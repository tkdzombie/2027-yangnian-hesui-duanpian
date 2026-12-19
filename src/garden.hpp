#pragma once
#include "lamb.hpp"
const F candle=f(1,.34,.061),butter=f(1,.66,.18),ivory=f(1,.90,.61);
const Paint powder(0xd0e5ff,Snow,.73),wood(0x542023,Cedar,.64),darkwood(0x30141e,Cedar,.78);
inline Paint fire(F color,float amount){return Paint(color,Fire,.5,0,amount);}
inline void lightNight(Scene& s,float dawn=0,float warmth=0){
    auto &u=s.u;
    u.envTop=v(mix3(rgb(0x050c25),rgb(0x396b95),dawn),0);
    u.envMid=v(mix3(rgb(0x0a254f),rgb(0xf09a70),dawn),0);
    u.envBase=v(mix3(rgb(0x172970),rgb(0xffcd7a),dawn),0);
    u.sun=v(unit(f(.39,.255,-1)),.10);
    u.moon=v(mix3(f(2.81,2.22,1.55),f(4.55,2.61,1.23),dawn),1);
    u.haze=v(mix3(rgb(0x14285d),rgb(0xed9668),dawn),.015);
    u.mist=v(-1,.061,.26,.42);
    u.light=v(unit(f(-.51,.69,.67)),1);
    u.key=v(mix3(f(.032,.087,.24),f(1.99,1.10,.61),sat(warmth+dawn)),0);
    u.sky=v(mix3(f(.011,.041,.118),f(.36,.40,.66),dawn),0);
    u.bounce=v(mix3(f(.009,.019,.055),f(.36,.19,.15),dawn),0);
    u.rimDir=v(unit(f(.41,.35,-.86)),0);
    u.rim=v(mix3(f(.33,.73,1.43),f(2.74,1.33,.61),dawn),0);
    u.glow=v(.215,1.32,.011,.015);
    u.grade.w=.68f+.10f*dawn;
    u.mood.y=1.052;
    u.weather=v(1.28*(1-dawn),.65f-.11f*dawn,0,.025);
}
inline void moonAt(Scene& s,float x,float y,float size){
    auto &cam=s.cam;F fwd=cam.forward(),right=cam.lateral(),up=cross(right,fwd);
    float k=tanf(.5f*cam.fov*rad);F dir=unit(fwd+k*(right*(x*2-1)*(16.f/9)+up*(1-2*y)));
    s.u.sun=v(dir,2*k*size);
}
inline void snowfall(Scene &s,F center,float width,float height,int count,float scale=1,float speed=1,float gold=0,float start=0){
    Dice r(991292);
    float t=s.t-start;
    F eye=s.cam.eye,dir=s.cam.forward();
    for(int i=0;i<count;i++){
        float x=r.sym()*width,z=r.sym()*width,a=r()*tau,freq=r.range(.46,1.27);
        float y=height*(frac(r()-speed*t*r.range(.21,.56)/height)-.23f);
        float size=scale*r.range(.002,.011);
        float alpha=r.range(.16,.85);
        bool warm=r()<gold;
        F pos=center+f(x+.34f*sinf(t*freq+a)+.11f*cosf(t*1.91f-a),y,z+.21f*cosf(t*.75f+a));
        float d=dot(pos-eye,dir);
        float defocus=s.cam.blur*fabsf(1.f-s.cam.focusDist()/std::max(.05f,d));
        float top=.84f+.16f*sinf(a+t*2);
        float vis=ss(.31f,1.41f,d)*ss(width*1.8f,width*.23f,d);
        if(vis<.001)continue;
        float radius=defocus*s.cam.fov*rad*d*.77f;
        float sz=sqrtf(size*size+radius*radius);
        alpha*=vis*size/std::max(size,sz)*top;
        if(warm){s.spark(pos,sz*1.3,candle*4,alpha*2,4,1,t*.45f+a);s.spark(pos,sz*3.9,candle,alpha*.38,0);}
        else s.spark(pos,sz,f(.57,.78,1.33),alpha,1);
    }
}
inline float snowY(float x,float z) {
    float k=ss(1.44f,6.f,sqrtf(x*x+z*z));
    return -.012f+k*((fb(x*.27f+39,z*.27f,5)-.5f)*2.14f+.27f*sinf(x+.15f*z)*sinf(z*.73f))+ss(4,12,-z)*.91f;
}
inline void ground(){
    static Mesh m=repo.cached("first snow",[](Mesh q){
        skin(q,192,160,[](float u,float w){
            float x=(u-.5f)*36,z=(.43f-w)*28;
            return f(x,snowY(x,z),z);
        });
    });m->add(I,powder);
}
inline Mesh alp(int i){
    return repo.cached("quartz"+std::to_string(i%15),[=](Mesh q){
        float seed=i%15;
        auto pos=[=](float u,float w){
            float a=u*tau;
            float j=std::clamp(1.f-w,0.f,1.f);
            float rad=powf(j,.52f+.14f*sinf(seed))*(1+.34f*sq(1-w));
            float rx=sinf(a),rz=cosf(a);
            float fr=fb(3*rx+seed*24+w,3*rz-3*w+seed);
            float range=1+.29f*sinf(3*a+seed+1.8f*w)+.12f*cosf(7*a+3*w)+.64f*(fr-.5f);
            float x=rx*rad*range+.39f*w*sinf(seed+1.2f*w);
            float z=rz*rad*range+.32f*w*cosf(seed);
            float y=w+rad*((fr-.5f)*.34f+.046f*sinf(6*w+sin(a)));
            return f(x,y,z);
        };
        skin(q,110,63,pos);
    });
}
inline void mountains(F origin,float base,float scale,float cut=0,bool gold=false,int count=56){
    Dice rng(38266);
    for(int j=0;j<count;j++){
        int layer=j%3;
        float a=(j/3+layer*.37f)*tau/std::max(1,count/3)+.038f*rng.sym();
        float ds=rng.range(38,49)+layer*32;
        float w=rng.range(7.1,13.4)+layer*4.1;
        float h=rng.range(7,22.2)+layer*8;
        h*=1.f-.51f*peak(fabsf(a-PI-.25f)/.38f);
        float phi=rng.sym()*PI;
        F here=origin+scale*(sph(a,0)*ds+Y*(base-h*.62f-layer*1.61f));
        if(dot(here-scene.cam.eye,scene.cam.forward())<-w*scale*1.6f)continue;
        M tr=T(here)*RY(phi)*S(w*scale,h*scale,w*scale*1.08f);
        F color=mix3(rgb(0x102438),rgb(0x21465d),layer*.33f);
        Paint c(color,Mountain,.76,0,0,v(.674f+cut,0,0,0));
        alp(j)->add(tr,c);
    }
}
// Each bough has a sloping upper crust and a scalloped lower edge.
inline Mesh pineBough(int index,bool top,bool coarse){
    return repo.cached("branch"+std::to_string(index%4)+std::to_string(top)+std::to_string(coarse),[&](Mesh q){
        float phi=index%4*1.75f;
        skin(q,coarse?16:56,coarse?6:14,[&](float u,float t){
            float a=tau*u;
            float wave=.8f+.119f*sinf(5*a+phi)+.051f*cosf(8*a+phi)+.032f*sinf(16*a+2.6f*phi);
            float b=.031f*sinf(a*8+phi)+.071f*cosf(a*4+2*phi);
            float v=std::clamp(t,.0f,1.f);
            float x=top?ss(.02,1,v):ss(.27,1,v);
            float r=powf(std::max(.00002f,1-x),.82f)*(top?.96f:1);
            if(top)r*=.93f+.07f*ss(.0,.15,v);else r*=.14f+.86f*ss(.0,.27,v);
            float y=.57f*x+.26f*x*x-(.05f+b)*r;
            y+=top?.063f+.05f*ss(.01,.28,v):-.114f*ss(.32,.0,v);
            return sph(a,0)*wave*r+Y*y;
        });
    });
}
inline void pine(M tr,int seed=0,int lod=0,bool icy=true){
    if(!lod)pole(tr,f(0,-.06,0),f(0,.94,0),.037f,darkwood,10);
    int n=lod?6:9;
    for(int i=0;i<n;i++){
        float t=float(i)/(n-1);float r=.293f-.223f*t,y=.131f+t*.734f;
        M a=tr*T(.036f*t*t,y,0)*RY(1.824f*i+seed)*S(r,r*(.94f+.9f*t*t),r);
        pineBough(i,false,lod)->add(a,Paint(0x0b3035,Cedar,.73));
        if(icy)pineBough(i,true,lod)->add(a,powder.tone(.89f));
    }
}
inline void pineGrove(){
    Dice r(309581);
    for(int i=0;i<106;i++){
        float x=r.sym()*21,z=r.range(-14.5,-1.2),s=r.range(1.23,4.76),a=r.sym()*PI;
        float keep=1-ss(0,4.9,fabsf(x+1));
        if(fabsf(x)<4.2&&z>-6.55)continue;
        if(x<3.4&&x>-.3f&&z<-7)s*=.44f;
        if(length(f(x,0,z)-scene.cam.eye)>20&&i%4==0)continue;
        F pos=f(x,snowY(x,z)-.33,z);
        pine(T(pos)*RY(a)*S(s),i,fabsf(x)>7||z<-6.93);
    }
    for(int i=0;i<89;i++){
        float x=r.sym()*12,z=r.range(-8,3),s=r.range(.06,.76),a=r.sym()*PI;
        if(x*x+z*z<5)continue;
        F pos=f(x,snowY(x,z)-.19*s,z);
        M tr=T(pos)*RY(a)*S(s,s*r.range(.34,.94),s*r.range(.84,1.25));
        ball(tr,zero,f(1,.72,1),Paint(0x233747,Mountain,.72),16);
        ball(tr,Y*.36f,f(.97,.57,.95),powder,20);
    }
}
// Stylised plum blossoms, a five-lobed cup plus stamens. Opening angle is animated.
inline Mesh petalMesh(bool detailed){
    return repo.cached(detailed?"petal-m":"petal-s",[&](Mesh a){
        skin(a,detailed?28:9,detailed?16:6,[](float u,float w){
            float k=u*tau;
            float span=powf(std::max(.0001f,sinf(PI*w)),.54f)*(.36f+.24f*w);
            float x=sinf(k)*span;
            float y=w-.075f*peak(6*x)*ss(.83,1,w);
            float z=.28f*w*w+.38f*x*x+.049f*span*cosf(k)+.075f*sinf(x*6)*w*w+.018f*cosf(x*17)*w;
            return f(x,y,z);
        });
    });
}
inline void plum(M tr,float open,float variety,int level=1,float light=0){
    Paint petals(mix3(rgb(0xeb183d),rgb(0xffb299),variety),Blossom,.58,.022,.12f+.35f*light);
    if(open<.20f){float r=1-ss(.03,.20,open);ball(tr,f(0,0,.31),f(.392,.392,.534)*r,petals,level?10:26);if(open<.02f)return;tr=tr*S(ss(.02,.135,open));}
    float a=.071f+(1-open)*1.29f;
    for(int i=0;i<5;i++){
        M mat=tr*RZ(tau*i/5.f)*T(0,.128,0)*RX(a+.121f*sinf(i*1.67f+variety))*RY(.159f);
        petalMesh(!level)->add(mat,petals.tone(1+.088f*sinf(i*2.14)));
    }
    ball(tr,f(0,0,.19),f(.244,.244,.131),Paint(0xffad33,Ore,.41,.29,.46+light*.82),level?10:22);
    if(!level){
        for(int i=0;i<19;i++){
            float a=i*2.39996,t=sqrtf((i+.44f)/19);F n=f(cosf(a),sinf(a),0);
            F e=n*(.349f*t)+Z*(.51f-.07f*t+.051f*cosf(i*3.73f));
            pole(tr,n*.072f+Z*.186f,e,.0093f,Paint(0xffc371,Silk,.49,0,.43),6);
            orb(tr,e,.034f,Paint(0xffcd54,Ore,.36,.31,.71+light),10);
        }
        ring(tr*T(0,0,.192),.224,.015,gilt,36,8);
    }
}
inline void petals(Scene &s,F center,int count,float spread,float height,float strength,float size=.05f,float time=-1){
    if(strength<.0001f)return;
    Dice r(19667);float t=time<0?s.t:time;
    for(int i=0;i<count;i++){
        float rate=r.range(.5,1.38),a=r()*tau,age=frac(t*rate*.126f+r());
        float x=(r.sym()*.89f+age*.71f-.28f)*spread,y=(1-age)*height,z=r.sym()*spread;
        F pos=center+f(x+.47f*cosf(age*16+a),y+.21f*sinf(t*rate*2+a),z+.6f*sinf(age*8+a));
        float sz=size*r.range(.52,1.37)*strength*window(0,.08,.94,1,age);
        float phase=r.sym()*PI;
        if(sz<.00001f)continue;
        M tr=T(pos)*RY(t*rate+phase)*RX(t*2.41f+a)*RZ(a+t)*S(sz);
        petalMesh(false)->add(tr,Paint(mix3(rgb(0xea1b42),rgb(0xff9991),a/tau),Blossom,.54,0,.29));
    }
}


