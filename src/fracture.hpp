#pragma once
#include "escapement.hpp"
namespace splice {
constexpr float splitX=3.5f*pitch;
const F rupture={splitX,.094,-3.67};
constexpr int slots[]={10,16,308,42,52,71,307,108,123,131,304,165,300,241,246,250,305,262,272};
inline float rag(float y){
    // A tear through the emulsion and the exposed upper and lower edges.
    float x=.124f*sinf(4.74f*y)+.061f*sinf(9.1f*y)+.146f*sinf(y*.752f);
    float t=29.61f*y;
    return x+.116f*(noise2(t,96)-.5f)+.052f*(noise2(t*3.44f,702)-.5f)+.038f*(noise2(t*8.1f,91)-.5f);
}
inline M before(float x,float t){
    float u=ss(12.91f,20.12f,x);
    auto pt=[&](float z){
        float w=ss(12.91f,20.12f,z);
        F base=at(trackway(z,20));
        float y=.074f*sinf(t*1.563f);
        F end=rupture+X*(z-splitX)+Y*(y+.077f*(z-splitX));
        return mix3(base,end,w);
    };
    F d=unit(pt(x+.016f)-pt(x-.016f));
    F up=unit(cross(Z,d));
    float a=-PI*.5f+.263f*ss(3.36,9.2,fabsf(x))*sinf(.37f*x)*(1-u);
    return axes(d,up,cross(d,up),pt(x))*RX(a);
}
inline M after(float x,float t,float mend=0){
    float q=x-splitX;
    float k=1-mend;
    float startAngle=.923f+.094f*sinf(1.37f*t);
    float taper=ss(.0,6.42,q);
    auto pt=[&](float x){
        float u=x-splitX;
        float dist=std::max(0.f,u-5.216f);
        float wave=.037f*sinf(t*1.43f+u*.326f);
        F base=rupture+X*u+Y*(.074f*sinf(t*1.563f)+.077f*u);
        F gap=f(4.614f+.47f*sinf(t*.852f),.426f+.267f*sin(t*.963f)+wave,0);
        F shift=f(.42f*taper,.126f*u+.701f*ss(0,6,u),.618f*sinf(.177f*u)-.323f*u);
        F tail=f(0,.051f*dist*dist,0);
        return base+(shift+gap)*k+tail+f(.091f*dist,0,.067f*dist*dist);
    };
    F d=unit(pt(x+.012f)-pt(x-.012f));
    F up=unit(cross(Z,d));
    float turn=.36f*ss(6.45,9.341,q);
    return axes(d,up,cross(d,up),pt(x))*RX(-PI*.5f+k*startAngle+turn);
}
inline M shoe(float x,float t,float lane){
    return before(x,t)*T(0,lane,.024f)*RX(.5f*PI);
}
template<typename Frame>
inline void rawEdge(Scene&s,Frame fn,bool right,float charge,float activity=1){
    auto lip=[&](float a,float offset){
        float y=(a-.5f)*ht;
        float x=splitX+rag(y)+offset;
        return at(fn(x),f(0,y,.014f));
    };
    float fade=ss(.06f,.321f,activity);
    if(fade<=.00001f)return;
    Paint rim(0xffb56f,Ore,.385,.173,.291f+1.11f*charge);
    for(int j=0;j<2;j++){
        float d=right?1:-1;
        line(I,j?copper:rim,378,6,[&](float a){return lip(a,d*.0187f*j);},(j?.013f:.0086f)*fade);
    }
    Dice r(5862);
    float t=s.t;
    for(int i=0;i<66;i++){
        float u=r.range(.011,.99);
        F pos=lip(u,0);
        float h=fade*r.range(.041f,.283f)*(i%9?1:1.614f);
        float g=sin(t*2.153f+u*21.263f);
        F vel=f(right?-1:1,.26f*g-.261f,r.sym()*.36f);
        auto paper=[=](float l){
            return pos+h*(l*vel+Y*((i%7?.291f:.87f)*sin(l*PI)-l*l*.32f));
        };
        stroke(I,i%5==0?lightBrass.lit(.95f+charge):i%3?dark:copper,9,5,paper,[=](float l){return fade*.0164f*(1.01f-l*l);},.71f);
        if(i%3==0)s.spark(pos,.038f,f(1,.364,.134),1.048f*charge*sq(g),4,.779f,t+u);
        if(i%6==2)s.spark(paper(1),.18f,candle,charge*sq(g)*.502f,2);
    }
    for(int i=0;i<403;i++){
        float u=frac(r()+t*r.range(.094f,.21f));
        F origin=lip(r(),.013f);
        float a=r()*tau;
        F dir=f(right?-1:1,.074f,r.sym()*.371f);
        F q=origin+dir*u*r.range(.53,3.489)*activity
               +f(.384f*sinf(a+u*4),.532f*sinf(a+u*7),.734f*cosf(a+u*4))*u
               -Y*(u*u*5.785f)*activity;
        float w=fade*ss(1,.211,u)*charge*r();
        if(i%8==0){
            float radius=fade*r.range(.024f,.109f)*(.172f+.831f*w);
            box(T(q)*RZ(a+u*11.8f)*RX((9.86f*a)*u),zero,f(radius,radius*1.873,.009f),i%3?copper.lit(.481f*w):dark);
        }else{
            s.spark(q,.006f+.051f*r(),f(1,.261,.04),w*2.19f,0);
            if(i%6==1)s.spark(q,.137f,candle,w*.344f,2);
        }
    }
}
inline void tornEnd(Scene&s,bool right,float mend=0,float charge=.816,bool eyelets=false){
    Mesh img=repo.moving(),film=repo.moving(),tail=repo.moving(),back=eyelets?repo.moving():film;
    auto frame=[&](float x){return right?after(x,s.t,mend):before(x,s.t);};
    auto rip=[&](float u,float y){return rag(y)*ss(eyelets?.107f:.143f,.019f,right?u:1-u);};
    int id=right?4:3;
    expose(img,film,eyelets?68:41,198,slots[id+12],frame,rip,false,pitch*id,0);
    if(right){
        for(int j=5;j<=6;j++)expose(tail,back,58,slots[j+12],frame,true,pitch*j);
    }else for(int j=-5;j<3;j++)expose(tail,back,47,slots[j+12],frame,false,pitch*j);
    img->noShadow=film->noShadow=tail->noShadow=back->noShadow=true;
    auto imagePaint=right?print(-1,1.118f,(1-mend)*.138f,.451f):print(-1,.568f,.341f,.379f);
    auto base=backing(.731f);
    if(eyelets){imagePaint.custom.w+=right?3:2;base.custom.w=right?1:-1;}
    img->add(I,imagePaint);
    film->add(I,base);
    if(eyelets)back->add(I,backing(.731f));
    tail->add(I,print(-1,.658f,.307f,.328f));
    if(mend<.99999f)rawEdge(s,frame,right,charge,1.f-.94f*mend);
}
inline float gallop(float t){
    float a=20.412f,b=a+.816f,c=24.799f,d=25.932f;
    float speed=(splitX-1.027f)/((b-a)*.5f+(c-b)+(d-c)*.5f);
    if(t<b)return std::max(0.f,t-a)*std::max(0.f,t-a)*speed/(2*(b-a));
    float x=speed*((b-a)*.5f+std::min(c,t)-b);
    float delta=sat((t-c)/(d-c));
    return x+speed*(d-c)*delta*(1-.5f*delta);
}
inline float aisle(float t){
    return -2.057f+2.03f*ss(20.493,22.991,t)+.446f*sinf(t*2.641f)*window(22,23.7,24.47,25.61,t);
}
inline Performance dash(float t){
    float x=gallop(t),run=window(20.551,21.236,24.831,25.711,t);
    float stop=bell(24.8,25.509,26.488,t);
    float lane=aisle(t);
    float turn=ss(33.317,34.416,t);
    Performance m;
    float jump=hop(t,22.586f,23.568f);
    float away=.093f*bell(25.876,26.236,26.752,t);
    float recoil=.17f*ss(25.881,26.362,t);
    m.root=shoe(x-recoil,t,lane)*T(0,jump*.628f+away,0)*RY(PI*.5f+.324f*window(20.543,21.4,22.086,23.177,t)-turn*2.867f)*RX(.214f*(t-23.08f)*jump-.231f*stop);
    m.time=t;
    m.run=run*(1-jump);
    m.cycle=x*.443f+.874f;
    m.swift=run*.71f;
    m.soar=jump+.41f*stop;
    m.fold=.391f*stop+.296f*bell(25.844,25.988,26.311,t)+.221f*bell(30.791,31.56,32.143,t);
    m.wind=run+.382f+.519f*stop;
    m.shut=std::max({bell(20.72,20.83,20.97,t),bell(23.58,23.679,23.84,t),stop,eyelids(t,.159f)*ss(26,26.47,t),bell(32.78,32.887,33.046,t)});
    m.joy=track(t,{{20,.344},{21.087,.77},{23.14,1},{24.227,.6},{24.752,0},{32.794,.05},{33.651,.471}});
    m.wonder=window(24.412,25.121,33.383,34.616,t);
    m.pitch=track(t,{{20.51,.17},{21.19,.03},{22.663,.157},{22.975,.183},{23.449,-.233},{23.692,.138},{24.411,.121},{25.171,.322},{25.915,-.356},{26.481,-.455},{27.617,.054},{28.879,.26},{29.64,.11},{31.174,-.653},{31.651,-.538},{32.811,.113},{33.43,.269},{34.491,-.093},{35.93,.016}});
    m.yaw=track(t,{{20.612,0},{21.617,-.167},{22.521,.11},{24.667,0},{26.121,-.1},{26.831,.091},{28.389,.078},{29.693,-.086},{31.66,-.38},{32.844,-.619},{33.554,-1.113},{34.418,.614},{35.59,.036}});
    m.tilt=.136f*sinf(4.213f*t)*run+.241f*bell(26,26.56,27.717,t)-.294f*bell(29.517,31.482,32.19,t)+.19f*bell(32.684,33.1,34.66,t);
    m.chime=.338f*sinf(m.cycle*tau+.21)*run+stop*.746f;
    m.ear=run*.429f*sinf(t*13.711f)-.665f*bell(25.61,26.67,30.021,t)+.776f*bell(31.537,31.967,32.686,t);
    m.lookY=1.86f*m.pitch;m.lookX=m.yaw;
    m.luster=.328f+run*.186f+.941f*bell(31.154,32.325,33.967,t);
    float point=window(29.95,30.932,31.652,32.335,t);
    m.toe[0]=f(-.023,.206,.32)*point;
    m.toeRoll[0]=point*.474f;
    return m;
}
inline void contacts(Scene&s,Anchors& actor,float t){
    for(int i=0;i<4;i++){
        F start=actor.hooves[i];
        if(t>25.8f)s.light(start+Y*.036f,f(.75f,.276f,.061f),.396f,.091f);
    }
    // The photochemical image lights up below each step.
    for(int i=0;i<23;i++){
        float x=.671f+.926f*i;
        float d=gallop(t)-x;
        if(d<0||d>5.195f||x>8.688f&&x<12.227f)continue;
        float w=ss(4.23f,.272f,d);
        float y=-2.028f+2.04f*ss(0,10.118f,x)+(i%2?.19f:-.19f);
        F o=at(shoe(x,t,y));
        s.spark(o+Y*.053f,.216f,butter,w*2.582f,2);
        s.spark(o+Y*.071f,.123f,butter,w*1.647f,4,.96f,t);
        Dice r(i*415);
        for(int j=0;j<42;j++){
            F k=f(-r(),.791f*r(),r.sym()*.226);
            F q=o+d*.36f*k-.041f*d*d*Y;
            if(q.y>o.y-.116f)s.spark(q,r.range(.003f,.026f),butter,w*2.351f,0);
        }
    }
}
}

