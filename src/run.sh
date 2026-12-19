#!/bin/bash
# 春铃 | Standalone macOS entry point. Invoke from anywhere with bash.
set -euo pipefail
cd "$(dirname "$0")/.."
export PATH=/opt/homebrew/bin:$PATH
mkdir -p build test film
task="${1:-help}"
if [ "$#" -gt 0 ]; then shift; fi
case "$task" in
  check)
    for tool in clang++ ffmpeg ffprobe python3; do command -v "$tool"; done
    sw_vers
    clang++ --version
    ffmpeg -version | sed -n '1p'
    ffmpeg -hide_banner -encoders | grep -E 'libx264 |libx265 |aac |alac '
    ;;
  stock)
    if [ "${1:-both}" != plates ]; then
      build/cinema 640 360 8 2048 60 .48 stock 0 300 >build/memory.next
      mv build/memory.next build/memory.rgba
    fi
    if [ "${1:-both}" != memory ]; then
      build/cinema 3072 1728 36 4096 60 .48 stock 300 12 >build/plates.next
      mv build/plates.next build/plates.rgba
    fi
    if [ "${1:-both}" = both ]; then bash src/run.sh contact; fi
    ;;
  sculpture)
    mkdir -p build/stills
    build/cinema exhibit
    ;;
  gallery)
    bash src/run.sh sculpture
    if [ ! -s film/Chunling_2027_Card.jpg ]; then bash src/run.sh card; fi
    variant=${1:-auto}
    if [ "$variant" = auto ]; then
      if [ -s film/Chunling_2027_4K60.mp4 ] && [ -s film/score.wav ]; then variant=live;else variant=still;fi
    fi
    case "$variant" in
      still) python3 -I src/album.py;;
      live)
        bash src/seconds.sh
        python3 -I src/album.py build/seconds/index.json
        ;;
      *) echo 'Use gallery still, live, or auto.' >&2; exit 2;;
    esac
    ;;
  contact)
    build/cinema 384 216 7 1792 60 .48 contact 0 348 >build/positive.next
    mv build/positive.next build/positive.rgba
    ;;
  compile)
    clang++ -O3 -ffast-math -mcpu=native -std=c++20 -fobjc-arc \
      -framework Metal -framework Foundation -framework ImageIO -framework CoreGraphics -framework CoreText \
      src/camera.mm -o build/cinema
    ;;
  soundtrack)
    clang++ -O3 -ffast-math -mcpu=native -std=c++20 src/cutmusic.cpp -o build/rewind
    nice -n 8 build/rewind "$@"
    bash src/run.sh meter "$1"
    ;;
  blocking)
    clang++ -O3 -ffast-math -mcpu=native -std=c++20 -fobjc-arc \
      -framework Metal -framework Foundation -framework ImageIO -framework CoreGraphics -framework CoreText \
      src/blocking.mm -o build/blocking
    nice -n 8 build/blocking build/blocking.next
    mv build/blocking.next build/blocking.bin
    ;;
  headphones)
    bash src/run.sh blocking
    clang++ -O3 -ffast-math -mcpu=native -std=c++20 -DCHUNLING_HEADPHONES src/cutmusic.cpp -o build/headphones
    nice -n 8 build/headphones build/space.wav 0 300 2.04 mix
    bash src/run.sh meter build/space.wav
    ;;
  score)
    bash src/run.sh soundtrack film/score.wav 0 300 "${1:-2.04}" mix
    ;;
  test)
    bash src/run.sh check
    bash src/run.sh compile
    bash src/run.sh stock
    build/cinema 1024 576 8 2048 60 .48 frame \
      10.6 test/opening.jpg 20.03 test/lamb.jpg 90.21 test/loop.jpg 125.41 test/paper.jpg \
      205.17 test/thread.jpg 229.74 test/light.jpg 270.84 test/fireworks.jpg 297.39 test/card.jpg
    bash src/run.sh soundtrack test/test.wav 196 211 2.04 mix
    bash src/encode.sh 1193 1209 testclip 1024 6 2048 60 high .48 reel
    bash src/run.sh inspect testclip
    ;;
  film)
    bash src/run.sh check
    bash src/run.sh compile
    bash src/run.sh stock
    bash src/run.sh score
    bash src/run.sh headphones
    bash src/reels.sh
    bash src/package.sh master
    bash src/package.sh share
    bash src/run.sh audit 4K60 1080p
    ;;
  extras)
    bash src/package.sh music
    bash src/package.sh pocket
    bash src/run.sh art
    bash src/run.sh gallery
    bash src/mobile.sh final
    bash src/run.sh audit OST Vertical Pocket
    ;;
  all)
    bash src/run.sh film
    bash src/run.sh extras
    bash src/run.sh inspect Chunling_2027_4K60 Chunling_2027_1080p Chunling_2027_Pocket Chunling_2027_Vertical
    ;;
  reels|encode|package|mobile)
    bash "src/$task.sh" "$@"
    ;;
  audit)
    nice -n 8 python3 -I src/audit.py "$@"
    ;;
  inspect)
    nice -n 8 python3 -I src/checkframes.py "$@"
    ;;
  art)
    build/cinema 5120 2880 144 6144 60 0 frame 301 film/Chunling_2027_Cover.jpg
    build/cinema 3600 5400 144 6144 60 0 frame 302 film/Chunling_2027_Poster.jpg
    bash src/run.sh card
    ;;
  card)
    build/cinema 3840 2160 144 6144 60 0 frame 297.37 film/Chunling_2027_Card.jpg
    ;;
  scan)
    width=$1
    n=$2
    sw=$3
    shift 3
    args=()
    archive=()
    for tick in "$@"; do
      args+=("$tick" "test/tn$tick.jpg")
      archive+=("test/tn$tick.jpg")
    done
    build/cinema "$width" "$((width*9/16))" "$n" "$sw" 60 .48 frame "${args[@]}"
    COPYFILE_DISABLE=1 tar --no-xattrs -cf test/proofs.tar "${archive[@]}"
    ;;
  stills) build/cinema "$@";;
  meter)
    for filepath in "$@"; do
      echo "$filepath"
      nice -n 8 ffmpeg -hide_banner -nostdin -i "$filepath" -vn -af 'ebur128=peak=true:framelog=verbose' -f null - 2>&1 | tail -14
    done
    ;;
  status)
    for job in "$@"; do
      echo "$job"
      tail -3 "build/$job.log"
    done
    df -h . | tail -1
    ;;
  help)
    echo 'bash src/run.sh test | film | extras | all'
    echo 'Steps: check, compile, stock, score, headphones, reels, encode, package, mobile, audit, inspect, art, gallery [auto|still|live], stills, meter'
    ;;
  *) echo "Unknown task $task" >&2; exit 2;;
esac
