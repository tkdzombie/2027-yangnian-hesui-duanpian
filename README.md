# 2027羊年贺岁短片

**《春铃》**　·　丁未羊年　·　原创三维动画　·　05:00

[![《春铃》海报。系着红围巾的小羊跃出钟面，脚下是一条记录了旅途的胶片。](.github/cover.jpg)](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/tag/v1.0.0)

除夕夜，倒数停在了「1」。桥上的三只小羊一同跃起，只有一只落下来。它踩在了银幕外的黑边上。

**[下载 4K 正片](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/download/v1.0.0/Chunling_2027_4K60.mp4)　·　[下载五分钟手机版](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/download/v1.0.0/Chunling_2027_Pocket.mp4)　·　[浏览全部文件](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/tag/v1.0.0)**

## 选一个版本

| 影片 | 片长 | 格式 | 文件大小 |
| --- | --- | --- | ---: |
| [4K 正片](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/download/v1.0.0/Chunling_2027_4K60.mp4) | 05:00 | 3840 × 2160 · 60 fps · 10 位 HEVC · 双音轨 | 1.36 GB |
| [1080p 兼容版](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/download/v1.0.0/Chunling_2027_1080p.mp4) | 05:00 | 1920 × 1080 · 30 fps · H.264 | 533 MB |
| [720p 手机版](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/download/v1.0.0/Chunling_2027_Pocket.mp4) | 05:00 | 1280 × 720 · 30 fps · H.264 | 99.9 MB |
| [竖屏贺岁](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/download/v1.0.0/Chunling_2027_Vertical.mp4) | 00:30 | 1080 × 1920 · 60 fps · 独立构图和编曲 | 78.7 MB |

三个完整版本都带有十二个章节和同一条立体声音轨。戴上耳机观看 4K 版时，可以在播放器里选第二条音轨「双耳空间声 · 耳机」。听听开场消失的一秒，在哪儿重新响了起来。

## 看完再玩

下载 [互动彩蛋《回望》](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/download/v1.0.0/Chunling_2027_Gallery.html)，保存为 HTML 文件，用浏览器离线打开。

- 拖动镜头，试着自己找到 03:38 之后的三个视角。5,721 张画格始终留在原位。
- 点开一张照片，按「还它一秒」。打开声音，可以听见照片里那一刻的配乐和动作声。
- 走到最后一个视角，看看数字零里藏着什么。

另有 [无损原声](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/download/v1.0.0/Chunling_2027_OST.m4a)、[横版封面](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/download/v1.0.0/Chunling_2027_Cover.jpg)、[竖版海报](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/download/v1.0.0/Chunling_2027_Poster.jpg) 和 [拜年贺卡](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/download/v1.0.0/Chunling_2027_Card.jpg)。

## 从代码开始

角色、布景、材质、灯光、音乐和音效均由程序生成。未使用 AI 生成图片、外部模型、录音或采样音色。镜头里的胶片也取自这部电影。中文题字使用 macOS 系统字体。

在 Apple Silicon Mac 上准备 Xcode 命令行工具、Python 3、FFmpeg、ffprobe 和所需字体。可直接克隆这个仓库，也可以下载 [制作源码包](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/download/v1.0.0/Chunling_2027_Source.zip)。

```bash
bash src/run.sh check
bash src/run.sh test
```

确认试片正常后，在项目根目录执行完整制作。

```bash
caffeinate -i bash src/run.sh all
```

[制作手册](MAKING_OF.md) 收录了分镜、摄影机与声音设计、字体清单、单帧渲染和逐卷制作方法。后半篇会揭示剧情。

## 核对下载

影片与互动文件保存在 [v1.0.0 发行页](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/tag/v1.0.0)。下载十个成品文件和 [校验清单](https://github.com/tkdzombie/2027-yangnian-hesui-duanpian/releases/download/v1.0.0/SHA256SUMS.txt) 后，在下载目录执行以下命令。

```bash
shasum -a 256 --check SHA256SUMS.txt
```

校验清单对应本次发布的文件。不同硬件和编码器重新渲染、压缩后的文件校验值可能不同。

