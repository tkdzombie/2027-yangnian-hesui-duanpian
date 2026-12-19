"""Bind the original Metal scenery, exact key cameras, and prints into one offline file."""
import base64, json, re, struct, zlib, os, sys
from pathlib import Path
os.chdir(Path(__file__).resolve().parents[1])
b = Path("build")
out = Path("film")
def b64(data):
    return base64.b64encode(data).decode("ascii")
def photo(path):
    data = path.read_bytes()
    if data[:2] != b"\xff\xd8" or data[-2:] != b"\xff\xd9":
        raise ValueError(path)
    return "data:image/jpeg;base64," + b64(data)
def calligraphy():
    mask=(b/"mark.a8").read_bytes()
    w,h=struct.unpack("<ii",mask[:8])
    assert len(mask)==8+w*h
    # CoreText opacity as a two-channel white+alpha PNG, with no fonts shipped.
    row=b'\xff'+b'\0'
    def scan(i):
        line=bytearray(row*w)
        line[1::2]=mask[8+i*w:8+(i+1)*w]
        return b'\x00'+line
    def chunk(tag,stream):
        return struct.pack(">I",len(stream))+tag+stream+struct.pack(">I",zlib.crc32(tag+stream))
    data=b"\x89PNG\r\n\x1a\n"+chunk(b"IHDR",struct.pack(">IIBBBBB",w,h,8,4,0,0,0))
    data+=chunk(b"IDAT",zlib.compress(b''.join(map(scan, range(h))),9))+chunk(b"IEND",b"")
    return "data:image/png;base64,"+b64(data)
def chapters():
    data=Path("src/chapters.ffmeta").read_text(encoding="utf-8").split("[CHAPTER]")[1:]
    chapters=[]
    for part in data:
        cues=dict(line.split("=",1) for line in part.strip().splitlines())
        chapters.append((int(cues["START"])*.001,cues["title"].split("　")[-1]))
    return chapters
def content():
    film=(b/"optics.bin").read_bytes()
    eyes=(b/"lenses.bin").read_bytes()
    assert len(film)%40==0 and len(eyes)==156
    assert set(rec[-1] for rec in struct.iter_unpack("<10f",film))==set(range(349))
    return {
      "cards":b64(film),"optics":b64(eyes),"chapters":chapters(),
      "atlas":photo(b/"albummap.jpg"),
      "shots":[photo(b/"stills"/(str(i)+".jpg")) for i in range(349)],
      "gift":photo(out/"Chunling_2027_Card.jpg")
    }
def read(name):
    return (Path("src")/name).read_text(encoding="utf-8")
def run(motion=None,target=None):
    data=content()
    code=read("gallery.html")
    perforations=''
    if motion:
        perforations=Path(motion).read_text(encoding='ascii')
        assert '<' not in perforations
        index=json.loads(perforations)
        assert len(index['pool'])==5295 and len(index['records'])==350
        del index
    for key,value in [
        ("COUNT",format(len((b/'optics.bin').read_bytes())//40,',')),
        ("STYLE",read("gallery.css")),("TYPE",calligraphy()),("JS",read("gallery.js")),
        ("SECONDS",perforations),
        ("DATA",json.dumps(data,separators=(',',':'),ensure_ascii=True))]:
        token="@@"+key+"@@"
        assert code.count(token)==1, token
        code=code.replace(token,value)
    assert not re.search(r'(?:href|src)=["\']https?://',code)
    dest=Path(target) if target else out/"Chunling_2027_Gallery.html"
    stage=dest.with_suffix(".partial")
    stage.write_text(code,encoding="utf-8")
    os.replace(stage,dest)
    print("Built", dest, dest.stat().st_size,"bytes")
if __name__=="__main__":
    run(*sys.argv[1:])
