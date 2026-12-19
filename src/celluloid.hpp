#pragma once
#include "negative.hpp"

// The strip is a pair of ruled surfaces. Positive longitudinal distance
// is the order of the frames; the second axis points to the upper edge.
// Perforations are true holes. A matching curve is used as the walking rig.
namespace splice {
constexpr float pitch=6.24f,ht=5.4f, aperture=6.f, imageH=3.375f;
const Paint dark(0x180f15,Ore,.39,.15), polish(0xd9a258,Ore,.223,.87,.076);
const Paint lightBrass(0xffc365,Ore,.272,.787,.325), copper(0xa3512f,Ore,.293,.79,.059);
const Paint matte(f(0.f),VelvetBlack,1,0,0);
inline float hop(float t,float a,float b){float h=sat((t-a)/(b-a));return 4*h*(1-h);}
inline Paint print(float slot=-1,float lum=1,float gray=.046,float wear=.12,F tint=white){
    return Paint(tint,Celluloid,.292,.21,1,v(slot,lum,gray,wear));
}
inline Paint backing(float gain=.838f,F base=rgb(0x362427),float slots=12){
    return Paint(base,Sprocket,.284,.356,.118,v(slots,gain,0,0));
}
inline Mesh slide(){
    static Mesh shape=repo.cached("flat movie",[](Mesh m){
        grid(m,1,1,[](float u,float a){return Vertex{f(u-.5f,.5f-a,0),Z,v(u,a,1,0)};});
        m->noShadow=true;
    });
    return shape;
}
inline void still(M m,int idx,float w=6,float lum=1,float gray=.02,float wear=.04,F tint=white){
    slide()->add(m*S(w,w*.5625f,1),print(idx,lum,gray,wear,tint));
}
template<class G,class H>
inline void expose(Mesh m,Mesh backing,int seg,int cross,int id,G fn,H widthCut,bool blank=false,float shift=0,float h=0){
    auto build=[&](Mesh sheet,bool picture){
        grid(sheet,seg,cross,[&](float u,float a){
            float y=(.5f-a)*(picture?imageH:ht)+h;
            float x=(u-.5f)*(picture?aperture:pitch)+shift+widthCut(u,y);
            M base=fn(x);
            F point=at(base,f(0,y,picture?.015f:0.f));
            return Vertex{point,unit(vec(base,Z)),v(u,a,1,float(id))};
        });
    };
    build(backing,false);
    if(!blank)build(m,true);
}
template<class G>
inline void expose(Mesh m,Mesh s,int seg,int id,G fn,bool blank=false,float shift=0){
    expose(m,s,seg,1,id,fn,[](float,float){return 0.f;},blank,shift);
}
inline void auditorium(Scene &s,float strength=1){
    s.u.key=v(f(1.533,.896,.622),0);
    s.u.light=v(unit(f(-.38,.61,.53)),1);
    s.u.rimDir=v(unit(f(.363,.435,-.72)),0);
    s.u.rim=v(f(2.214,.87,.37),0);
    s.u.sky=v(f(.295,.491,.692),0);s.u.bounce=v(f(.224,.117,.096),0);
    s.u.haze=v(f(.027,.053,.083)*strength,.0083*strength);s.u.mist=v(0,.015,0,0);
    s.u.grade=v(1,1,1,.927);s.u.glow=v(.145,1.45,.014,0);
    s.u.mood=v(1,1.036,0,0);
    s.u.theater.x=1;
}
inline void motes(Scene &s,F area,float range=28,float alpha=1,int num=2100,int key=832){
    if(alpha<=.0001)return;
    Dice r(key);
    for(int i=0;i<num;i++){
        F pos=area+r.ball()*(range*powf(r(),.381f));
        float a=r()*tau;
        pos+=f(sinf(a+.46f*s.t),cosf(a+s.t*.47f),sinf(1.78f*a+s.t*.227f))*.613f;
        float d=length(s.cam.eye-pos);
        float z=range*.00091f*r.range(.22f,1.41f);
        float sun=alpha*sq(r())*ss(.414,2.9,d)*(.58f+.42f*cosf(s.t*r.range(.5,3.88)+a));
        F c=i%4==0?f(.6f,.797f,1.07f):f(1,.568,.224);
        s.spark(pos,z,c,sun*2.37f,0,1,0);
        if(i%7==2)s.spark(pos,z*5.4f,c,.42f*sun,2);
    }
}
// Brass clock drive. Each rib is modelled, including the slotted screw head,
// flange, turned rim, recessed openings and tangential teeth.
inline void wheel(M tr,float radius,float spin,int teeth=64,int ribs=8,int style=0){
    M a=tr*RZ(spin)*S(radius);
    auto bronzed=style==1?Paint(0x8a563d,Ore,.27,.835,.028):Paint(0x774335,Ore,.284,.819,.017);
    const Paint niello(0x222332,Ore,.27,.67,.061);
    auto c=style==2?copper:polish;
    for(float d:{-1.f,1.f}){
        M b=a*T(0,0,d*.043f);
        ring(b,.901,.029,bronzed,148,10);
        ring(b,.917,.0057,c,160,8);
        ring(b,.137,.017,c,85,8);
        ring(b,.114,.007,niello,64,8);
        ring(b,.084,.016,copper,64,9);
        if(!style)ring(b,.817,.0071,c,168,7);
    }
    ring(a,.946,.057,bronzed,184,12);
    ring(a,.235,.019,bronzed,84,9);
    pole(a,-Z*.084f,Z*.084f,.132,bronzed,54);
    pole(a,-Z*.226f,Z*.226f,.068,niello,44);
    for(int i=0;i<teeth;i++){
        M b=a*RZ(tau*i/teeth);
        box(b,Y*.997f,f(2.52f/teeth,.088,.079f),bronzed);
        box(b,Y*1.039f,f(2.39f/teeth,.005,.078f),c);
        if(i%2==0)ball(b,f(0,.916,.045),f(.009,.009,.01),c,8);
    }
    for(int i=0;i<ribs;i++){
        M b=a*RZ(i*tau/ribs);
        box(b,.492f*Y,f(.077,.803,.052),bronzed);
        box(b,f(0,.52,.029),f(.013,.726,.008),c);
        for(float d:{-1.f,1.f}){
            M h=b*T(0,.643,0)*RZ(.557f*d);
            box(h,.156f*Y,f(.023,.325,.043),bronzed);
            for(float y:{.197f,.791f}){
                pole(b,f(0,y,d*.026f),f(0,y,d*.047f),.021,c,10);
                box(b*T(0,y,.0476f*d)*RZ(.7f*y+i),zero,f(.005,.024,.002),niello);
            }
        }
    }
}
inline M ribbonFrame(int n,float x){
    auto pt=[&](float q){
        float a=q*.027f+.177f*n;
        // Flowing, off-centre helices and hanging loops outside the walkable set.
        if(n<4){
            float rr=25.37f+4.481f*n+2.51f*sinf(1.88f*a+n*.36f);
            float theta=a*1.249f+n*1.61f;
            return f(rr*sinf(theta)+6,3.21f+10.41f*cosf(theta*1.837f+n*1.51f)+6.26f*(n-1.5f),rr*cosf(theta)-2.27f);
        }
        float sign=n%2?-1:1;
        F o=f(-7+5.45f*n,sign*(11.f+4.87f*float(n-4)),1.5f*n-25);
        if(n==4)o=f(-9,2,-31);
        if(n==5)o=f(-25,15,12);
        float a0=q*.034f+n*.98f;
        return o+f(.471f*q,-8.5f*sinf(a0),-12.5f*cosf(a0*1.067f));
    };
    F dir=unit(pt(x+.025f)-pt(x-.025f)),up=unit(cross(Z,dir));
    if(n<4)up=unit(cross(dir,cross(Y,dir)));
    float twist=.633f*sinf(x*.047f+n*1.872f)+.581f*sinf(x*.103f);
    return axes(dir,up,cross(dir,up),pt(x))*RX(twist);
}
inline void archiveHall(Scene &s,float time,float amp=1,int flag=0){
    if(amp<=0)return;
    for(int n=0;n<10;n++){
        const int count=n<4?33:37;
        float scale=n<4?.783f+n*.197f:.776f;
        string key="hall footage "+std::to_string(n);
        // Cache both sides with independent geometry but identical UV rule.
        for(int h=0;h<2;h++){
            Mesh m=repo.cached(key+std::to_string(h),[=](Mesh a){
                Shape tmp{};
                for(int i=-count/2;i<=count/2;i++){
                    auto fn=[&](float x){return ribbonFrame(n,x*scale)*S(scale);};
                    int idx=(n*113+i*9+756)%282+7;
                    expose(h?a:&tmp,h?&tmp:a,12,idx,fn,false,pitch*i);
                }
                a->noShadow=true;
            });
            float j=ss(0.f,1.f,amp)*(.218f+.585f*sq(sinf(n*.682f+.24f*time)));
            M tr=T(0,1.27f*sinf(.242f*time+n*2.18f),0)*RY(.055f*sinf(time*.167f+1.12f*n));
            if(flag==2&&n<4)tr=T(3,0,0)*S(1.782f,1.13f,1.146f)*tr;
            if(flag==2&&n>=4)tr=T(0,n==5?9:(n%2?-6:5),-5)*tr;
            m->add(tr,h?print(-1,j*.641f,.391f,.563f,f(1,.938,.885)):backing(j*fabsf(sinf(n*2.14f))+.204f));
        }
    }
    if(flag==1)return;
    wheel(T(-14.81f,4.8f,-18.57f)*RY(.34),10.131f,time*.078f,96,11,1);
    wheel(T(-6.98f,-4.8f,-16.71f)*RY(.34),3.048f,-time*.259f,32,6,0);
    wheel(T(20.227f,10,-21.654f)*RY(-.673),13.832f,-time*.041f,120,10,2);
    wheel(T(33,-3.43f,-9.114f)*RY(-.673),6.831f,time*.083f,56,8,1);
    wheel(T(28,5,20.1)*RY(.82f),13.15f,time*.04f,128,10,1);
    wheel(T(6,5,29.32)*RY(-.36f),7.38f,-time*.083f,72,8,0);
    wheel(T(-15,-9.3,10)*RX(-.74f)*RY(1.82),9.771f,.076*time,102,10,2);
}
} // namespace

