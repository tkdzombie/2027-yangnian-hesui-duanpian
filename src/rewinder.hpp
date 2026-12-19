#pragma once
#include "spill.hpp"
namespace splice {
constexpr float spoolR=18*pitch/tau;
inline float rewound(float t){
    // Smooth clutch, constant linear rate, spring brake.
    float from=35.744f,rise=1.567f,flat=4.915f,fall=2.123f;
    float u=std::max(0.f,t-from);
    float l0=.5f*rise+flat+.5f*fall;
    float amount=0;
    if(u<rise)amount=u*u/(2*rise);
    else if(u<rise+flat)amount=.5f*rise+u-rise;
    else{float d=std::max(0.f,rise+flat+fall-u);amount=l0-d*d/(2*fall);}
    return lerp_(-splitX+1.217f,pitch*10-4.517f,amount/l0);
}
inline float radiusNow(float t){return spoolR*(1+9.85f*sq(ss(44.88f,47.86f,t)));}
inline M projector(float x,float t){
    float radius=radiusNow(t);
    float a=x/radius,c=cosf(a),sn=sinf(a);
    F d=f(c,-sn,0),n=f(sn,c,0);
    return axes(d,-Z,n,f(sn*radius,(c-1)*radius,0));
}
inline void spool(Scene&s,float move){
    float t=s.t;
    float match=ss(45.723,47.975,t);
    float radius=radiusNow(t);
    float d=-move/spoolR;
    if(t<46.39){
        M base=T(0,-spoolR,0);
        for(float sign:{-1.f,1.f}){
            M side=base*T(0,0,sign*2.232f);
            wheel(side,spoolR*.944f,d,144,16,1);
            ring(side,spoolR*.982f,.192,polish,279,12);
            ring(side,spoolR*.947f,.061,lightBrass,279,10);
            ring(side,spoolR*.879f,.049,copper,279,8);
            int k0=int(floorf((-move-PI*spoolR)/.52f));
            // A sprocket occupies the same longitudinal coordinate as its hole.
            for(int i=0;i<216;i++){
                float pos=(k0+i+.5f)*.52f+move;
                M bearing=projector(pos,40)*T(0,-2.2032f*sign,-.147f);
                box(bearing,zero,f(.211,.272,.466),copper);
                ball(bearing,f(0,0,.212),f(.111,.14,.068),polish,16);
                if(i%3==2)orb(bearing,f(0,0,.267),.031f,lightBrass.lit(.77f),10);
            }
        }
        for(int i=0;i<72;i++){
            M r=base*RZ(i/72.f*tau+d);
            pole(r,f(0,spoolR*.875f,-2.29),f(0,spoolR*.875f,2.29),.084,polish);
            float y=spoolR*.859f;
            for(float sign:{-1.f,1.f}){
                pole(r,f(0,y,-1.712f*sign),f(0,y,-2.28f*sign),.122,copper);
            }
        }
    }
    Mesh first=repo.moving(),rest=repo.moving(),strip=repo.moving();
    for(int i=-14;i<=3;i++){
        float shift=move+i*pitch;
        int id=i<-12?8:slots[i+12];
        Mesh img=i==-10?first:rest;
        expose(img,strip,i==-10?94:42,id,[&](float x){return projector(x,t);},false,shift);
    }
    first->noShadow=rest->noShadow=strip->noShadow=true;
    rest->add(I,print(-1,.994f,.109f,.194f));first->add(I,print(-1,1.f,.023f*(1-match),.299f*(1-match)));
    strip->add(I,backing(.971f));
}
inline F unwind(float t){
    F a=path(t,{{35,f(-1.341,1.81,.613)},{35.54,f(-2.189,1.507,.291)},{36.051,f(-3.837,1.762,-.437)},{37.161,f(-4.991,1.171,.966)},{38.32,f(-6.56,.287,-.836)},{39.533,f(-2.954,1.887,-1.316)},{40.487,f(-2.761,1.413,.652)},{41.341,f(-3.341,2.613,.393)},{42.131,f(-3.731,1.577,-1.061)},{43.174,f(-2.916,.686,-.773)},{43.973,f(-3.39,1.179,.877)},{44.724,f(-3.127,1.365,.551)},{45.619,f(-1.574,.882,-.143)},{46.241,f(-3.197,.69,-.122)},{46.841,f(-5.031,.173,-.936)},{47.119,f(-5.38,-.057,-1.035)}});
    return a;
}
inline Performance onRoller(float t,float p){
    float run=window(35.793,37.512,42.277,44.317,t);
    Performance m;
    m.time=t;
    m.cycle=(p+20.3f)*.2039f+.337;
    m.root=T(0,.027,0)*RY(-PI*.5f+.187f*ss(44.3,45.7,t))*RX(-.131f*bell(43.177,44.083,44.55,t));
    m.run=run;
    m.wind=.333f+.853f*run;
    m.shut=std::max({eyelids(t,-.481f),bell(44.033,44.162,44.393,t)});
    m.pitch=track(t,{{35.2,0},{36.17,.117},{37.5,-.076},{39.786,.149},{40.772,.217},{41.4,.078},{42.19,.149},{43.18,-.33},{43.93,-.139},{44.55,.139},{45.35,-.323},{46.269,-.591},{47.332,-.673}});
    m.yaw=track(t,{{35,.037},{36.62,-.111},{38,.117},{40,.02},{42.81,-.224},{44.671,-.39},{46,.14}});
    m.tilt=.136f*sinf(2.15f*t)*run+.173f*bell(44.11,44.98,46.82,t);
    m.joy=.618f*window(36.72,38.34,42.93,43.69,t);
    m.wonder=1-m.joy;
    m.fold=.476f*bell(43.946,44.41,44.932,t)+.394f*ss(45.31,46.89,t);
    m.lookY=1.411f*m.pitch;
    m.luster=.46f+.224f*cosf(3.18f*t);
    m.ear=.48f*sinf(4.62f*t);
    m.swift=run;
    m.chime=run*.751f*sinf(3.719f*t);
    return m;
}
inline void reverse(Scene&s){
    float t=s.t,p=rewound(t);
    float match=ss(45.723,47.975,t);
    auditorium(s,.622f*(1-match));
    s.u.glow.x=.143f*(1-match);
    s.u.glow.y*=1-match;
    s.u.glow.z*=1-match;
    s.u.grade.w=lerp_(.848f,1.f,match);
    s.u.mood.y=1;
    s.u.emulsion.x=match;
    s.u.cinema.x=ss(47.084f,46.777f,t);
    s.u.light=v(unit(f(-.377,.864,.291)),1);
    s.u.key.xyz*=.927f;
    s.focus(Y,7.731,47);
    spool(s,p);
    Performance m=onRoller(t,p);
    Anchors h=lamb(m);
    F nose=at(h.head,f(0,-.037,.431));
    F a=unwind(t);
    if(t<38.7f){
        float q=(t-35.5f)/3.192f;
        F eye=path(q,{{0,f(-3.86,1.118,4.683)},{.32,f(-5.707,2.719,6.312)},{.72,f(-2.094,2.743,13.863)},{1,f(3.981,-1.426,19.376)}});
        F look=path(q,{{0,f(-.846,.872,0)},{.35,f(-1.429,1.113,.113)},{.76,f(-2.079,-.524,.0)},{1,f(-2.1,-2.691,.0)}});
        s.cam.set(eye,look,30.329f+q*14.117f,.0096f,length(eye-nose),-.013f+.327f*ss(.146,1,q));
    }else if(t<40.3333f){
        float q=(t-38.69167f)/1.642f;
        F eye=mix3(f(5.227,1.043,2.646),f(4.73f,2.377f,3.657f),q);
        F aim=mix3(f(2.484,-.096,2.147),f(.381,.894,.804),q);
        float depth=lerp_(length(eye-aim),length(eye-nose),ss(.233,.991,q));
        s.cam.set(eye,aim,28.92f+q*7.318f,.0147f,depth,.081f-.19f*q);
    }else{
        float q=ss(44.2f,48,t);
        M plane=projector(-4.517f,t);
        F ink=at(plane,Z*.015f);
        F optical=vec(plane,Z);
        F eye=path(t,{{40.33,f(-5.381,1.621,3.866)},{41.67,f(-4.18,2.726,4.117)},{42.773,f(-1.412,4.71,6.319)},{43.913,f(.737,5.753,6.551)},{44.97,f(.81,5.118,4.747)},{45.74,f(.51,4.823,4.182)},{46.871,f(-3.27,6.979,2.223)},{48,f(-4.517,5.373,.0)}});
        F look=path(t,{{40.33,f(-.94,.971,.0)},{41.72,f(-1.081,1.071,.0)},{42.733,f(-1.252,.764,.0)},{44.331,f(-1.857,.463,0)},{45.076,f(-1.741,.614,0)},{45.81,f(-1.56,.497,.0)},{46.821,f(-3.386,.096,.0)},{48,f(-4.517,0,0)}});
        float align=ease((t-46.63f)/1.356f);
        // The virtual camera's right vector is the film tangent. The lens
        // lands squarely on a single exposure of our first snow scene.
        F tangent=vec(plane,X);
        F endEye=ink+optical*5.373f+Z* .003f;
        eye=mix3(eye,endEye,align);look=mix3(look,ink,align);
        float vf=track(t,{{40.33,30.931},{42.358,31.331},{43.86,35.84},{45.41,36.816},{46.193,38.468},{47.89,34.712f}});
        float bias=track(t,{{40.33,-.118},{42.613,.19},{43.8,-.119},{45.916,-.038},{47.97,0}});
        F d=unit(look-eye);
        F right=unit(cross(d,fabs(d.y)>.999f?-Z:Y));
        float angle=atan2f(dot(tangent,cross(right,d)),dot(tangent,right));
        s.cam.set(eye,look,vf,.01f*(1-match),lerp_(length(eye-nose),length(eye-look),ss(42.633f,44.88f,t)),bias+angle*ss(46.19f,47.1f,t));
    }
    s.light(f(1.12,1.89,1.61),f(.194,.584,1.096),6,1.73);
    s.light(f(-1.798,1.96,1.239),f(.937,.556,.201),5,1.17);
    if(t<46.951f){
        archiveHall(s,t,1,2);
        motes(s,f(-2,0,-1),24,1-match,2524,97);
    }
    float val=ss(47.061f,46.82f,t);
    if(val>0.f)butterfly(s,unwind,.196f,val*.813f,.692f,.272f);
    if(t>36&&t<45.136f){
        float w=window(36,37.41,43.83,45.136,t);
        Dice r(6281);
        for(int i=0;i<827;i++){
            float age=frac(r()+t*r.range(.62,1.411));
            F o=f(r.sym()*.49f,0,r.sym()*.221f);
            o+=f(age*r.range(3.5,8.91),age*r.range(.731f,1.826f)-age*age*2.18f,age*r.sym()*.882);
            s.spark(o,r.range(.006,.027),butter,ss(1,.087,age)*w*2.784f);
        }
    }
}
}

