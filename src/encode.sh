#!/bin/bash
set -euo pipefail
# Prerequisite: bash src/run.sh stock. The renderer streams limited-range BT.709 YUV.
cd "$(dirname "$0")/.."
export PATH=/opt/homebrew/bin:$PATH
first=$1
last=$2
name=$3
width=$4
spp=$5
shadow=$6
fps=$7
encoder=$8
shutter=$9
mode=${10:-reel}
case "$mode" in movie|reel) ;; *) exit 2;; esac
h=$((width*9/16))
ct=$((last-first))
[[ "$name" =~ ^[A-Za-z0-9_-]+$ ]] || { echo 'Invalid reel name' >&2; exit 2; }
if (( ct<=0 || first<0 || width<256 || width%32!=0 || spp<1 || fps<1 || shadow<128 )); then
  echo 'Invalid bounds. Use a multiple of 32 for the frame width.' >&2
  exit 2
fi
mkdir -p film
case "$encoder" in
high) args=(-c:v libx265 -pix_fmt yuv420p10le -preset medium -crf 15.2 -tag:v hvc1 -x265-params 'aq-mode=3:aq-strength=0.84:psy-rd=1.8:psy-rdoq=1.25:frame-threads=4:pools=16:open-gop=0:bframes=6:log-level=warning:repeat-headers=1:keyint=120');;
share) args=(-c:v libx264 -pix_fmt yuv420p -preset medium -crf 16.1 -threads 18 -g 60);;
proxy) args=(-c:v libx264 -pix_fmt yuv420p -preset veryfast -crf 17.2 -threads 12 -g 48);;
*) exit 2;;
esac
date
nice -n 6 build/cinema "$width" "$h" "$spp" "$shadow" "$fps" "$shutter" "$mode" "$first" "$ct" | nice -n 8 ffmpeg -y -nostdin -loglevel warning -f rawvideo -pix_fmt yuv420p10le -s:v "${width}x${h}" -r "$fps" -colorspace bt709 -color_primaries bt709 -color_trc iec61966-2-1 -color_range tv -chroma_sample_location center -i pipe:0 -an -vf 'setparams=range=limited:color_primaries=bt709:color_trc=iec61966-2-1:colorspace=bt709' "${args[@]}" -colorspace bt709 -color_primaries bt709 -color_trc iec61966-2-1 -color_range tv -chroma_sample_location center -video_track_timescale 60000 -movflags +faststart "film/$name.temp.mp4"
real=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "film/$name.temp.mp4")
if [ "$real" = "$ct" ]; then
  mv "film/$name.temp.mp4" "film/$name.mp4"
  ls -lh "film/$name.mp4"
  echo "$name $real frames complete"
  date
else echo "expected $ct, got $real" >&2; exit 2; fi
