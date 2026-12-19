#pragma once
// A sculpture in three-point perspective, carved by intersecting three
// printing cones. Each camera station has its own film gate and focal length.
namespace cameraObscura {
struct Stencil {
    int width,height;
    float aspect;
    vector<uint8_t> ink;
    Stencil(string shape,string face,float letterspace,float bleed,int res=246){
        Mask source=inkMask(shape,face,letterspace,902);
        int x0=source.w,y0=source.h,x1=0,y1=0;
        auto covers=[&](int x,int y){return x>=0&&y>=0&&x<source.w&&y<source.h&&source.data[y*source.w+x]>92;};
        for(int y=0;y<source.h;y++)for(int x=0;x<source.w;x++)if(covers(x,y)){
            x0=std::min(x0,x);x1=std::max(x1,x);
            y0=std::min(y0,y);y1=std::max(y1,y);
        }
        float ratio=float(x1+1-x0)/(y1+1-y0);
        int padding=int(res*.07f)+1;
        width=std::max(2,int(res*ratio+.5f))+padding*2;
        height=res+2*padding;
        aspect=float(width)/height;
        ink.resize(width*height);
        int n=int(res*bleed+.51f);
        for(int j=0;j<height;j++)for(int i=0;i<width;i++){
            int xx=int(floorf(x0+(i+.5f-padding)*(y1+1-y0)/res));
            int yy=int(floorf(y0+(j+.5f-padding)*(y1+1-y0)/res));
            if(!covers(xx,yy))continue;
            for(int a=-n;a<=n;a++)for(int b=-n;b<=n;b++)
                if(a*a+b*b<=n*(n+.27f))ink[(j+a)*width+i+b]=1;
        }
    }
    inline int sample(P uv)const{
        int x=int(width*.5f+height*uv.x);
        int y=int(height*(.5f-uv.y));
        if(unsigned(x)>=width||unsigned(y)>=height)return -1;
        return ink[y*width+x]?y*width+x:-1;
    }
};
struct Valve {
    float roll,h,shiftX,shiftY,pan,tilt,scaleX;
};
struct Station {
    M axes3;
    F right,up,facing;
    P offset;
    float distance,height,scaleX;
    Station(int i,Valve v,float depth=20.738f){
        M base=i==0?I:i==1?RY(PI*.5f):RX(-PI*.5f);
        axes3=base*RY(v.pan)*RX(v.tilt)*RZ(v.roll);
        right=vec(axes3,X);up=vec(axes3,Y);facing=vec(axes3,Z);
        distance=depth;height=v.h;offset=p(v.shiftX,v.shiftY);
        scaleX=v.scaleX;
    }
    inline P project(F q)const{
        float f=distance/(distance-dot(q,facing));
        return (p(dot(right,q),dot(up,q))*f-offset)/p(height*scaleX,height);
    }
    inline F fromFilm(P uv,float depth)const{
        P film=uv*p(height*scaleX,height)+offset;
        float a=1-depth/distance;
        return right*(film.x*a)+up*(film.y*a)+facing*depth;
    }
    F eye()const{return facing*distance;}
    F target()const{return right*offset.x+up*offset.y;}
};
struct Masks {
    Stencil maps[3];
    Masks(string face="STSongti-SC-Bold",string figures="BodoniSvtyTwoITCTT-Bold",int res=247):
        maps{{"羊",face,0,.017f,res},{"年",face,0,.016f,res},{"2027",figures,.031f,.0191f,res}}{}
};
}

