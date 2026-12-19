#pragma once
#include "magic.hpp"
inline void garden(Scene &s,float stage){
    ground();mountains(f(0,-1,0),-1,1);pineGrove();
    M tr=T(-1.91,-.142,-.66);
    plumTree(tr,stage,0,true,.34f);
    int i=0;
    for(F o:{f(-.47,2.01,.22),f(.882,2.75,-.055),f(2.3,2.903,.167),f(-1.3,2.44,.17)}){windTag(tr*T(o),.63+(i%2)*.27,i,stage);i++;}
    snowfall(s,zero,7.5,8,5220,.87,.91,.047f+.107f*stage);
    petals(s,f(.41,-.8,-.67),188,4.3,6,ss(.19,1,stage),.05f);
    s.light(f(-1.45,2.84,.86),f(2.21,.41,.063)*ss(.23,1,stage),5,.46);
    s.light(f(.73,2.14,1.31),f(1.42,.51,.17)*ss(.13,1,stage),4,.66);
}
inline void titleCard(Scene& s){
    float t=s.t;
    float op=window(6.98,7.93,11.84,13.51,t);
    float aspect=.318f+.026*ss(6.98,13.56,t);
    float y=.414f-.023f*ss(7,13.56,t);
    writeText("春铃",.50,y,aspect,op,0,"STXingkaiSC-Bold",-.013,ss(6.92,9.62,t),-.076f);
    float x=.5f+aspect*.53f;
    seal("未",x,y+.056f,.057f,window(9.17,9.59,11.84,13.44,t));
    float op2=window(8.71,9.96,11.84,13.52,t);
    yearMark(.50,y+.221f,.051f,op2);
    writeText("丁 未 羊 年",.5,y+.293f,.040f,op2,1,"STSongti-SC-Bold",.156f);
}
inline void skyStart(Scene& s){
    float t=s.t;
    lightNight(s);
    s.u.weather=v(1.89,.24,0,.028);
    s.u.haze=v(rgb(0x214386),.018f);s.u.envBase=v(rgb(0x37467b),0);
    s.u.grade.w=.74f;
    s.u.mist=v(0,.047,.11,.73);
    if(t<6.5f){
        float k=t/6.5f;
        F eye=mix3(f(-6.4,4.51,8),f(-1.11,3.0,1.21),k);
        F dir=unit(mix3(f(.21,.50,-1),f(.02,.093,-1),ss(.26,6.99,t)));
        s.cam.set(eye,eye+dir*18,38+7*ss(1,6.48,t),.001,0,-.078f+.082f*k);
        s.u.sun=v(unit(f(.531,.381,-1)),.123f);
        auto star=[](float t){return path(t,{{-.8,f(10.1,21,-29.12)},{.67,f(8.33,13.67,-24.6)},{2.32,f(6.64,11.94,-21.92)},{4.44,f(-6.83,6.63,-14.7)},{5.52,f(-3.46,3.74,-8)},{6.18,f(-.26,3.23,-3.65)},{6.67,f(1.23,3.89,.61)}});};
        float fade=ss(.37,1.19,t);
        F pos=star(t);
        wisp(pos,fade*2.23);
        s.spark(pos,1.84f,ivory,fade*.91f,4,.85,t*.47f);
        goldenTrail(star,t,1.46,.51f,fade,1,true,butter,2704);
        starStream(f(-28,6,-37),f(32,31,-24),16,43211,t,ivory,.92f);
        snowfall(s,eye+dir*4,7,8,3381,1.25,.57,.26);
        s.u.mood=v(1,1.03,0,1-ss(0,1.37,t));
    }else{
        float k=(t-6.5f)/7.5f;
        F eye=mix3(f(-.45,2.41,8),f(.7,1.83,5.38),k);
        s.cam.set(eye,mix3(f(-.57,5.3,-5),f(-.26,4.58,-5),k),36.6-2.84f*k,.004,10);
        s.u.sun=v(unit(f(-.42,.328,-1)),.079f);
        s.u.moon=::v(f(2.71,1.73,.98),1);
        s.u.weather.x=2.01;
        s.u.haze.w=.0094;
        s.u.envMid=::v(rgb(0x091935),0);
        s.u.glow.x=.32f;
        auto star=[](float t){return path(t,{{4.9,f(16,9,-13)},{6.5,f(8.49,7.62,-8.2)},{7.59,f(1.31,6.31,-6.34)},{8.59,f(-4.21,4.16,-4.25)},{9.71,f(-3.02,2.27,-3.0)},{10.8,f(1.44,2.7,-2.23)},{11.74,f(3.75,4.22,-1.9)},{12.75,f(2.48,3.02,-1.46)},{14.24,f(1.36,.68,-1.1)}});};
        F pos=star(t);
        wisp(pos,1.51);
        goldenTrail(star,t,1.76,.19f,1,.82f,true,butter,1976);
        titleCard(s);
        snowfall(s,f(0,1,3),6,9,2687,1.07,.6,.26);
    }
    mountains(f(0,-3,0),-2,1.35,0,false,84);
    for(int i=-6;i<=6;i++){
        float x=i*3.2f;
        float y=-12.7f+1.68f*std::abs(i)+2.4f*cosf(i*3.7f);
        M tr=T(x,y,-16.3f-3.54f*sinf(i*3.01f))*RY(i*.69f)*S(4.12f,10.2f,5);
        alp(i+21)->add(tr,Paint(0x061424,Mountain,.78,0,0,::v(.472,0,0,0)));
    }
}
inline F firstFlight(float t){
    F a=path(t,{{12.7,f(3.58,5.7,-1.8)},{14,f(2.94,3.2,.42)},{15.61,f(1.46,1.39,.87)},{17.37,f(-.49,1.64,1.31)},{18.4,f(.03,1.13,1.59)},
                {19.21,f(.486,.779,1.344)},{20.68,f(.552,.774,1.126)},{21.87,f(1.018,.997,1.05)},{22.62,f(1.01,1.62,.87)},
                {23.88,f(1.42,1.53,.49)},{24.93,f(1.29,1.17,.87)},{26.3,f(.79,1.78,1.33)},{27.34,f(-.296,1.97,.94)},{28.4,f(-.34,1.1,1.21)},{29.39,f(.61,.81,1.2)},
                {30.57,f(.39,.717,.918)},{31.23,f(.36,.712,.852)},{32.5,f(.21,1.172,1.02)},{33.83,f(-.56,1.93,.48)},{34.97,f(-.84,2.17,.316)},{36.81,f(-.5,2.42,.42)},
                {39.62,f(1.01,3.11,.27)},{41.72,f(-3.2,3.74,.25)},{43.36,f(-1.1,2.35,1.187)},{44.49,f(.32,2.09,1.25)},{45.87,f(1.87,1.71,1.14)},{47.05,f(3.07,1.92,.18)},{48.9,f(5.96,2.03,-.63)}});
    return a+f(.041f*sinf(t*3.8f),.052f*sinf(t*5.28f),.033f*cosf(t*5.17f));
}
inline void firstBud(Scene &s){
    float t=s.t;float k=ss(34,39,t);
    s.cam.set(mix3(f(-.41,.31,1.23),f(.61,.21,1.21),k),f(.026,.014,.01),26.3f-5.61f*k,.024f,0,-.106f+.23f*k);
    s.focus(zero,1.4,7);
    s.u.sun.w=0;
    auto branch=[](float t){return curve(f(-1.6,-.51,-.12),f(-.37,-.21,-.12),f(.116,.063,-.12),f(1.5,.18,-.41),t);};
    stroke(I,wood,54,15,branch,[](float t){return .031f*(1.5f-t);});
    bez(I,f(-.19,-.11,-.141),f(-.096,-.11,-.1),f(-.063,-.03,-.07),f(.02,-.026,-.02),.013f,wood,.32f);
    float u=ss(34.62,37.1,t);
    float scale=.139f*lerp_(.41f,1.f,ss(34.36,37.11,t));
    M a=T(0,.012,-.02)*RY(.16f)*RX(-.17f)*RZ(-.07f)*S(scale);
    plum(a,.012f+.988f*u,.14,0,ss(34.53,36.7,t)*.12);
    for(int j=0;j<4;j++){
        float w=.41f+.086f*(j+.2f);
        F b=branch(w)+f(0,.006,.028);
        plum(T(b)*RY(.21f)*RX(-.31+.34f*cosf(j*3.2f))*RZ(.7f*j)*S(.072f),ss(35.5+j*.41,37.09+j*.41,t),.29,0,.67);
    }
    s.light(f(.17,.38,.18),f(1.82,.93,.43)*(.28f+.72f*u),1.8,.072);
    s.light(f(-.3,-.1,.166),f(.76,.27,.19)*u,.97,.14);
    Dice r(83241);
    for(int i=0;i<429;i++){
        F z=f(r.sym()*2.8,r.sym()*1.2,r.range(-3,-.58));
        float a=r();float size=r.range(.022,.129);
        float v=(.47f+.32f*sinf(i*2.11f+t*1.05f))*(.64f+.82f*u);
        s.spark(z,size,a>.72?candle*2.15f:f(.137,.265,.51),v*.58,5);
    }
    for(int j=0;j<553;j++){
        float a=j*2.399963f;float u=frac((t-34)*.56+r());float d=u*r.range(.084,.39);
        F z=f(d*cosf(a+t*.8f),d*sinf(a+t*.8f)+.084f*u,d*r.sym()*.81);
        s.spark(z,r.range(.00091,.0039),butter,2.33*window(0,.17,.36,1,u)*ss(34.49,36,t),j%7?0:4,1,a+t);
    }
    resonance(f(0,.01,-.04),t-35.4,.39,1.78,.84,butter,I);
}
inline void discovery(Scene &s){
    float t=s.t;
    lightNight(s,0,.017);
    if(t>=34&&t<39){firstBud(s);s.u.mood.z=1;s.u.mood.w=.84f*peak((t-33.99f)*3.43f);return;}
    float stage=ss(35.42,42.97,t)*1.19f;
    Performance m;m.root=RY(.433f+.071f*ss(23,28,t)+.843f*ss(45.48,47.79,t));
    m.fold=1-ss(22.12,24.41,t);
    m.pitch=track(t,{{14,-.166},{18,-.11},{19.76,.04},{21,.13},{22,.32},{23.78,.17},{24.85,.047},{26.71,.27},{28.21,-.063},{29.9,-.164},{31.41,.041},{32.96,.297},{34,.44},{40.13,.48},{42,.376},{44.8,.25},{46,.123},{47,.167},{47.7,-.067},{48,.018}});
    m.yaw=track(t,{{14,-.02},{19,.002},{21.2,.108},{23.65,.447},{25,.21},{26.6,-.14},{28,-.46},{29.49,.032},{31.1,.01},{34,-.606},{39,-.53},{40,.012},{41.6,-.78},{43,-.71},{45.24,.09},{46.87,.31},{48,.014}});
    m.tilt=track(t,{{14,-.097},{18,-.07},{20.7,.011},{22.6,-.2},{24.7,-.156},{26,.109},{28,.18},{30.4,.016},{32,.13},{39,.18},{41,-.021},{44.61,-.21},{46.23,.126},{48,.011}});
    m.ear=track(t,{{14,-.32},{17.7,-.29},{18.14,.81},{18.55,-.2},{19.6,.1},{20.66,.68},{21.91,-.05},{27.4,.38},{30,-.45},{31.39,1},{33,.29},{42,.26},{44.73,-.18},{46,.66},{48,.07}});
    m.shut=std::max({1-ss(19.26f,20.15f,t),eyelids(t,-.31),bell(20.38,20.53,20.66,t),bell(31.22,31.45,31.96,t)});
    m.wonder=track(t,{{14,0},{19.8,.71},{21.44,1},{23.34,.42},{28,.14},{31.3,.76},{33.8,.97},{42,.37},{45,.01}});
    m.joy=window(39,41.25,46.4,47.65,t)*.817;
    m.lookY=track(t,{{19,0},{20.1,-1},{22.1,1},{25,-.15},{26.8,.91},{28.9,-.77},{31,-.81},{34,.9},{45,.76},{46,.29},{48,.18}});
    m.lookX=sin(t*2.07f)*.19f+.6f*m.yaw;
    m.chime=ss(30.93,31.28,t)*expf(-std::max(.0f,t-31.3f)*.86f)*sinf((t-31)*17);
    m.luster=ss(29.3,31.18,t)*(.42f+1.24f*peak((t-31.26f)*1.51f)+.39f*peak(t-32.9f));
    m.step=window(46.91,47.15,47.57,48,t);
    if(t>47.41){m.root=T(.82f*sq((t-47.41f)/.59f),0,0)*m.root;m.run=ss(47.42,48,t);m.cycle=(t-47.41f)*1.45f;}
    Anchors h=lamb(m);
    F face=at(h.head,f(0,-.051,.461)),bel=at(h.medal);
    F gen=firstFlight(t);
    if(t<18.5){
        float k=(t-14)/4.5f;
        F eye=mix3(f(3.61,1.44,7.78),f(1.73,.74,3.1),k);
        s.cam.set(eye,mix3(f(.01,1.57,.26),face,.34f+.66f*k),35-5*k,.012+.009*k,distance(eye,mix3(gen,face,ss(14.7,17.4,t))));
    }else if(t<23.2f){
        float k=(t-18.5f)/4.7f;
        F eye=mix3(f(.37,.87,2.87),f(1.76,1.504,2.88),k);
        s.cam.set(eye,face*.79f+gen*.21f,29.7f-4.5f*sinf(k*PI),.022f,distance(eye,face)-.026f+.04f*sinf(k*PI));
    }else if(t<29.5){
        float k=(t-23.2f)/6.3f;
        F eye=path(k,{{0,f(-2.54,.74,3.71)},{.55,f(.23,1.169,4.02)},{1,f(2.1,1.517,3.11)}});
        s.cam.set(eye,mix3(f(.21,1.23,.54),gen,.243f),31.4-2.14*k,.019f,distance(eye,face)+.014f);
    }else if(t<34){
        float k=(t-29.5f)/4.5f;
        F eye=bel+mix3(f(.093,.074,1.13),f(1.042f,-.133f,.983f),k);
        s.cam.set(eye,mix3(bel,gen,.16*ss(32,34,t)),23.1+6.51*ss(31.9,34,t),.027,distance(eye,bel)-.085f);
        s.focus(bel,2.64,16);
    }else if(t<44){
        float k=(t-39)/5;
        F eye=mix3(f(.64,4.48,6.06),f(4.08,1.24,10.57),k);
        s.cam.set(eye,mix3(f(-.67,2.59,0),f(-.73,2.38,0),ss(0,1,k)),36.67f-6.81f*k,.007f);
    }else{
        float k=(t-44)/4;
        F eye=mix3(f(-1.33,1.4,2.57),f(.28,.664,4.79),k)+X*(.53f*ss(47,48,t));
        F o=mix3(face,f(1.32,1.09,.52),k);
        s.cam.set(eye,o,27.5f+5.9*k,.018,distance(eye,face));
    }
    s.u.sun=v(unit(f(.273,.217,-1)),.081);
    s.u.haze.w=.009;
    garden(s,stage);
    s.light(f(-.53,1.77,2.2),f(.56,.69,1.03),4.73,.86f);
    s.light(gen,f(1.19,.42,.083),2.88f,.256);
    float fade=1-window(30.46,31.46,32.23,32.99,t);
    if(fade>.002&&s.u.cinema.w>=0)butterfly(s,firstFlight,(.134f+.045f*ss(34,42,t)-.045f*window(16.8,18.9,21.2,22.9,t))*fade,fade,.82f,.31,window(18.9,19.7,20.43,21.41,t));
    resonance(bel,t-31.26,2.06,1.86,1.26,butter,look(s.cam.eye-bel));
    resonance(bel,t-31.71,1.35,1.66,.62,candle,look(s.cam.eye-bel));
    if(t>=39)resonance(f(-1.61,2.11,-.12),t-38.8,4.21,4.1,1.22,butter,RX(.42));
    float whiteout=peak((t-33.99f)*3.43f);
    s.u.mood.z=1;s.u.mood.w=whiteout*.84f;
}

