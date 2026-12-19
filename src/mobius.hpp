#pragma once
#include "rewinder.hpp"

// A continuous snowy landscape on a one-sided band. The centre line is
// parameterised by travelled distance. Reaching the same point after one
// circuit exchanges the snowy and the photographic faces of the ribbon.
namespace snowloop {
using splice::backing;
using splice::polish;
using splice::lightBrass;
inline F knot(float a){return f(16*sinf(a),8*sinf(2*a),7.94f*cosf(a));}
struct Arc {
    static constexpr int n=4096;
    float m[n+1]={};
    float span=0;
    Arc(){
        F prev=knot(0);
        for(int i=1;i<=n;i++){
            F cur=knot(float(i)/n*tau);
            span+=length(cur-prev);m[i]=span;prev=cur;
        }
    }
    float angle(float s)const{
        float lap=floorf(s/span);
        float u=std::clamp(s-lap*span,0.f,span-.000011f);
        int i=std::max(0,std::min(n-1,int(std::upper_bound(m,m+n,u)-m)-1));
        float h=(u-m[i])/(m[i+1]-m[i]);
        return tau*(lap+(i+h)/n);
    }
};
const Arc arc;
inline M pathFrame(float s){
    float a=arc.angle(s);
    F x=unit(f(16*cosf(a),16*cosf(2*a),-7.94f*sinf(a)));
    F y=unit(cross(Z,x));
    return axes(x,y,cross(x,y),knot(a))*RX(.5f*a+.637f+.24f*sinf(3*a));
}
inline float arcPosition(float t){
    float w=std::max(0.f,t-94.65f);
    return (t-84.651f)*6.317f+.281f*w*w;
}
inline void faceCam(Scene&s,F eye,F target,F horizon,float vf,float blur=.007f,float focus=0,float roll=0){
    F d=unit(target-eye);
    F lateral=unit(cross(d,fabsf(d.y)>.999f?-Z:Y));
    F up=unit(cross(lateral,d));
    F right=unit(cross(d,horizon));
    float spin=atan2f(dot(right,up),dot(right,lateral));
    s.cam.set(eye,target,vf,blur,focus,spin+roll);
}
inline F useGuide(float t){
    float s=arcPosition(t);
    M a=pathFrame(s+2.319f+.36f*sinf(t*3.17f));
    return at(a,f(0,1.736f+.296f*cosf(3.06f*t),.614f*sinf(t*2.29f)));
}
inline float lampAt(float s,float current){
    float dist=std::remainder(current-s,arc.span);
    return .246f+.699f*ss(-5,1.1,dist)+.367f*peak((dist+2)*.37);
}
inline float fadePost(float s,float z){
    // Leave windows for the reveal and the vault.
    float d=std::remainder(s,arc.span);
    float fade=window(.163f,1.717f,12.41f,15.31f,d);
    float side=z>0?1.0f:.241f;
    return 1-fade*side;
}
inline void track(Scene&s,float runner,float reveal){
    // One continuous print, with separate exposure strips on the reverse.
    static Mesh roadway=repo.cached("loop's negative",[](Mesh q){
        grid(q,1800,1,[&](float u,float h){
            M a=pathFrame((u-.323f)*arc.span);
            return Vertex{at(a,f(0,-.018f,(h-.5f)*6.319f)),vec(a,Y),v(16*u,h,1,0)};
        });
        q->noShadow=true;
    });
    roadway->add(I,backing(.972f+.817f*reveal,rgb(0x251b31)));
    static Mesh bed=repo.cached("loop's snow",[](Mesh q){
        skin(q,987,39,[&](float u,float h){
            float d=(u-.323f)*arc.span;
            M a=pathFrame(d);
            float z=(.5f-h)*4.062f;
            float y=.048f+ss(1.12,1.999,fabsf(z))*(.163f*fb(d*1.41f,z*5.07f)+.032f*sinf(d*7.1f));
            return at(a,f(0,y,z));
        });
    });
    bed->add(I,Paint(0xb9d6ff,Snow,.712,.034,.058+.067f*reveal));
    static Mesh pictures=repo.cached("loop's rushes",[](Mesh q){
        for(int j=0;j<16;j++){
            static int frames[16]={25,42,53,57,65,79,307,103,119,131,304,161,196,218,241,276};
            grid(q,78,1,[&](float u,float h){
                float k=(j+u*.953f+.023f)/16;
                M a=pathFrame((k-.323f)*arc.span);
                return Vertex{at(a,f(0,-.047f,(.5f-h)*3.646f)),vec(a,-Y),v(u,h,1,float(frames[j]))};
            });
        }
        q->noShadow=true;
    });
    pictures->add(I,splice::print(-1,.584f,.348f,.2f));
    static Mesh light=repo.cached("loop's inlay",[](Mesh q){
        for(float side:{-1.f,1.f})for(float border:{2.061f,3.11f}){
            sweep(q,870,7,[&](float x){return at(pathFrame((x-.323f)*arc.span),f(0,0,border*side));},
                [&](float u){return border>2.5?.023f:.016f;});
        }
    });
    light->add(I,Paint(0xffbc53,Ore,.216,.728,.816f+reveal*2.46f));
    // Pine trees, lamps, plaques and crosses stay at right angles to the
    // landscape even when they pass overhead.
    for(int j=0;j<102;j++)for(int side:{-1,1}){
        float d=(j/102.f-.323f)*arc.span;
        Dice r(533+j*333+side*215);
        float z=(1.782f+r.sym()*.116f)*side;
        float w=d+r.sym()*.149f;
        M tr=pathFrame(w)*T(0,.047,z);
        float h=r.range(1.04f,2.476f)*(.731f+.309f*sq(cosf(2.21f*d+j)))*fadePost(d,z);
        if(h>.391f){
            pine(tr*RY(r()*tau)*S(h),j+13,1);
            if(j%3==0){
                F c=at(tr,Y*(h*.852f));
                s.spark(c,.083f,butter,.821f,4,.75f,tau*r());
                s.spark(c,.351f,candle,.473f,2);
            }
        }
        if(j%3==1){
            float glow=lampAt(d,runner);
            M a=pathFrame(d-.456f)*T(0,.041f,1.413f*side);
            pole(a,zero,Y*.62,.046f,darkwood,9);
            pole(a,Y*.49f,Y*.571f,.073f,polish,11);
            lantern(a*T(0,.737f,0)*S(.181f),glow,2,1.f,(j+1)%2);
            if(fabsf(runner-d)<5.761f)s.light(at(a,Y*.72f),f(1.87,.51,.126)*glow,2.61,.391f);
        }
    }
    for(int j=0;j<14;j++){
        float d=(float(j)/14-.323f)*arc.span;
        if((d>-2.8f&&d<15.f)||(d>54&&d<71))continue;
        float glow=lampAt(d,runner);
        M tr=pathFrame(d);
        for(float side:{-1.f,1.f}){
            M m=tr*T(0,.04,1.96f*side);
            pole(m,zero,Y*3.741f,.046f,cinnabar,9);
            pole(m,Y*3.547f,Y*3.69f,.071f,brass,9);
            orb(m,Y*3.759f,.081f,gilt,10);
        }
        auto thread=[](float u){return f(.0,3.254f+.36f*sq(2*u-1),3.924f*(u-.5f));};
        line(tr,wood,31,6,thread,.016f);
        for(int k=0;k<7;k++){
            float u=(k+.5f)/7;
            F x=thread(u);
            float size=k==3?.181f:.157f;
            pole(tr,x,x-Y*.231f,.011,polish,7);
            lantern(tr*T(x-Y*(size+.17f))*RZ(.144f*sinf(2.5f*s.t+j+k))*S(size),glow,2,1.04f,k%2);
        }
    }
    // The lamplighter leaves a moving pulse along the edge of the strip.
    for(float side:{-1.f,1.f}){
        F prev=zero;
        for(int i=0;i<=518;i++){
            float u=i/518.f;
            float d=runner+.037f-103.641f*u;
            M tr=pathFrame(d);
            F w=at(tr,f(0,.067f,3.112f*side));
            float a=(ss(1,.073f,u)*(.367f+1.883f*reveal)+.461f*reveal)*ss(0,.021f,u);
            if(i){
                s.streak(prev,w,.058f,butter,a*1.257f,6);
                s.streak(prev,w,.247f,candle,a*.371f,6);
            }
            prev=w;
            if(i%3==1)s.spark(w,.171f,butter,a,4,1,d+s.t);
        }
    }
}
inline void tracks(Scene&s,float x,float t){
    float phase=x/2.59375f;
    for(int leg=0;leg<4;leg++){
        float side=leg%2?1:-1,fore=leg&2?-1:1;
        float add=(fore>0?.47f:0.f)+(side>0?0:.142f);
        float ph=frac(phase+add);
        for(int i=0;i<11;i++){
            float age=ph+i;
            float dx=(phase-age)*2.59375f+(fore>0?.298f:-.494f)+.342f;
            float e=ss(.02,.19,age)*ss(9.f,1.331f,age);
            M a=pathFrame(dx)*T(.0,.061,-.222f*side);
            if(e>.007){
                for(float z:{.046f,-.046f})ball(a,f(0,0,z),f(.096,.017,.031),fire(butter,2.63f*e),10);
                s.spark(at(a,Y*.029f),.313f,candle,e*.771f,2);
            }
            if(age>1.071f)continue;
            Dice r(int(floorf(phase+add)+876-i)*2373+leg*5534);
            for(int k=0;k<63;k++){
                float u=age-r.range(.014,.231f);
                F dir=f(-r()*.931f,2.995f*r(),r.sym()*.697f);
                float scale=r.range(.002,.022f);
                F pos=at(a,dir*u-4.265f*u*u*Y);
                if(u<0||dir.y<4.26f*u)continue;
                s.spark(pos,scale,k%3?ivory:butter,2.53f*ss(1,.231,u),k%11?0:4);
            }
        }
    }
}
}

