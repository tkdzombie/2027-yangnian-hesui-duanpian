#!/usr/bin/env python3
"""Validate duration, every packet timestamp, color tags, chapter cues and the audio stream."""
import sys
from pathlib import Path
from fractions import Fraction
import subprocess as sp
import hashlib
import json
import re

EDITIONS = {
    '4K60': (3840, 2160, 60, 300, 'hevc','hvc1','yuv420p10le'),
    '1080p': (1920,1080,30,300,'h264','avc1','yuv420p'),
    'Pocket': (1280,720,30,300,'h264','avc1','yuv420p'),
    'Vertical': (1080,1920,60,30,'h264','avc1','yuv420p'),
    'OST': (0,0,0,300,None,None,None)
}
CUES = [0,20.6,48,80,103,122.5,160,184.533,218,243,252,280,300]
def require(value,reason):
    if not value:
        raise RuntimeError(reason)
def digest(path):
    h=hashlib.sha256()
    with path.open('rb') as f:
        for piece in iter(lambda:f.read(2**20),b''):h.update(piece)
    return h.hexdigest()
def probe(path,opts):
    args=['ffprobe','-v','error','-of','json']+opts+[str(path)]
    return json.loads(sp.check_output(args))
def audit(version,path=None,check_hash=True):
    width,height,fps,dur,codec,tag,pix=EDITIONS[version]
    if path is None:path=Path('film/Chunling_2027_'+version+('.mp4' if codec else '.m4a'))
    data=probe(path,['-show_streams','-show_format','-show_chapters'])
    if version=='Pocket':require(path.stat().st_size<100000000,'Pocket file larger than planned')
    duration=Fraction(data['format']['duration'])
    require(duration==dur,'Unexpected movie duration '+str(duration))
    streams=data['streams']
    v=[s for s in streams if s['codec_type']=='video']
    a=[s for s in streams if s['codec_type']=='audio']
    require(len(v)==int(bool(codec)) and len(a)==(2 if version=="4K60" else 1), 'Unexpected number of video/audio tracks')
    for s in v+a:
        require(int(s['start_pts'])==0,'Stream start')
        require(Fraction(s['time_base'])*int(s['duration_ts'])==dur,'Stream duration')
    tracks=a
    for idx,a in enumerate(tracks):
        require(a['channels']==2 and int(a['sample_rate'])==48000,'Audio layout')
        require(a['codec_name']==('aac' if codec else 'alac'),'Audio codec')
        if not codec:require(a['bits_per_raw_sample']=='24','Source depth')
        if len(tracks)>1:
            require(a['disposition']['default']==(1-idx),'Audio default')
            expected=['立体声','双耳空间声 · 耳机'][idx]
            require(a['tags'].get('handler_name')==expected,'Audio label')
    frames=fps*dur
    if v:
        vid=v[0]
        require(vid['codec_name']==codec and vid['codec_tag_string']==tag,'Video codec')
        require((vid['width'],vid['height'])==(width,height),'Video dimensions')
        require(vid['pix_fmt']==pix and Fraction(vid['avg_frame_rate'])==fps,'Video sample format and rate')
        require(vid['color_range']=='tv' and vid['color_space']=='bt709' and vid['color_primaries']=='bt709' and vid['color_transfer']=='iec61966-2-1','Incorrect color tags')
        require(int(vid['nb_frames'])==frames,'Unexpected number of frames')
    chapters=data.get('chapters',[])
    names=[]
    if dur==300:
        require(len(chapters)==len(CUES)-1,'Chapter count')
        for j,c in enumerate(chapters):
            require(float(c['start_time'])==CUES[j] and float(c['end_time'])==CUES[j+1],'Chapter timing')
            names.append(c['tags']['title'])
    packets=probe(path,['-show_packets','-show_entries','packet=stream_index,pts,dts,duration,flags'])['packets']
    if v:
        pkts=[p for p in packets if p['stream_index']==vid['index']]
        step=1/(Fraction(vid['time_base'])*fps)
        require(step.denominator==1,'Time base')
        step=int(step)
        require(len(pkts)==frames,'Packet count')
        require(sorted(p['pts'] for p in pkts)==list(range(0,frames*step,step)), 'PTS discontinuity')
        require('K' in pkts[0]['flags'],'Initial key frame')
        require(all(i['dts']+step==j['dts'] for i,j in zip(pkts,pkts[1:])), 'DTS discontinuity')
    results=[]
    for idx,a in enumerate(tracks):
        ap=[p for p in packets if p['stream_index']==a['index']]
        require(all(i['pts']+i['duration']==j['pts'] for i,j in zip(ap,ap[1:])), 'Audio discontinuity')
        require(ap[0]['pts']<=0 and ap[-1]['pts']+ap[-1]['duration']>=dur*48000, 'Audio coverage')
        log=sp.check_output(['ffmpeg','-nostdin','-xerror','-hide_banner','-nostats','-i',str(path),'-map','0:a:'+str(idx),'-vn','-af','ebur128=peak=true:framelog=verbose','-f','null','-'],stderr=sp.STDOUT).decode()
        loudness=float(re.findall(r'I:\s+(-?[.\d]+) LUFS',log)[-1])
        peak=float(re.findall(r'Peak:\s+(-?[.\d]+) dBFS',log)[-1])
        require(-19<loudness<-12 and peak<-.75,'Audio level outside target')
        results.append({'track':a.get('tags',{}).get('handler_name'),'lufs':loudness,'dBTP':peak})
    loudness,peak=results[0]['lufs'],results[0]['dBTP']
    a=tracks[0]
    summary={'name':path.name,'duration':dur,'resolution':[width,height] if codec else None,'video':codec,'frames':frames,'fps':fps,'chapters':names,
        'audio':a['codec_name'],'sample_rate':48000,'channels':2,'lufs':loudness,'dBTP':peak,
        'tracks':results,'size':path.stat().st_size,'sha256':digest(path) if check_hash else None}
    return summary
if __name__=='__main__':
    versions=sys.argv[1:] or list(EDITIONS)
    Path('test').mkdir(exist_ok=True)
    for version in versions:
        report=audit(version)
        print(json.dumps(report,ensure_ascii=False),flush=True)
        Path('test/'+version+'-report.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n')
