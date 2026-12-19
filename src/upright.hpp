#pragma once
#include "director.hpp"
inline void mobile(Scene&s,float t){
    if(t>=25.5f){mobileCard(s,t);return;}
    auto shot=[&](float in,float out,float a,float b,float f0,float f1,float x0=.5f,float x1=.5f,float y0=.5f,float y1=.5f,bool letter=false){
        float k=sat((t-in)/(out-in)),q=ss(0,1,k);
        direct(s,lerp_(a,b,k));
        if(!letter)words.clear();
        float factor=lerp_(f0,f1,q);
        s.framing=(s.framing*p(256.f/81,1)+p((.5f-lerp_(x0,x1,q))*2.f*256.f/81.f,(lerp_(y0,y1,q)-.5f)*2))/factor;
        s.cam.fov=2*atanf(tanf(s.cam.fov*.5f*rad)*factor)/rad;
        s.cam.blur/=factor;
    };
    auto homeX=[&](F target,float x,float w){
        auto &m=s.cam;
        F a=m.forward(),h=m.lateral(),v=cross(h,a);
        F xAxis=h*cosf(m.roll)+v*sinf(m.roll);
        F d=target-m.eye;
        float px=dot(xAxis,d)/(.5625f*tanf(m.fov*.5f*rad)*dot(a,d));
        s.framing.x=lerp_(s.framing.x,x*2-1-px,w);
    };
    if(t<1.5f){
        shot(0,1.5,.139,3.139,1.948f,1.661f);
        s.u.mood.w=1-ss(0,.14,t);s.u.mood.z=0;
    }else if(t<3.5f){
        shot(1.5,3.5,3.351,6.123,1.146f,1.244f,.5,.5,.5,.5,true);
    }else if(t<7.5f){
        shot(3.5,7.5,9.713,16.813,1.332,1.538,.5,.5,.505,.5);
        auto hero=splice::runner(s.t);
        homeX(at(hero.root,Y*1.2f+Z*.492f),.548f,ss(6.37,7.41,t));
    }else if(t<9.5f){
        shot(7.5,9.5,86.923,92.849,1.891,2.842,.54,.484,.521,.491);
        float op=window(7.926,8.147,9.301,9.49,t);
        writeText("春铃",.49,.187,.144f,op,0,"STXingkaiSC-Bold",-.014,ss(7.88f,8.298f,t),-.073f);
        seal("未",.761,.218,.029f,op*ss(8.079f,8.327f,t));
        yearMark(.5,.822,.047f,op);
        writeText("丁未羊年",.5,.882,.026f,op,1,"STSongti-SC-Bold",.23f);
    }else if(t<11.5f){
        shot(9.5,11.5,104.965,109.782,1.513,1.44,.633,.624,.381,.441);
    }else if(t<14.f){
        shot(11.5,14,123.143,128.724,1.402,1.709,.512,.559,.414,.444);
        float now=s.t;
        theatreSide=1;
        box(I,f(12,-7.42,-2.237),f(24,8.0,.113),claret);
        for(int j=0;j<11;j++){
            float q=j*2.96f;
            M foot=T(q,-4.227+.143f*sin(.813f*q+now),.134)*S(1.236f);
            cut(foot,ruyi(),j%3?rouge:claret,foil,.012);
        }
        theatreSide=0;
    }else if(t<16.f){
        shot(14,16,134.412,138.56,1.357,1.373,.458,.463,.51,.46);
    }else if(t<17.5f){
        shot(16,17.5,160.711,164.572,2.671,1.942);
    }else if(t<19){
        shot(17.5,19,201.142,209.546,2.146,2.143,.478,.516);
        s.cam.roll+=.623f+.213f*ss(17.7,18.81,t);
    }else if(t<20.5f){
        shot(19,20.5,213.557,216.217,2.121,2.181,.487,.417);
    }else if(t<21.5f){
        shot(20.5,21.5,244.511,246.24,2.017,1.681,.489,.504);
    }else if(t<22.25f){
        shot(21.5,22.25,249.231f,250.331f,1.231,1.897,.50,.5,.499,.513);
    }else{
        float x=track(t,{{22.25,.534},{22.8,.525},{23.32,.529},{23.84,.572},{24.57,.501}});
        float r=track(t,{{22.25,1.739},{22.88,1.913},{23.31,2.174},{23.82,2.326},{24.55,2.468},{25.5,2.259}});
        shot(22.25,25.5,268.59,276.027,r,r,x,x,.481,.536);
        s.u.mood.z=1;s.u.mood.w=ss(25.313,25.501,t);
    }
}
