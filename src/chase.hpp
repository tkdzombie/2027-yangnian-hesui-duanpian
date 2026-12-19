#pragma once
#include "origin.hpp"
inline void seaOfClouds(Scene&s,float h,float scale=4.8,float visible=1,float dawn=0){
    s.u.world=v(h,scale,visible,.137);
    s.u.meadow=v(mix3(f(.025,.044,.132),f(.168,.127,.183),dawn),0);
    s.u.control=v(mix3(f(.306,.48,.811),f(1.45,.692,.34),dawn),0);
}
inline void cliff(){
    static Mesh top=repo.cached("precipice",[](Mesh a){
        skin(a,86,99,[](float u,float w){
            float z=(.5f-w)*27;
            float end=101.64f+.302f*sinf(z*1.8f)-.081f*z*z+.122f*cosf(z*6);
            float x=end-28*(1-u);
            float y=-.012f+ss(1.2,7,fabsf(z))*(fb(x*.5f,z*.46f)*1.74f-.81f)+.074f*ss(.976f,1,u);
            return f(x,y,z);
        });
    });top->add(I,powder);
    static Mesh rock=repo.cached("precipiceStone",[](Mesh m){
        skin(m,128,45,[](float w,float t){
            float z=(.5f-w)*27;
            float end=101.64f+.302f*sinf(z*1.8f)-.081f*z*z+.122f*cosf(z*6);
            float y=-.011f+ss(1.2,7,fabsf(z))*(fb(end*.5f,z*.46f)*1.74f-.81f)+.074f;
            float x=end+t*(3*fb(z*1.7f,3*t)-2)-1.5f*sinf(t*PI);
            return f(x,y-t*17,z);
        });
    });rock->add(I,Paint(0x293252,Mountain,.65,0,0,v(.46,0,0,0)));
    Dice r(1793);
    for(int i=0;i<137;i++){
        float z=r.sym()*9;
        float x=101.61f+.302f*sinf(z*1.8f)-.081f*z*z+.122f*cosf(z*6);
        float thick=r.range(.09,.58);
        F pos=f(x-.156f,-.047f-.253f*thick,z);
        if(fabsf(z)>.8f)ball(I,pos,f(thick,.49*thick,thick),powder,14);
        if(fabsf(z)<7){
            float h=r.range(.12,1.37);
            auto shard=pot("icicle",7,3,[](float t){return p(.002f+t*t,-1+t);});
            shard->add(T(pos+X*.076f)*S(thick*.46,h,thick*.46),Paint(0x70a1cf,Glass,.19,.46,.11));
        }
    }
}
inline float raceX(float t){
    if(t<54)return (t-48)*4.83f;
    if(t<58)return 28.98f+(t-54)*1.23f;
    if(t<69.5f)return 33.9f+(t-58)*5.32f;
    if(t<71.15f){float k=(t-69.5f);return 95.08f+5.32f*k-1.6121212f*k*k;}
    if(t<80.5f)return 99.469f;
    if(t<82.5f){float k=(t-80.5f)*.5f;return 99.469f+2.075f*k*k;}
    return 101.544f+1.92f*(t-82.5f);
}
inline float raceAltitude(float t){
    float k=std::max(0.f,t-82.31f);
    return 1.74f*k-.495f*k*k;
}
inline F chaseLight(float t){
    if(t>=69.5){
        return path(t,{{68.4,f(91.5,1.31,-.41)},{69.5,f(97.431,1.876,-.21)},{70.9,f(101.7,1.3,-.31)},{72.32,f(104.41,2.02,1.7)},{74.39,f(106.701,3.151,-1.018)},{76.8,f(104.42,.57,-2.1)},{78.2,f(100.8,1.02,-.79)},{79.7,f(101.26,2.21,.38)},{80.88,f(103.27,2.31,-.403)},{82.1,f(104.63,1.72,1.44)},{83.8,f(106.49,2.76,.19)},{85.1,f(110.35,1.42,-.88)},{87.3,f(114,-4,-1.44)},{88.2,f(116,-6.75,-3)}})+Y*.067f*sinf(t*6);
    }
    float x=raceX(t);
    return f(x+2.126f+.368f*sinf(x*.49f),1.74f+.255f*sinf(x*.913f),.72f*cosf(.56f*x)-.74f*ss(58,59,t)*ss(64.55,63.2,t));
}
inline void snowshoeTrail(float x,float t){
    // Stance spans .83 world units. Each mark remains stationary after toe-off.
    float phase=x/2.59375f;
    Dice r(827);
    for(int leg=0;leg<4;leg++){
        float s=leg%2?1:-1;
        float fore=leg&2?-1:1;
        float add=(fore>0?.47f:0.f)+(s>0?0:.142f);
        float ph=frac(phase+add);
        for(int i=0;i<10;i++){
            float age=ph+i;
            float worldX=(phase-age)*2.59375f+(fore>0?.298f:-.494f)+.342f;
            if(worldX>100||worldX<-.5)continue;
            F pt=f(worldX,-.018f,-.222*s);
            float e=ss(0,.16,age)*ss(7.f,1,age)*ss(74.f,71.2f,t);
            M tr=T(pt)*RY(s*.156);
            for(float j:{-1.f,1.f}){
                ball(tr,f(0,-.014,j*.044),f(.096,.029,.037),Paint(0x132f64,Clay,.7),12);
                if(e>.002)ball(tr,f(.0,.002,j*.044),f(.085,.016,.031),fire(candle,e*1.92f),12);
            }
            if(e>.003)scene.spark(pt+Y*.041,.37,candle,.69*e,2);
            if(age>=1.562f||t>72.15)continue;
            for(int k=0;k<99;k++){
                unsigned seed=uint32_t(std::max(0.f,floorf(phase+add)-i)+1767)*987617u+leg*10563u+k*14561u;
                Dice q(seed);
                float u=age-q.range(.017,.34);
                float vx=q.range(-1.25,.23),vy=q.range(.34,2.21),vz=q.sym()*.52f;
                F from=pt+f(q.sym()*.07,.021f,q.sym()*.041);
                auto traj=[&](float w){return from+f(w*vx,vy*w-w*w*2.74f,vz*w);};
                F pos=traj(u);
                if(pos.y<-.004f||u<0)continue;
                float vis=ss(1,.44,u)*ss(0,.051,u)*ss(72.f,71.1f,t);
                float z=q.range(.003,.018);
                if(k%3)scene.spark(pos,z,f(.49,.59,.98),vis*.92f,1);
                else{
                    scene.streak(traj(u-.025f),pos,z*.83f,butter,vis*1.75f);
                    scene.spark(pos,z*1.21f,butter,vis*2.78,4,1,t+k);
                }
            }
        }
    }
}
inline void stoneLight(F base,float height,float light){
    M m=T(base)*S(height);
    Paint stone(0x243249,Cedar,.58,.069);
    auto oct=[&](float a,float b,float r,Paint c){pole(m,Y*a,Y*b,r,c,8);};
    oct(-.12,.09,.229,stone);oct(.09,.126,.171,stone);oct(.125,.367,.103,stone);
    oct(.36,.437,.187,stone);oct(.42,.465,.183,brass);
    oct(.462,.74,.147,Paint(0xff9829,Paper,.37,0,.12f+light*2.69f));
    for(int k=0;k<8;k++){F a=sph(tau*k/8,0)*.147f;pole(m,a+Y*.445f,a+Y*.721f,.017,stone,7);}
    static Mesh roof=pot("stoneLantern",8,11,[](float t){return p(.064f+.217f*sq(1-t),.711f+.217f*t);});
    roof->add(m,stone);roof->add(m*T(0,.044,0)*S(.946,1,.946),powder);
    oct(.704f,.728,.296f,brass);
    orb(m,Y*.973,.066,brass,12);
    F o=at(m,Y*.59f);
    scene.spark(o,height*.96,candle,.95*light,2);
    if(light>.001f)scene.light(o,candle*4.89f*light,height*1.71,height*height*.29f);
}
inline void firRoad(Scene &s,float x){
    float t=s.t;
    if(x<87){
        static Mesh road=repo.cached("running snow",[](Mesh m){
            skin(m,368,98,[](float u,float w){float dx=128*u-30,z=44*(.5-w);
                return f(dx,-.012f+ss(2.65,7.5,fabsf(z))*(z>0?.28f:1.f)*(2*fb(dx*.31f,z*.31f)+.37f*sinf(dx*.4f+z)-.53f),z);
            });
        });road->add(I,powder);
    }
    if(x>68)cliff();
    for(int j=-17;j<83;j++){
        float o=1.191f*j;
        if(fabsf(x-o)>32)continue;
        for(int side:{-1,1})for(int k=0;k<3;k++){
            Dice r(1000+j*1743+k*187+side*43);float z=3.51f+3.87f*k+r.range(-.41,2.62);
            float h=r.range(2.15,5.81)+k;
            if(o>94)h*=.68;
            if(side==1&&t<58)z+=6.81f;
            if(o>88&&side==1&&t>69)z+=3.4f;
            F pos=f(o+r.sym()*.72f,-.257,z*side);
            if(length(pos-s.cam.eye)<.36f*h)continue;
            pine(T(pos)*RY(r()*tau)*S(h),j,abs(o-x)>9||k>0);
        }
    }
    for(int j=-3;j<26;j++){
        float o=j*4.06f;
        if(fabsf(o-x)>21||o>96)continue;
        float glow=ss(-4,-.45,x-o)*ss(14,3,x-o);
        for(int side:{-1,1}){
            if(t<58&&side==1)continue;
            float z=2.26f*side;
            stoneLight(f(o,-.01,z),1.02,.176f+.84f*glow);
        }
    }
    if(t>=58){
        for(int k=4;k<10;k++){
            float o=k*7.38f;
            if(fabsf(o-x)>32)continue;
            float light=.174f+.82f*ss(-4,-1,x-o);
            M arch=T(o,0,0);
            for(int side:{-1,1}){
                float z=2.96f*side;
                pole(arch,Z*z-Y*.06f,Z*z+Y*4.351f,.071f,cinnabar,10);
                pole(arch,Z*z+Y*3.9f,Z*z+Y*4.35f,.082f,brass,10);
                orb(arch,Z*z+Y*4.4f,.121,gilt,12);
            }
            auto thread=[](float u){return f(.0,3.33f+.78f*sq(2*u-1),5.92f*(u-.5f));};
            line(arch,wood,24,5,thread,.021);
            for(int j=0;j<7;j++){
                float u=(j+.5f)/7;
                F pt=thread(u);
                float scale=j==3?.235f:.176f;
                pole(arch,pt,pt-Y*.24f,.012f,gilt,7);
                lantern(arch*T(pt-Y*(scale+.18f))*RZ(.11f*sinf(2.5f*t+j+k))*S(scale),light,1,1.12f,j%2);
            }
        }
    }
    if(t>68)mountains(f(101,-4,0),-2,1.81,.13f,false,80);
    else mountains(f(x,0,0),-1,1.73f,.13f,false,40);
    if(t<73)snowshoeTrail(x,t);
}


