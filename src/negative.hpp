#pragma once
#include "portrait.hpp"
// An exposed strip is a cache of frames of our own scenes. Each run of
// "stock" starts without any textures except for the code-generated noise.
namespace archive {
constexpr int images=300, plates=12, thumbnails=348;
constexpr int width=640,height=360, heroWidth=3072,heroHeight=1728;
inline void bridgeBackdrop(Scene&s,float t,bool empty=false,float action=0){
    s.t=t;moonTown(s);
    s.cam.set(f(0,deckY(0)+1.187,5.39),f(0,deckY(0)+1.345,0),34.79,.0114,5.48);
    s.u.ripples.w=0;
    s.focus(f(0,4.46,-.39),7.7,52);
    s.u.glow.x=.161;
    s.u.grade.w=.73;
    s.u.rim=v(f(1.15,.738,.39),0);
    s.light(f(.21,6.73,2.62),f(.981,.684,.452),6,4.619);
    s.light(f(-1.63,4.21,.24),f(.16,.31,.871),5,2.296);
    s.light(f(1.34,4.73,1.37),f(.871,.36,.036),4,1.121);
    if(!empty){
        for(int i:{1,2}){
            float side=i==1?-1:1;
            Performance m;
            m.root=T(side*1.587f,deckY(1.51f)+.34f+.067f*i,-.418f)*RY(-side*.487f)*RZ(-side*.13f)*S(i==1?.864f:.791f);
            m.friendID=i;m.time=t+i;m.wind=.621;m.soar=.945;
            m.pitch=.369;m.yaw=.21f*side;m.tilt=.211f*side;m.lookY=.711;m.joy=.927;m.chime=.481;m.luster=.714f;
            if(action>0){
                float a=action;
                float beat=.489f+i*.027f;
                float loft=1-sq(sat(a/beat));
                float impact=bell(beat-.03f,beat+.14f,beat+.44f,a);
                float glance=window(.664f+i*.062f,1.127f,.1f*i+1.437f,1.901f,a);
                float sky=ss(1.597f,2.113f,a);
                float lean=ss(.173f,1.171f,a);
                float x=side*(1.587f-.194f*lean);
                m.root=T(x,deckY(x)+(.34f+.067f*i)*loft,-.418f+.592f*lean)
                    *RY(-side*(.487f+.417f*glance-.291f*sky))*RZ(-side*(.13f*loft+.081f*glance))*S(i==1?.864f:.791f);
                m.fold=impact*.622f;
                m.shut=std::max(impact,bell(1.107f+.151f*i,1.234f+.151f*i,1.4f+.151f*i,a));
                m.soar=.945f*loft;m.step=.861f*bell(.609,1.071,1.46,a);
                m.pitch=.369f*loft-.161f*impact+.213f*glance+.563f*sky;
                m.yaw=side*(.21f*loft-.371f*glance+.079f*sky);
                m.lookX=-side*.77f*glance; m.lookY=.711f*loft+.173f*glance+.88f*sky;
                m.tilt=.211f*side*loft-.226f*side*glance;
                m.chime=.481f*loft-.374f*impact+.143f*sinf(11.61f*a);
                m.ear=-.57f*impact+.429f*glance;
                m.joy=.926f-.621f*impact;
                m.luster=.714f+impact*1.37f;
            }
            lamb(m);
        }
    }
    walkingLantern(s,true);lanternTown(s,1,true);banks(s,true,true);
    paperSky(s,.956);
    snowfall(s,f(0,4,0),8,9,3468,1.069,.883,.968);
    Dice r(8261);
    for(int i=0;i<346;i++){
        F pos=f(r.sym()*4.352,3.691f+r()*4.112f,-2.117+r.sym()*3.2f);
        float size=r.range(.014,.06);
        if(action>0){
            float u=action;
            float height=u*(.73f+1.85f*rand01(i+1876))-.962f*u*u;
            pos+=f(u*.636f*sinf(pos.x*2.32f+u*2),height,.413*u*cosf(i*1.772f));
            size*=ss(2.63f,1.617f,u);
        }
        if(i%7==0)plum(T(pos)*RY(r()*tau)*RX(r()*1.86)*S(size*1.16),1,.542,0,.761);
        else box(T(pos)*RY(r()*tau)*RX(r()*tau)*RZ(r()*tau),zero,f(size,size*1.832f,.003),i%3?gilt.lit(.42):cinnabar.lit(.471));
    }
}
inline float negativeTime(int idx){
    if(idx<300)return idx+.481f;
    constexpr float tm[plates]={242.216f,241.1f,10.586f,20.134f,156.81f,275.731f,289.17f,97.399f,18.60f,18.60f,173.9998f,173.9998f};
    return tm[idx-300];
}
inline void expose(Scene&s,int idx){
    if(idx==300||idx==301)bridgeBackdrop(s,s.t,idx==301);
    else {if(idx==309)s.u.cinema.w=-1;story(s);
        if(idx==311){s.cam.fov=2.f*atanf(3.8f*tanf(.5f*s.cam.fov*rad))/rad;s.cam.blur=.004f;}
    }
}
}

