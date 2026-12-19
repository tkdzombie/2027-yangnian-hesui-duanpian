#!/bin/bash
# The 348 regular prints were exposed at half-second intervals. With an
# IDR every 15 frames any two adjacent blocks can become a one-second film.
# The bridge and greeting card get separate, higher-resolution exposures.
set -euo pipefail
cd "$(dirname "$0")/.."
export PATH=/opt/homebrew/bin:$PATH
movie="${1:-film/Chunling_2027_4K60.mp4}"
out="${2:-build/seconds}"
test -s "$movie"
test -s film/score.wav
mkdir -p "$out"
ff() { nice -n 10 ffmpeg -v warning -nostdin -xerror -y "$@"; }
common=(-map_metadata -1 -map_chapters -1 -an -sn -dn -c:v libx264 -preset slow -threads:v 6
  -g 15 -keyint_min 15 -sc_threshold 0 -bf 0 -x264-params 'open-gop=0' -video_track_timescale 60000
  -pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc iec61966-2-1 -color_range tv)
# All three seeks target the nearest exposure centre on a 60 fps master.
scale='flags=lanczos+accurate_rnd,setsar=1,format=yuv420p'
ff -ss 0.233 -t 174.636 -i "$movie" -map 0:v:0 \
  -vf "setpts=PTS-STARTPTS,fps=30,scale=416:234:$scale" -frames:v 5235 \
  "${common[@]}" -crf 24.25 "$out/small.mp4"
one="setpts=PTS-STARTPTS,fps=30,trim=end_frame=30,scale=1152:648:$scale"
ff -ss 218.033 -t 1.136 -i "$movie" -ss 297.366 -t 1.136 -i "$movie" \
  -filter_complex "[0:v:0]${one}[a];[1:v:0]${one}[b];[a][b]concat=n=2:v=1:a=0[v]" -map '[v]' \
  "${common[@]}" -crf 18.5 "$out/large.mp4"
ls -lh "$out/"{small,large}.mp4
nice -n 10 python3 -I src/moments.py "$out"
