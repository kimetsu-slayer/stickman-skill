"""
YouTube R&D Collector for Stickman Stories PH
---------------------------------------------
Collects video titles, URLs, durations, and view counts from target YouTube
channels or search queries.

Supports two sanctioned modes:
1. Catalog mode (default): Fast flat listing of videos/views/durations.
2. Enriched API mode (when YOUTUBE_API_KEY env var or --api-key is set):
   Uses the official YouTube Data API v3 to fetch exact stats, channel
   subscriber counts (Outlier Score), and top viewer comments with no bot blocks.

Optional: Pass --with-transcripts to attempt public caption retrieval via
youtube-transcript-api (note: some networks/IPs may be blocked by YouTube).

Usage examples:
  python youtube_rnd_scraper.py --channel "https://www.youtube.com/@BarangayLS971/videos" --limit 15 --scan-pool 40
  python youtube_rnd_scraper.py --search "stickman story tagalog" --limit 15
  python youtube_rnd_scraper.py --channel "https://www.youtube.com/@MOREntertainmentPH/videos" --limit 15 --api-key YOUR_KEY
"""

import argparse
import json
import os
import re
import time
from datetime import datetime
from pathlib import Path
from typing import Any, Dict, List, Optional

import requests
import yt_dlp

try:
    from youtube_transcript_api import YouTubeTranscriptApi
except ImportError:
    YouTubeTranscriptApi = None


RAW_DIR = Path(__file__).resolve().parent.parent / "raw"
RAW_DIR.mkdir(parents=True, exist_ok=True)
PROJECT_ROOT = Path(__file__).resolve().parent.parent.parent
YT_API_BASE = "https://www.googleapis.com/youtube/v3"


def load_dotenv() -> None:
    """Lightweight .env loader (handles UTF-8 BOM, no external dependency required)."""
    env_file = PROJECT_ROOT / ".env"
    if not env_file.exists():
        return
    for raw_line in env_file.read_text(encoding="utf-8-sig").splitlines():
        line = raw_line.strip()
        if not line or line.startswith("#") or "=" not in line:
            continue
        key, val = line.split("=", 1)
        key = key.strip()
        val = val.strip().strip('"').strip("'")
        if key and val and not os.getenv(key):
            os.environ[key] = val


def slugify(text: str) -> str:
    text = text.lower().strip()
    text = re.sub(r"[^a-z0-9]+", "-", text)
    return text.strip("-")[:60] or "export"


def list_entries(url_or_query: str, limit: int, is_search: bool) -> List[Dict[str, Any]]:
    """Fast flat listing of video entries (titles, IDs, view counts, durations)."""
    target = f"ytsearch{limit}:{url_or_query}" if is_search else url_or_query
    ydl_opts = {
        "quiet": True,
        "no_warnings": True,
        "extract_flat": "in_playlist",
        "playlistend": limit,
        "ignoreerrors": True,
    }
    with yt_dlp.YoutubeDL(ydl_opts) as ydl:
        info = ydl.extract_info(target, download=False)
    if not info:
        return []
    channel_title = info.get("channel") or info.get("uploader") or info.get("title")
    entries = info.get("entries") or [info]
    cleaned = []
    for e in entries:
        if not e or not e.get("id"):
            continue
        vid = e["id"]
        cleaned.append({
            "id": vid,
            "url": f"https://www.youtube.com/watch?v={vid}",
            "title": e.get("title"),
            "channel": e.get("channel") or e.get("uploader") or (None if is_search else channel_title),
            "duration_sec": e.get("duration"),
            "view_count": e.get("view_count") or 0,
        })
    return cleaned


