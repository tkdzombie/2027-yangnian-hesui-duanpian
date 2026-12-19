#pragma once
#include "shared.h"
#include <array>
#include <vector>
#include <string>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <functional>
#include <unordered_map>
#include <memory>
#include <utility>
#include <limits>
#include <chrono>
#include <stdexcept>
#include <cassert>
#include <unistd.h>

using std::vector, std::string, std::pair, std::array;
constexpr float PI=M_PI, tau=M_PI*2, rad=M_PI/180.;
constexpr F X={1,0,0},Y={0,1,0},Z={0,0,1},zero={0,0,0},white={1,1,1};
inline F f(float x,float y,float z){return F{x,y,z};}
inline F f(float x){return f(x,x,x);}
inline P p(float x,float y){return P{x,y};}
inline V v(F a,float w){return V{a.x,a.y,a.z,w};}
inline V v(float x,float y,float z,float w){return V{x,y,z,w};}
inline float sat(float a){return std::clamp(a,0.f,1.f);}
template<class T> inline T lerp_(T a,T b,float t){return a+(b-a)*t;}
inline float ss(float a,float b,float t){float u=sat((t-a)/(b-a));return u*u*(3-2*u);}
inline float ease(float u){u=sat(u);return u*u*u*(u*(u*6-15)+10);}
inline float bell(float a,float b,float c,float t){return ss(a,b,t)*ss(c,b,t);}
inline float window(float a,float b,float c,float d,float t){return ss(a,b,t)*ss(d,c,t);}
inline float frac(float t){return t-floorf(t);}
inline float sq(float t){return t*t;}
inline float peak(float t){return expf(-t*t);}
inline float signedpow(float x,float e){return copysignf(powf(fabsf(x),e),x);}
inline F unit(F a){float d=length_squared(a);return d<1e-16f?Y:a/sqrtf(d);}
inline F mix3(F a,F b,float k){return a+(b-a)*k;}
inline F rgb(unsigned c){F a=f((c>>16)&255,(c>>8)&255,c&255)/255.f;return a*a*(.77f+.23f*a);}
inline F sph(float a,float e){return f(sinf(a)*cosf(e),sinf(e),cosf(a)*cosf(e));}
inline F curve(F a,F b,F c,F d,float u){float r=1-u;return a*r*r*r+3*b*u*r*r+3*c*r*u*u+d*u*u*u;}
inline F catmull(F a,F b,F c,F d,float u){return b+.5f*u*((c-a)+u*(2*a-5*b+4*c-d+u*(3*b-a-3*c+d)));}
inline float track(float t,std::initializer_list<pair<float,float>> keys){
    auto a=keys.begin(); if(t<=a->first)return a->second;
    for(auto b=a+1;b<keys.end();a=b++){if(t<=b->first)return lerp_(a->second,b->second,ss(a->first,b->first,t));}
    return a->second;
}
inline F path(float t,std::initializer_list<pair<float,F>> keys){
    auto a=keys.begin(); if(t<=a->first)return a->second;
    for(auto b=a+1;b<keys.end();a=b++){if(t<=b->first){
        const auto c=a==keys.begin()?a:a-1,d=b+1==keys.end()?b:b+1;
        float h=b->first-a->first,w=(t-a->first)/h;
        return curve(a->second,a->second+(b->second-c->second)*(h/(3*(b->first-c->first))),
                        b->second-(d->second-a->second)*(h/(3*(d->first-a->first))),b->second,w);
    }}return a->second;
}
inline unsigned mash(unsigned x) {x^=x>>16; x*=0x7feb352d; x^=x>>15; x*=0x846ca68b; x^=x>>16;return x;}
inline float rand01(unsigned i){return (mash(i)>>8)*5.96046447754e-8f;}
struct Dice {
    unsigned seed;
    explicit Dice(unsigned s):seed(s){}
    float operator()(){seed+=0x9e3779b9;return rand01(seed);}
    float range(float a,float b){return lerp_(a,b,(*this)());}
    float sym(){return 2*(*this)()-1;}
    F ball(){float z=sym(),a=tau*(*this)(),s=sqrtf(1-z*z);return f(cosf(a)*s,z,sinf(a)*s);}
};
inline float hash_(int x,int y){return rand01(unsigned(x)*452597+unsigned(y)*5953271);}
inline float noise2(float a,float b){int i=floorf(a),j=floorf(b);float u=ss(0,1,a-i),w=ss(0,1,b-j);return lerp_(lerp_(hash_(i,j),hash_(i+1,j),u),lerp_(hash_(i,j+1),hash_(i+1,j+1),u),w);}
inline float fb(float x,float y,int n=5){float s=0,g=.5f;for(int k=0;k<n;k++){s+=g*noise2(x,y);float tx=1.62*x+1.18*y;y=-1.18*x+1.62*y+5;x=tx+21;g*=.51f;}return s;}
inline M axes(F a,F b,F c,F t=zero){return simd_matrix(v(a,0),v(b,0),v(c,0),v(t,1));}
const M I=matrix_identity_float4x4;
inline M T(F o){return axes(X,Y,Z,o);}
inline M T(float x,float y,float z){return T(f(x,y,z));}
inline M S(F s){return axes(X*s.x,Y*s.y,Z*s.z);}
inline M S(float d){return S(f(d));}
inline M S(float x,float y,float z){return S(f(x,y,z));}
inline M RX(float a){float c=cosf(a),s=sinf(a);return axes(X,f(0,c,s),f(0,-s,c));}
inline M RY(float a){float c=cosf(a),s=sinf(a);return axes(f(c,0,-s),Y,f(s,0,c));}
inline M RZ(float a){float c=cosf(a),s=sinf(a);return axes(f(c,s,0),f(-s,c,0),Z);}
inline M R(float a,F n){return simd_matrix4x4(simd_quaternion(a,unit(n)));}
inline F at(M a,F l=zero){return (a*v(l,1)).xyz;}
inline F vec(M a,F l){return (a*v(l,0)).xyz;}
inline M look(F dir,F ref=Y){F z=unit(dir);if(fabsf(dot(z,ref))>.999f)ref=X;F x=unit(cross(ref,z));return axes(x,cross(z,x),z);}
inline M along(F dir){F y=unit(dir),x=unit(cross(y,fabs(y.z)>.99f?X:Z));return axes(x,y,cross(x,y));}

