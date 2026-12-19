#pragma once
#include "koi.hpp"
// Build raised lettering from Core Text outlines in the same scene as the inlaid metal.
inline Mesh glyph(string name,string font="STKaitiSC-Black",int precision=216){
    return repo.cached("raised-"+name+font+std::to_string(precision),[&](Mesh m){
        Mask a=inkMask(name,font,.03f,precision);
        F norm=Z;
        for(int y=0;y<a.h;y++){
            int x=0;while(x<a.w){
                if(a.data[y*a.w+x]<100){x++;continue;}
                int start=x++;
                while(x<a.w&&a.data[y*a.w+x]>=100)x++;
                float l=float(start-a.w*.5f)/a.h,r=(x-a.w*.5f)/a.h;
                float top=.5f-float(y)/a.h,bot=top-1.f/a.h;
                unsigned k=m->vert.size();
                for(F h:{f(l,bot,0),f(r,bot,0),f(r,top,0),f(l,top,0)})m->vert.push_back({h,norm,v(h.x,h.y,1,0)});
                quad(m,k,k+1,k+2,k+3);
            }
        }
        m->noShadow=true;
    });
}
inline void inscription(M tr,string name,float size,Paint tint,string font="STKaitiSC-Black",int precision=216){
    glyph(name,font,precision)->add(tr*S(size),tint);
}
inline void scrollMedallion(M tr,float time,float extent,float power,int kind=0,bool face=true){
    M a=tr*S(extent);
    Paint gold=Paint(0xfbb736,Ore,.238,.861,.318f+power*.74f),bright=Paint(0xffd775,Ore,.224,.69,.31f+power*1.622f);
    Paint cinn(0x99131b,Vermilion,.39,.21,.02+power*.29f);
    Paint jade(0x0c7372,Ore,.32,.61,.13+power*.78);
    Paint ground=Paint(kind==1?0x921623:0x102238,Ore,.49,.51,.07f+power*.19f);
    ring(a,1,.014,gold,184,12);
    ring(a,.983,.0036,bright,168,7);
    ring(a,.851,.0086,gold,164,9);
    ring(a,.823,.0027,bright,172,7);
    ring(a,.756,.0071,gold,160,10);
    if(kind<2){
        static Mesh disk=repo.cached("band",[](Mesh m){
            grid(m,192,3,[](float u,float w){
                return Vertex{f(cosf(u*tau),sinf(u*tau),0)*(.852f+.13f*w),Z,v(u,w,1,0)};
            });
        });disk->add(a,ground);
        static const string branches[]={"子","丑","寅","卯","辰","巳","午","未","申","酉","戌","亥"};
        for(int i=0;i<12;i++){
            M h=a*RZ(-tau*(i/12.f))*T(0,.914,0);
            Paint ink=i==7?fire(ivory,1.674f+power*1.8f):gold;
            if(i==7)pole(h,f(0,0,-.001),f(0,0,.003),.064,cinn,32);
            inscription(h*T(0,0,face?.008:-.008)*S(face?1.f:-1.f,1,1),branches[i],.124f,ink);
            for(int s:{-1,1}){
                M tr2=a*RZ(-tau*i/12+s*.194f)*T(0,.915,0);
                box(tr2*RZ(PI*.25f),zero,f(.034,.034,.018),i%2?cinn:jade);
                for(int j=0;j<3;j++)orb(a*RZ(-tau*i/12+s*(.093f+.029f*j)),f(0,.916f,.002f),j==1?.0083:.0047,gold,9);
                M tip=a*RZ(-tau*(i+.5f)/12.f)*T(0,.917,0);
                if(s==1)box(tip,zero,f(.003,.119,.009),gold);
            }
        }
    }
    M rotate=a*RZ(time*.23f);
    for(int j=0;j<144;j++){
        float z=tau*j/144;
        float l=j%12==0?.076f:j%3?.021f:.039f;
        M g=rotate*RZ(z);
        box(g,f(0,1.03f+.5f*l,0),f(.0047,l,.005),j%3?gold:bright);
        if(j%12==0){orb(g,Y*1.122f,.0143f,bright,12);scene.spark(at(g,Y*1.122f),extent*.103f,butter,power*1.61f,4,1,z+time);}
    }
    M inner=a*RZ(-time*.314f);
    static Mesh arabesque=repo.cached("cloud lace",[](Mesh m){
        for(int k=0;k<24;k++){
            float a=tau*k/24;
            auto fn=[=](float u){float ang=a+.126f*(2*u-1),r=.731f+.094f*powf(std::max(.0f,sinf(PI*u)),.74f);
                return f(sinf(ang)*r,cosf(ang)*r,.006f);};
            sweep(m,13,6,fn,[](float t){return .0031f+.0013f*sinf(t*PI);});
            for(float s:{1.f,-1.f}){
                auto q=[=](float u){
                    float angle=tau*1.35f*u;float r=(1-.89f*u)*.041f;
                    F local=f(s*(.037f+cosf(angle)*r),.77f+sinf(angle)*r,0);
                    return at(RZ(a),local);
                };
                sweep(m,29,5,q,[](float u){return .0037f-.0016f*u;});
            }
        }
    });
    arabesque->add(inner,gold);
    if(kind==0){
        M wheel=a*RZ(-time*.081f);
        for(int j=0;j<12;j++){
            M tr2=wheel*RZ(tau*j/12)*T(0,1.221f,0);
            ring(tr2,.085,.0045,bright,44,6);
            if(j%2==0)plum(tr2*S(.068),1,.23,1,power*2.34);
            else{
                ring(tr2,.047,.007,jade,28,7);
                box(tr2*RZ(PI*.25f),zero,f(.055,.055,.013),gold);
            }
        }
    }
}
inline void goldCurrent(M frame,float time,float phase,int n,F hue,float scale=1){
    Dice r(310355+int(phase*11));
    float len=73;
    for(int i=0;i<n;i++){
        float d=r.range(-.4,.61f);
        float w=frac(r()+time*r.range(.035,.051));
        float x=(w-.5f)*len;
        float y=1.43f*sinf(x*.239f+phase+time*.71f)+.57f*sinf(x*.51f+time*.46f)+d;
        float z=2.26f*sinf(x*.188f+phase+time*.483f)+r.sym()*.6f;
        float gain=.68f+.32f*cosf(time*r.range(1.7f,4.3f)+phase+i);
        F pos=at(frame,f(x,y,z));
        bool star=i%83==0;
        float size=r.range(.006,.043)*scale;
        float bright=r.range(.43f,2.28f)*gain*window(0,.13,.817,1,w);
        scene.spark(pos,size*(star?5:1),hue,bright*(star?3.11f:1.67f),star?4:0,1,phase+x*.42f);
    }
}
inline F pivot(float t){
    return f(4.71f*(t-94),.48f*sinf(.864f*(t-94)),.69f*sinf((t-94)*.52f));
}
inline M fishFrame(float t){
    F center=pivot(t);
    float k=1-ss(88.44,94.13,t);
    center+=f(-13.2f*k,-7.2f*k,.071f*k);
    float roll=.093f*sinf(1.421f*t)+.19f*window(103,106,107.5,109.1,t)-.21f*bell(110,112,115,t);
    float up=.09f*cosf(.91f*(t-94))+.301f*bell(91.71,93.213,94.73,t);
    return T(center)*RY(.039f*sinf(t*.56f))*RZ(up)*RX(roll);
}
inline F wingGuide(float t){
    F center=pivot(t);
    return center+f(3.883f+.769f*sinf(t*1.67),2.39f+.859f*cosf(t*2.49),1.134f*sinf(t*1.47));
}
inline void smallKoi(Scene&s,F travel,float t,float amount,int n=24){
    Dice r(901721);
    for(int i=0;i<n;i++){
        float angle=tau*i/n+.224f*t+.464f*r();
        float delay=r.range(-14,8);
        float speed=r.range(.19,.34);
        float phi=i*2.39f;
        auto loc=[&](float t){
            float x=delay+5.488f*sinf(.52f*t+phi);
            float angle=i*2.399f+speed*t+.147f*cosf(t+phi);
            float radius=5.44f+2.61f*cosf(.43f*t+phi);
            return f(x,1.24f+radius*sinf(angle),radius*cosf(angle));
        };
        float w=loc(t).z;
        F pos=travel+loc(t);
        F v=X*4.71f+(loc(t+.014f)-loc(t-.014f))/.028f;
        float scale=r.range(.126,.312)*amount;
        scale*=ss(3.57,6.47,length(pos-s.cam.eye));
        if(s.titleClearance)scale*=1-ss(3.07f,4.137f,loc(t).y);
        F along=unit(travel+Y-s.cam.eye);
        float depth=dot(along,pos-s.cam.eye);
        float offCenter=length(cross(along,unit(pos-s.cam.eye)));
        scale*=1-ss(.247f,.106f,offCenter)*ss(1.54f,4.79f,length(travel-s.cam.eye)-depth);
        if(scale<.018f)continue;
        M frame=T(pos)*look(v)*RY(-.5f*PI)*RX(.28f*sinf(phi+t))*S(scale);
        auto k=Koi(frame,2.72f*t+phi,2,i%4,i*.17f);k.draw();
        babyShimmer(frame,t,scale,1.06f);
        F last=at(frame,-X*5);
        for(int j=0;j<36;j++){
            float e=j/36.f;
            F q=travel-X*e*6.02f+loc(t-e*1.3f)-unit(v)*scale*4.69f;
            scene.streak(last,q,.068f*scale,i%4==1?f(.32,1,.94):butter,(1-e)*.89f,6);
            last=q;
        }
    }
}
inline void tunnel(Scene &s,F pivot_,float t){
    for(int i=0;i<10;i++){
        float u=119.37f+1.62f*i;
        float x=pivot(u).x;
        float d=x-pivot_.x;
        if(t<121&&d<-14)continue;
        if(t>=121&&d>19)continue;
        float power=.21f+.97f*peak(d*.176f)+.39f*peak((u-t-1.62f)*1.7);
        float extent=7.13f+.46f*cosf(i*1.39f);
        M tr=T(x,.82f,0)*RY(-.5f*PI)*RZ((i%2?1:-1)*((t-117)*.198f+i*.28f));
        scrollMedallion(tr,t+i*1.737f,extent,power,i%3?2:0,t<121);
        if(i%2==0){
            F c=butter;
            for(int j=0;j<24;j++){
                M a=tr*RZ(j*tau/24.f);
                F z=at(a,Y*.862f*extent);
                s.spark(z,extent*.29f,c,.217f*power,2);
                if(j%3==0)lantern(a*T(0,extent*1.427,0)*S(.49f),.86f,1,1.11,j%2);
            }
        }
    }
}
inline void starWheel(Scene&s){
    float t=s.t,u=(t-126.5f)/5.5f;
    float energy=ss(.0,.98,u);
    lightNight(s,0,.86);
    s.u.sun.w=0;s.u.weather=v(.44,.22,0,.0);
    s.u.envTop=v(rgb(0x160627),0);s.u.envMid=v(rgb(0x270e31),0);s.u.envBase=v(rgb(0x3a0717),0);
    s.u.haze=v(mix3(rgb(0x321128),rgb(0x971d1a),energy),.012);
    s.u.rim=v(f(2.46,.51,.069),0);
    s.u.sky=v(f(.306,.116,.065),0);
    s.u.grade.w=.69f;
    s.u.glow.x=.274;
    F eye=path(u,{{0,f(1.62,1.77,13.13)},{.38,f(.14,.25,11.73)},{.82,f(0,0,9.91)},{1,f(0,0,2.7)}});
    s.cam.set(eye,zero,39.4f,.003,0,.26f*(1-ss(0,.5,u)));
    s.focus(zero,11.6,44);
    M r=RZ((1-ss(.0,.56,u))*1.76f+7*tau/12);
    scrollMedallion(r,t,4.34f,.74f,1);
    scrollMedallion(T(0,0,-.67)*RZ(t*.19f),6.81f+t,6.09f,.45f,2);
    scrollMedallion(T(0,0,-1.71)*RZ(-t*.27f),2.8f+t,8.6f,.31f,2);
    for(int k=0;k<12;k++){
        M b=RZ(k*tau/12)*T(0,2.68,-.18)*RZ(t*.72f);
        plum(b*S(.327f),1,.18,1,1.67);
    }
    static Mask han=inkMask("羊","STXingkaiSC-Bold",0,308);
    static vector<P> dots;
    if(dots.empty()){
        for(int j=0;j<han.h;j+=2)for(int i=0;i<han.w;i+=2)
            if(han.data[j*han.w+i]>126)dots.push_back(p((i-han.w*.5f)/han.h,.5f-float(j)/han.h));
    }
    Dice rand(509);
    for(int i=0;i<19617;i++){
        P x=dots[i%dots.size()];
        float ready=ss(.04f,.45f,u-rand.range(.0,.27));
        float phi=rand()*tau+(1-ready)*8.48f+t*.33f;
        float off=ss(.855f,1,u);
        float radius=rand.range(2.23f,4.81f);
        F source=f(cosf(phi)*radius,sinf(phi)*radius,rand.sym()*2.36f);
        F target=f(x.x*5.12,x.y*5.12,.31)+rand.ball()*rand.range(.004,.039);
        F pos=mix3(source,target,ready)+rand.ball()*off*rand.range(.1,3.44f);
        float l=.68f+.32f*sinf(t*6.17f+phi+i*.73f);
        s.spark(pos,rand.range(.009,.054)*(i%23?1:2),mix3(candle,ivory,rand()),l*(.84f+ready*1.25f),i%23?0:4,1,t+phi);
    }
    s.u.mood.w=ss(.92,1,u);s.u.mood.z=1;
}


