#pragma once
#include "constellation.hpp"
namespace splice {
using cameraObscura::fullSize;
using cameraObscura::faceSeat;
using cameraObscura::wholeClock;
constexpr float restart=249.5f;
constexpr float spoolZ=-1.044f;
constexpr float stationZ=spoolZ+5.39f;
inline F pendulumMoth(float t){
    float angle=cameraObscura::second(t);
    F w=at(RZ(-angle*tau),f(-.054f,.894f,.105f));
    F p=path(t,{{242.93,w},{243.22,f(-.264,.853,.133)},{243.639,f(-.391,.893,.197)},
          {243.89,f(-.627,.767,.177)},{244.304,f(-.187,.887,.126)},{244.703,f(-.026,.926,.121)},
          {245.051,f(.261,.73,.213)},{245.499,f(.645,.234,.293)},{246.125,f(.911,-.412,.376)},
          {246.631,f(1.367,-.673,.728)},{247.14,f(1.54,-.88,.739)}});
    return at(wholeClock(),mix3(p,w,window(244.14f,244.301f,244.573f,244.682f,t)));
}
inline void turning(Scene&s){
    float t=s.t;
    float u=ss(243,244.52,t);
    float jump=bell(244.61,244.866,245.218,t);
    float open=ss(245.497f,247.294f,t);
    float glide=ss(247.152f,248.158f,t);
    float land=ss(248.47f,249.512f,t);
    float shake=bell(243.235,243.354,243.498,t);
    F pin=at(wholeClock(),Z*.009f);
    F eye=faceSeat+path(t,{{243,cameraObscura::startEye},{243.46,cameraObscura::sweepEye},{244.237,f(-1.572,1.86,13.851)},
       {244.611,f(-1.009,1.171,14.641)},{245.308,f(.14,.34,16.83)},{245.96,f(.697,-.16,16.117)},
       {246.563,f(.873,.241,12.413)},{247.211,f(.36,.13,9.567)},{248.136,f(-.007,-.151,8.902)},
       {248.581,f(-.126,-.094,8.132)},{249.5,f(0,0,6.043)}});
    F cut=mix3(faceSeat,f(0,1.372,spoolZ),open);
    F target=cut+path(t,{{243,zero},{243.591,f(-.227,.433,.067)},{244.114,f(-.763,1.284,.109)},
        {244.617,f(-.186,.511,.17)},{245.21,zero},{245.67,zero},{246.275,f(1.163,.203,.451)},
        {246.91,f(.78,.291,.612)},{247.37,f(-.414,-.079,.916)},{248.317,f(-.319,-.024,.796)},{249.38,zero}});
    F d=eye-faceSeat;
    float fov=track(t,{{243,34.3},{243.547,33.1},{244.216,29.63},{245.17,35.47},{245.9,31.11},{246.94,30.7},{247.774,25.63},{248.217,25.167},{249.5,34.79}});
    float focal=lerp_(length(eye-pin),length(eye-pendulumMoth(t)),window(243.17f,243.943f,244.52f,244.807f,t));
    focal=lerp_(focal,length(eye-target)-1.218f+.816f*land,open);
    float roll=track(t,{{243,0},{244.358,-.071},{244.94,.027},{245.47,0},{246.29,.117},{247.79,-.052},{248.97,0}});
    float calm=ss(244.3f,243.f,t);
    F chief=eye-Z*d.z;
    target=mix3(target,chief,calm);
    s.cam.set(eye+Y*.034f*shake,target,fov+jump*1.719f,.01227f-.0071f*open,focal,roll+.018f*shake);
    float h=d.z*tanf(fov*rad*.5f);
    s.framing=calm*p(d.x/(h*(16.f/9)),d.y/h);
}
inline void clockPass(Scene&s){
    float t=s.t;
    auditorium(s,.147);
    s.u.theater.y=1;
    s.u.grade.w=.972f;
    s.u.glow=v(.106f,1.721,.009f,0);
    s.u.mood.y=1;
    s.u.bounce.xyz*=.583f;
    cameraObscura::eyeOfClock(s,true);
    turning(s);
    float unfold=ss(245.43f,246.428f,t);
    float clap=peak((t-244.897f)*7.6f);
    F twelve=at(wholeClock(),f(0,.901,.115));
    float activity=window(242.996f,243.329f,245.573f,246.16f,t);
    s.light(twelve,f(1.571,.421,.037)*activity,3.614f,2.6);
    s.spark(twelve,.831f,butter,clap,4,.921,t*1.19f);
    if(t<246.23)butterfly(s,pendulumMoth,.478f*activity,activity*.729f,.359f,.291f);
    resonance(twelve,t-244.613,3.916f,1.461f,.881f,butter,I);
    float flash=peak((t-245.096f)*9.726f);
    s.u.mood.z=1;s.u.mood.w=flash*.112f;
    if(unfold>.0003f){
        M center=T(faceSeat)*T(0,0,.532f);
        float radius=3.575f*unfold;
        s.u.theater.w=radius;
        // A fresh spring shutter expands inside the counter of the 0.
        pole(center,Z*-.164f,Z*.024f,radius+.018,matte,218);
        for(int j=0;j<3;j++)
            ring(center*T(0,0,.131),radius+unfold*j*.069f,(j==1?.039f:.018f)*unfold,j==1?polish:lightBrass,254,8);
        for(int k=0;k<72;k++){
            M a=center*RZ(tau*k/72.f+unfold*1.278f)*T(0,radius+.069f*unfold,.137f);
            box(a*RZ(.7854),zero,f(.069,.069,.041)*unfold,k%3?brass:lightBrass);
            if(k%6==0)s.spark(at(a,Z*.03f),.327f,candle,.614f*unfold,2);
        }
        float colour=ss(248.544f,249.331f,t);
        still(T(0,1.372f,spoolZ),300,6,.508f+.674f*colour,.944f*(1-colour),.064f*(1-colour));
        float bar=std::min(3.12f,radius);
        if(unfold>.31f){
            float up=-1.544f+(1.544f+landing)*ss(245.717,246.476,t);
            float down=3.16f-1.181f*ss(245.79,246.61,t);
            float out=ss(248.311f,249.093f,t);
            up-=out*.738f;down+=out*1.427f;
            float tremble=.095f*expf(-4.512f*std::max(0.f,t-247.111f))*sinf(22.7f*std::max(0.f,t-247.111f));
            up-=tremble;
            float over=ss(246.094f,247.119f,t)*ss(248.401f,248.219f,t);
            s.u.cinema.z=down;s.u.cinema.w=up;
            float settle=ss(246.138f,246.884f,t)*ss(248.868f,248.34f,t);
            float extent=std::min(2.997f,sqrtf(std::max(0.f,sq(radius-.061f)-sq(up-1.372f))));
            if(extent>.02f&&settle>.0001f){
                float length=2.602f*settle;
                M shelf=T(0,up,spoolZ+.009f)*RX(-.239f*(1-settle));
                box(shelf,f(0,-.047,length*.5f),f(2*extent,.093,length),Paint(0x4f1621,Silk,.583,.033,.049));
                box(shelf,f(0,-.223,length),f(2*extent,.366,.094f),Paint(0x380f13,Ore,.294,.652,.079));
                box(shelf,f(0,-.008,length+.047),f(2*extent,.019,.009),polish);
                box(shelf,f(0,-.284,length+.047),f(2*extent,.012,.009),copper);
                for(int i=-12;i<=12;i++){
                    float x=extent*i/12.6f;
                    M inset=shelf*T(x,-.151f,length+.047);
                    box(inset,zero,f(.141,.148,.009),dark);
                    box(inset*T(0,0,.008)*RZ(.7854),zero,f(.051,.051,.007),i%3?copper:lightBrass);
                }
            }
            s.light(f(0,.268,1.284),f(1.579,.642,.144)*over,2.841f,.872f);
        }
        s.u.grade.w+=.041f*unfold;
    }
    motes(s,faceSeat,14,.473f*window(243.013,243.567,245.879,246.819,t),1954,1126);
}
inline Performance flyIn(float t){
    float w=ss(246.96f,248.094f,t),pivot=ss(247.447f,248.097f,t);
    float wind=ss(247.487,245.981,t);
    float spin=ease((t-248.357f)/1.125f),up=ss(248.36f,249.449f,t);
    float tilt=ss(247.227f,246.127f,t);
    float crunch=bell(247.062,247.231,247.586,t);
    float crouch=bell(247.967,248.329,248.588,t);
    float h=hop(t,248.334f,249.438f);h*=ss(249.428f,249.314f,t);
    F pos=path(t,{{245.77,f(10.731,4.841,1.079)},{246.38,f(5.176,2.227,.674)},{246.816,f(1.891,.76,.917)},
            {247.114,f(-.236,.217,1.07)},{247.32,f(-.673,.217,1.026)},{247.861,f(-.541,.217,.966)},{248.321,f(-.441,.217,.951)},{249.419,f(0,.518f,-.077f)}});
    if(t>=247.114f)pos.y=.217f+.301f*up+.223f*h;
    if(t>=247.107f&&t<248.339f)pos.y-=.095f*expf(-4.512f*std::max(0.f,t-247.111f))*sinf(22.7f*std::max(0.f,t-247.111f));
    float angle=-1.177f+.653f*ss(246.416,247.476,t)+.493f*pivot+spin*tau;
    float scale=1-.047f*up;
    Performance m;
    m.time=lerp_(t,249.418f,ss(249.246,249.429,t));
    m.root=T(pos)*RY(angle)*RZ(-.532f*wind-.17f*crunch+.073f*h)*RX(-.247f*wind+.103f*crunch-.11f*h)*S(scale);
    m.scarfLength=.149;
    m.joy=.747f+.241f*up-.479f*crunch;
    m.wonder=.782f*wind+.862f*bell(247.353f,247.88f,248.316f,t);
    m.shut=std::max({crunch,.896f*crouch,window(248.63f,248.787f,248.891f,249.124f,t)});
    m.step=.617f*bell(247.367,247.821,248.27,t);
    m.pitch=track(t,{{245.53,.171},{246.361,.231},{246.931,-.233},{247.241,-.288},{247.891,.07},{248.267,-.216},{248.517,.176},{248.986,.514},{249.391,.321}});
    m.yaw=track(t,{{245.8,.321},{246.66,.487},{247.361,.268},{247.807,.838},{248.12,.226},{248.591,-.364},{249.19,.036},{249.41,0}});
    m.tilt=track(t,{{245.81,.19},{246.39,-.194},{247.23,.24},{247.89,-.23},{248.417,.083},{249.212,.096}});
    m.lookX=sin(m.yaw)*.813f;
    m.lookY=std::clamp(m.pitch*2.411f,-1.f,1.f);
    m.soar=.746f*ss(247.154f,246.819f,t)+.823f*up+.369f*h;
    m.chime=wind*.376f+crunch+.683f*h+.11f*sinf(t*5)*w;
    m.wind=.633f+wind*.716f;
    m.fold=.579f*crunch+.561f*crouch;
    m.ear=wind*.443f-.56f*crunch+.481f*h;
    m.luster=.891f+.744f*crunch-.719f*up;
    return m;
}
inline void flashBell(Scene&s,Anchors& a,float t);
inline void onTheHour(Scene&s){
    float t=s.t;
    clockPass(s);
    if(t<245.842f)return;
    Performance m=flyIn(t);
    float day=ss(247.905,249.439,t);
    if(day>0){
        M film=T(0,1.372f,stationZ)*RX(-atanf(.158f/5.39f))*T(0,-4.767f,-5.39f);
        auto move=[&](V& c,F y){c.xyz=mix3(c.xyz,y,day);};
        move(s.u.light,vec(film,unit(f(-.52,.94,.43))));
        move(s.u.key,f(.517,.294,.18));move(s.u.sky,f(.116,.161,.29));
        move(s.u.rimDir,vec(film,unit(f(.32,.46,-.91))));
        move(s.u.rim,f(1.15,.738,.39));move(s.u.bounce,f(.251,.082,.034));
        s.u.grade.w=lerp_(s.u.grade.w,.73f,day);
        s.u.glow.x=lerp_(s.u.glow.x,.161f,day);
        s.u.glow.y=lerp_(s.u.glow.y,1.11f,day);
        s.u.more.y=1.f-.344f*day;
        for(int i=0;i<s.lights;i++)s.u.lamps[i].power.xyz*=1-day;
        s.light(at(film,f(.21,6.73,2.62)),day*f(.981,.684,.452),6,4.619);
        s.light(at(film,f(-1.63,4.21,.24)),day*f(.16,.31,.871),5,2.296);
        s.light(at(film,f(1.34,4.73,1.37)),day*f(.871,.36,.036),4,1.121);
    }
    auto actor=lamb(m);
    flashBell(s,actor,t);
    F body=at(actor.body),forehead=at(actor.head,f(0,.046,.42));
    if(t<247.642f){
        F base=at(actor.head,f(.517,.237,.189));
        float release=ss(247.093f,247.659f,t);
        F end=base+release*f(-1.246,6.59,-.541);
        F pivot=f(-.73,11.79,-.748);
        F bow=f(-.241f,.134f,.163f)*(1-.717f*release);
        auto cord=[=](float u){return mix3(end,pivot,u)+sin(PI*u)*bow;};
        skein(cord,.037f,.257f,t*.688f,246);
        float carry=ss(247.221,247.076,t);
        if(carry>.001)ring(actor.head*T(.516,.247,.132)*RY(1.33)*S(carry),.174,.036,yarn(.261f),63,11);
        s.spark(end,.164f,candle,1.227f*release,4);
    }
    s.light(forehead+f(-1.67,1.371f,1.272f),f(1.627,.793,.26)*(1-.816f*day),5,1.621);
    s.light(forehead+f(1.263,.741f,1.084f),f(.341,.416,1.472)*(1-.974f*day),5,1.537);
    s.focus(body,5.824,45);
    float bump=peak((t-247.119f)*8.213f);
    s.light(f(-.236,.361,1.109),f(2.661,1.341,.431)*bump,2.717,.644f);
    s.spark(f(-.236,.241,1.179),.476,butter,bump,2);
    for(int i:{0,1,2,3}){
        s.spark(actor.hooves[i],.221f,candle,bump,4,1,.663);
    }
}
}