// One shape language for the hanging lights on the ridge, the bridge and the roofs.
inline void tassel(M t,float len,Paint dye,float sway=0,int lod=0){
    M m=t*RZ(sway)*S(len);
    pole(m,zero,-Y*.31f,.024f,gilt,8);
    orb(m,-Y*.23f,.088f,dye,12);
    orb(m,-Y*.32f,.061f,gilt,10);
    if(!lod){
        for(int i=0;i<13;i++){
            float a=i*2.39996f;F d=sph(a,0)*sqrtf((i+.5f)/13.f);
            pole(m,-Y*.34f+d*.025f,-Y*(1-.037f*sinf(i*3.7f))+d*.094f,.016,dye,6);
        }
    }else pole(m,-Y*.34f,-Y,.054f,dye,7);
}
inline void lantern(M a,float lit=1,int level=1,float shape=.875f,int pattern=0){
    float tim=scene.t;
    Paint red(mix3(rgb(0x891629),rgb(0xfa2c09),sat(lit)),Paper,.51,.016,.062f+lit*1.86f,v(18,1,2,0));
    if(pattern==1)red.c=mix3(rgb(0x551c1d),rgb(0xff8629),sat(lit));
    if(pattern==2)red.c=mix3(rgb(0x154654),rgb(0x27bdad),sat(lit));
    Paint trim=brass.lit(.07+lit*.41);
    M q=a*S(1,shape,1);
    auto body=pot("lamp"+std::to_string(level),level>1?20:54,level>1?10:24,[](float w){float y=w*2-1;return p(.375f+.625f*powf(std::max(.0f,1-y*y),.724f),y);});
    body->add(q,red);
    for(int i:{-1,1}){
        float y=i;
        pole(q,f(0,.976*y,0),f(0,1.145*y,0),.391f,trim,level>1?12:32);
        if(level<=1){
            ring(q*T(0,y*.96,0)*RX(PI*.5),.472f,.039f,trim,32,8);
            ring(q*T(0,y*.85,0)*RX(PI*.5),.627f,.013f,trim,32,7);
            ring(q*T(0,y*1.145,0)*RX(PI*.5),.40f,.031f,trim,32,7);
        }
    }
    if(!level){
        static Mesh ribs=repo.cached("lantern wire",[](Mesh m){
            for(int k=0;k<18;k++){
                float a=tau*(k+.25)/18;
                sweep(m,18,6,[=](float u){float y=1.933f*(u-.5f);float r=.375f+.625f*powf(std::max(.0f,1-y*y),.724f);return sph(a,0)*(r+.001f)+Y*y;},[](float){return .009f;});
            }
        });ribs->add(q,Paint(0xed8130,Ore,.45,.43,.15+.32*lit));
    }
    float size=length(vec(a,X));F o=at(a);
    if(level<2)tassel(a*T(0,-shape*1.094,0),1.25,Paint(0xf21d16,Silk,.42,0,.04+lit*.15),.085f*sinf(tim*2.5f+o.y+o.x),level);
    if(lit>.018f){
        scene.spark(o,4.6f*size,candle,.56f*lit,2);
        if(level==0)scene.light(o,f(4.83,1.10,.26)*lit,size*6.8f,size*size*1.93f);
    }
}
struct TwigBloom {M frame;F pt;float shade,timing;};
struct OldPlum {
    Mesh main,cap,tiny;vector<TwigBloom> blossoms;
    Dice r{49938};
    OldPlum(){
        main=repo.get();cap=repo.get();tiny=repo.get();
        // Leave the centre of the canopy open so the moon can shine through.
        bough(f(0,-.44,0),f(.13,.8,0),f(-1.14,1.62,-.16),f(-.08,2.9,-.27),.312,.147,0);
        bough(f(-.08,2.89,-.27),f(1.29,4.57,-.23),f(1.81,3.85,.21),f(2.56,4.97,.05),.158,.038,3);
        bough(f(-.36,2.43,-.16),f(-.61,3.29,.126),f(-1.82,3.62,.29),f(-1.72,4.97,.04),.185,.038,3);
        bough(f(-.319,2.19,-.22),f(.65,3.04,-.18),f(2.63,2.37,.27),f(3.49,3.71,.11),.133,.027,3);
        bough(f(-.33,1.91,-.18),f(-1.02,2.84,0),f(-2.53,1.68,.71),f(-3.32,2.87,.93),.148,.025,3);
        bough(f(-.257,2.52,-.22),f(-.81,3.187,-1.29),f(-.67,3.91,-1.87),f(.47,4.44,-2.18),.17,.039,3);
        bough(f(-.26,2.32,0),f(.002,2.45,.19),f(.47,1.59,.39),f(1.08,2.14,.49),.057,.017,2);
        bough(f(-.324,1.33,0),f(-.73,.83,.38),f(-1.41,1.33,.26),f(-1.44,2.04,.21),.076,.018,2);
        for(int k=0;k<7;k++){
            F d=sph(k*tau/7+.28f*r.sym(),0);
            bough(f(0,.63,0),d*.16f+Y*.07f,d*.68f+Y*.18f,d*.82f-Y*.26f,.139,.06,0);
        }
    }
    void bough(F a,F b,F c,F d,float start,float end,int level){
        auto pt=[=](float t){return curve(a,b,c,d,t);};
        auto sz=[=](float t){return lerp_(start,end,t)*(.986f+.072f*sinf(15*t+4*b.x));};
        sweep(start>.031f?main:tiny,start>.031f?22:10,start>.031f?12:7,pt,sz);
        if(start>.031f){
            grid(main,12,8,[&](float u,float w){F dir=sph(tau*u,(w-.5f)*PI);return Vertex{a+dir*start,dir,v(u,w,1,0)};});
            grid(main,10,6,[&](float u,float w){F dir=sph(tau*u,(w-.5f)*PI);return Vertex{d+dir*end,dir,v(u,w,1,0)};});
        }
        if(start>.044f)sweep(cap,21,9,[&](float t){float s=.061f+.881f*t;return pt(s)+Y*sz(s)*.813f;},[&](float t){return sz(t)*.70f*powf(std::max(0.f,sinf(PI*t)),.4f);},.71,Z);
        if(level>0){
            int branches=level==3?6:(level==2?4:2);
            for(int k=0;k<branches;k++){
                float t=(k+r.range(.46,.956))/branches;
                F o=pt(t),dir=unit(pt(t+.01f)-pt(t-.01f));
                F right=unit(cross(dir,fabsf(dir.z)>.95?X:Z));
                float side=k%2?1:-1;
                F to=unit(.48f*dir+.34f*Y+side*right*r.range(.45,1.1)+Z*r.range(-.63,.57));
                float span=(.46f*level+.15f)*r.range(.54,1.15);
                F e=o+to*span;
                bough(o,o+(dir*.32f+to*.15f)*span,e-Y*(span*.29f)+r.ball()*.14f*span,e,.62f*sz(t),.34f*end,level-1);
            }
        }
        if(start<.06f) {
            int count=int(length(d-a)*7)+1;
            for(int k=0;k<count;k++){
                float t=(k+r.range(.41,.91))/count;
                F n=unit(r.ball()+f(0,.39,.49));
                float s=r.range(.034,.093);
                F loc=pt(t)+n*(sz(t)+s*.26f);
                M a=T(loc)*look(n)*RZ(r()*tau)*S(s);
                blossoms.push_back({a,loc,r.range(.0,.83),r.range(-.4,.6)});
            }
        }
    }
};
inline void plumTree(M tr,float stage,int lod=1,bool hasSnow=true,float emission=0){
    static OldPlum plumModel;
    auto &tree=plumModel;
    tree.main->add(tr,Paint(0x4a1f24,Cedar,.76));tree.tiny->add(tr,Paint(0x53232d,Cedar,.68));
    if(hasSnow)tree.cap->add(tr,powder);
    int index=0;
    F eye=scene.cam.eye;
    for(auto &it:tree.blossoms){
        index++;
        if(lod>=2&&index%3)continue;
        float dist=length(it.pt-f(1.1,1.6,.45));
        float time=stage-(.14f*dist+.16f*it.timing);
        float open=ss(.0,.245,time);
        float sh=.33f+.67f*open;
        M mat=tr*it.frame*S(sh);
        float sparkle=peak((time-.19f)*8)*ss(0,.02,stage);
        float l=emission*open+sparkle*1.22f;
        float nearD=length(at(mat)-eye);
        if(lod>=2||nearD>14||open<.07f){
            ball(mat,zero,f(.628,.676,.53),Paint(mix3(rgb(0xdf122a),rgb(0xff665c),it.shade),Paper,.57,.03,.18+.45*l),8);
        }else plum(mat,open,it.shade,lod==0&&nearD<1.6f?0:1,l);
        if(l>.006&&index%4==0)scene.spark(at(mat),.139f*length(vec(tr,X)),butter,l*1.91f,4,1,it.timing+scene.t*.44f);
    }
}
inline void windTag(M tr,float size,int i,float lit=0){
    float t=scene.t;
    M b=tr*RZ(.093*sinf(1.72*t+i*3.4)+.038f)*S(size);
    pole(b,zero,-Y*.71f,.009f,brass,7);
    orb(b,-Y*.56f,.052f,cinnabar,14);
    orb(b,-Y*.64f,.037f,gilt,14);
    b=b*T(0,-.697,0)*RY(.47f*sinf(t*.91f+i));
    box(b,f(0,-.23,0),f(.17,.465,.018),cinnabar.lit(lit*.32f));
    for(float k:{-1.f,1.f}){
        box(b,f(.066*k,-.23,.01),f(.007,.424,.005),gilt);
        box(b,f(0,-.23+.21*k,.01),f(.138,.008,.005),gilt);
    }
    huadian(b*T(0,-.228,.017)*S(.84),1,0);
    tassel(b*T(0,-.465,0),.24,cinnabar,-.184*sinf(2*t+i),1);
}