inline void celestial(Scene &s){
    float t=s.t;
    if(t>=126.5f){starWheel(s);return;}
    float toGate=ss(111.6f,120.2f,t);
    float fall=1-ss(89.1,94.24,t);
    lightNight(s,0,.37f+.34f*toGate);
    s.u.light=v(unit(f(.41,.726,.67)),1);
    s.u.envTop=v(mix3(rgb(0x030824),rgb(0x230824),toGate),0);
    s.u.envMid=v(mix3(rgb(0x0f2861),rgb(0x4b1641),toGate),0);
    s.u.envBase=v(mix3(rgb(0x164974),rgb(0xb32936),toGate),0);
    s.u.haze=v(mix3(rgb(0x234b6c),rgb(0x70273e),toGate),.009f);
    s.u.sun=v(unit(f(-.37,.222,-1)),.103f);
    s.u.moon=v(f(2.51,1.863,1.25),1);
    s.u.weather=v(1.711,.18,.91f*(1-toGate),.06f);
    s.u.sky=v(f(.134,.21,.326),0);
    s.u.rim=v(f(1.02,1.376,2.214),0);
    s.u.rimDir=v(unit(f(-.61,.52,-.69)),0);
    s.u.glow.x=.207;
    s.u.mood.z=.921f;s.u.mood.w=1-ss(88.03,89.17,t);
    s.u.grade.w=.753;
    F c=pivot(t);
    F dropOffset=f(13.2f*fall,7.2f*fall,0);
    M a=fishFrame(t);
    Koi queen(a,t*2.26f);
    F here=at(queen.saddle())+dropOffset+Y*(4.13f*fall);
    Performance m;
    float impact=bell(94.06,94.35,95.19,t);
    m.root=T(dropOffset+Y*(4.13f*fall))*queen.saddle()*RX(fall*.721f)*RZ(-1.7f*sq(fall));
    m.fold=impact*.66f;m.soar=ss(94.33,92.87,t);
    m.run=0;m.wind=1;
    m.luster=.51f+impact*.66f+.18f*cosf(t*3);
    m.shut=std::max({eyelids(t,.744),1-ss(90.43,91.3,t),impact,bell(124.6,125,125.76,t)});
    m.wonder=window(90.57,91.37,94.3,95.34,t)+.56*window(110,113,117,121,t);
    m.ear=.42f*sinf(t*3.33f);
    m.joy=.92f*window(95.5,98.31,108,111,t)+window(119,120.88,123.7,125,t);
    m.pitch=track(t,{{88,.12},{90,-.044},{91.41,-.38},{93.8,-.24},{94.42,-.37},{95.7,.21},{98,-.14},{100.6,-.27},{102.5,.18},{104,.27},{107,.21},{112,.13},{116,.354},{121,.13},{124,-.14},{126.5,-.01}});
    m.tilt=.144f*cosf(t*1.3f);
    m.yaw=track(t,{{88,.31},{92,-.41},{95.47,-.15},{97,-.43},{99,-.28},{101.7,-.82},{103.81,-.381},{106,-.091},{110,.34},{112,.22},{115,-.14},{119,-.22},{122,-.48},{125,.17}});
    m.lookY=-.841f*window(90,91.3,94.41,96,t)+.48f*sinf(1.76*t);
    Anchors h=lamb(m);
    F nose=at(h.head,f(0,-.04,.391));
    F fishEye=at(a,f(2.241,.261,.794));
    if(t<92.5){
        float k=(t-88)/4.5f;
        F eye=here+path(k,{{0,f(3.31,5.65,.41)},{.43,f(3.81,2.74,3.38)},{1,f(2.14,.1,5.71)}});
        s.cam.set(eye,mix3(at(h.body),at(h.head),.406f)-Y*.092f,34.65f+4*k,.012f,distance(eye,nose),.715f*(1-k));
        s.u.sun=v(unit(f(-.37,.241,-1)),.109f);
        s.u.weather.z=.49;
        s.u.mist.z=.12f;
        seaOfClouds(s,-4.56+7.17*fall,4.73f,.984);
        starStream(here+f(-6,-9,-6),here+f(2,11,-3),6.88,18330,t,butter,.96);
    }else if(t<99.5){
        float u=(t-92.5f)/7;
        F eye=c+path(u,{{0,f(1.21,2.37,9.63)},{.43,f(-1.41,1.25,10.41)},{.74,f(2.89,1.24,13.16)},{1,f(7.53,3.84,11.83)}});
        F o=mix3(here+Y*.68f,c+f(-.42,.59,.07),ss(0,.54,u));
        s.cam.set(eye,o,32.25+3.56*sinf(PI*u),.009,distance(eye,here)-.17f,-.067*cosf(PI*u));
        seaOfClouds(s,-4.211,4.73f,1);
    }else if(t<104.5){
        float k=(t-99.5f)/5;
        F eye=c+path(k,{{0,f(4.89,.37,3.1)},{.55,f(4.17,2.47,3.38)},{1,f(3.65,2.81,2.53)}});
        F look=mix3(fishEye,nose,ss(.07,.64,k));
        s.cam.set(eye,look,26.81f+3.62f*cosf(PI*k),.023f,distance(eye,look),-.079f*sinf(PI*k));
        seaOfClouds(s,-5.21,4.73f);
        s.u.sun.w=0;
    }else if(t<111){
        float k=(t-104.5f)/6.5f;
        F eye=c+path(k,{{0,f(7.54,2.65,10.79)},{.27,f(3.43,7.61,14.84)},{.61,f(-2.748,13.5,10.84)},{1,f(-10.02,14.01,3.61)}});
        s.cam.set(eye,c+f(-.24,.64,.096),40.84+10.11f*k,.006,distance(eye,c),-.41f*sinf(k*PI));
        s.u.sun=v(unit(f(.54,.19,-1)),.118);
        seaOfClouds(s,-6.11,5.83,1,.114);
    }else if(t<121){
        float k=(t-111)/10;
        F eye=c+path(k,{{0,f(-10.13,5.82,3.112)},{.4,f(-11.67,4.86,-2.93)},{.69,f(-13.78,4.46,-1.96)},{1,f(-12.31,4.47,2.84)}});
        s.cam.set(eye,c+f(.43,1.31,.11),43.26f+9.31f*sinf(PI*k),.007f,distance(eye,c)+1.5f,-.247f*sinf(k*tau));
        s.u.sun.w=0;
        seaOfClouds(s,-7.63,5.77,1,.28+toGate*.56f);
    }else{
        float k=(t-121)/5.5f;
        F eye=c+path(k,{{0,f(9.52,1.44,4.49)},{.44,f(10.81,3.12,.91)},{.77,f(8.21,2.61,-1.22)},{1,f(5.42,2.45,.31)}});
        s.cam.set(eye,mix3(c+Y*.964f,nose,ss(.62,.99,k)),35.9+3.75f*cosf(k*PI),.011,distance(eye,nose),.139*sinf(k*tau));
        s.u.sun.w=0;seaOfClouds(s,-8.52,4.6,.93,.81);
    }
    s.focus(at(a)+Y,11,54);
    s.light(here+f(2.32,2.43,1.8),f(1.07,.61,.27),6.1,1.81);
    s.light(c+f(3.37,1.05,3.627),f(2.46,.81,.33),6.73,2.72);
    s.light(c+f(-1.7,.21,-2.69),f(.61,1.24,1.69),6.11,2.42);
    queen.draw();
    if(t<116.9f)mountains(c+f(0,-9,0),-3,1.84,.252);
    if(t<99.5){
        if(t>92)resonance(here,t-94.21,4.51,2.72,.88,butter,RX(1.16f));
        s.light(at(h.head,f(.4,.5,1)),f(2.1,1.06,.54),2.3,.26);
    }
    float school=window(95.16f,99.36f,113.41f,119.3f,t);
    if(t<99.5||t>=104.5)smallKoi(s,c,t,school,31);
    if(t>=99.5f&&t<104.5f){
        auto flutter=[](float t){return pivot(t)+path(t,{{98,f(4,1.33,1.41)},{99.5,f(2.71,.74,1.21)},{100.6,f(2.31,1.06,1.17)},{102.4,f(2.54,2.67,.321)},{103.84,f(1.14,2.93,.91)},{104.74,f(.68,3.31,1.642)}});};
        butterfly(s,flutter,.156f,1,.68f,.23f);
    }else if(t>=104.5&&t<121)butterfly(s,wingGuide,.213f,1,1.09f,.24);
    if(t>=111)tunnel(s,c,t);
    if(t>90){
        float light=ss(90,94,t);
        for(int j=0;j<3;j++){
            F pos=c+f(.0,-2.23f-.91f*j,-4.32f*j+3.34f);
            goldCurrent(T(pos)*RX(j*.15f),t,j*1.79f,j==0?12131:8744,(j==1?ivory:butter)*light*.831f,1.09);
        }
    }
    for(int i=0;i<2;i++){
        auto tail=[=](float t){return at(fishFrame(t),f(-4.11f,i?.824f:-.784f,.71f*sinf(t*2.26f-4)));};
        goldenTrail(tail,t,1.53,.309f,ss(91,94,t),1.03f,true,butter,1188,i+11412);
    }
    if(t>=125.61f){
        resonance(at(h.medal),t-125.84f,5,1.2f,1.24,ivory,RY(PI*.5f));
        wisp(at(h.medal)+X*.39f,ss(125.87,126.46,t)*3.34f);
    }
}

