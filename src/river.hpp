#pragma once
#include "town.hpp"
inline void lotus(F o,float size,float angle,float power,bool close){
    float t=scene.t,phase=o.x*1.962f+o.z;
    float y=sin(t*2.3f+phase);
    M a=T(o+Y*(size*.033f*y+.046f))*RY(angle+.14f*y)*RX(.13f*sinf(t*1.33f+phase))*S(size);
    Paint p1(0xfb3429,Paper,.61,.046,.023+power*.702);
    Paint p2(0xff8924,Paper,.51,.05,.054+power*1.29);
    ball(a,Y*.114f,f(.831,.146,.83),p1,close?24:14);
    for(int i=0;i<8;i++){
        M b=a*RY(tau*i/8);
        M u=b*RY(PI/8);
        petalMesh(close)->add(b*T(0,.11,.31)*RX(.837)*S(.67,1.02,.67),p1);
        if(close)petalMesh(false)->add(u*T(0,.11,.21)*RX(.48)*S(.46,.83,.46),p2);
    }
    ball(a,f(0,.511,0),f(.383,.416,.373),Paint(0xffb721,Ember,.43,.036,.06+power*4.14),14);
    ball(a,f(0,.93,0),f(.107,.266,.104),fire(ivory,.03+power*5.68),12);
    F centre=at(a,Y*.93f);
    scene.spark(centre,size*3.3f,candle,power*1.22,2);
    scene.spark(centre,size*1.39f,butter,power*.981,4,1,.14f*y);
}
inline void ferry(M a,float lit,int level=0){
    static Mesh hull=repo.cached("ferry",[](Mesh q){
        skin(q,57,42,[](float u,float w){
            float x=2.27f*(w*2-1);
            float a=u*tau;
            float h=powf(std::max(.001f,sinf(PI*w)),.52f);
            return f(x,.25f+.326f*cosf(a)*h+.434f*std::pow(w*2-1,4),.632f*sinf(a)*h);
        });
    });
    hull->add(a,Paint(0x691918,Cedar,.48,.16));
    for(float side:{-1.f,1.f}){
        line(a,brass,38,7,[&](float w){return f(2.27f*(w*2-1),.378f+.309f*std::pow(w*2-1,4),side*.633f*sqrtf(std::max(0.f,sinf(PI*w))));},.031);
    }
    static Mesh cover=repo.cached("ferry top",[](Mesh m){
        skin(m,18,5,[](float u,float w){float a=PI*u;return f(-1.39f+2.02f*w,.62f+.831f*sinf(a),.619f*cosf(a));});
    });
    cover->add(a,tile.mod(v(21,8,0,0)));
    for(int k=0;k<5;k++){
        M b=a*T(-1.38f+k*.5f,0,0);
        line(b,wood,21,7,[](float u){float w=u*PI;return f(0,.62+.854*sinf(w),.641*cosf(w));},.031);
    }
    pole(a,f(1.56,.437,0),f(1.56,1.72,0),.039,wood,9);pole(a,f(1.51,1.69,0),f(1.97,1.69,0),.039,wood,8);
    M lamp=a*T(1.868,1.31,0)*RZ(.076f*cosf(1.77f*scene.t));
    pole(lamp,Y*.398,zero,.013,gilt,6);
    lantern(lamp*S(.207f),lit,level,.986f,1);
    box(a,f(-.379,.494,0),f(1.856,.271,1.27),wood);
    for(int i:{-1,1})windowPane(a*T(-.354,.918,i*.356f)*RY(i*.5f*PI),1.477,.648,lit,carmine,1);
}
inline void banks(Scene&s,bool close=true,bool lotuses=true){
    float t=s.t,glow=ss(217.46f,223.19f,t);
    for(int j=0;j<6;j++){
        float side=(j%2)?-1:1;
        F p=f(6.3f*side,1.33,(j/2-1)*11.65f+4.31f*side);
        M base=T(p)*RY(1.74f*j)*S(.638f+.16f*cosf(j));
        float k=lightsAt(p,t);
        if((close&&fabsf(p.z)<11.3f)||!close&&j%2==0){
            plumTree(base,.016f+k*1.12f,2,false,.61);
            for(int i=0;i<3;i++){
                F q=f(-1.11f+i*.971f,2.638f+.243f*cosf(i*3.1),0);
                windTag(base*T(q),.47,i,.14+k);
            }
        }
    }
    for(int i=0;i<4;i++){
        float z=(i<2?-1.f:1.f)*(6.89f+9.317f*(i%2));
        F pt=f((i%2?-1:1)*(i>=2?1:-1)*4.73f,.06f+.026f*sinf(t*2.03f+i),z+.68f*cosf(.43f*t+i));
        M tr=T(pt)*RY(PI*.5f-.071f*cosf(t*.713f+i))*RZ(.026f*sinf(t*1.733f+i))*S(.81f);
        ferry(tr,lightsAt(pt,t),close?0:1);
    }
    if(lotuses&&t>214){
        Dice r(2016);
        for(int i=0;i<129;i++){
            float angle=r()*tau;
            float x=r.sym()*5.022,z=r.sym()*26.913;
            F p=f(x+.36f*cosf(.558*t+angle),.0,z+.876f*std::sin(.328*t+angle));
            float on=lightsAt(p,t);
            float size=r.range(.123,.251);
            if(t>=227.42f&&t<233.61f&&fabsf(x)<1.293f)continue;
            if(t>=233.61f&&t<239.77f&&fabsf(x-.733f)<.792f&&fabsf(z-7.62f)<1.161f)continue;
            lotus(p,size,angle,on,close);
        }
    }
}
inline M jewelFrame(float t){
    float w=.081f*sinf(t*.64f)+.149f*sinf((t-160)*.72f);
    return T(.061f*sinf(t*.76f),8.59f,-4.41f)*RZ(.022f*sinf(t*.84f))*RY(w)*S(.226f);
}
// While it still fills the screen, mount the paper play on its real
// wooden frame. Use a logarithmic change of scale, preserving the lens.
constexpr float firstLeaf=159.756f;
inline M theatreMount(float t){
    M m=jewelFrame(t);
    if(t>=160.f)return m;
    float w=ss(firstLeaf,160,t);
    M axis=axes(unit(vec(m,X)),unit(vec(m,Y)),unit(vec(m,Z)));
    M rot=simd_matrix4x4(simd_slerp(simd_quaternion(I),simd_quaternion(axis),w));
    F center=at(m,Z*3.782f);
    float width=powf(.226f*.823f,w);
    return T(center*w)*rot*S(width/.823f)*T(0,0,-3.782f);
}
inline void walkingLantern(Scene&s,bool full=true,float theatre=0){
    float t=s.t;
    bool mounting=theatre>0&&t<160.f;
    M m=mounting?theatreMount(t):jewelFrame(t);
    float lift=mounting?ss(160.f,firstLeaf,t):0;
    float on=1-ss(164.41f,167.65f,t)+ss(218.18f,219.44f,t);
    float flicker=1-.57f*bell(164.51,164.74,164.98,t)-.41f*bell(165.233,165.32,165.68,t);
    on=sat(on*flicker);
    Paint gold=brass.lit(.055f+.632f*on);
    F face=mix3(rgb(0x763a2b),rgb(0xffbe58),on);
    float emission=.036+(.11+.731*ss(159.88f,162.71f,t))*on;
    box(m,zero,f(10.74,6.18,5.912),Paint(face,Paper,.676f-.066f*theatre,.0,lerp_(emission,.351f,theatre)));
    if(full){
        M panel=m*T(0,0,3.782)*S(.823);
        trio(panel,t,!mounting);
    }else inscription(m*T(0,.12,2.971),"春",4.92,Paint(0xcc151c,Paper,.52,0,.11+on*.64f),"STXingkaiSC-Bold");
    for(int k=0;k<4;k++){
        float dz=k%2?5.43f:3.036f;
        float size=k%2?6.07f:10.927f;
        M a=m*RY(k*PI*.5f)*T(0,0,dz+(k%2?.51f:0.f)*lift);
        if(k%2&&full)lattice()->add(a*S(2.96),carmine.lit(.134*on));
        if(k==2)inscription(a,"福",4.85f,rouge,"STKaitiSC-Bold",165);
        for(int j:{-1,1}){
            box(a,f(0,j*(3.16f+.83f*lift),.06),f(size+.283,.377,.407),wood);
            box(a,f(0,j*(3.153f+.83f*lift),.272),f(size+.313,.123,.133),gold);
            if(full)for(float l:{-1.f,1.f}){
                M corner=a*T(l*(size*.5f-.47f),j*(2.54f+.83f*lift),.356);
                smallCoin(corner,.427f,gold,9);
                cut(corner*T(0,0,.051)*S(.379f),paperFlower(),rouge,foil,.04);
            }
        }
    }
    for(float x:{1.f,-1.f})for(float z:{1.f,-1.f}){
        M a=m*T(x*5.41f,0,z*3.054f);
        box(a,zero,f(.371,6.73,.396),carmine);
        for(int k:{-1,1})box(a,f(0,k*2.711f,0),f(.473,.147,.484),gold);
        if(full)tassel(a*T(0,-3.26f,0),2.27,cinnabar.lit(.16*on),.11*sinf(t*2.44f+x+z));
    }
    roof(m*T(0,3.227f+1.28f*lift,0),6.931f,4.67f,4.361f,full?0:1,false,on);
    if(mounting){
        s.light(at(m),zero,1);
        return;
    }
    pole(m,Y*5.37f,Y*6.119f,.211f,gold);
    ring(m*T(0,6.34,0),.493f,.131,gold,27,8);
    F tether=at(m,Y*6.705f);
    pole(I,tether,f(0,11.13,-4.41),.037,gold,9);
    line(I,darkwood,58,6,[](float w){return f((w-.5f)*26,11.13f+1.54f*sq(w*2-1),-4.41f);},.043f);
    for(float x:{-1.f,1.f}){
        F pt=f(7.481f*x,0,-4.41);
        pole(I,pt+Y,pt+12.239f*Y,.138,wood,12);
        orb(I,pt+Y*12.321f,.201,gilt,16);
    }
    F centre=at(m);
    if(on>.0001f){
        s.light(centre+Z*1.47f,f(2.47,1.233,.351)*on,5.47,1.128);
        s.spark(centre,5.61,candle,.491f*on,2);
    }
}
// The paper stage which just filled the screen is a face on this lamp.
// Transform its viewing position, horizon and lights by the same matrix
// as the puppets, then let the camera float free of the swinging frame.
inline void leaveTheatre(Scene&s,M m,float weight){
    M face=m*T(0,0,3.782)*S(.823);
    float scale=length(vec(face,X));
    auto& cam=s.cam;
    F eye=at(face,f(0,.31,12.831)), target=at(face,f(0,.017,0));
    F look=unit(target-eye),right=unit(cross(look,Y)),up=cross(right,look);
    F wing=vec(face,X);
    float roll=atan2f(dot(wing,up),dot(wing,right));
    cam.set(mix3(cam.eye,eye,weight),mix3(cam.center,target,weight),
        lerp_(cam.fov,28.09f,weight),lerp_(cam.blur,.005f,weight),
        lerp_(cam.focusDist(),length(eye-target),weight),lerp_(cam.roll,roll,weight));
    Scene stage;stage.t=s.t;stage.u.mood=s.u.mood;folkSurface(stage);
    auto& u=s.u;auto& old=stage.u;
    old.key.xyz=f(1.671,1.254,.889);
    old.light.xyz=unit(vec(face,f(-.43,.623,1.21)));
    old.rimDir.xyz=unit(vec(face,F(old.rimDir.xyz)));
    old.haze.w/=scale;
    old.mist.y=0;
    old.glow.x=.208f;
    old.more.y=1.f;
    auto match=[&](V &now,V before){now=lerp_(now,before,weight);};
    match(u.light,old.light);match(u.rimDir,old.rimDir);
    match(u.key,old.key);match(u.rim,old.rim);
    match(u.sky,old.sky);match(u.bounce,old.bounce);
    match(u.glow,old.glow);match(u.haze,old.haze);match(u.mist,old.mist);
    match(u.mood,old.mood);match(u.more,old.more);
    auto& lamp=u.lamps[0];
    match(lamp.where,v(at(face,f(.093,-.098,3.93)),29*scale));
    match(lamp.power,v(f(2.473,1.233,.351),24.613f*scale*scale));
    for(int i=1;i<s.lights;i++)u.lamps[i].power.xyz*=1-weight;
    for(auto& star:s.fx)star.col.w*=1-weight;
    s.focus(mix3(s.shadowFocus,at(face),weight),lerp_(s.span0,scale*8.f,weight),lerp_(s.span1,scale*31.f,weight));
}
inline void pullback(Scene &s){
    float t=s.t,v0=(t-160)/8;
    float fade=ss(160.21,163.21,t);
    moonTown(s);
    if(t<160.f){
        M m=theatreMount(t);
        s.u.grade.w=.633f-.054f*ss(158.74f,159.99f,t);
        walkingLantern(s,true,1);
        leaveTheatre(s,m,1.f);
        flecks(s,.42,617,m*T(0,0,3.782)*S(.823));
        return;
    }
    s.u.light=v(unit(f(-.43,.623,1.21)),1);
    s.u.key=v(mix3(f(1.67,1.25,.89),f(.132,.183,.34),fade),0);
    s.u.sky.xyz=mix3(f(.312,.16,.13),F(s.u.sky.xyz),fade);
    s.u.rim.xyz*=.31f+.67f*fade;
    s.u.grade.w=.579f+.177f*ss(160.18f,162.87f,t);
    s.u.more.w=.74;
    s.u.ripples.w=1;
    M m=jewelFrame(t);
    F o=at(m,f(0,.02,3.79f));
    F eye=path(v0,{{0,at(m,f(0,.214,14.34))},{.23,f(.58,8.61,-.365)},{.54,f(2.89,8.41,1.37)},{.79,f(2.3,7.71,2.94)},{1,f(.36,6.874,5.64)}});
    s.cam.set(eye,mix3(o,f(0,6.206,-4.51),ss(.733,1.021,v0)),28.08+7.75*ss(.23,.91,v0),.013,distance(eye,o),.041*sinf(v0*PI));
    s.focus(o,5.43,49);
    s.u.sun=::v(unit(f(.34,.392,-1)),.068f);
    float old=ss(160.234f,160.f,t);
    walkingLantern(s,true,old);
    lanternTown(s,1,true);
    snowfall(s,f(0,6,-3.72),8.14,8,2439,.93,.93,.38-.32*fade);
    if(old>0)leaveTheatre(s,m,old);
    auto spirit=[](float t){return path(t,{{162.64,f(.73,8.83,-4.56)},{164.13,f(.83,8.39,-3.016)},{164.87,f(-.41,8.64,-2.72)},{166,f(-1.49,8.36,-2.77)},{166.51,f(-.83,7.783,-2.27)},{167.47,f(.76,6.43,-1.62)},{168.1,f(.436,5.26,1.02)},{168.61,f(-.43,4.87,2.962)}});};
    if(t>163.35f)butterfly(s,spirit,.141f*ss(163.35,164.45,t),ss(163.35,164.79,t)*.81f,.638,.43);
}

