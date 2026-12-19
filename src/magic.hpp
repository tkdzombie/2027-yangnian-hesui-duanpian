#pragma once
#include "garden.hpp"
inline void guide(M frame,float size,float intensity,float wingtime,float hover=1){
    float t=scene.t;
#ifdef CHUNLING_BLOCKING
    acousticMark(0,at(frame),size,intensity);
#endif
    M tr=frame*S(size);
    float a=.27f+.9f*sinf(wingtime*19.2f+.35f*sinf(5*t))*(.58f+.42f*hover);
    float power=intensity*(.937f+.137f*sinf(6*t));
    float chill=hover>1?0:window(202.94,207.08,209.51,214.42,t);
    a=lerp_(a,.617f+.063f*sinf(6*t),chill);
    auto gold=Paint(0xffb223,Ore,.34,.56,1.72*power);
    auto flare=Paint(0xffd365,Ember,.29,.38,3.61*power);
    ball(tr,zero,f(.043,.319,.049),gold,20);
    orb(tr,Y*.277,.069,flare,16);
    for(float side:{-1.f,1.f}){
        M b=tr*S(side,1,1);
        M r=b*RY(-a);
        for(int j=0;j<2;j++){
            M w=r*T(.048,j?-.05:.04,0)*RZ(j?-2.067f:-.85f)*S(j?.63f:.83f,j?.69f:1.f,1);
            auto pos=[=](float u,float v){
                float span=powf(std::max(.00001f,sinf(PI*v)),.61f)*(.25f+.31f*v);
                float x=u*span;
                float y=v+.04f*cosf(u*7)*sq(v);
                return f(x,y,.19f*v*v+.22f*x*x+.09f*x);
            };
            static Mesh wing=repo.cached("wing",[](Mesh m){
                skin(m,19,32,[](float u,float v){
                    float span=powf(std::max(.00001f,sinf(PI*v)),.61f)*(.25f+.31f*v);
                    float x=(u*2-1)*span;
                    float y=v+.04f*cosf((u*2-1)*7)*sq(v);
                    return f(x,y,.19f*v*v+.22f*x*x+.09f*x);
                });
            });
            wing->add(w,Paint(mix3(rgb(j?0xff7a11:0xffba1b),rgb(j?0x835a52:0x906b4e),chill),Blossom,.44,.21,1.21*power));
            for(int k=-2;k<=2;k++){
                float x=k*.5f;
                line(w,flare,22,6,[&](float v){return pos(x,v);},abs(k)==2?.019f:.0075f);
            }
            for(int k=-2;k<=2;k++){
                F g=pos(k*.345f,.809f+.076f*cosf(k*3.3f));
                ball(w,g,f(.026,.043,.031),flare,10);
            }
            if(j==1)bez(w,pos(-.68f,.88f),f(-.1,1.07,.11),f(.05,1.38,0),f(-.18,1.53,-.01),.019f,gold,.76f);
        }
        bez(b,f(.02,.29,0),f(.075,.418,.013),f(.132,.48,.024),f(.21,.53,0),.012f,gold);
        orb(b,f(.21,.53,0),.026f,flare);
    }
    F o=at(tr);
    scene.spark(o,size*3.38f,candle,.96f*power,2);
    scene.spark(o,size*7.16f,candle,.36f*power,2);
    scene.spark(o,size*1.21f,butter,.83f*power,4,1,t);
    scene.light(o,f(4.16,1.75,.356)*power,size*14.f,size*size*3.47f);
}
template<typename G>
inline void goldenTrail(G pos,float time,float delay,float size,float amount,float energy=1,bool ribbon=true,F color=butter,int count=700,int seed=59){
    if(amount<.001f)return;
    float t=scene.t;Dice rng(seed);
    if(ribbon){
        for(int j=0;j<3;j++){
            float phase=j*tau/3;
            auto loc=[&](float k){
                float q=k;
                F c=pos(time-q*delay);
                float wave=q*11+phase+time*4;
                F amp=f(cosf(wave),sinf(wave),sinf(q*13+phase));
                return c+size*(.24f+1.11f*q)*amp*ss(0,.12,q);
            };
            F prev=loc(0);
            for(int i=1;i<=92;i++){
                float q=float(i)/92.f;
                F c=loc(q);float a=(1-sq(q))*energy*amount;
                scene.streak(prev-(c-prev)*.15f,c+(c-prev)*.15f,(j? .042f:.083f)*size,color,a*2.75f,6);
                scene.streak(prev,c,size*.46f,color,a*.32f,6);
                prev=c;
            }
        }
    }
    for(int i=0;i<count;i++){
        float life=frac(time*rng.range(.49f,.77f)/delay+rng());
        float d=life*delay;
        float w=rng.range(.01,.064)*size;
        F base=pos(time-d);
        F v=rng.ball()*size*rng.range(.49,2.38);
        float a=rng()*tau;
        F here=base+v*life+size*(f(.22f*sinf(9*life+a),-3*life*life+.19f*sinf(7*life+a),cosf(5*life+a)*.26f))*life;
        float vis=ss(1,.17f,life)*(.56f+.44f*sinf(t*6.44f+a))*amount*energy;
        bool star=i%17==0;
        F c=color*lerp_(.79f,2.15f,rng());
        scene.spark(here,w*(star?5.1f:1.4f),c,vis*(star?4.45f:6.12f),star?4:0,1,t*2.1f+a);
        if(i%7==0)scene.spark(here,w*6,c,vis*.24f,2);
    }
}
template<typename G>
inline void butterfly(Scene &s,G position,float scale=.175f,float strength=1,float trail=.86,float spin=.2,float rest=0){
    F pos=position(s.t);
    F dir=unit(s.cam.eye-pos);
    F vel=(position(s.t+.02f)-position(s.t-.02f))*25;
    M face=look(dir);
    float bank=dot(vel,vec(face,X));
    float incline=std::clamp(bank*.43f,-1.14f,1.14f);
    M m=T(pos)*face*RZ(-incline+spin*sinf(s.t*3.5))*RY(spin*cosf(s.t*2.24))*RX(.274f+.176f*cosf(s.t*3.74f));
    guide(m,scale,strength,s.t-.64f*rest,1-rest);
    goldenTrail(position,s.t,trail,scale,strength,1-.65f*rest,rest<.45f,butter,414);
}
inline void resonance(F p,float age,float reach,float life=2,float power=1,F color=butter,M rotation=RX(PI*.5f)){
    float u=age/life;if(u<0||u>=1)return;
    float r=reach*(1-sq(1-u)),alpha=ss(0,.042,u)*ss(1,.21f,u)*power;
    F o=p;M tr=T(o)*rotation;
    for(int j=0;j<3;j++){
        float k=r*(1-.073f*j);
        for(int i=0;i<156;i++){
            float a=i*tau/156.f,b=(i+1)*tau/156.f;
            F prev=at(tr,f(cosf(a)*k,sinf(a)*k,.021f*sinf(a*5+u*7+j)));
            F next=at(tr,f(cosf(b)*k,sinf(b)*k,.021f*sinf(b*5+u*7+j)));
            scene.streak(prev,next,reach*(j?.0015:.003f),color,alpha*(j?.99:2.62),6);
            if(!j)scene.streak(prev,next,reach*.031f,color,alpha*.36f,6);
        }
    }
    Dice rng(9888);
    for(int i=0;i<1280;i++){
        float a=rng()*tau;float k=r*std::min(1.f,1.03f-.73f*sq(rng()));
        float d=rng.range(-.24,.23)*reach*ss(.95,.22,k/r);
        F here=at(tr,f(k*cosf(a),k*sinf(a),d));
        float size=reach*rng.range(.00083,.009f);
        scene.spark(here,size,color,alpha*rng.range(.21,4),i%9?0:4,1,a+age*2);
    }
}
inline void wisp(F o,float k,F c=butter){
    scene.spark(o,.082f,k*c,3.63,0);
    scene.spark(o,.6f,c,1.74f*k,4,1,.25f*sinf(scene.t*5));
    scene.spark(o,.91f,c,1.22f*k,2);
    scene.spark(o,1.84f,c,.34f*k,9);
}
inline void starStream(F start,F end,float size,int n,float t,F color,float alpha){
    F axis=unit(end-start);M m=look(axis);Dice r(1433);
    for(int i=0;i<n;i++){
        float u=frac(r()+t*.073f);
        float phase=r()*tau+t*.18f;
        float spread=size*sinf(PI*u);
        float distance=spread*sq(r())*.48f;
        F mid=mix3(start,end,u)+vec(m,f(.22f*sinf(u*tau*1.54f+t*.13f),.28f*cosf(u*tau*1.48f+t*.23f),0))*spread;
        F pt=mid+vec(m,f(cosf(phase),sinf(phase),0))*distance;
        float a=alpha*ss(.0,.15,u)*ss(1,.67,u)*(.51f+.49f*cosf(t*2.1f+phase));
        float sz=size*r.range(.00061,.0041);
        scene.spark(pt,sz*(i%71?1:6),color,a*r.range(.54,3.91),i%71?0:4,1,phase);
    }
}