namespace splice {
inline void flashBell(Scene&s,Anchors& a,float t){
    float age=t-restart;
    float warm=peak(age*8.821f);
    F bell=at(a.medal,f(0,.021,.139));
    s.light(bell+f(0,.147,.273),f(1.431,.767,.189)*warm,4.16,.471f);
    s.spark(bell,.437f,butter,.992f*warm,4,1,.746f);
    s.spark(bell,1.139f,candle,.845f*warm,2);
    s.u.mood.z=1;s.u.mood.w+=.229f*warm;
}
inline void wake(Scene&s){
    float t=s.t;
    float age=t-restart;
    float a=age*ss(.0,.323,age);
    archive::bridgeBackdrop(s,242.216f+a,false,a);
    // Preserve the three foreground lamps responsible for the cut. Replace
    // the farthest lanterns before submitting the moving chime and bounce.
    while(s.lights>29){
        int far=6;
        F centre=f(.014,4.721,.26);
        for(int i=7;i<s.lights;i++){
            if(length(s.u.lamps[i].where.xyz-centre)>length(s.u.lamps[far].where.xyz-centre))far=i;
        }
        --s.lights;s.u.lamps[far]=s.u.lamps[s.lights];
    }
    Performance m=flyIn(restart);
    M original=T(0,deckY(0)+1.187f,5.39f)*RX(atanf(.158f/5.39f))*T(0,-1.372f,-stationZ);
    float drop=sq(sat(a/.534f)),down=bell(.504,.678,.991,a);
    float glance=window(.733,1.182,1.26,1.76,a);
    float upper=ss(1.421,1.918,a);
    float lean=ss(.035f,.534f,a);
    F home=at(original*m.root);
    F o=mix3(home,f(.011f,deckY(0),.398),drop);
    o.z=lerp_(home.z,.398f,lean)-.244f*ss(1.19,2.247,a);
    m.root=T(o)*RX(atanf(.158f/5.39f)*(1-lean))*RY(-.031f+.413f*glance-.573f*window(1.31,1.657,1.717,2.054,a))*S(.953f+.047f*lean);
    m.time+=a;
    m.pitch=m.pitch*(1-drop)-.22f*down+.191f*glance+.464f*upper;
    m.yaw=.371f*glance-.517f*window(1.194f,1.671f,1.751f,2.062f,a);
    m.lookX=.717f*m.yaw;m.lookY=m.pitch*2.176f;
    m.tilt=m.tilt*(1-lean)+.143f*glance-.23f*bell(1.343f,1.71f,2.091f,a);
    m.shut=down;
    m.chime=.11f*sinf(t*5)+down+.226f*glance;
    m.fold=.709f*down;
    m.soar=.823f*(1-drop);
    m.luster=.172f+.851f*lean+1.31f*down;
    m.ear=.417f*lean-1.29f*down+.113f*sinf(12*a)*lean;
    m.step=.709f*bell(1.234,1.814,2.21,a);
    m.joy=.987f-.711f*down;
    m.wonder=upper*.74f;
    auto actor=lamb(m);
    auto root=at(actor.body);
    float rise=ss(249.51f,250.412f,t);
    float up=ss(251.161f,252.38f,t);
    F l=path(t,{{249.5,f(0,4.767,5.39)},{250.173,f(-.096,5.533,5.977)},{250.947,f(-.497,5.881,6.651)},{251.364,f(-.364,5.724,6.85)},{252.11,f(-.127,5.262,8.931)}});
    F target=path(t,{{249.5,f(0,4.925,0)},{250.174,f(0,4.637,0)},{250.662,f(0,4.473,0)},{251.363,f(.1,4.792,0)},{252.111,f(.111,7.222,-.867)}});
    float crush=peak((a-.62f)*11.107f);
    s.cam.set(l+Y*.061f*crush,target,34.79f-4.146f*rise+8.81f*up,.0107f,length(l-at(actor.head))-.061f,-.039f*glance);
    s.light(root+f(.547,1.966,1.495),f(.579,.236,.131),4,.967f);
    flashBell(s,actor,t);
    for(int j=0;j<3;j++){
        F pos=f(j?(j==1?-1.473:1.473):.024,deckY(j?1.47f:0.f)+.037f,-.189f+.224f*j);
        resonance(pos,a-.574f-.022f*j,1.327f,1.093f,.49f,butter);
    }
    float hint=ss(251.371f,252.43f,t);
    s.light(f(.431,7.826,1.832),f(1.541,.444,.161)*hint,8,4.22);
}
}

