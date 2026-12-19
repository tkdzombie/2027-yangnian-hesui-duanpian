#!/bin/bash
# Stand-alone portrait cut for sharing. Build the renderer before calling this script.
set -euo pipefail
cd "$(dirname "$0")/.."
export PATH=/opt/homebrew/bin:$PATH
mkdir -p film test build
case "${1:-final}" in
  final) width=1080; fps=60; spp=48; sw=3584; base=film/Chunling_2027_Vertical; preset=slow; crf=15.8;;
  proof) width=360; fps=24; spp=4; sw=1536; base=test/mobile-proof; preset=veryfast; crf=17.5;;
  *) exit 2;;
esac
height=$((width*16/9))
frames=$((30*fps))
clang++ -O3 -ffast-math -mcpu=native -std=c++20 src/mobile.cpp -o build/mobile
nice -n 8 build/mobile build/portrait.wav
color=(-color_range tv -colorspace bt709 -color_primaries bt709 -color_trc iec61966-2-1)
nice -n 7 build/cinema "$width" "$height" "$spp" "$sw" "$fps" .517 reel "$((400*fps))" "$frames" | \
  nice -n 8 ffmpeg -loglevel warning -nostdin -xerror -y -f rawvideo -pix_fmt yuv420p10le -s:v "${width}x${height}" \
    -r "$fps" "${color[@]}" -chroma_sample_location center -i pipe:0 -i build/portrait.wav \
    -map 0:v:0 -map 1:a:0 -vf 'scale=iw:ih:flags=accurate_rnd+full_chroma_int,format=yuv420p' \
    -c:v libx264 -threads:v 12 -preset "$preset" -crf "$crf" -g "$((fps*2))" "${color[@]}" \
    -bsf:v h264_metadata=colour_primaries=1:transfer_characteristics=13:matrix_coefficients=1:chroma_sample_loc_type=1 \
    -af 'volume=-0.82dB' -c:a aac -ar 48000 -b:a 320k -metadata title="春铃 · 三十秒贺岁" -metadata date=2027 -metadata:s:a:0 language=zxx \
    -video_track_timescale 60000 -movflags +faststart "$base.partial.mp4"
nb=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$base.partial.mp4")
if [ "$nb" != "$frames" ]; then echo "Bad frame count $nb"; exit 1; fi
mv "$base.partial.mp4" "$base.mp4"
ls -lh "$base.mp4"
bash src/run.sh meter "$base.mp4"
