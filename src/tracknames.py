"""Write ISO title boxes to the reserved per-track names in our own MP4 exports.

FFmpeg's MP4 track title is a raw 'name' field. The system audio menu
expects a localized 'titl' instead. The two fixed slots preserve every
byte offset, even for movies using 64-bit chunk offsets. No sample data
or chapter tables are changed. Call only on the intermediate exports.
"""
from pathlib import Path
from struct import pack, unpack_from
import sys
import os
def box(code, body):
    assert len(code)==4
    return pack(">I4s",len(body)+8,code)+body
def title(language, label):
    lang=sum((ord(letter)-96) << (10-5*k) for k,letter in enumerate(language))
    return box(b'titl',pack(">IH",0,lang)+label.encode('utf8')+b'\x00')
def patch(path):
    labels=[("立体声","Stereo"),("双耳空间声 · 耳机","Binaural for Headphones")]
    with Path(path).open('r+b') as f:
        while True:
            pos=f.tell()
            chunk=f.read(8)
            if len(chunk)!=8:raise ValueError("no moov")
            size,kind=unpack_from('>I4s',chunk)
            if kind==b'moov' and 8<size<67108864:break
            if size<8 or kind==b'mdat':raise ValueError("expected fast-start export")
            f.seek(pos+size)
        data=f.read(size-8)
        if len(data)!=size-8:raise ValueError("truncated moov")
        todo=[]
        for k,(zh,en) in enumerate(labels):
            slot=('spring%02d'%k).ljust(152,'_').encode()
            name=box(b'name',slot)
            if data.count(name)!=1:raise ValueError("reserved audio title missing")
            body=title('zho',zh)+title('eng',en)
            body+=box(b'free',bytes(len(name)-len(body)-8))
            assert len(body)==len(name)
            todo.append((pos+8+data.index(name),body))
        for offset,body in todo:
            f.seek(offset)
            f.write(body)
        f.flush()
        os.fsync(f.fileno())
if __name__=="__main__":
    patch(sys.argv[1])