def enrich_with_youtube_api(videos: List[Dict[str, Any]], api_key: str, max_comments: int = 5) -> None:
    """Enrich video entries using the official YouTube Data API v3."""
    if not videos:
        return
    ids = [v["id"] for v in videos]
    # Batch video stats (up to 50 IDs per request)
    stats_map: Dict[str, Dict[str, Any]] = {}
    channel_ids = set()
    for i in range(0, len(ids), 50):
        batch = ",".join(ids[i : i + 50])
        resp = requests.get(
            f"{YT_API_BASE}/videos",
            params={"part": "snippet,statistics", "id": batch, "key": api_key},
            timeout=20,
        )
        resp.raise_for_status()
        for item in resp.json().get("items", []):
            vid = item["id"]
            sn = item.get("snippet", {})
            st = item.get("statistics", {})
            cid = sn.get("channelId")
            if cid:
                channel_ids.add(cid)
            stats_map[vid] = {
                "channel": sn.get("channelTitle"),
                "channel_id": cid,
                "published_at": sn.get("publishedAt"),
                "view_count": int(st.get("viewCount", 0)),
                "like_count": int(st.get("likeCount", 0)),
                "comment_count": int(st.get("commentCount", 0)),
                "tags": (sn.get("tags") or [])[:15],
            }

    # Batch channel subscriber counts
    subs_map: Dict[str, int] = {}
    cid_list = list(channel_ids)
    for i in range(0, len(cid_list), 50):
        batch = ",".join(cid_list[i : i + 50])
        resp = requests.get(
            f"{YT_API_BASE}/channels",
            params={"part": "statistics", "id": batch, "key": api_key},
            timeout=20,
        )
        resp.raise_for_status()
        for item in resp.json().get("items", []):
            subs_map[item["id"]] = int(item.get("statistics", {}).get("subscriberCount", 0))

    for v in videos:
        extra = stats_map.get(v["id"])
        if extra:
            v.update(extra)
            subs = subs_map.get(extra.get("channel_id") or "", 0)
            v["channel_subs"] = subs
            v["outlier_score"] = round(v["view_count"] / subs, 2) if subs > 0 else None

        if max_comments > 0:
            try:
                c_resp = requests.get(
                    f"{YT_API_BASE}/commentThreads",
                    params={
                        "part": "snippet",
                        "videoId": v["id"],
                        "order": "relevance",
                        "maxResults": min(max_comments, 20),
                        "textFormat": "plainText",
                        "key": api_key,
                    },
                    timeout=20,
                )
                if c_resp.status_code == 200:
                    comments = []
                    for item in c_resp.json().get("items", []):
                        top = item.get("snippet", {}).get("topLevelComment", {}).get("snippet", {})
                        comments.append({
                            "author": top.get("authorDisplayName"),
                            "likes": top.get("likeCount", 0),
                            "text": (top.get("textDisplay") or "").replace("\n", " ").strip()[:350],
                        })
                    v["top_comments"] = comments
            except Exception:
                v["top_comments"] = []


def fetch_transcript(video_id: str, languages: List[str]) -> Dict[str, Any]:
    """Optional public caption fetch via youtube-transcript-api."""
    if YouTubeTranscriptApi is None:
        return {"available": False, "error": "youtube-transcript-api not installed"}
    try:
        api = YouTubeTranscriptApi()
        transcript_list = api.list(video_id)
        chosen = None
        for lang in languages:
            try:
                chosen = transcript_list.find_transcript([lang])
                break
            except Exception:
                pass
        if chosen is None:
            for t in transcript_list:
                chosen = t
                break
        if chosen is None:
            return {"available": False, "error": "no transcripts"}
        fetched = chosen.fetch()
        snippets = [
            {
                "start": getattr(s, "start", 0),
                "text": getattr(s, "text", "").replace("\n", " ").strip(),
            }
            for s in fetched
        ]
        hook_15s = " ".join(s["text"] for s in snippets if s["start"] <= 15.0 and s["text"]).strip()
        full_text = " ".join(s["text"] for s in snippets if s["text"]).strip()
        return {
            "available": True,
            "language": getattr(chosen, "language_code", None),
            "hook_15s": hook_15s,
            "full_text": full_text,
            "char_count": len(full_text),
        }
    except Exception as exc:
        return {"available": False, "error": type(exc).__name__}


