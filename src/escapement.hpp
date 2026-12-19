#pragma once
#include "edge.hpp"
namespace splice {
inline Mesh halfCircle(bool top){
    return repo.cached(top?"obverse":"reverse",[=](Mesh m){
        grid(m,191,23,[=](float u,float w){
            float angle=u*PI+(!top?PI:0);
            F p=f(cosf(angle),sinf(angle),0);
            return Vertex{p*.869f*w+Y*(top?.0061f:-.0061f),Z,v(u,w,1,0)};
        });
    });
}
inline Mesh halfDigit(int num,bool top){
    string name=std::to_string(num);
    return repo.cached("split"+name+(top?"H":"L"),[=](Mesh m){
        Mesh whole=glyph(name,"BodoniSvtyTwoITCTT-Bold",1374);
        for(int i=0;i<whole->vert.size();i+=4){
            if((whole->vert[i].p.y>0)!=top)continue;
            uint32_t j=m->vert.size();
            for(int k=0;k<4;k++)m->vert.push_back(whole->vert[i+k]);
            quad(m,j,j+1,j+2,j+3);
        }
        m->noShadow=true;
    });
}
inline void flap(M tr,int n,bool top,float phase){
    Paint plate(0x710b10,Spool,.307,.279,.098,v(phase,.51,0,0));
    auto a=halfCircle(top);
    a->add(tr,plate);
    M c=tr*T(0,top?.0083:-.0083,.0081)*S(1.209f,1.217f,1.f);
    halfDigit(n,top)->add(c,Paint(0xffdd9b,Ore,.235,.621,.701f));
    float sign=top?1:-1;
    for(float radius:{.634f,.652f,.839f,.854f}){
        line(tr,lightBrass.lit(radius>.8f?.46:.062),129,7,[&](float u){
            float a=u*PI;
            return f(radius*cosf(a),sign*(.0061f+radius*sinf(a)),.0046f);
        },radius==.634f?.0031f:.004f);
    }
    for(int i=0;i<60;i++){
        float rad=.018f*(i%5==2?2.61f:1);
        M b=tr*T(0,sign*.0061f,.0067f)*RZ(sign*(i+.5f)*PI/60.f);
        box(b,f(.819f-rad*.5f,0,0),f(rad,.006,.004),lightBrass);
    }
}
inline void drive(M tr,int digit,float alpha,float tick,float t,bool jammed=false){
    Paint face(0x261a23,Ore,.367,.51,.062);
    Paint warm(0xffb64d,Ore,.267,.85,.276);
    Paint base(0x591715,Ore,.242,.921,.06);
    pole(tr,zero-Z*.337f,-Z*.096f,.972,face,180);
    ring(tr*T(0,0,-.024f),.919f,.061f,copper,200,23);
    ring(tr*T(0,0,.023f),.887f,.012f,lightBrass,223,9);
    ring(tr*T(0,0,.022f),.942f,.021f,polish,242,12);
    ring(tr*T(0,0,.015f),.967f,.008f,warm,227,12);
    ring(tr*T(0,0,-.03f),1.022,.046f,base,245,14);
    ring(tr*T(0,0,.009f),1.033f,.014f,copper,245,12);
    for(int j=0;j<120;j++){
        M a=tr*RZ(-tau*j/120.f);
        bool big=j%10==0;
        bool marked=j/120.f<=tick;
        F o=f(0,.918,.041);
        if(big){
            orb(a,o,.0183f,Paint(marked?0xffba59:0xbc592f,Ore,.223,.82,marked?1.12:.082),16);
        }else box(a,o,f(.0068,j%5==0?.047f:.0212f,.009),marked?warm.lit(.771):copper);
        if(j%2==0){
            ball(a,f(0,.993,-.018),f(.009,.018,.021),polish,10);
        }
    }
    float localScale=length(vec(tr,X));
    M hand=tr*RZ(-tick*tau);
    M point=hand*T(0,.881,.076)*RZ(PI*.25);
    box(point,zero,f(.060,.06,.016),warm.lit(2.5f));
    scene.spark(at(point),localScale*.167f,butter,1.661,4,1,.5f+t);
    scene.spark(at(point),localScale*.312f,candle,1.673,2);
    // The top card turns to become the incoming lower card. Both sides of
    // the turning flap are present in the shutter interval.
    if(alpha>.00001&&alpha<.99999){
        flap(tr*T(0,0,-.031f),digit,true,tick);
        flap(tr*T(0,0,-.031f),digit+1,false,tick);
        flap(tr*RX(alpha*PI),digit+1,true,tick);
        flap(tr*RX((alpha-1)*PI),digit,false,tick);
    }else{
        flap(tr,digit,true,tick);flap(tr,digit,false,tick);
    }
    for(float dir:{-1.f,1.f}){
        M a=tr*RY(dir>0?0:PI);
        F z=Z*dir;
        pole(a,f(.786,0,0),f(1.166,0,0),.0516,copper,22);
        for(float j:{.812f,.867f,.917f,1.044f,1.086f,1.143f})
            ring(a*T(j,0,0)*RY(PI*.5f),.057f,.0137f,warm,42,9);
        box(a,f(1.215,0,0),f(.224,.183,.117),base);
        orb(a,f(1.21,0,dir*.072f),.091,polish,27);
        M side=tr*T(dir*1.571f,.0f,-.033);
        box(side,f(0,0,-.041),f(.321,1.427,.05),Paint(0x2b1018,Ore,.652,.236,.023));
        for(float d:{-1.f,1.f})box(side,f(d*.146,0,-.003),f(.0048,1.37,.004),polish);
        for(int i:{-1,1}){
            string str=dir<0?(i>0?"除":"夕"):(i>0?"子":"時");
            inscription(side*T(0,.129f*i,0),str,.212f,Paint(0xffcd81,Ore,.37,.37,.51));
            pole(side,f(0,i*.325,0),f(0,i*.617,0),.0046f,lightBrass,8);
            box(side*T(0,i*.297,0)*RZ(.785),zero,f(.038,.038,.008),lightBrass);
        }
    }
}
inline void countIn(Scene&s){
    float t=s.t;
    auditorium(s,.138);
    float alt=ss(3.046,3.31,t);
    float instant=t-.175f;
    int step=std::clamp((int)floorf(instant+.148f),0,2);
    float tick=sat(instant-step+.148f);
    float flip=ss(.0,.214,tick);
    if(step==0)flip=1;
    float stop=ss(3.034,3.212,t);
    float sweep=std::min(.98f,t*.311f);
    float shutter=bell(.874,1.104,1.287,t)+bell(1.874,2.104,2.287,t);
    float focus=1-ss(.0,.82,t);
    s.cam.set(f(-.517f*focus+.237f*sinf(t*1.96),.261f*focus-.119f,3.907f-.556f*focus+.133f*sinf(t*4.2f)-.541f*alt),f(.168f*focus,0,0),34.3f+.92f*shutter,.0127f,0.f,.212f*focus+.026f*cosf(t*1.816f));
    s.focus(zero,5,26);
    s.u.grade.w=.741f;
    s.u.glow=v(.129,1.847,.018,0);
    s.u.sky.xyz*=.535f;s.u.bounce.xyz*=.255f;
    s.u.key.xyz*=.796f;
    s.u.rim.xyz*=1.371f;
    s.light(f(1.576,.821,1.697),f(1.944f,.984f,.241f),5,1.159);
    s.light(f(-1.881f,-.692f,1.208f),f(.617,.737,1.218),5,.872);
    s.light(f(.336,.721f,-.593f),f(1.583,.561,.235),3,.771);
    drive(I,3-step,flip,sweep,t);
    wheel(T(-1.903,.873,-.681),1.326,t*.66f,72,8,1);
    wheel(T(1.915,-.982,-.694),1.441,-t*.705f,78,8,2);
    wheel(T(1.88,1.171,-.712),.769,t*1.37f,40,5,0);
    wheel(T(-1.622,-1.098,-.631),.671,-t*1.27f,36,6,1);
    wheel(T(0,0,-.351),1.456,-.299*t,96,10,1);
    wheel(T(.31,.0,-1.331),2.611,.136*t,116,16,1);
    box(I,f(0,0,-1.66),f(14,8,.05),Paint(0x090711,Ore,.6,.38));
    float time=t*1.832f;
    motes(s,zero,4,.71,628);
    s.u.mood.w=ss(.151,0,t)*.912f;
}
inline void echo(Scene &s,float t){
    float impulse=jam(t);
    if(impulse<.001)return;
    writeText("1",.5+.004f*sinf(t*968),.499f+.056f*cosf(t*86),.717f,.862f*impulse,1,"BodoniSvtyTwoITCTT-Bold");
    s.u.mood.z=.003f;
    s.u.mood.w=.59f*impulse;
    M tr=T(0,1.302f,1.312f);
    for(float radius:{.725f,.744f,.794f}){
        ring(tr,radius,.0036f,Paint(f(.916f,.296,.1),Fire,.21,.06,.619f*impulse),188,9);
    }
}
}

