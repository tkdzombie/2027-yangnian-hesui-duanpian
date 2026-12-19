#pragma once
#include "river.hpp"
// A single drifting spark ties the paper theatre to the physical town.
inline F downToWater(float t){
    return path(t,{{166.51,f(-.83,7.783,-2.27)},{167.47,f(.76,6.43,-1.62)},{168.1,f(.436,5.26,1.02)},
        {168.61,f(-.43,4.87,2.962)},{169.2,f(-1.61,3.71,4.81)},{169.98,f(-1.28,1.593,6.37)},
        {170.77,f(-.38,.124,6.77)},{171.36,f(.17,.484,6.51)},{172.06,f(.75,.523,6.11)},
        {172.91,f(1.26,1.49,5.71)},{173.57,f(1.17,2.32,5.63)},{174.31,f(.54,3.18,5.43)}});
}
inline void moonTouch(Scene&s){
    moonTown(s);
    float t=s.t,k=(t-168)/6;F pos=downToWater(t);
    F eye=path(t,{{168,f(2.28,5.83,8.37)},{169.28,f(1.91,2.94,8.21)},
               {170.91,f(.23,.563,9.25)},{172.29,f(-.415,.383,9.61)},{174,f(-1.031,.51,10.43)}});
    F mark=mix3(pos, f(.18,3.791,.11),ss(171.96,174.37,t)*.7f);
    mark.y-=.17f*bell(169.35,171.14,172.67,t);
    s.cam.set(eye,mark,32+10.3*ss(171.41,174.27,t),.009,distance(eye,pos)+5*ss(172.13,174.5,t),-.068f*sinf(k*tau));
    s.focus(pos,4.17,54);
    s.u.ripples.x=-.38;s.u.ripples.y=6.77;s.u.ripples.z=std::max(0.f,(t-170.77f)*1.84f);
    s.u.sun=v(unit(f(.413,.319,-1)),.08);
    butterfly(s,downToWater,.146,.72f-.447f*ss(169.13,172.4,t),.43,.27);
    for(int j=0;j<3;j++)resonance(f(-.38,.037,6.77),t-170.764f-.177f*j,2.57f-j*.17f,2.17,.47f-j*.099f);
    Dice r(6128);
    for(int i=0;i<784;i++){
        float a=tau*r();
        float w=t-170.76f-r()*.25f;
        float vy=r.range(.131,1.38),d=r.range(.19,1.06);
        F b= f(-.38,.038,6.77)+f(cosf(a)*d,vy-2.31f*w,sinf(a)*d)*w;
        if(b.y>.029f&&w>0)s.spark(b,.0163f,butter,1.74f*ss(.0,.016,w)*ss(.02,.071,b.y),1);
    }
    s.light(pos,f(.369,.19,.036),2,.19);
    walkingLantern(s);
    lanternTown(s,0);banks(s);
    snowfall(s,f(0,3,1.46),10.14,8,4906,.72,.66,.072);
}
inline M returningKoi(float t){
    F a=path(t,{{172,f(-34,20.64,7.45)},{174,f(-19,15.93,3.79)},{175.79,f(-10.16,13.29,1.41)},
            {177.11,f(-6.6,10.69,-.371)},{178.66,f(-2.971,6.98,-.964)},
            {179.15,f(-1.499,6.666,-1.117)},{180.16,f(2.08,7.75,-1.44)},{181.74,f(8.43,13.96,-1.42)},
            {183.3,f(19.47,18.143,-1.34)},{185.07,f(32.57,23.63,-1.04)}});
    float nose=track(t,{{174,-.03},{176.64,-.178},{178.2,-.426},{179.07,-.07},{180.53,.71},{181.67,.53},{183,.091}});
    float bank=.17f*sinf(t*1.64f)-.21f*bell(175.88,177.45,179.22,t);
    return T(a)*RY(.139f-.232f*ss(178,182,t))*RZ(nose)*RX(bank);
}
inline F dropMark(float t){
    return f(.104f,deckY(.104),-.197f);
}
inline F returningSpirit(float t){
    return path(t,{{173.57,f(1.17,2.32,5.63)},{174.31,f(.54,3.18,5.43)},{175.9,f(-.48,4.994,4.87)},{177.27,f(2.831,6.31,1.71)},
            {178.4,f(2.643,6.11,.92)},{179.53,f(1.845,5.69,.79)},{180.71,f(-.78,5.381,1.27)},
            {181.496,f(-1.27,4.917,1.02)},{182.61,f(-1.738,5.22,.453)},{183.96,f(-1.412,5.681,.41)},
            {184.81,f(-.764,5.516,.637)},{186.137,f(.738,5.43,1.04)},{187.29,f(1.041,5.503,.368)},
            {188.793,f(.734,6.316,-.473)},{190.16,f(.102,7.01,-2.33)},{191.62,f(.57,7.23,-3.21)},
            {192.64,f(.933,7.93,-3.19)},{193.83,f(.316,7.082,-2.48)},{195.35,f(-1.374,5.987,-1.64)},
            {196.61,f(-1.648,5.373,-.23)},{198.46,f(-1.041,4.972,.818)},{199.73,f(.072,5.166,1.26)},
            {201.24,f(.32,4.831,1.33)},{202.68,f(-.241,4.477f,1.31)},{204.4,f(.127,4.012,1.194)},
            {205.01,f(-.057,3.701,1.277)},{206,f(-.09,3.665,1.244)},{208.46,f(-.09,3.665,1.244)}});
}
inline float warmthOfWings(float t){
    float flicker=.48f+.11f*cosf(t*4.31f)-.19f*bell(191.58,192.46,193.51,t);
    float power=track(t,{{174,.62},{189,.8},{192.2,1.17},{192.84,1.68},{193.291,.67},{196,.523},{201,.872},{203.768,.47},{205.21,.104},{206,.054},{206.4,.261},{207,.084},{207.866,.009},{208,.006}});
    return flicker*power;
}
inline void riverReturn(Scene&s){
    moonTown(s);
    float t=s.t;
    s.u.ripples.w=t<178.4f?1.f:0.f;
    Koi fish(returningKoi(t),t*2.5);
    fish.draw();
    const float start=179.19f,end=181.314f;
    float leap=sat((t-start)/(end-start));
    float impact=bell(end-.09f,end+.134f,end+.759f,t);
    Performance m;
    if(t<start)m.root=fish.saddle();
    else{
        M saddle=Koi(returningKoi(start),start*2.5).saddle();
        F o=mix3(at(saddle),dropMark(t),leap);
        o+=f(.39f,2.173f,.967f)*sinf(PI*leap);
        M kick=RY(1.57f*(1-ss(.01,.79,leap))+.061f)*RX(.279f*sinf(PI*leap))*RZ(.191f*sinf(tau*leap));
        m.root=T(o)*simd_matrix4x4(simd_slerp(simd_quaternion(saddle),simd_quaternion(kick),ss(0,.212,leap)));
    }
    m.shut=std::max({eyelids(t,1.43),impact,bell(start-.682f,start-.319f,start+.11f,t)});
    m.fold=.54f*bell(start-.713f,start-.224f,start,t)+.625f*impact;
    m.soar=window(start-.01f,start+.39f,end-.4f,end,t);
    m.wind=1-.76*ss(end-.48,end+.31,t);
    m.tilt=.141f*cosf(t*2.068);
    m.yaw=track(t,{{174,-.72},{175.3,-.341},{176.37,-.18},{178.6,-.681},{179.84,.057},{180.71,-.374},{181.5,-.112},{182.53,.718}});
    m.pitch=track(t,{{174,-.186},{176,.121},{178.1,-.23},{179.55,.284},{180.779,-.308},{181.51,-.112},{182.588,.413}});
    m.joy=.821f*bell(175.17,176.29,177.671,t)+.826f*bell(start-.14,start+.71,end,t);
    m.wonder=.93*window(177.511,178.068,178.91,179.17,t)+.751*ss(181.83,182.36,t);
    m.luster=.36f+.31f*cosf(t*2.96);
    m.lookY=-.92f*window(177,177.915,179.22,179.77,t)+.78f*ss(181.671,182.311,t);
    m.chime=.56f*sinf(t*6.82f)*m.soar;
    m.lod=t<178.4f?1:0;
    Anchors h=lamb(m);
    F rider=at(h.body),nose=at(h.head,f(0,-.04,.37)),trunk=at(fish.m);
    if(t<178.4){
        float k=(t-174)/4.4f;
        F eye=trunk+path(k,{{0,f(9.19,-.83,7.31)},{.37,f(4.267,2.34,8.697)},{.676,f(.83,4.11,10.68)},{1,f(-1.97,3.05,11.17)}});
        s.cam.set(eye,mix3(trunk,rider,.417f)+X*.154,34.13f+4.86*sinf(k*PI),.0064,distance(eye,nose),.092*sin(k*tau));
        s.u.sun=v(unit(f(-.541,.175,-1)),.102);
        s.focus(rider,9,71);
    }else if(t<181.23f){
        float k=(t-178.4f)/2.83f;
        F eye=path(k,{{0,f(5.163,8.17,6.54)},{.424,f(2.13,7.82,6.166)},{.75,f(-1.485,6.74,5.64)},{1,f(-1.588,5.322,3.943)}});
        F o=mix3(mix3(trunk,rider,.7f),rider+f(.082,.259,0),ss(.116,.463,k));
        s.cam.set(eye,o,36.37f-2.12*ss(.26,.92,k),.0097,distance(eye,nose),-.107f*sinf(k*PI));
        s.focus(rider,6.1,63);
    }else{
        float k=(t-181.23f)/1.37f;
        F eye=f(-.526,4.442,2.355)+f(1.23,.421,-.081)*k;
        F o=mix3(rider+Y*.348f,nose-Y*.089f,ss(0,.91,k));
        s.cam.set(eye,o,46.1f-7.6*k,.015,distance(eye,nose)+.09);
        s.focus(rider,3.74,54);
    }
    s.light(rider+f(-1,2,1.93),f(2.831,1.664,.828),7,1.42);
    s.light(trunk+f(2.31,.34,3.73),f(11.93,4.12,1.36),10,2.39);
    s.light(trunk+f(-3.15,1.78,.27),f(15.3,5.68,1.93),9,3.731);
    s.light(f(.0,5.523,1.731),f(.719,.664,.887),5,1.821);
    auto wake=[](float x){return at(returningKoi(x),f(-3,-.183,.38*cosf(x*3.37)));};
    goldenTrail(wake,t,2.42,.58,.711,1,true,butter,2254,1908);
    if(t>=178.4)butterfly(s,returningSpirit,.153,warmthOfWings(t),.624,.274);
    resonance(dropMark(t)+Y*.04f,t-end,1.67f,1.47,.73);
    walkingLantern(s,true);lanternTown(s,t<178.4?2:1,true);banks(s,true,false);
    snowfall(s,f(0,6.74,0),12.9,18,3857,.909,.78,.12);
}
