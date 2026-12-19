#!/bin/bash
# From frame-accurate segment boundaries to the original 4K and shareable editions.
set -euo pipefail
cd "$(dirname "$0")/.."
export PATH=/opt/homebrew/bin:$PATH
mkdir -p test build film
full=film/Chunling_2027_4K60
share=film/Chunling_2027_1080p
pocket=film/Chunling_2027_Pocket
origin=film/Chunling_2027_OST
audio=build/film_mix.m4a
ears=build/headphone_mix.m4a
finalize() {
  local base=$1 count=$2 actual
  actual=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$base.partial.mp4")
  if [ "$actual" != "$count" ]; then echo "Wrong frame count $actual / $count"; exit 1; fi
  mv "$base.partial.mp4" "$base.mp4"
  ls -lh "$base.mp4"
}
make_list() {
  local n
  echo 'ffconcat version 1.0'
  for n in "$@"; do
    [[ "$n" =~ ^[A-Za-z0-9_-]+$ ]] || { echo 'Invalid reel name' >&2; exit 2; }
    if [ ! -s "film/$n.mp4" ]; then echo "Missing segment $n" >&2; exit 2; fi
    printf 'file ../film/%s.mp4\n' "$n"
  done
}
ff() { nice -n 8 ffmpeg -hide_banner -loglevel warning -nostdin -xerror -y "$@"; }
param=(-movflags +faststart -video_track_timescale 60000 -metadata:s:v:0 language=und -metadata:s:a:0 language=zxx)
printf -v first "%-152s" spring00
printf -v second "%-152s" spring01
labels=(-metadata:s:a:0 "title=${first// /_}" -metadata:s:a:0 'handler_name=立体声' -metadata:s:a:1 "title=${second// /_}" -metadata:s:a:1 'handler_name=双耳空间声 · 耳机' -metadata:s:a:1 language=zxx -disposition:a:0 default -disposition:a:1 0)
video=(-c:v libx264 -pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc iec61966-2-1 -color_range tv -g 60)
# The renderer bakes an sRGB transfer function before the YUV matrix. Carry it into both VUI and nclx.
mastervideo=(-c:v copy -tag:v hvc1 -bsf:v hevc_metadata=colour_primaries=1:transfer_characteristics=13:matrix_coefficients=1:chroma_sample_loc_type=1 -colorspace bt709 -color_primaries bt709 -color_trc iec61966-2-1 -color_range tv)
avcmark=(-bsf:v h264_metadata=colour_primaries=1:transfer_characteristics=13:matrix_coefficients=1)
case "${1:-master}" in
music)
  clang++ -O3 -ffast-math -mcpu=native -std=c++20 src/cutmusic.cpp -o build/rewind
  nice -n 8 build/rewind build/instrumental.wav 0 300 2.04 music
  ff -i build/instrumental.wav -i src/chapters.ffmeta -map 0:a -map_metadata 1 -map_chapters 1 \
    -metadata title="春铃 · 电影原声配乐" -metadata genre=Soundtrack -c:a alac -sample_fmt s32p -movflags +faststart "$origin.m4a"
  bash src/run.sh meter "$origin.m4a"
  ls -lh "$origin.m4a"
  ;;
mix)
  ff -i film/score.wav -map 0:a:0 -c:a aac -b:a 320k -ar 48000 -metadata title="春铃" "$audio"
  ff -i build/space.wav -map 0:a:0 -c:a aac -b:a 320k -ar 48000 -metadata title='春铃 · 耳机' "$ears"
  bash src/run.sh meter "$audio" "$ears"
  ;;