def main() -> None:
    load_dotenv()
    parser = argparse.ArgumentParser(description="YouTube R&D Collector for Stickman Stories PH")
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--channel", help="YouTube channel /videos or /shorts URL")
    group.add_argument("--search", help="YouTube search query")
    parser.add_argument("--limit", type=int, default=15, help="Videos to include in report")
    parser.add_argument("--scan-pool", type=int, default=40, help="Channel videos to scan before sorting")
    parser.add_argument("--sort", choices=["default", "views"], default="views")
    parser.add_argument("--api-key", default=os.getenv("YOUTUBE_API_KEY"), help="Optional official YouTube Data API v3 key")
    parser.add_argument("--comments", type=int, default=5, help="Top comments per video (requires --api-key)")
    parser.add_argument("--with-transcripts", action="store_true", help="Attempt public transcript download")
    parser.add_argument("--delay", type=float, default=1.0)
    parser.add_argument("--label", help="Custom output prefix")
    args = parser.parse_args()

    is_search = bool(args.search)
    source = args.search if is_search else args.channel
    pool_size = args.limit if is_search else max(args.limit, args.scan_pool)

    print(f"[1/3] Scanning catalog from: {source} (pool={pool_size})...")
    entries = list_entries(source, limit=pool_size, is_search=is_search)
    print(f"      Found {len(entries)} videos.")

    if args.sort == "views":
        entries.sort(key=lambda e: e.get("view_count") or 0, reverse=True)
    selected = entries[: args.limit]

    if args.api_key:
        print(f"[2/3] Enriching {len(selected)} videos via official YouTube Data API v3...")
        enrich_with_youtube_api(selected, args.api_key, max_comments=args.comments)
    else:
        print("[2/3] Catalog mode (set YOUTUBE_API_KEY for subs/outlier scores & top comments).")

    if args.with_transcripts:
        print("      Attempting public caption lookup...")
        for idx, v in enumerate(selected, start=1):
            v["transcript"] = fetch_transcript(v["id"], ["tl", "fil", "en"])
            if v["transcript"].get("error") == "RequestBlocked":
                print("      [STOP] YouTube blocked unauthenticated transcript fetches from this IP.")
                break
            if idx < len(selected) and args.delay > 0:
                time.sleep(args.delay)

    timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
    prefix = slugify(args.label or (f"search-{args.search}" if is_search else source.split("@")[-1]))
    json_path = RAW_DIR / f"yt_{prefix}_{timestamp}.json"
    md_path = RAW_DIR / f"yt_{prefix}_{timestamp}_summary.md"

    payload = {
        "source": source,
        "mode": "search" if is_search else "channel",
        "enriched_with_api": bool(args.api_key),
        "scraped_at": datetime.now().isoformat(),
        "count": len(selected),
        "videos": selected,
    }
    json_path.write_text(json.dumps(payload, ensure_ascii=False, indent=2), encoding="utf-8")

    lines = [
        f"# YouTube R&D Catalog: `{source}`",
        f"- Collected: {datetime.now().strftime('%Y-%m-%d %H:%M')} | Videos: {len(selected)} | API Enriched: {bool(args.api_key)}",
        "",
        "| # | Title | Channel | Views | Duration (s) | Link |",
        "| :--- | :--- | :--- | ---: | ---: | :--- |",
    ]
    for i, v in enumerate(selected, start=1):
        title = (v.get("title") or "").replace("|", "-")
        ch = (v.get("channel") or "-").replace("|", "-")
        views = f"{v.get('view_count', 0):,}"
        dur = v.get("duration_sec") or "-"
        lines.append(f"| {i} | {title} | {ch} | {views} | {dur} | [Watch]({v.get('url')}) |")

    if args.api_key:
        lines.append("\n## Top Comments & Outlier Highlights\n")
        for i, v in enumerate(selected, start=1):
            lines.append(f"### {i}. {v.get('title')} (Outlier: {v.get('outlier_score')}x)")
            for c in (v.get("top_comments") or [])[:3]:
                lines.append(f"- ({c['likes']} likes) {c['text'][:200]}")
            lines.append("")

    md_path.write_text("\n".join(lines), encoding="utf-8")
    print(f"[3/3] Done! Saved:\n      - {json_path}\n      - {md_path}")


if __name__ == "__main__":
    main()
