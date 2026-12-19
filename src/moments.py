"""Give each print its original second of motion and sound.

All 350 films can be viewed and saved independently. We keep the video
packets shared by neighbouring prints only once. The indexed chunks form
an ordinary fast-start MP4 when concatenated, even without WebCodecs.
"""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
from functools import partial
import sys, json, base64, subprocess as sp, hashlib, os

def b64(data):
    return base64.b64encode(data).decode('ascii')

def info(path):
    # count_frames makes the decoder actually visit all video & audio frames.
    fields='stream=index,codec_name,nb_frames,nb_read_frames,start_pts,duration_ts,time_base,width,height,sample_rate,channels:packet=stream_index,pts,pos,size,flags'
    cmd=['ffprobe','-v','error','-count_frames','-show_packets','-show_streams',
         '-show_entries',fields,'-of','json',str(path)]
    result=sp.run(cmd,capture_output=True,check=True)
    if result.stderr:raise ValueError((path,result.stderr))
    return json.loads(result.stdout)

def one(root,i):
    photo=i<348
    seek=i*.5 if photo else float(i-348)
    soundtrack=.5*(i+.491) if photo else (218.04 if i==348 else 297.37)
    negative=root/('small.mp4' if photo else 'large.mp4')
    path=root/('%03d.mp4'%i)
    # The sound tails are separate. A new click cannot play over the next
    # or previous second, even if the browser temporarily drops frames.
    cmd=['ffmpeg','-v','error','-nostdin','-xerror','-y','-ss',str(seek),'-i',str(negative),
         '-ss','%.6f'%soundtrack,'-i','film/score.wav','-t','1','-map','0:v:0','-map','1:a:0',
         '-map_metadata','-1','-map_chapters','-1','-c:v','copy','-video_track_timescale','60000',
         '-af','afade=t=in:d=0.042,afade=t=out:st=0.883:d=0.117','-ar','48000','-ac','2',
         '-c:a','aac','-b:a','96k','-movflags','+faststart',str(path)]
    sp.run(cmd,check=True)
    d=info(path)
    v,a=d['streams']
    assert v['codec_name']=='h264' and v['index']==0 and v['time_base']=='1/60000'
    assert v['start_pts']==0 and v['duration_ts']==60000 and int(v['nb_read_frames'])==int(v['nb_frames'])==30,(path,v)
    assert (v['width'],v['height'])==((416,234) if photo else (1152,648))
    assert a['codec_name']=='aac' and a['time_base']=='1/48000' and a['channels']==2
    assert a['start_pts']==0 and a['duration_ts']==48000 and int(a['nb_read_frames'])>0,(path,a)
    frames=[p for p in d['packets'] if p['stream_index']==0]
    assert len(frames)==30 and [int(p['pts']) for p in frames]==list(range(0,60000,2000)),path
    assert [i for i,p in enumerate(frames) if 'K' in p['flags']]==[0,15],path
    return path,frames

def build(root):
    pool,records=[],[]
    copies=0
    with ThreadPoolExecutor(4) as workers:
        for i,(path,frames) in enumerate(workers.map(partial(one,root),range(350))):
            buf=path.read_bytes()
            pattern=[]
            base=i*15 if i<348 else 5235+(i-348)*30
            last=0
            for n,p in enumerate(frames):
                start=int(p['pos'])
                assert last<=start
                if last<start:pattern.append(b64(buf[last:start]))
                end=start+int(p['size'])
                piece=b64(buf[start:end])
                pos=base+n
                if pos==len(pool):pool.append(piece)
                else:
                    assert pool[pos]==piece,(path,n)
                    copies+=1
                pattern.append(pos)
                last=end
            if last<len(buf):pattern.append(b64(buf[last:]))
            rebuilt=b''.join(base64.b64decode(pool[c] if isinstance(c,int) else c) for c in pattern)
            assert rebuilt==buf,path
            records.append(pattern)
            if i%50==49:print('Verified %d / 350 seconds'%(i+1),flush=True)
    assert copies==347*15 and len(pool)==5295
    tmp=root/'index.partial'
    tmp.write_text(json.dumps({'pool':pool,'records':records},separators=(',',':')))
    os.replace(tmp,root/'index.json')
    data=(root/'index.json').read_bytes()
    print('Shared %d packets, index %d bytes'%(copies,len(data)),hashlib.sha256(data).hexdigest())

if __name__=='__main__':
    build(Path(sys.argv[1]))

