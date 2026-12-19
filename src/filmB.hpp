#pragma once
#include "mobius.hpp"

namespace snowloop {
inline void memory(Scene &s,float time){
    if(time<55.5f)s.t=time-29.4f;
    else if(time<70)s.t=time-26.f;
    else s.t=time-22.f;
    story(s);
    if(time>=65&&time<70){
        float k=(time-65)/5;
        float a=window(65.597,66.412,69.387,69.979,time);
        float slip=ss(0,.51,k);
        s.u.cinema.y=.883f*window(65.107,65.94,69.614,70,time);
        s.framing.x+=.343f+.124f*slip;
        s.framing.y+=.051f+.051f*slip;
        writeText("春铃",.211,.396f,.241f+.019f*k,a,0,"STXingkaiSC-Bold",-.019,ss(65.614,67.437,time),-.117f);
        seal("未",.365,.446,.048,window(67.16,67.572,69.31,69.913,time));
        writeText("丁 未 羊 年",.215,.64,.039f,a*ss(66.71f,67.733f,time),1,"STSongti-SC-Bold",.174f);
        yearMark(.215,.57,.044,a*ss(66.71f,67.531f,time));
    }
}
constexpr float take=95.42f;
inline M shoeAt(float t){
    float w=std::max(0.f,t-take);
    M a=pathFrame(arcPosition(std::min(t,take)));
    if(w>0)a=a*T(w*(4.971f-.317f*w),4.039f*w-1.821f*w*w,w*1.847f);
    return a*T(0,.053,0);
}
inline F escapeGuide(float t){
    if(t<94.56)return useGuide(t);
    F pt=at(shoeAt(t),f(2.164f,2.56f+.44f*cosf(1.757f*t),.071f+1.343f*ss(94.3,96.1,t)));
    return mix3(useGuide(t),pt,ss(94.56,95.6,t));
}
inline void loop(Scene&s){
    float t=s.t;
    float wx=arcPosition(t);
    float cut=std::min(t,take),stop=arcPosition(cut);
    float reveal=window(85.474,89.83,92.966,93.08,t);
    float leap=ss(95.11,95.79,t);
    lightNight(s,.018,.107);
    s.u.haze=v(f(.037,.062,.147),.0161f-.01377f*reveal);
    s.u.envMid.xyz=f(.022,.037,.086);s.u.envTop.xyz=f(.003,.008,.038);
    s.u.envBase.xyz=f(.034,.016,.082);
    s.u.mist=v(-.2,.007,0,0);
    s.u.grade.w=.743f+.017f*reveal;
    s.u.glow=v(.185f+.018f*reveal,1.239f,.013,0);
    s.u.weather=v(2.11,.417,.014,.019);
    s.u.sky=v(f(.087,.14,.299),0);s.u.bounce=v(f(.041,.037,.122),0);
    s.u.key=v(f(.623,.503,.49),0);
    s.u.rim=v(f(.661,.882,1.781),0);
    M base=shoeAt(t);
    F pos=at(base);
    F out=vec(base,X),up=vec(base,Y),side=vec(base,Z);
    Performance m;
    float w=t-take;
    m.root=base*RY(.5f*PI-.246f*ss(94.533,95.951,t))*RX(.237f*bell(95.141,95.653,96.168,t)-.818f*ss(96.121,98.94,t))*RZ(-.971f*ss(96.16,99,t));
    m.time=t;m.run=1-leap;m.swift=1;m.cycle=wx/2.59375f;
    m.fold=.314f*bell(94.682,95.227,95.47,t);
    m.soar=leap;
    m.wind=.71f+leap*.431f;
    m.yaw=::track(t,{{80,.131},{81.717,-.131},{82.537,-.011},{83.388,.275},{85.53,.011},{87.14,-.219},{89.268,.28},{92.94,.04},{93.797,-.26},{95.16,.147},{97.07,-.071},{98.314,.19}});
    m.pitch=.033f+.022f*cosf(wx)+::track(t,{{80,.13},{81.69,-.04},{82.533,.264},{84.17,.139},{87.014,.23},{93.37,-.063},{94.74,.23},{95.17,-.149},{95.73,.191},{96.67,.036},{98.145,-.162},{99,.04}});
    m.tilt=.081f*sinf(wx*.78f);
    m.joy=window(79.78,80.122,82.78,83.31,t)*.723f+.833f*window(85,86.6,95.071,97.537,t);
    m.wonder=std::max(1-m.joy,.219f);
    m.lookY=1.67f*m.pitch;
    m.shut=std::max({eyelids(t,1.061f),bell(95.11,95.24,95.533,t),ss(98.161,98.867,t)});
    m.luster=.603f+.13f*sinf(wx*1.837f)+leap*.431f;
    m.chime=.347f*sinf(m.cycle*tau)+.517f*leap;
    auto h=lamb(m);
    F nose=at(h.head,Z*.423f);
    F aim=at(base,Y);
    if(t<83.5166667f){
        float u=(t-80)/3.51667f;
        F eye=at(pathFrame(wx+4.723f-.258f*u),f(0,1.196f+.297f*cosf(u*tau),.41f*cosf(PI*u)));
        faceCam(s,eye,mix3(aim,nose,.322),up,33.217f+u*2.827f,.0113f,length(eye-nose),.073f*sinf(u*tau));
    }else if(t<93){
        float q=ss(84.98f,90.036f,t);
        F chase=at(base,path(t,{{83.51,f(-4.711,1.83,.262)},{84.537,f(-4.887,2.468,.132)},{85.17,f(-4.802,3.611,.326)},{86.313,f(-3.91,4.724,.786)},{87.9,f(0,6.881,.113)},{89.741,f(0,5.616,0)}}));
        F eye=path(t,{{84.93,f(-3.12,5.482,12.11)},{86.174,f(2.317,10.451,17.15)},{87.31,f(6.731,12.484,23.831)},{88.873,f(8.041,8.166,38.516)},{90.07,f(3.446,3.053,44.618)},{91.537,f(-2.153,-.271,45.147)},{93,f(-7.764,-3.91,39.43)}});
        // Duck under the last line of lanterns before lifting into the wide shot.
        // Match position, velocity and acceleration at both ends of the dip.
        float windowOfTravel=sat((t-83.73f)/(85.93f-83.73f));
        float bend=4*windowOfTravel*(1-windowOfTravel);
        chase-=up*(.826f*bend*bend*bend);
        eye=mix3(chase,eye,ss(84.872f,87.297f,t));
        F look=mix3(aim+out*.419f,f(0,.0,.171),ss(86.236,90.13,t));
        F horizon=unit(mix3(up,Y,ss(85.773f,88.996f,t)));
        float fov=::track(t,{{83.516,36.37},{85.771,40.2},{87.832,42.133},{89.921,38.61},{91.87,38.97},{93.12,41.61}});
        faceCam(s,eye,look,horizon,fov,.0098f-.0067f*q,length(eye-look),.136f*sinf(q*tau));
    }else if(t<95.45f){
        float q=(t-93)/2.453f;
        F eye=at(pathFrame(wx+3.871f+q*.591f),f(0,1.073f-.24f*sinf(q*PI),.286f*cosf(q*PI)));
        faceCam(s,eye,mix3(nose,aim,.47f),up,29.033f+q*7.312f,.0126f,length(eye-nose),-.116f+.147f*q);
    }else{
        float q=sat((t-95.45f)/3.547f);
        F eye=at(base,path(q,{{0,f(-2.73,1.19,6.571)},{.331,f(.126,1.671,7.521)},{.649,f(3.711,3.121,4.381)},{1,f(2.037,5.677,1.106)}}));
        faceCam(s,eye,aim+out*.511f,up,36.726f+q*8.417f,.0097f,length(eye-aim),.073f+.692f*ss(.21,1,q));
        if(t>96.83f){
            // As the loop recedes, first catch a thin cloud with the
            // backlight and only then let it fill the lens.
            float fade=ss(97.413,98.93,t);
            float inlet=ss(96.83f,97.468f,t);
            s.u.haze=s.u.haze*(1-inlet)+inlet*v(f(.51,.641,.91),.018f+.174*sq(fade));
            s.u.mood.z=.921;s.u.mood.w=ss(98.22,99,t);
        }
    }
    s.u.light=v(unit(mix3(unit(-.41f*out+.81f*up+.49f*side),unit(f(-.369,.51,.673)),reveal)),1);
    s.u.rimDir=v(unit(mix3(unit(.37f*out+.48f*up-.72f*side),unit(f(.571,.17,-.83)),reveal)),1);
    s.focus(aim,6.093,48);
    s.light(at(base,f(1.41,2.046,1.171)),f(1.61,.711,.324),4.8,1.03);
    s.light(at(base,f(-1.44,1.81,-1.168)),f(.71,1.037,1.719),4.69,.971);
    s.light(at(base,f(1.014,.446,-.092)),f(.791,.391,.108),3.47,.91);
    track(s,stop,reveal);
    tracks(s,wx,t);
    butterfly(s,escapeGuide,.157f+reveal*.13f,.849f+reveal*.85f,.617f+reveal*1.417f,.27);
    if(t<83.5166667f)moonAt(s,.741f,.19f,.0831f);
    else if(t<93){
        s.u.sun=v(unit(f(-.613f,.239f,-1)),.036);
        s.u.moon.xyz*=.456f;
    }else s.u.sun=v(unit(out+up*.21f-side*.78f),.082);
    if(t>95.431){
        auto flight=[](float t){return at(shoeAt(t),Y*.194f);};
        goldenTrail(flight,t,1.83,.256f,ss(95.511,96.17,t),1.49,true,butter,2034);
    }
    snowfall(s,aim,9.41,9.32,3957,.916,1.17,.148f);
    starStream(f(-33,-9,-21),f(27,14,-19),10,17500,t,ivory,.821f);
    s.spark(at(base,f(.171,1.232,0)),2.197f,butter,1.06f*reveal,2);
    s.spark(at(base,f(.171,1.232,0)),.679f,ivory,1.116f*reveal,4,.89f,t);
}
}

