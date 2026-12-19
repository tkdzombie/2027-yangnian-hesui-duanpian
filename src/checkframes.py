#!/usr/bin/env python3
"""Decode all frames. Produce measurements, without needing video-analysis packages."""
from pathlib import Path
import subprocess as sp
import sys, json, array
from statistics import mean
def probe(name):
    return json.loads(sp.check_output(['ffprobe','-v','error','-show_format','-show_streams','-of','json',name]))
def measure(stem):
    name=Path('film')/(stem+'.mp4')
    info=probe(name)
    out=Path('test')
    (out/(stem+'-probe.json')).write_text(json.dumps(info,indent=2))
    stream=next(s for s in info['streams'] if s['codec_type']=='video')
    w,h=(96,54) if stream['width']>=stream['height'] else (54,96)
    rate=stream['avg_frame_rate'].split('/')
    fps=int(rate[0])/int(rate[1])
    cmd=['ffmpeg','-v','error','-xerror','-i',name,'-an','-map','0:v:0','-vf',f'scale={w}:{h}:flags=area','-pix_fmt','gray','-f','rawvideo','-']
    p=sp.Popen(cmd,stdout=sp.PIPE,bufsize=1024*1024)
    prev=None
    stats=[]
    while True:
        im=p.stdout.read(w*h)
        if len(im)==0:break
        assert len(im)==w*h
        a=sum(im)/len(im)
        diff=sum(map(abs,map(int.__sub__,im,prev)))/len(im) if prev else 0
        stats.append((len(stats),len(stats)/fps,a,min(im),max(im),diff))
        prev=im
    assert p.wait()==0
    print(name,stream['codec_name'],stream['pix_fmt'],stream['width'],'x',stream['height'],fps,len(stats),stream['duration'])
    assert len(stats)==int(stream['nb_frames'])
    print('mean light range',min(r[2] for r in stats),max(r[2] for r in stats))
    print('top differences',', '.join(f'{r[1]:.3f}s({r[5]:.1f})' for r in sorted(stats,key=lambda r:-r[5])[:20]))
    with (out/(stem+'-light.csv')).open('w') as f:
        f.write('frame,time,mean,low,high,delta\n')
        f.writelines('%d,%.5f,%.3f,%d,%d,%.4f\n'%row for row in stats)
    print('all frames decoded')
if __name__=='__main__':
    for item in sys.argv[1:]:measure(item)

