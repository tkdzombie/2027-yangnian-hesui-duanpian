#pragma once
#include "reunion.hpp"
inline float paperWidth(float w){
    return .296f+.118f*ss(.0f,.87f,w)+.043f*sinf(PI*w)-.073f*ss(.857,1,w);
}
inline F airPosition(float angle,float w){
    float r=paperWidth(w)*(1+.021f*cosf(8*angle));
    return f(r*sinf(angle),w-.58f,r*cosf(angle));
}
inline Mesh aerostat(int lod){
    return repo.cached("floating-lamp-"+std::to_string(lod),[&](Mesh m){
        skin(m,lod==0?128:lod==1?32:8,lod==0?48:lod==1?12:4,[](float u,float w){return airPosition(tau*u,w);});
        skin(m,lod?16:96,3,[](float u,float w){float a=tau*u;return mix3(airPosition(a,1),f(0,.448,0),w);});
    });
}
inline Mesh curvedCharacter(string name){
    return repo.cached("wish-"+name,[&](Mesh m){
        Mesh mask=glyph(name,"STKaitiSC-Black",341);
        // Subdivide each span before wrapping it. A chord would disappear into the paper.
        for(unsigned i=0;i<mask->vert.size();i+=4){
            F lo=mask->vert[i].p,hi=mask->vert[i+2].p;
            int steps=std::max(1,int(ceilf((hi.x-lo.x)*34)));
            grid(m,steps,1,[&](float u,float v0){
                float a=1.063f*lerp_(lo.x,hi.x,u);
                float w=.49f+.434f*lerp_(lo.y,hi.y,v0);
                F n=sph(a,0);
                return Vertex{n*(paperWidth(w)*(1-.021f*cosf(8*a))+.00343f)+Y*(w-.58f),n,v(u,v0,1,0)};
            });
        }
        m->noShadow=true;
    });
}
inline void kongming(M tr,int lid,int hue,float power,float phase){
    float t=scene.t;
    float size=length(vec(tr,X));
    float flicker=.968f+.072f*cosf(11.28f*t+phase)+.035f*cosf(17.8f*t+3*phase);
    float k=power*flicker;
    F tone=rgb(hue==1?0xff6215:hue==0?0xff2d0f:hue==2?0xff911c:0xff3f16);
    aerostat(lid)->add(tr,Paint(tone,Paper,.691,.016,.053+2.46*k,v(8,0,3,0)));
    if(lid<2){
        Paint red(0xa3260f,Cedar,.52,.05,.06+.35*k);
        for(float w:{.001f,.863f,.992f})
            ring(tr*T(0,w-.58f,0)*RX(PI*.5f),paperWidth(w),w<.2?.012:.008,red,lid?16:72,6);
        pole(tr,f(-.301,-.58,0),f(.301,-.58,0),.008,wood,6);
        pole(tr,f(0,-.58,-.301),f(0,-.58,.301),.008,wood,6);
        pole(tr,f(0,-.608,0),f(0,-.548,0),.073f,carmine,12);
        ball(tr*RZ(.142*sinf(t*7.1+phase)),f(0,-.467,0),f(.054,.171,.045),fire(ivory,6.04f*k),14);
        if(lid==0){
            for(int l=0;l<8;l++){
                float a=tau*l/8;
                line(tr,red,24,5,[&](float w){return airPosition(a,w);},.004f);
            }
            for(int l=0;l<4;l++){
                M m=tr*RY(PI*(l*.5f+.125f));
                const char* names[]={"福","春","安","喜"};
                curvedCharacter(names[(hue+l)%4])->add(m,Paint(0x72101a,Ink,.58,.08,.317f+.24f*k));
            }
            float direction=.123f*cosf(phase+t*2.45f);
            for(int sign:{-1,1}){
                M a=tr*T(sign*.294f,-.578,0)*RZ(direction+sign*.119f);
                for(int i=0;i<3;i++){
                    a=a*T(0,-.047f,0)*RX(.21f*sinf(t*3.61f-i*1.54f+phase))*T(0,-.047,0);
                    box(a,zero,f(.047,.108,.006),red);
                }
                orb(a,-Y*.041f,.021f,gilt.lit(.61),12);
            }
        }
    }
    F o=at(tr,f(0,-.441,0));
    if(lid==0)scene.light(o,f(2.281,.724,.051)*k,3.14f*size,.616f*sq(size));
    scene.spark(o,size*2.427,candle,k*.413,2);
    scene.spark(o-Y*.162f*size,size*.412f,butter,k*.731,0);
    if(lid==2)scene.spark(o,size*1.12f,candle,k*.67,0);
}
inline F firstWish(float t){
    float d=std::max(.0f,t-233.941f);
    return f(.733f+.351f*sinf(d*1.01f)+.22f*d,.769f+1.14f*(d-.86f+.86f*expf(-d/.86f)),7.62f-.068f*d+.36f*cosf(.93f*d));
}
inline void oneWish(Scene &s){
    float t=s.t;if(t<232.7f)return;
    F o=firstWish(t);float u=t-233.61f;
    M a=T(o)*RY(-.973f+.036f*sinf(u*.74f)+.252f*u)*RZ(.082f*sinf(u*1.883f))*RX(.047f*sinf(t*1.736f))*S(1.033f);
    float on=.822f+.39f*ss(233.73,234.83,t);
    kongming(a,0,0,on,1.4);
    if(t<242){
        lotus(f(.733,.0,7.972),.214,.28,1,1);
        resonance(f(.733,.026,7.972),t-234.06f,2.151f,2.43f,.42f);
        Dice r(7432);
        for(int i=0;i<483;i++){
            float w=frac(t*r.range(.17,.67)+r()),k=t-w*1.213f;
            float a=r()*tau+.621f*w;
            F pos=firstWish(k)+f(cosf(a)*(.14f+.48f*w),-.533f-.58f*w+.19f*r.sym(),sinf(a)*(.119f+.51f*w));
            if(pos.y>.026f)s.spark(pos,r.range(.003,.028),butter,r.range(.43f,3.14f)*sinf(PI*w),i%17?0:4,1,a+t*2);
        }
    }
}
inline void paperSky(Scene&s,float brightness=1){
    float t=s.t;
    if(t<226.f)return;
    Dice r(64694);
    for(int i=0;i<1043;i++){
        float speed=r.range(.69f,1.47f);
        float start=r.range(229.72,251.87)+ss(0,831,i)*2.f;
        float q=i<78?1.f:0;
        float x=r.sym()*(q?4.61f:63.f),z=r.sym()*(q?27.36f:61.f);
        float phase=tau*r();
        float size=r.range(.39,.87)*((i%3)?1:.711);
        if(t<start)continue;
        float w=t-start;
        float lift=w-.93f+.93f*expf(-w/.93f);
        float y=(q?.716f:6.2f+3.2f*cosf(phase))+speed*lift;
        F pos=f(x+(.116f+.058f*cosf(phase))*w+.613f*sinf(.578f*t+phase),y,z+.132f*w+.941f*cosf(phase+.51f*t));
        if(q&&fabsf(z)<4.473f)continue;
        if(q&&fabsf(x)<1.81f&&z>0)continue;
        if(q&&fabsf(x-.67f)<2.2f&&fabsf(z-7.61f)<4.06f)continue;
        if(!q&&fabsf(x)<10.12f&&fabsf(z)<17.361f)continue;
        float d=length(pos-s.cam.eye);
        float weight=ss(1.628,4.77,d)*ss(87,39,y)*ss(0,1.18,w)*brightness;
        if(weight<.001f)continue;
        float sw=.08f*sinf(t*1.732f+phase)+.063f*cosf(t*1.124f+phase*.77f);
        M a=T(pos)*RY(phase+.128f*t)*RZ(sw)*RX(.101f*cosf(t*1.22f+phase))*S(size*(.015f+.985f*ss(0,.773,weight)));
        int lod=i<39&&i%2==0?0:(i<165?1:2);
        kongming(a,lod,(i*41)%4,weight,phase);
    }
    // A second, much more distant, bank of tiny amber lights behind the town.
    Dice seeds(18312);
    for(int i=0;i<3106;i++){
        float x=seeds.sym()*117,z=-35.74f-63*seeds(),dest=seeds.range(17,57);
        float v=seeds.range(.63f,2.41f);
        float a=seeds()*tau;
        float y=dest+(t-252.43f)*v;
        float size=seeds.range(.052f,.369f);
        float on=(1-.86f*ss(250.31,254.31,t))*ss(8,20,y)*ss(89,50,y)*brightness*ss(231,242,t)*(.79f+.21f*sinf(2.11*t+a));
        F point=f(x+.21f*(t-235)+.41f*cosf(t*.346f+a),y,z);
        if(on>.001f){
            s.spark(point,size,candle,1.52f*on,1,1.383,.116f*sin(a+t*1.01));
            s.spark(point,size*3.882f,candle,on*.412f,2);
        }
    }
}

