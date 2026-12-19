#pragma once
// The optical sculpture exported for a self-contained, offline viewer.
// Use the actual four vertices and frame index from the geometry accepted
// by the Metal renderer. No text outlines, view masks or target shapes
// are supplied to the viewer.
namespace album {
struct Output {
    FILE *handle;
    Output(const char *path){handle=fopen(path,"wb");if(!handle)throw std::runtime_error(path);}
    ~Output(){fclose(handle);}
    void send(const void *bytes,size_t n){
        if(fwrite(bytes,1,n,handle)!=n)throw std::runtime_error("album output");
    }
    void vector3(F o){
        float xyz[]={o.x,o.y,o.z};
        send(xyz,sizeof(xyz));
    }
    void tile(F centre,F right,F down,int id){
        vector3(centre);vector3(right);vector3(down);
        float f=id;
        send(&f,sizeof(f));
    }
};
inline void geometry(){
    using namespace cameraObscura;
    auto &c=sculpture();
    Mesh photographs=repo.get(),frames=repo.get();
    c.construct(photographs,frames);
    Output cards("build/optics.bin");
    for(size_t i=0;i<photographs->vert.size();i+=4){
        const Vertex *v=&photographs->vert[i];
        int frame=int(v[0].attr.w+.5f)-400;
        if(frame<0||frame>=348)throw std::runtime_error("negative reference");
        cards.tile(.5f*(v[0].p+v[3].p),v[1].p-v[0].p,v[2].p-v[0].p,frame);
    }
    cards.tile(c.bridge,c.closeup*vantages[0].right,-c.closeup*.5625f*vantages[0].up,348);
    Output eyes("build/lenses.bin");
    for(int j=0;j<3;j++){
        auto &p=vantages[j];
        eyes.vector3(p.right);eyes.vector3(p.up);eyes.vector3(p.facing);
        eyes.vector3(f(p.offset.x,p.offset.y,p.distance));
    }
    eyes.vector3(dialSeat());
    auto sign=inkMask("春铃","STXingkaiSC-Bold",-.021,166);
    Output glyph("build/mark.a8");
    int32_t dims[2]={sign.w,sign.h};
    glyph.send(dims,8);
    glyph.send(sign.data.data(),sign.data.size());
}
inline void frames(){
    using Color=uint8_t;
    constexpr int n=348;
    constexpr int w=384,h=216, factor=4, M=20, N=18;
    constexpr int px=w/factor,py=h/factor,border=2;
    constexpr int tw=px+2*border,th=py+2*border,aw=M*tw,ah=N*th;
    vector<Color> atlas(aw*ah*4,0),buf(w*h*4);
    FILE *contact=fopen("build/positive.rgba","rb");
    FILE *hero=fopen("build/plates.rgba","rb");
    if(!contact||!hero)throw std::runtime_error("Run bash src/run.sh stock first");
    // Tile 348 is the unique larger picture on the central axis.
    for(int i=0;i<=n;i++)@autoreleasepool{
        int W=i<n?384:3072,H=i<n?216:1728;
        buf.resize(size_t(W)*H*4);
        if(fread(buf.data(),1,buf.size(),i<n?contact:hero)!=buf.size())
            throw std::runtime_error("Incompatible stock");
        int f=W/px;
        for(int y=-border;y<py+border;y++)for(int x=-border;x<px+border;x++){
            int x0=std::clamp(x,0,px-1)*f,y0=std::clamp(y,0,py-1)*f;
            int idx=4*(((i/M)*th+y+border)*aw+(i%M)*tw+x+border);
            for(int channel=0;channel<3;channel++){
                int total=0;
                for(int j=0;j<f;j++)for(int k=0;k<f;k++)
                    total+=buf[4*((y0+j)*W+x0+k)+channel];
                atlas[idx+channel]=(total+(f*f)/2)/(f*f);
            }
            atlas[idx+3]=255;
        }
        string path="build/stills/"+std::to_string(i)+".jpg";
        if(i==n){
            // A higher-resolution still rewards the first visitor to the origin.
            vector<Color> front((W/2)*(H/2)*4);
            for(int y=0;y<H/2;y++)for(int x=0;x<W/2;x++)for(int j=0;j<4;j++){
                int a=(y*2*W+x*2)*4+j;
                front[(y*(W/2)+x)*4+j]=(buf[a]+buf[a+4]+buf[a+4*W]+buf[a+4*W+4]+2)/4;
            }
            save(path,W/2,H/2,front.data(),.879);
        }else save(path,w,h,buf.data(),.755);
    }
    fclose(contact);fclose(hero);
    save("build/albummap.jpg",aw,ah,atlas.data(),.947);
}
}