earproof)
  ff -ss 16 -i film/NeedleE.mp4 -ss 190 -i film/score.wav -ss 190 -i build/space.wav \
    -map 0:v -map 1:a:0 -map 2:a:0 -t 28 -vf 'fps=30,scale=1920:1080:flags=lanczos+accurate_rnd,format=yuv420p,fade=t=in:d=0.32,fade=t=out:st=27.5:d=0.5' \
    "${video[@]}" -preset fast -crf 16.5 "${avcmark[@]}" -af 'afade=t=in:d=0.35,afade=t=out:st=27.41:d=0.59' \
    -c:a aac -ar 48000 -b:a 320k "${param[@]}" "${labels[@]}" -metadata title='春铃 · 一线牵春' test/Ears.mp4
  python3 src/tracknames.py test/Ears.mp4
  ffprobe -v error -show_entries stream=index,codec_name,nb_frames,duration:stream_disposition=default:stream_tags=title,handler_name -of compact test/Ears.mp4
  ff -i test/Ears.mp4 -map 0 -f null -
  ;;
master)
  shift || true
  if [ "$#" = 0 ]; then set -- NeedleA NeedleB NeedleC NeedleD NeedleE NeedleF NeedleG NeedleH; fi
  make_list "$@" >build/reels.ffconcat
  bash src/package.sh mix
  ff -f concat -safe 0 -i build/reels.ffconcat -i "$audio" -i "$ears" -i src/chapters.ffmeta -map 0:v:0 -map 1:a:0 -map 2:a:0 \
    -map_metadata 3 -map_chapters 3 "${mastervideo[@]}" -c:a copy "${param[@]}" "${labels[@]}" "$full.partial.mp4"
  python3 src/tracknames.py "$full.partial.mp4"
  finalize "$full" 18000
  ;;
share)
  ff -i "$full.mp4" -map 0:v:0 -map 0:a:0 -map_metadata 0 -map_chapters 0 \
    -vf "fps=30,scale=1920:1080:flags=lanczos+accurate_rnd,format=yuv420p" "${video[@]}" -preset slow -crf 16.4 "${avcmark[@]}" \
    -c:a copy "${param[@]}" "$share.partial.mp4"
  finalize "$share" 9000
  ;;
pocket)
  # Five minutes under 100 MB. Weight complex shots across the full reel.
  sizing=(-map 0:v:0 -vf 'fps=30,scale=1280:720:flags=lanczos+accurate_rnd,format=yuv420p'
    "${video[@]}" -threads:v 12 -preset slower -profile:v high -level:v 3.1
    -b:v 2330k -maxrate:v 7800k -bufsize:v 11200k
    -x264-params 'aq-mode=3:aq-strength=0.91:qcomp=0.71:ref=5:bframes=5:rc-lookahead=60'
    -passlogfile build/pocket)
  ff -i "$full.mp4" "${sizing[@]}" -map_chapters -1 -an -pass 1 -f null -
  ff -i "$full.mp4" "${sizing[@]}" -map_chapters -1 -map_metadata -1 -an -pass 2 \
    "${avcmark[@]}" -movflags +faststart -video_track_timescale 60000 build/pocket-video.mp4
  bash src/package.sh pocketmux
  ;;
pocketmux)
  # Reuse the untouched 320 kb/s stereo stream when it fits. The video
  # encoder may allocate slightly different numbers of bits across versions.
  bind_audio() {
    local from=$1
    shift
    ff -i build/pocket-video.mp4 -i "$from" -i src/chapters.ffmeta \
      -map 0:v:0 -map 1:a:0 -map_metadata 2 -map_chapters 2 -c:v copy "$@" \
      "${param[@]}" -metadata:s:a:0 handler_name=立体声 "$pocket.partial.mp4"
  }
  bind_audio "$full.mp4" -c:a copy
  if (( $(wc -c <"$pocket.partial.mp4") >= 100000000 )); then
    bind_audio film/score.wav -c:a aac -b:a 192k -ar 48000
  fi
  python3 -I -c 'import pathlib,sys; assert pathlib.Path(sys.argv[1]).stat().st_size < 100000000' "$pocket.partial.mp4"
  finalize "$pocket" 9000
  ;;
*) exit 2;;
esac
