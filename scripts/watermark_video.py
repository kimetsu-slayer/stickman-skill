"""
Reusable Anti-Theft Watermark Applicator for Kwentukutu (@kwentukutu) 1080x1920 Masters.
Overlays brand/kwentukutu/watermark_1080x1920.png cleanly via FFmpeg with zero audio re-encode.

Usage:
  .venv\Scripts\python.exe scripts\watermark_video.py films\out\ep002_slug\ep002_slug.mp4
"""
import argparse
import os
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_WM = ROOT / "brand" / "kwentukutu" / "watermark_1080x1920.png"


def find_ffmpeg() -> str:
    if shutil.which("ffmpeg"):
        return "ffmpeg"
    base = Path(os.environ.get("LOCALAPPDATA", "")) / "Microsoft" / "WinGet"
    for p in base.glob("Packages/*FFmpeg*/*/bin/ffmpeg.exe"):
        return str(p)
    raise SystemExit("ffmpeg not found in PATH or WinGet Packages")


def main() -> None:
    ap = argparse.ArgumentParser(description="Overlay Kwentukutu watermark onto a 1080x1920 .mp4 master.")
    ap.add_argument("input_mp4", help="Path to source 1080x1920 .mp4")
    ap.add_argument("--watermark", default=str(DEFAULT_WM), help="Path to 1080x1920 transparent PNG watermark")
    ap.add_argument("--out", default="", help="Optional output path (default: <stem>_kwentukutu.mp4)")
    args = ap.parse_args()

    src = Path(args.input_mp4)
    wm = Path(args.watermark)
    if not src.exists():
        raise SystemExit(f"Source video not found: {src}")
    if not wm.exists():
        raise SystemExit(f"Watermark PNG not found: {wm}")

    dst = Path(args.out) if args.out else src.with_name(f"{src.stem}_kwentukutu.mp4")
    ffmpeg = find_ffmpeg()
    cmd = [
        ffmpeg, "-y",
        "-i", str(src),
        "-i", str(wm),
        "-filter_complex", "[0:v][1:v]overlay=0:0:format=auto",
        "-c:v", "libx264", "-crf", "17", "-preset", "medium", "-pix_fmt", "yuv420p",
        "-c:a", "copy",
        "-movflags", "+faststart",
        str(dst),
    ]
    subprocess.run(cmd, check=True)
    print(f"Saved watermarked HD master: {dst} ({dst.stat().st_size / 1e6:.1f} MB)")


if __name__ == "__main__":
    main()