struct Paint {
    F c; int mat; float rough,metal,em; V custom;
    Paint(F a=white,int m=Clay,float r=.63f,float mt=0,float e=0,V x={}):c(a),mat(m),rough(r),metal(mt),em(e),custom(x){}
    Paint(unsigned a,int m=Clay,float r=.63f,float mt=0,float e=0,V x={}):Paint(rgb(a),m,r,mt,e,x){}
    Paint tone(float a)const{Paint q=*this;q.c*=a;return q;}
    Paint lit(float e)const{Paint q=*this;q.em=e;return q;}
    Paint mod(V z)const{Paint q=*this;q.custom=z;return q;}
};
const Paint brass(0xf7b74d,Ore,.25,.9,.055), gilt(0xffce69,Ore,.22,.88,.09), cinnabar(0xc72026,Silk,.43,.09), coal(0x32131a,Clay,.36);

// Optional signed clip plane for the two faces of a moving paper proscenium.
inline float theatreSide=0;
struct Shape {
    vector<Vertex> vert;
    vector<uint32_t> ind;
    vector<Obj> ins;
    bool noShadow=false,transient=false;
    unsigned gpuID=0;
    void add(M tr,Paint c){ins.push_back({tr,v(c.c,c.mat),v(c.rough,c.metal,c.em,theatreSide),c.custom});}
};
using Mesh=Shape*;
struct Library {
    vector<std::unique_ptr<Shape>> all;
    std::unordered_map<string,Mesh> cache;
    vector<Mesh> dynamic;
    size_t ndyn=0;
    void clear(){for(auto& m:all)m->ins.clear();ndyn=0;}
    Mesh get(){auto a=std::make_unique<Shape>();auto r=a.get();all.emplace_back(std::move(a));return r;}
    Mesh moving(){if(ndyn==dynamic.size())dynamic.push_back(get());auto m=dynamic[ndyn++];m->transient=true;m->vert.clear();m->ind.clear();m->noShadow=false;return m;}
    template<typename G> Mesh cached(string key,G gen){auto it=cache.find(key);if(it!=cache.end())return it->second;Mesh q=get();gen(q);cache.emplace(key,q);return q;}
} repo;
inline void tri(Mesh m,unsigned a,unsigned b,unsigned c){m->ind.insert(m->ind.end(),{a,b,c});}
inline void quad(Mesh m,unsigned a,unsigned b,unsigned c,unsigned d){tri(m,a,b,c);tri(m,a,c,d);}
template<typename G> void grid(Mesh m,int nx,int ny,G fn,bool derive=false,bool reverse=false){
    unsigned start=m->vert.size();m->vert.reserve(start+(nx+1)*(ny+1));m->ind.reserve(m->ind.size()+nx*ny*6);
    for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
        float u=float(i)/nx,w=float(j)/ny;auto z=fn(u,w);
        if(derive){
            float du=.08f/nx,dw=.08f/ny;float gu=std::clamp(u,.0001f,.9999f),gw=std::clamp(w,.0001f,.9999f);
            F a=fn(gu+du,gw).p-fn(gu-du,gw).p,b=fn(gu,gw+dw).p-fn(gu,gw-dw).p;
            z.n=unit(cross(a,b))*(reverse?-1.f:1.f);
        }
        m->vert.push_back(z);if(i<nx&&j<ny){unsigned l=start+j*(nx+1)+i;quad(m,l,l+1,l+nx+2,l+nx+1);}
    }
}
template<typename G> void skin(Mesh m,int nx,int ny,G fn,bool reverse=false){
    grid(m,nx,ny,[&](float u,float w){return Vertex{fn(u,w),Y,v(u,w,1,0)};},true,reverse);
}
inline Mesh sphere(int n=20){
    static Mesh table[512]={}; Mesh &m=table[n]; if(m)return m;
    m=repo.get();grid(m,n,n/2,[](float u,float w){F a=sph(tau*u,(w-.5f)*PI);return Vertex{a,a,v(u,w,1,0)};});return m;
}
inline void ball(M tr,F center,F size,Paint c,int n=20){sphere(n)->add(tr*T(center)*S(size),c);}
inline void orb(M tr,F center,float size,Paint c,int n=16){ball(tr,center,f(size),c,n);}
inline Mesh boxmesh(){
    static Mesh m=repo.cached("cube",[](Mesh a){
        for(F z:{X,Y,Z,-X,-Y,-Z}){M r=look(z);grid(a,1,1,[&](float u,float w){return Vertex{at(r,f(2*u-1,2*w-1,1)),z,v(u,w,1,0)};});}
    });return m;
}
inline void box(M tr,F o,F size,Paint c){boxmesh()->add(tr*T(o)*S(size*.5f),c);}
inline Mesh tube(int n=16){
    static Mesh table[512]={}; Mesh &m=table[n]; if(m)return m;
    m=repo.get();
    grid(m,n,1,[](float u,float w){F k=sph(tau*u,0);return Vertex{k+Y*(2*w-1),k,v(u,w,1,0)};});
    for(float s:{-1.f,1.f})grid(m,n,1,[s](float u,float w){return Vertex{sph(tau*u,0)*w+Y*s,Y*s,v(u,w,1,0)};});
    return m;
}
inline void pole(M tr,F a,F b,float r,Paint c,int n=12){if(length_squared(b-a)<1.e-11f)return;tube(n)->add(tr*T((a+b)*.5f)*along(b-a)*S(r,length(b-a)*.5f,r),c);}
inline void capsule(M tr,F a,F b,float r,Paint c,int n=12){pole(tr,a,b,r,c,n);orb(tr,a,r,c,n);orb(tr,b,r,c,n);}
template<typename G,typename H> void sweep(Mesh m,int rings,int sides,G pos,H radius,float squash=1,F initial=Z){
    unsigned st=m->vert.size();
    F prev=initial;
    for(int i=0;i<=rings;i++){
        float t=float(i)/rings,dt=.25f/rings,l=max(0.f,t-dt),r=min(1.f,t+dt);
        F o=pos(t),d=pos(r)-pos(l),y=unit(d);
        if(fabsf(dot(y,prev))>.999f)prev=fabsf(y.x)>.96f?Z:X;
        F x=unit(cross(y,prev)),z=cross(x,y);prev=z;
        float slope=(radius(r)-radius(l))/max(.0001f,length(d)),sz=max(.000025f,radius(t));
        for(int j=0;j<=sides;j++){
            float w=float(j)/sides,a=w*tau,s=sinf(a),c=cosf(a);
            m->vert.push_back({o+sz*(x*s+z*(c*squash)),unit(x*s+z*(c/squash)-y*slope),v(w,t,1,0)});
            if(i<rings&&j<sides){unsigned k=st+i*(sides+1)+j;quad(m,k,k+1,k+sides+2,k+sides+1);}
        }
    }
}
template<typename G,typename H> void stroke(M tr,Paint c,int rings,int sides,G pos,H radius,float squash=1,F initial=Z){
    Mesh m=repo.moving();sweep(m,rings,sides,pos,radius,squash,initial);m->add(tr,c);
}
template<typename G> void line(M tr,Paint c,int rings,int sides,G pos,float radius){
    stroke(tr,c,rings,sides,pos,[=](float){return radius;});
}
inline void ring(M tr,float r,float tubeR,Paint c,int n=64,int sides=10){
    float k=tubeR/r;
    Mesh m=repo.cached("O"+std::to_string(n)+"a"+std::to_string(sides)+"b"+std::to_string(int(k*1e4f)),[=](Mesh a){
        grid(a,n,sides,[=](float u,float w){F b=f(cosf(u*tau),sinf(u*tau),0),norm=b*cosf(tau*w)+Z*sinf(tau*w);return Vertex{b+k*norm,norm,v(u,w,1,0)};});
    });m->add(tr*S(r),c);
}
template<typename G> Mesh pot(string id,int n,int h,G fn){
    return repo.cached(id,[&](Mesh a){
        skin(a,n,h,[&](float u,float w){P z=fn(w);return sph(u*tau,0)*z.x+Y*z.y;});
    });
}
struct Lens {
    F eye=f(0,1.2,4),center=f(0,1,0);float fov=33,roll=0,focus=0,blur=.008;
    void set(F eye_,F target,float vf,float b=.009f,float focal=0,float tilt=0){
        eye=eye_;center=target;fov=vf;blur=b;focus=focal;roll=tilt;
    }
    F forward()const{return unit(center-eye);}
    F lateral()const{return unit(cross(forward(),fabs(forward().y)>.999f?-Z:Y));}
    float focusDist()const{return focus>.001f?focus:length(center-eye);}
};
struct Scene {
    View u={};
    Lens cam;
    P framing={0,0};
    bool titleClearance=false;
    vector<Flare> fx;
    F shadowFocus={0,1,0};float span0=5,span1=33;
    int lights=0,occluders=0;
    void occlude(F pos,float r){if(occluders<32)u.volumes[occluders++]=v(pos,r);}
    float t;
    void reset(float tt){
        repo.clear();t=tt;u={};cam={};framing=p(0,0);titleClearance=false;fx.clear();lights=occluders=0;
        u.light=v(unit(f(-.6,.8,.5)),1); u.key=v(f(2.05,1.35,.91),0);
        u.sky=v(f(.48,.61,.92),0);u.bounce=v(f(.27,.16,.22),0);
        u.rimDir=v(unit(f(.55,.37,-.73)),0);u.rim=v(f(2.4,1.5,.78),0);
        u.envTop=v(rgb(0x101939),0);u.envMid=v(rgb(0x27467b),0);u.envBase=v(rgb(0x936699),0);
        u.sun=v(unit(f(-.3,.24,-1)),.095);u.moon=v(f(2.5,2.18,1.53),1);u.haze=v(f(.16,.23,.44),.023);
        u.mist=v(.0,.13,.015,0);u.glow=v(.12,1.1,.015,.02);u.mood=v(1,1,0,0);
        u.grade=v(1,1,1,1);u.stamp=v(0,0,0,0);u.weather=v(.85,.45,.0,0);u.ripples=v(0,0,0,0);
        u.world=v(0,0,0,0);u.control=v(0,0,0,0);u.meadow=v(0,0,0,0);
        shadowFocus=f(0,1,0);span0=5;span1=35;
    }
    void light(F pos,F color,float radius,float falloff=.06f){
        if(lights<32)u.lamps[lights++]={v(pos,radius),v(color,falloff)};
    }
    void spark(F position,float sz,F color,float alpha=1,int kind=0,float aspect=1,float angle=0,float shape=0,F axis=zero){
        if(alpha<=.0001f||sz<=0)return;
        fx.push_back({v(position,sz),v(color,alpha),v(kind,aspect,angle,shape),v(axis,0)});
    }
    void streak(F a,F b,float width,F c,float strength,int type=3){
        if(length_squared(b-a)<1.e-10f)return;
        spark((a+b)*.5f,width,c,strength,type,1,0,0,(b-a)*.5f);
    }
    void focus(F o,float nearSize=5,float farSize=32){shadowFocus=o;span0=nearSize;span1=farSize;}
    void camera(int w,int h,int sw,float dx,float dy,P iris,P lamp){
        auto &m=cam; F z=m.forward(),x=m.lateral(),y=cross(x,z);
        float co=cosf(m.roll),si=sinf(m.roll);F xx=x*co+y*si,yy=y*co-x*si;x=xx;y=yy;
        float g=tanf(.5f*m.fov*rad),asp=float(w)/h,near=.018f;
        float radius=std::min(.24f,m.blur*2*g*m.focusDist()*.82f);
        P lensShift=iris*(radius/.058f);F eye=m.eye+lensShift.x*x+lensShift.y*y;
        M view=transpose(axes(x,y,z))*T(-eye);
        P shift=framing+p(dx*2.f/w,dy*2.f/h)+lensShift/(m.focusDist()*p(asp*g,g));
        M pr=simd_matrix(v(1/(asp*g),0,0,0),v(0,1/g,0,0),v(shift.x,shift.y,0,1),v(0,0,near,0));
        u.proj=pr*view;u.eye=v(eye,t);u.dir=v(z,near);u.right=v(x,asp);u.up=v(y,g);u.jitter=v(shift.x,shift.y,sw,lights);
        u.screen=v(w,h,1.f/w,1.f/h);u.lens=v(m.focusDist(),m.blur*(length_squared(iris)>0?.56f:1.f),g,occluders);
        F l=unit(u.light.xyz);u.light.xyz=l;
        M b=transpose(look(unit(l+vec(look(l),f(lamp.x,lamp.y,0)*(u.more.w>0?u.more.w:1)))));
        for(int k=0;k<2;k++){
            float wide=k?span1:span0;
            F o=at(b,shadowFocus);
            o.x=roundf(o.x*sw/wide)*wide/sw;o.y=roundf(o.y*sw/wide)*wide/sw;
            u.sunMatrix[k]=T(0,0,.5)*S(2/wide,2/wide,-.18f/wide)*T(-o)*b;
        }
        u.shadow=v(span0,span1,1.f/sw,1);
    }
} scene;


struct Letter{
    string text,font;
    V pos; // centre UV, requested height, tilt
    V tint,options;
    float kern;
};
vector<Letter> words;
inline void writeText(string text,float x,float y,float ht,float alpha=1,int style=0,string font="STXingkaiSC-Bold",float space=.0f,float reveal=1,float tilt=0,F tint=white){
    if(alpha<.0001f||reveal<=0||ht<=0)return;
    words.push_back({text,font,v(x,y,ht,tilt),v(tint,sat(alpha)),v(style,reveal,scene.t,0),space});
}
inline void seal(string text,float x,float y,float ht,float alpha){
    writeText(text,x,y,ht,alpha,2,"STKaitiSC-Black",.018f,1,.029);
}
inline void yearMark(float x,float y,float ht,float alpha){
    writeText("2027",x,y,ht,alpha,1,"BodoniSvtyTwoITCTT-Book",.21f);
}

