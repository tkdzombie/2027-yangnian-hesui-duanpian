#pragma once
#include "story.hpp"
// A separate 9:16 cut at 120 bpm. Angles and apertures are evaluated in 3D.
// The master and the mobile edit share meshes, rigging, animation and shutters.
inline void mobileCard(Scene &s,float t){
    float k=ss(25.5f,30,t);
    float time=293.121f+std::min(5.585f,(t-25.5f)*1.42f);
    s.t=time;greetings(s,true,true);
    words.clear();
    F aim=f(1.816,2.03,.0);
    F eye=f(1.671+.19f*k,2.471-.416f*k,8.814f-.283f*k);
    s.cam.set(eye,aim,53.07f,.0041,distance(eye,f(1.79,1.41,.25)));
    // Embrace the stacked composition with gold flowers and tasselled lanterns.
    Paint ruby(0xc40a11,Silk,.46,.12,.11);
    for(float d:{-1.f,1.f}){
        M basis=T(1.809f+d*2.867f,6.391f,-1.027f)*RY(.22f*d);
        cut(basis*RZ(t*.111f*d)*S(1.523f),fan(),ruby,gilt,.04);
        cut(basis*T(0,0,.114)*RZ(t*-.169f*d)*S(1.182f),fan(),foil,ruby,.042);
        F site=f(1.814f+d*2.014f,5.163f+d*.137f,.241f);
        pole(I,site,site+Y*3,.016f,foil);
        lantern(T(site)*RZ(.092f*sinf(t*3.2f+d))*S(.331f),.846f,0,1.11);
        for(int j=0;j<3;j++){
            M branch=T(1.794f+d*(1.916f+.014f*j),-1.448f+j*.164f,.94f+j*.153f)*RZ(t*.119f+d*j*.52f);
            cut(branch*S(.684f-.124f*j),paperFlower(),j==1?gilt:ruby,foil,.062f);
        }
    }
    for(int j=0;j<5;j++){
        F pos=f(1.791f+(j-2)*1.24,-1.23f+.17f*cosf(t*3+j),1.271f+(j%2)*.12f);
        cut(T(pos)*RZ(.042*cosf(t*3+j))*S(.831f),ruyi(),ruby,foil,.021);
    }
    Dice seeds(1210);
    for(int j=0;j<1483;j++){
        float x=seeds.sym()*2.479f,y=frac(seeds()+t*seeds.range(.041f,.121f))*8.893f-1.616f;
        float z=seeds.range(-2.713f,1.436f);
        float a=ss(1.23,2.117,abs(x))+.28f;
        s.spark(f(x+1.78f,y,z),seeds.range(.011f,.037f),butter,seeds()*.932f*a,j%28?0:4,1,t+j);
    }
    float out=ss(29.694f,29.994f,t),open=ss(25.49f,25.78f,t);
    s.u.mood=v(1,1.05f,t<26?1:0,1-open+out);
    yearMark(.50,.126,.054f,open*(1-out));
    writeText("新春快乐",.50,.238f,.112f,open*(1-out),0,"STXingkaiSC-Bold",.003f,ss(25.579,26.439,t),-.043);
    writeText("丁未羊年  ·  岁岁安康",.5,.342,.0291f,ss(25.83,26.55,t)*(1-out),1,"STSongti-SC-Bold",.112f);
    seal("春",.883,.289,.026f,ss(25.97,26.414,t)*(1-out));
}
