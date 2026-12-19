#pragma once
#include "papercarp.hpp"
namespace shears {
inline F ferry(float t){
    float q=t-125.653f;
    float slide=ss(135.1,137.729,t);
    float x=q*1.861f+.63f*std::min(0.f,q+2.15f);
    return f(x+.26f*sinf(q*.73f),.279f*sinf(1.584f*q)+.176f*cosf(q*2.774f)-slide*6.72f,.183f*sinf(q*1.731f));
}
inline M flight(float t){
    float q=t-125.653f;
    return T(ferry(t))*RZ(.078f*cosf(q*1.53f)-.414f*ss(134.88,137.626,t)+.113f*bell(132.013,133.791,135.733,t));
}
inline F paperOrigin(float t){
    constexpr float start=134.837f;
    M ship=flight(std::min(t,start));
    float leap=sat((t-start)/(138.694f-start));
    float height=1.224f*splice::hop(t,start,138.694f);
    return mix3(at(ship,f(1.126,1.224,.043)),f(24.712,.041,.171),leap)+Y*height;
}
inline void gate(Scene&s,float t){
    M a=T(0,.38,0)*RY(-PI*.5);
    float q=ss(122.68f,124.71f,t);
    M p=a*RZ(.087f*t);
    ring(p,5.817,.024,gilt.lit(.531),173,10);
    ring(p,5.423,.019,splice::lightBrass,173,12);
    ring(p,5.067,.011,splice::polish.lit(.697),179,8);
    for(int i=0;i<40;i++){
        M m=p*RZ(i/40.f*tau);
        if(at(m,Y*5.391f).z>3.217f)continue;
        box(m,Y*5.592f,f(.044,.365,.073),splice::polish);
        box(m*T(0,5.283,0)*RZ(.785f),zero,f(.163,.163,.045),i%2?gilt:cinnabar);
        if(i%5==0){
            M n=m*T(0,6.127,0);
            lantern(n*S(.394),.87,1,1.06);
        }
    }
    float active=window(122.639f,123.327f,128.192f,129.711f,t);
    s.light(f(0,1.327,2),f(2.714,.958,.23)*active,4.3f,.846f);
    for(int j=0;j<3;j++){
        float z=j==0?4.98f:(j==1?3.492f:.051f);
        float strength=j==0?.73f:j==1?.101f:.641f;
        F o=f(0,.33,z);
        s.streak(o-Y*6.11f,o+Y*6.11f,.022f,ivory,strength*2.9f*active,6);
        s.streak(o-Y*6.11f,o+Y*6.11f,.138f,candle,strength*.691f*active,6);
    }
    Dice d(1317);
    float start=ferry(t).x;
    for(int i=0;i<1303;i++){
        float age=frac(t*d.range(.7f,1.63f)+d());
        float y=d.range(-1.56,3.925);
        float x=d.sym()*1.371f;
        float z=d.range(-.487,2.89);
        F point=f(age*x,y+age*1.826f,z);
        float w=active*ss(1,0,age)*(.269f+.877f*peak((y+.118f)*.913f));
        s.spark(point,d.range(.006,.039),i%3?butter:ivory,w*3.71f,i%13?0:4,.73f,t+i);
        if(i%29==0&&w>.0001f){
            float rad=.13f*w;
            box(T(point)*RY(age*7.616f)*RX(i+age*8.214f),zero,f(rad,rad*2.74,.017f),i%2?foil:scarlet);
        }
    }
    if(start>3.f)return;
    M behind=T(-9,.391f,-1)*RY(-1.271f)*RZ(-.11f*t);
    ring(behind,5.31,.077,splice::lightBrass,187,9);
    ring(behind,5.81,.107,splice::polish,187,12);
}
inline void morning(M tr,float t){
    float u=ss(131.041,137.81,t);
    float az=ss(131.035,134.85,t);
    float x=ferry(t).x;
    theatreSide=0;
    float width0=4.81f*ss(128.383,131.771,t);
    box(tr,f(20-width0,1,-7.717),f(40+2*width0,33,.231),Paint(0xffdbac,Paper,.621,.017,.277));
    theatreSide=1;
    F o=f(5.031+.567*x,3.176,-6.727);
    pole(tr,o-Z*.1f,o,2.696,Paint(0xe64021,Paper,.59,.087,.138),152);
    ring(tr*T(o),2.718,.036,foil,183,9);
    ring(tr*T(o),2.9,.032,rice,183,7);
    M disk=tr*T(o+Z*.049f)*RY(PI*ss(129.746,131.941,t))*RZ(.041f);
    if(t<130.8435f)inscription(disk*T(0,0,.018),"羊",3.667,foil,"STXingkaiSC-Bold",422);
    else inscription(disk*RY(PI)*T(0,0,.018),"春",3.667,foil,"STXingkaiSC-Bold",422);
    for(int i=0;i<8;i++){
        M m=tr*T(1.61f+i*5.351f+.17f*x,6.86f+.672f*sinf(3.643f*i+t*.611f),-5.817)*S((i%2?-1:1)*1.827f,1.42f,1);
        cut(m,ruyi(),i%2?rice:foil,verm,.024f);
    }
    for(int k=0;k<3;k++)for(int j=-1;j<=2;j++){
        M h=tr*T((2.94f+2.4f*k)+x*(.308f-.097f*k)+j*17.35f,-1.616f-.561f*k+.251f*sinf(k+j),-4.651+k*.874f)*S(1,1.29f+.181*sinf(k*5.67f),1);
        mountainCut(k)->add(h,k==0?Paint(0xc16836,Paper,.63,.11,.038):k==1?Paint(0xc33124,Paper,.61):claret);
    }
    for(int i=0;i<14;i++){
        float q=i*3.22f+.536f*cosf(i*1.67f);
        M z=tr*T(q,-3.16+.24*sin(.51f*q+t*.77f),.213f)*RZ(.037f*sin(i*1.26f+t*2))*S(1.742f,1.526f,1);
        cut(z,ruyi(),i%3?claret:rouge,foil,.019);
    }
    for(int j=0;j<9;j++){
        float w=3.34f+j*4.214f;
        M lamp=tr*T(w,5.72f+.835f*sinf(j*2.417f),-.774)*RZ(.113f*sinf(t*2.311f+j));
        pole(lamp,f(0,6,0),Y*.22f,.016f,claret,7);
        lantern(lamp*S(.424f),.429,1,1.14f);
    }
    M landing=tr*T(24.712,0,.171f);
    box(landing,f(7.161,-1.277,-.217),f(19,2.422,.163),rouge);
    box(landing,f(7.161,-.028,-.217),f(19,.076,.219),foil);
    for(int j=0;j<38;j++){
        float r=(j%3?.196f:.291f);
        float k=j*3.712f+t*.341f;
        F point=f(1.72f+33.4f*frac(j*.6181f)+.743f*sinf(k),8.471f*frac(j*.271f-t*.049f)-2.833f,j%2?-3.161f:2.86f);
        cut(tr*T(point)*RZ(t*.737f+j)*RY(.877f*cosf(3.11f*j+t*.827f))*S(r),paperFlower(),j%2?foil:verm,j%2?rouge:foil,.023);
    }
}
inline void crossing(Scene&s){
    float t=s.t;
    float change=ss(123.12,128.97,t);
    float x=ferry(t).x;
    float q=std::max(t-122.5f,0.f);
    M body=flight(t);
    folkSurface(s);
    s.u.key.xyz=mix3(f(1.07,.596,.277),s.u.key.xyz,change);
    s.u.light=v(unit(mix3(f(.17,.541,1.04),f(-.42,.61,1.48f),change)),1);
    s.u.haze=v(rgb(0x512241),.007);
    s.u.envTop=v(rgb(0x111847),0);s.u.envMid=v(mix3(rgb(0x611553),rgb(0x152850),ss(122.54,124.322,t)),0);s.u.envBase=v(rgb(0x742d57),0);
    s.u.mist.w=0;
    s.u.rimDir=v(unit(f(-.723,.428,-.61)),0);
    s.u.rim=v(mix3(f(2.41,1.331,.517),f(1.55,.61,.284),change),0);
    s.u.glow.x=lerp_(.212f,.127f,change);
    s.u.grade.w=lerp_(.797f,.664f,change);
    s.u.weather=v(1.27,.244,0,0);
    if(t<127.8f)seaOfClouds(s,-4.761,4.71,1-ss(124.771,127.41,t),.613);
    F approach=paperOrigin(t);
    if(t<132){
        F eye=path(q,{{0,f(-13.317,3.171,12.53)},{.921,f(-7.541,2.122,11.741)},{1.832,f(-1.611,1.641,11.48)},{2.486,f(-.018,1.714,10.671)},{3.017,f(.051,1.671,11.17)},{4.471,f(1.49,1.539,12.781)},{6.11,f(6.175,2.543,15.171)},{7.661,f(10.224,2.36,16.481)},{9.5,f(16.817,1.37,11.971)}});
        float focus=track(q,{{0,.581},{1.91,1.153},{2.494,1.274},{4.741,-.271},{6.8,-.993},{9.5,.316}});
        F target=ferry(t)+f(focus,.983f+.256f*bell(1.617,2.596,4.167,q),0);
        s.cam.set(eye,target,33.324f+2.716f*sinf(.83f*q),.0076f,length(eye-target),.072f*ss(2.47f,0,q)-.094f*bell(5,7.11,9.61,q));
    }else{
        float u=(t-132)/6.7f;
        F eye=approach+path(u,{{0,f(2.784,1.391,5.373)},{.4,f(-2.477,1.189,6.88)},{.67,f(-2.709,2.619,9.958)},{1,f(-2.7,1.131,11.66)}});
        F target=approach+f(.414,.771f+.743f*ss(.367,1,u),.0);
        s.cam.set(eye,target,32.111f+.99f*sinf(PI*u),.0117f,0,.057f*sinf(u*tau));
    }
    s.focus(approach,9.163,37);
    s.light(ferry(t)+f(.58,2.411,3.6),mix3(f(1.871,.547,.091),f(.252,.116,.054),change),5.57,2.477);
    if(t<130.317f){
        theatreSide=-1;
        Koi queen(body,q*2.314f);
        queen.draw();
        Performance m;
        m.root=queen.saddle();m.time=t;
        m.shut=eyelids(t,.311f);m.pitch=.096+.081f*cosf(t*2.41f);
        m.yaw=-.359f+.153f*sinf(t*.991f);
        m.tilt=.137f*cosf(t*2.491f);m.joy=.589f;m.wind=1;m.luster=.381f;
        if(x<1.1f)lamb(m);
        for(int i=0;i<2;i++){
            auto tail=[=](float h){return at(flight(h),f(-4.11f,i?.824f:-.784f,.71f*sinf(h*2.26f-4)));};
            goldenTrail(tail,t,1.29,.281f,ss(127.047f,125.625f,t),1.03f,true,butter,831,i+11341);
        }
    }
    theatreSide=1;
    morning(I,t);
    carp(body,t);
    float leap=splice::hop(t,134.85f,138.7f);
    float size=.546f+.454f*ease((t-134.811f)/3.647f);
    profileRam(T(approach)*RZ(.109f*sinf(t*1.47f)+.14f*leap)*S(size),t*1.32f,ss(134,135.33,t),.163f*bell(132,133.847,134.52,t),sinf(t*3.31f),0);
    theatreSide=0;
    if(t<131)gate(s,t);
}
}

