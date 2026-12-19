#pragma once
#include "wishes.hpp"

inline void floweringLight(Scene&s){
    float t=s.t;
    for(int j=0;j<2;j++){
        float w=t-firstLight-j*3.673f;
        if(w<.02f||w>11.91f)continue;
        float k=window(.13,1.324,7.163,11.83,w);
        float R=(j?2.488f:4.6173f)*w;
        auto rose=[&](float a,float r){
            float m=1+(j?.26f:.106f)*cosf(5*a+w*.44f)+.012f*sinf(23*a);
            float x=sinf(a),z=cosf(a);
            float h=3.64f+ss(j?.0:2.31,j?5.6:12.46,r)*((j?12.53f:8.526f)+2.644f*sq(cosf(5*a-.361f*w)));
            return f(m*r*x,h+.316f*sinf(33*a),m*1.12f*r*z);
        };
        F hue=j?f(1,.623,.129):butter;
        if(j)k*=.89f*ss(1.19,2.48,w);
        F prev=rose(0,R);
        for(int i=1;i<=1174;i++){
            float a=tau*i/1174;
            F pt=rose(a,R);
            s.streak(prev,pt,.061f+j*.023f,hue,1.43f*k,6);
            s.streak(prev,pt,.71f,hue,.162f*k,6);
            prev=pt;
        }
        Dice r(92437+j);
        for(int i=0;i<15743;i++){
            float a=tau*r();
            float drift=r();
            float distance=std::max(.0f,R-drift*drift*6.91f);
            F pt=rose(a,distance)+r.ball()*(.194f+1.22f*drift);
            pt.y+=drift*(3.21f-2.13f*drift)+.37f*sinf(t*2.914f+5*a);
            float flux=k*(.64f+.36f*cosf(7*t+a+.07f*i))*ss(.0,.81,distance)*ss(1,.083,drift);
            float rad=r.range(.013,.074);
            s.spark(pt,rad*(i%28==0?6:1),hue,flux*3.14f,i%28==0?4:0,1,a+t*2.327f);
        }
    }
    if(t<221.76f){
        float w=t-219.147f;F o=at(jewelFrame(t),f(0,0,3.992));
        resonance(o,w,5.612,2.42,.71,butter,I);
        resonance(o,w-.211f,4.61,2.09,.614,f(1,.258,.041),I);
        s.spark(o,1.24,butter,.942*bell(-.08,.127,.61,w),4,1,w);
        s.light(o+Z*.321f,f(1.27,.471,.073)*bell(-.19,.39,1.43,w),3.62,.671);
    }
}
inline F skim(float t){
    return path(t,{{227.42,f(-.293,1.267,15.59)},{228.71,f(.383,.364,10.98)},
          {229.969,f(-.44,.672,6.2)},{231.3,f(-.25,.851,1.36)},{232.78,f(.42,.574,-4.14)},{233.61,f(.08,.923,-7.33)}});
}
inline void underBridge(Scene &s){
    float t=s.t;
    for(int i=0;i<6;i++){
        float side=i%2?-1:1;
        float when=228.11f+.91f*i;
        float z=7.747f-3.671f*i;
        float u=(t-when)/1.624f;
        if(u<-.7f||u>1.85f)continue;
        float wt=u*PI;
        float height=1.043f+.137f*sinf(i*2.4);
        auto position=[=](float w){
            return f(side*(w*5.13f-2.59f),height*sinf(w*PI)+.06f,z-1.19f*w);
        };
        float rise=.811f*cosf(wt);
        F pt=position(u);
        float size=.206f+.028f*cosf(i*1.28f);
        M m=T(pt)*RY(side>0?.228f:PI-.228f)*RZ(rise)*RX(.153f*sinf(t*2.61f))*S(size);
        if(u>-.39&&u<1.39){
            Koi fish(m,4.273f*t+i,0,i%3);
            fish.draw();
            s.light(pt+f(0,.241,.457),f(1.454,.775,.211),2.11,.37);
            babyShimmer(m,t,size,.421f);
        }
        for(int j=0;j<2;j++){
            float w=(u-j)*1.624f;
            if(w<-.179f||w>1.698f)continue;
            F c=position(j);
            resonance(c,w+.071f,1.375,1.37,.23);
            Dice r(8871+i+j*37);
            for(int k=0;k<823;k++){
                float a=r()*tau;
                float h=w+.063f-r()*.301f;
                float push=r.range(.306f,1.28f);
                float up=r.range(.093f,2.14f)-2.94f*h;
                F p=c+h*f(cosf(a)*push+side*.431,up,sinf(a)*push);
                float weight=ss(.0,.064,h)*ss(.023,.166,p.y);
                float size=r.range(.002,.0173);
                if(weight>0){
                    s.spark(p,size,ivory,weight*1.311,k%7?1:4,1,t);
                    s.streak(p,p+f(side*.013,(up-2.94f*h)*.031f,.003),size*.8f,f(.371,.681,1),.87f*weight);
                }
            }
        }
    }
}
inline void lanternFestival(Scene&s){
    float t=s.t;
    moonTown(s);
    int detail=1;
    s.u.ripples.w=1;
    s.u.mood.y=1.016;
    Company c;c.draw(t>=239.77f&&t<244.72f?0:2);
    if(t<222.75f){
        float k=(t-218.23f)/4.52f;
        F hero=ascension(t),lamp=at(jewelFrame(t),f(0,0,4.13));
        F eye=path(k,{{0,f(-.577,6.861,1.743)},{.261,f(.949,8.534,.746)},{.561,f(2.489,9.169,2.977)},
                       {.824,f(3.13,12.23,7.19)},{1,f(1.431,14.67,10.88)}});
        F aim=mix3(mix3(hero,lamp,ss(0,.186,k)),f(-.39,6.619,-.61),ss(.431,1.15,k));
        s.cam.set(eye,aim,33.18f+13.57f*ss(.37,1,k),.009f-.005f*k,distance(eye,aim),.062f*sinf(k*PI));
        s.u.sun=v(unit(f(-.39,.24,-1)),.086);
        s.focus(aim,7.4,79);
        blueLight(s,.63);
        answer(s,c);
        detail=1;
    }else if(t<227.42f){
        float k=(t-222.75f)/4.67f;
        F eye=path(k,{{0,f(6.22,21.57,13.39)},{.408,f(7.24,32.29,9.17)},{.749,f(3.02,41.121,6.421)},{1,f(-.41,43.057,4.78)}});
        s.cam.set(eye,f(0,5.036,-.74-3.63*k),48.f+8*k,.004f,0,-.231f+.391f*k);
        detail=2;
        s.focus(f(0,4,0),16,82);
        s.u.haze.w=.0084;
        s.u.grade.w=.823;
    }else if(t<233.61f){
        float u=(t-227.42f)/6.19f;
        F eye=skim(t);
        F look=eye+f(-.33f*sinf(t*2.616f),.044f+.241f*cosf(u*6.314f)+1.48f*ss(.813,1,u),-4.77);
        s.cam.set(eye,look,47.48f+5.2f*sinf(u*PI),.0057,3.72f+.84f*cosf(t),.046f*sinf(1.9*t));
        s.focus(eye-Z*3.41,7.54,58);
        s.u.ripples.z=(t-227.42f)*1.066f;s.u.ripples.y=15.03;
        detail=0;
        underBridge(s);
    }else if(t<239.77f){
        float k=(t-233.61f)/6.16f;
        F o=firstWish(t);
        F eye=o+path(k,{{0,f(-1.317,-.286,2.214)},{.37,f(-.238,-.078,2.638)},
                      {.697,f(1.64,-.218,2.39)},{1,f(3.42,-.913,2.31)}});
        s.cam.set(eye,o-Y*.077f,32.71f+7.55f*ss(.16,1,k),.018f-.008f*k,distance(eye,o)-.23f,-.043f*cosf(k*PI));
        s.u.sun=v(unit(f(-.542,.312,-1)),.062);
        s.focus(o,4.49,65);
        detail=0;
    }else if(t<244.72f){
        float k=(t-239.77f)/4.95f;
        F eye=path(k,{{0,f(2.061,4.916,2.246)},{.39,f(.845,4.832,2.274)},{.79,f(-.511,4.894,2.32)},{1,f(-1.835,4.903,2.334)}});
        F center=mix3(mix3(c.eye(2),c.eye(),ss(.0,.57,k)),c.eye(1),ss(.637,1.137,k));
        s.cam.set(eye,center-Y*.117f,39.12f+5.37f*sinf(k*PI),.016,distance(eye,center)-.02,-.067f*cosf(PI*k));
        s.u.ripples.w=0;
        s.u.sun=v(unit(f(.551,.509,-1)),.093);
        s.u.grade.w=.67;
        s.focus(center,4.733,47);
        s.light(f(0,5.916,1.249),f(1.4,.861,.411),4.23,1.03);
        for(int j:{-1,1}){
            float u=k-.271f*j;F pos=f(j*1.981,3.1f+5*u,1.17);
            kongming(T(pos)*RY(u*1.32f)*RZ(.099f*cosf(t*3))*S(.791),0,j==1?1:3,ss(0,.37,u),j);
        }
        detail=1;
    }else{
        float k=(t-244.72f)/7.28f;
        F eye=path(k,{{0,f(-2.986,7.193,6.718)},{.379,f(4.672,14.776,8.87)},{.74,f(8.841,21.141,11.43)},{1,f(4.519,24.227,11.84)}});
        F aim=path(k,{{0,f(1.119,9.57,-11.431)},{.293,f(-.768,11.47,-13.117)},
                       {.79,f(-.39,16.877,-25.714)},{1,f(-2.26,22.82,-26.756)}});
        s.cam.set(eye,aim,44.97f+5.77f*k,.0047,17.63f+13.42f*k,.115f*cosf(k*PI));
        s.u.sun=v(unit(f(.356,.258,-1)),.071f);
        s.u.haze.w=.0094f;
        s.u.grade.w=.81;
        detail=2;s.focus(aim,18,89);
    }
    if(t<227.42f)floweringLight(s);
    if(t>=233.61)oneWish(s);
    if(t>229.2)paperSky(s);
    walkingLantern(s,true);lanternTown(s,detail,true);banks(s,true,true);
    snowfall(s,f(0,7,0),19.188,24,11191,.93,.681,.881);
}
