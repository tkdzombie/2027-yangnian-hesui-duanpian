#pragma once
#include "fracture.hpp"
namespace splice {
inline F looseFrame(float t){
    return rupture+path(t,{{30,f(-.08f,-.37,.481)},{31.23,f(-.16,-.117,.428)},{31.83,f(-.219,.361,.573)},{32.26,f(-.049,.906,.423)},{32.93,f(-.173,1.88,.618)},{33.492,f(-1.593,1.962,1.183)},{34.185,f(-2.614,1.143,.471)},{35.22,f(-4.557,1.792,-.07)},{36,f(-6.787,1.379,-1.08)}});
}
inline void accident(Scene&s){
    float t=s.t;
    auditorium(s,.911);
    s.u.glow.x=.172f;
    s.u.grade.w=.853f;
    s.u.mist.y=.009f;
    s.u.light=v(unit(f(.493,.854,.359)),1);
    s.u.rimDir=v(unit(f(-.479,.497,-.57)),0);
    float x=gallop(t);
    float lane=aisle(t);
    Performance m=dash(t);
    Anchors a=lamb(m);
    F seat=at(m.root),nose=at(a.head,f(0,-.071,.482));
    F aim=seat+Y*.983f;
    if(t<23.4166667f){
        float u=(t-20.6f)/2.811f;
        F off=path(u,{{0,f(4.511,.706,3.761)},{.41,f(2.22,.731,4.551)},{.81,f(.039,1.441,5.117)},{1,f(-1.061,1.328,5.782)}});
        F eye=seat+off;
        F look=aim+f(.352,.06,.043);
        s.cam.set(eye,look,28.92f+u*3.61f,.0138f,length(eye-nose)+.096f,-.123f*cosf(PI*u));
    }else if(t<24.9666667f){
        float u=(t-23.411f)/1.556f;
        F eye=seat+mix3(f(-3.911,1.918,2.117),f(-3.127,2.547,1.362),u);
        F goal=seat+f(1.731,.784,-.168);
        s.cam.set(eye,goal,36.81f+u*7.891f,.0091f,length(eye-aim)+u*.916f,-.098f+.159f*u);
    }else if(t<27.0666667f){
        float u=ss(24.967,27.067,t);
        F eye=seat+mix3(f(4.269,1.468,3.617),f(3.996,.713,2.221),u);
        F look=seat+f(.462,.936-.04*ss(25.3,25.77,t),.13);
        float kick=bell(25.827,25.939,26.161,t);
        s.cam.set(eye+f(0,kick*.078,0),look,31.711f-u*3.12f,.0137f,length(eye-nose),.069f-.101f*u+.036f*kick);
    }else if(t<30.1833f){
        float q=(t-27.067f)/3.1163f;
        F eye=rupture+path(q,{{0,f(-3.83,7.617,8.846)},{.43,f(.852,8.771,10.377)},{1,f(4.638,6.311,9.698)}});
        F goal=rupture+mix3(f(2.979,.484,-.026),f(3.777,.667,-.621),q);
        s.cam.set(eye,goal,41.85f-2.71f*q,.0045f,0,-.119f+.178f*q);
    }else if(t<33.4666667f){
        float q=(t-30.1833f)/3.2837f;
        F eye=rupture+path(q,{{0,f(2.625,1.937,2.429)},{.47,f(2.327,1.242,2.436)},{.8,f(2.434,1.334,2.671)},{1,f(1.111,1.437,3.719)}});
        F goal=mix3(nose,looseFrame(t),.313f+.283f*ss(31.637,32.886,t));
        goal.y+=.162f+.15f*ss(32.177f,30.661f,t);
        float focal=lerp_(length(eye-nose),length(eye-looseFrame(t)),window(31.467,31.946,32.711,33.366,t));
        s.cam.set(eye,goal,33.711f-1.24f*q,.0147f,focal,.042f*cosf(q*PI));
    }else{
        float q=ss(33.467f,35.5f,t);
        F eye=rupture+mix3(f(-.927,1.627,4.446),f(-5.116,1.75,4.017),q);
        F goal=mix3(nose,looseFrame(t),.48f+.371f*q);
        s.cam.set(eye,goal,34.84f,.012f,length(eye-goal),-.037f-.22f*q);
    }
    s.focus(aim,6.971,36);
    s.light(aim+f(-2.116f,1.544f,1.052f),f(.142,.75,1.11),6,2.84);
    s.light(aim+f(1.206f,.97f,1.48f),f(1.012,.587,.171),4.15,1.74);
    archiveHall(s,t,1,2);
    tornEnd(s,false);tornEnd(s,true);
    motes(s,f(14,2,-4),22.27,1,3731,48);
    contacts(s,a,t);
    if(t>30.773f){
        F o=looseFrame(t);
        float q=ss(30.811,31.94,t);
        s.spark(o+Y*.066f,.633,butter,q*1.23,2);
        butterfly(s,looseFrame,.147f+.041f*q,q*.799f,.661,.184f);
        resonance(o,t-31.802,1.71,.813,.337,butter,look(s.cam.eye-o));
    }
}
}

