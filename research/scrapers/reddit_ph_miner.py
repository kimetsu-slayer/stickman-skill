"""
Reddit PH Theme & Conflict Miner (R&D Only)
-------------------------------------------
Fetches high-engagement post titles & discussion metrics from Pinoy subreddits
to discover what real-life emotions, humor, and moral dilemmas spark the most
comments and debate in the Philippines.

Note: Used strictly for theme/trigger pattern analysis—never copy personal posts.
Write 100% original fictionalized scripts inspired by recurring Pinoy dynamics.

Usage:
  python reddit_ph_miner.py --subreddits OffMyChestPH AkoBaYungGago CasualPH AskPH --time month --limit 15
"""

import argparse
import json
import time
from datetime import datetime
from pathlib import Path
from typing import Any, Dict, List

import requests

RAW_DIR = Path(__file__).resolve().parent.parent / "raw"
RAW_DIR.mkdir(parents=True, exist_ok=True)

HEADERS = {
    "User-Agent": "StickmanStoriesPH-Research/0.1 (educational content trend study)"
}


def fetch_subreddit_top(subreddit: str, timeframe: str, limit: int) -> List[Dict[str, Any]]:
    url = f"https://www.reddit.com/r/{subreddit}/top.json"
    params = {"t": timeframe, "limit": limit}
    resp = requests.get(url, headers=HEADERS, params=params, timeout=20)
    resp.raise_for_status()
    data = resp.json()
    posts = []
    for child in data.get("data", {}).get("children", []):
        p = child.get("data", {})
        if p.get("stickied") or p.get("over_18"):
            continue
        score = p.get("score", 0)
        num_comments = p.get("num_comments", 0)
        # Comment-to-upvote ratio indicates debate/controversy/relatability!
        debate_ratio = round(num_comments / max(score, 1), 2)
        posts.append({
            "subreddit": subreddit,
            "title": p.get("title", "").strip(),
            "flair": p.get("link_flair_text"),
            "score": score,
            "upvote_ratio": p.get("upvote_ratio"),
            "num_comments": num_comments,
            "debate_ratio": debate_ratio,
            "permalink": f"https://www.reddit.com{p.get('permalink', '')}",
            "snippet": (p.get("selftext") or "").replace("\n", " ").strip()[:240],
        })
    return posts


def main() -> None:
    parser = argparse.ArgumentParser(description="Reddit PH Theme Miner for R&D")
    parser.add_argument("--subreddits", nargs="+", default=["OffMyChestPH", "AkoBaYungGago", "CasualPH", "AskPH"])
    parser.add_argument("--time", choices=["day", "week", "month", "year", "all"], default="month")
    parser.add_argument("--limit", type=int, default=15)
    parser.add_argument("--delay", type=float, default=2.0)
    args = parser.parse_args()

    all_posts: List[Dict[str, Any]] = []
    for idx, sub in enumerate(args.subreddits, start=1):
        print(f"({idx}/{len(args.subreddits)}) Mining r/{sub} (top/{args.time})...")
        try:
            posts = fetch_subreddit_top(sub, args.time, args.limit)
            all_posts.extend(posts)
            print(f"      Collected {len(posts)} SFW posts.")
        except Exception as exc:
            print(f"      [WARN] Failed r/{sub}: {exc}")
        if idx < len(args.subreddits):
            time.sleep(args.delay)

    timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
    json_path = RAW_DIR / f"reddit_ph_{args.time}_{timestamp}.json"
    md_path = RAW_DIR / f"reddit_ph_{args.time}_{timestamp}_summary.md"

    json_path.write_text(json.dumps({"mined_at": datetime.now().isoformat(), "posts": all_posts}, ensure_ascii=False, indent=2), encoding="utf-8")

    # Sort by comments descending for summary
    by_comments = sorted(all_posts, key=lambda x: x["num_comments"], reverse=True)
    lines = [
        f"# Reddit PH Engagement Patterns (top/{args.time})",
        f"- Mined: {datetime.now().strftime('%Y-%m-%d %H:%M')}",
        f"- Total SFW posts: {len(all_posts)}",
        "",
        "## Most Commented Threads (Comment-Magnet Signals)",
        "",
    ]
    for i, p in enumerate(by_comments[:25], start=1):
        lines.append(f"{i}. **[r/{p['subreddit']}]** {p['title']}")
        lines.append(f"   - Upvotes: {p['score']:,} | Comments: {p['num_comments']:,} | Debate Ratio: {p['debate_ratio']} | Flair: {p['flair']}")
    md_path.write_text("\n".join(lines), encoding="utf-8")
    print(f"Done! Saved:\n - {json_path}\n - {md_path}")


if __name__ == "__main__":
    main()
