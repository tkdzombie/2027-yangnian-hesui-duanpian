#!/bin/bash
# The foreground render command. Atomic publication after each complete reel.
set -euo pipefail
cd "$(dirname "$0")/.."
export PATH=/opt/homebrew/bin:$PATH
if [ "$#" = 0 ]; then set -- NeedleA NeedleB NeedleC NeedleD NeedleE NeedleF NeedleG NeedleH; fi
for name in "$@"; do
  case "$name" in
    NeedleA) start=0; end=2880;;
    NeedleB) start=2880; end=6180;;
    NeedleC) start=6180; end=8322;;
    NeedleD) start=8322; end=10440;;
    NeedleE) start=10440; end=13080;;
    NeedleF) start=13080; end=14580;;
    NeedleG) start=14580; end=16800;;
    NeedleH) start=16800; end=18000;;
    *) echo "Invalid reel $name"; exit 2;;
  esac
  dst="film/$name.mp4"
  if [ -s "$dst" ]; then
    val=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames,width,height,codec_name,pix_fmt,color_transfer -of csv=p=0 "$dst")
    if [ "$val" = "hevc,3840,2160,yuv420p10le,iec61966-2-1,$((end-start))" ]; then
      echo "Complete reel on disk. Skipping $dst."
      continue
    fi
    echo "A different movie already exists at $dst. Move it to keep it." >&2
    exit 2
  fi
  echo "Starting $name from $start to $end"
  bash src/encode.sh "$start" "$end" "$name" 3840 72 4608 60 high .48 reel
done