inline void chase(Scene&s){
    lightNight(s,0,.039);
    float t=s.t,x=raceX(t),y=raceAltitude(t);
    float fly=ss(82.171f,82.643f,t);
    float run=1-ss(69.83f,71.38f,t)+ss(80.84f,82.21f,t)*(1-fly);
    Performance m;m.swift=1;m.run=run;m.cycle=x/2.59375f;
    m.soar=fly;m.wind=.2f+fly;
    m.root=T(x,y,0)*RY(PI*.5f)*RX(track(t,{{70,-.02},{71,.079},{71.93,0},{82,.049},{82.73,-.28},{84,.028},{85.76,.29},{88,.75}}));
    m.pitch=.056f*run+track(t,{{68,0},{70,-.038},{71.5,.12},{73,.32},{74.7,.26},{76.5,-.11},{77.75,-.23},{78.63,.146},{79.42,.223},{80.97,-.189},{82.05,.063},{82.61,.27},{84,.066},{86,-.27},{87.71,.13}});
    m.tilt=.12f*sinf(.49f*x)*run+track(t,{{70,0},{74,-.18},{76,.146},{78.07,-.107},{79.6,.21},{80.62,.024},{82,-.118},{85.5,.21},{87.2,.03}});
    m.yaw=.056f*sinf(.6f*x)+track(t,{{60,0},{62,-.17},{64,.174},{67,0},{72,-.12},{74.51,.21},{76.84,.41},{78.52,-.24},{79.89,-.36},{81.48,.087},{83.38,-.201},{85.7,-.03},{87.71,.14}});
    m.shut=std::max({eyelids(t,.01),bell(69.88,70.27,70.65,t),bell(80.11,80.57,81.01,t),bell(82.27,82.58,82.773,t),ss(86.81,87.58,t)});
    m.ear=.4f*cosf(t*3)*run+track(t,{{70,0},{73,.58},{77.31,-.84},{79.28,.76},{81.11,-.81},{84,.48},{86.21,-.78}});
    m.joy=window(48,49,65,67,t)*.67f+window(78.34,79.5,84.2,85.16,t)*.723f;
    m.wonder=std::max(window(69,71,76.5,78.12,t),window(84.01,85.66,86.81,87.36,t));
    m.fold=.39f*bell(69.73,70.75,71.71,t)+.36f*bell(79.8,80.793,81.69,t);
    m.luster=.41f+.13f*sinf(m.cycle*tau)*run+.62f*bell(78.4,82.2,84.67,t);
    m.lookY=track(t,{{70,0},{73,.57},{76,-.25},{77.21,-.93},{78.76,.84},{80.2,.17},{83,.48},{85,-.77}});
    Anchors h=lamb(m);
    F look=at(h.head,Z*.455f);
    F o=f(x,y,0),a=chaseLight(t);
    if(t<54){
        float u=(t-48)/6;
        F eye=o+mix3(f(2.45,.81,4.83),f(-.39,1.11,6.72),u)+Y*(.228f*sinf(u*PI*2));
        s.cam.set(eye,o+f(.623f,1.06,.03),32.2f-4.71f*u,.012,length(eye-o-Y*.94f),-.033f*sinf(u*PI));
        s.u.sun=v(unit(f(-.16,.214,-1)),.081f);
    }else if(t<58){
        float u=(t-54)/4;
        F eye=o+mix3(f(-.56,.264,2.06),f(.597,.471,1.946),u);
        s.cam.set(eye,o+f(-.244f+.32f*u,.239f,.16f),27.7f+.31f*sinf(u*7),.022,0,-.044+.121*u);
        s.u.sun.w=0;
    }else if(t<64.5){
        float u=(t-58)/6.5f;
        F eye=o+f(4.88-.97f*u,1.52+.79f*cosf(u*tau),1.51f*cosf(u*PI)-.21f);
        s.cam.set(eye,o+f(.44,1.032,0),30.62f+2.6*sinf(PI*u),.014f,distance(eye,look),-.11f*sinf(u*tau));
        s.u.sun=v(unit(f(-1,.107,-.05)),.092f);
    }else if(t<69.5){
        float u=(t-64.5)/5;
        F eye=o+path(u,{{0,f(-5.69,1.51,1.29)},{.31,f(-5.33,2.54,.51)},{.68,f(-2.02,6.64,.842)},{1,f(.34,10.48,.41)}});
        s.cam.set(eye,o+f(.89,1.11-.84*u,0),36.25f+10*u,.011f,distance(eye,o+Y),-.691f*ss(.24,1,u));
        s.u.sun=v(unit(f(1,.17,.27)),.1021f);
    }else if(t<72.5){
        float u=(t-69.5f)/3;
        F eye=mix3(f(104.951,2.48,5.13),f(104.33,1.17,3.68),u);
        s.cam.set(eye,o+f(.76,.83f,.0),27.95f+u*6.73f,.011f,distance(eye,look)+.17f);
        s.u.sun.w=0;
    }else if(t<77){
        float u=(t-72.5f)/4.5f;
        F eye=mix3(f(96.83,1.95,1.21),f(96.171,2.882,-1.581),u);
        F target=mix3(f(103.6,1.484,-.91),f(108.71,2.026,.53),u);
        s.cam.set(eye,target,37.22f+8.13f*ss(.06,.91,u),.0068f,lerp_(3.66f,7.43f,ss(.22,.81,u)));
        s.u.sun=v(unit(f(1,.148,-.242)),.116);
    }else if(t<80.5f){
        float u=(t-77)/3.5f;
        F eye=o+mix3(f(2.89,1.49,1.34),f(2.72,1.17,.21),u);
        s.cam.set(eye,look-Y*.011,28.74f+1.6f*cosf(PI*u),.021f,distance(eye,look)-.014f);
        s.u.sun=v(unit(f(-1,.28,.12)),.1);
    }else if(t<82.5f){
        float u=(t-80.5f)*.5f;
        F eye=mix3(f(101.62,.27,3.08),f(100.94,.59,5.31),u);
        s.cam.set(eye,o+f(.43,.902,.11),36.74f-4.11f*u,.016);
        s.u.sun=v(unit(f(.54,.33,-1)),.11f);
    }else{
        float u=(t-82.5f)/5.5f;
        F eye=o+path(u,{{0,f(-2.09,.36,5.48)},{.36,f(1.5,1.17,6.76)},{.662,f(4.18,1.83,2.58)},{1,f(2.1,4.37,.26)}});
        s.cam.set(eye,o+f(.64,.892,0),33.56f+11.46f*ss(.61,.93,u),.008f,distance(eye,o+Y),.68f*ss(.41,1,u));
        s.u.sun=v(unit(f(.68,.10,-1)),.113f);
    }
    s.u.haze.w=.018f;
    s.u.rim=v(f(.83,1.161,1.79),0);
    s.u.rimDir=v(unit(f(-.46,.45,-.89)),0);
    if(t>=69.5f){
        seaOfClouds(s,-5.17,3.2,1,.12);
        s.u.haze=v(rgb(0x43568c),.017);s.u.mist=v(-8,.096,.21,.74);
        s.u.weather.x=1.49f;s.u.weather.y=.28f;
    }
    s.focus(o+Y,5.1f,37);
    s.light(o+f(1.38,2.34,1.28),f(1.57,.79,.48),4.6f,1.11);
    s.light(o+f(1.65,2.53,-1.87),f(1.54,.91,.71),4.8,.94);
    s.light(o+f(-.79,.48,.16),f(.84,.37,.086),2.31,.461);
    firRoad(s,x);
    butterfly(s,chaseLight,.157f,1.04f,.39f+.29f*ss(68,71,t),.43);
    for(int i=-1;i<10;i++){
        F centre=f(13*i,y,0);
        if(fabsf(x-13*i)<29) snowfall(s,centre,12.81,9,3037,.91,1.06,.14,i*9.2f);
    }
    if(t>=70){
        starStream(f(109,-3.74,-11),f(127,3.216,16),7.71,25164,t,ivory,ss(71,74,t)*1.41);
        if(t>=82.5){
            auto jump=[](float u){return f(raceX(u),raceAltitude(u)+.162f,0);};
            goldenTrail(jump,t,2.09,.25,ss(82.492,83.6,t),1.51,true,butter,2679);
            s.u.mood.z=.921f;s.u.mood.w=ss(87.11,88,t);
        }
    }
}

