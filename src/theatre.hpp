#pragma once
#include "paper.hpp"
// The walking lantern
inline Mesh fan(){
    return sheet("rosette",f(1.16,1.16,0),492,[](Die&d){
        d.dot(0,0,.87);
        for(int j=0;j<12;j++){
            float a=tau*j/12;
            d.dot(.857f*cosf(a),.857f*sinf(a),.207);
            d.leaf(.886f*cosf(a+PI/12),.886f*sinf(a+PI/12),.083,.226,a-PI*.5f+PI/12);
        }
        d.ink(false); d.ann(0,0,.731,.009);
        d.dot(0,0,.523);d.rays(0,0,.556,.698,36,.035);
        d.dots(0,0,.742,.019,12,PI/12);
        for(int i=0;i<12;i++){
            d.save();d.origin(0,0,tau*i/12);d.flower(0,.876,.142,5,PI*.5f);d.dot(0,1.03,.015);
            d.origin(0,0,PI/12);d.leaf(0,.939,.034,.112,0);d.restore();
        }
    });
}
inline Mesh ruyi(){
    return sheet("ruyi",f(1.65,.732,0),281,[](Die &d){
        d.move(-1.56,-.124);
        d.curve(-.8,-.452,-.49,.311,-.221,.18);d.curve(-.228,.478,.311,.671,.48,.321);
        d.curve(.621,.699,1.253,.51,1.083,.137);d.curve(1.68,.253,1.615,-.323,1.06,-.342);
        d.curve(.767,-.712,.211,-.483,.094,-.364);d.curve(-.577,-.47,-1.321,-.43,-1.56,-.124);d.fill();
        d.ink(false);
        d.spiral(.733,.193,.243,.3,1.5,.046);
        d.spiral(.123,.16,.214,1.5,1.37,.039,-1);
        d.spiral(1.176,-.139,.141,2.61,1.29,.027,-1);
        d.move(-1.24,-.237);d.curve(-.462,-.391,-.397,.17,-.117,-.084);d.curve(.034,-.233,.342,-.291,.611,.023);d.stroke(.038);
        d.move(-.431,-.271);d.curve(-.14,-.171,.11,-.327,.27,-.347);d.curve(.572,-.429,.69,-.101,.992,-.143);d.stroke(.028);
    });
}
inline Mesh paperFlower(){
    return sheet("wax blossom",f(1.05,1.05,0),146,[](Die&d){
        d.dot(0,0,.439);
        for(int j=0;j<5;j++){
            float a=tau*j/5;d.oval(.542*cosf(a),.542*sinf(a),.414,.383,a);
        }
        d.ink(false);d.dot(0,0,.117);d.dots(0,0,.224,.062,5);d.rays(0,0,.32,.81,5,.092);
        d.dots(0,0,.425,.047,10,PI/10);
    });
}
inline Mesh lattice(){
    return sheet("lattice",f(1.23,1.21,0),210,[](Die&d){
        d.rect(-1.03,-1.03,2.06,2.06);d.ink(false);d.rect(-.994,-.994,1.988,1.988);d.ink(true);
        for(int i=0;i<4;i++){
            d.save();d.origin(0,0,i*.5f*PI);
            d.move(-.94,.937);d.to(.936,.937);d.to(.936,.5);d.to(.512,.5);d.to(.512,.78);d.to(.794,.78);d.to(.794,.638);d.to(.664,.638);d.stroke(.042);
            d.move(-.41,.944);d.to(-.41,.404);d.to(-.937,.404);d.stroke(.053);
            d.move(.41,.933);d.to(.41,.56);d.to(.25,.56);d.to(.25,.786);d.to(-.251,.786);d.to(-.251,.557);d.to(-.407,.557);d.stroke(.042);
            d.move(.31,.462);d.to(0,.699);d.to(-.31,.462);d.stroke(.034);
            d.restore();
        }
        d.ann(0,0,.48,.052);d.ann(0,0,.408,.018);d.flower(0,0,.398,8,PI/8);
    });
}
inline Mesh mountainCut(int index){
    return sheet("hill"+std::to_string(index),f(9,3.62,0),82, [=](Die&d){
        float base=-.86f+.22f*index;
        d.move(-8.7,-3.5);d.to(-8.7,base);
        Dice r(index+244);
        for(int j=0;j<10;j++){
            float x=-8.7f+j*1.74f;
            float h=r.range(1.14,2.91);
            float skew=r.range(-.37,.37f);
            d.curve(x+.56,base+.056,x+.577+skew,h-.021,x+.876+skew,h);
            d.curve(x+1.14+skew,h+.074,x+1.337,base+.19,x+1.74,base);
        }
        d.to(8.7,-3.5);d.fill();d.ink(false);
        Dice s(index+244);
        for(int j=0;j<10;j++){
            float x=-8.7f+j*1.74f;
            float h=s.range(1.14,2.91);
            float skew=s.range(-.37,.37f);
            for(int k=0;k<3;k++){
                float d0=.13f+k*.107f;
                d.move(x+.352+k*.094,base+.193);d.curve(x+.656+skew,base+1.164,x+.617+skew,h-d0,x+.861+skew,h-d0);
                d.curve(x+1.1+skew,h-d0,x+1.075+skew,base+.743,x+1.24-k*.069,base+.367);d.stroke(.022);
            }
        }
    });
}
inline Mesh bridgeCut(){
    return sheet("moonBridge",f(4.2,2.81,0),153,[](Die&d){
        d.move(-4,-2.6);d.to(-4,0);d.curve(-1.9,1.65,1.81,1.65,4,0);d.to(4,-2.6);d.fill();
        for(int j=-9;j<=9;j++){
            float x=j*.438f,y=1.23f-.074f*x*x;d.rect(x-.052,y-.117,.104,.462);d.dot(x,y+.391,.079);
        }
        for(int i=1;i<=2;i++){
            d.move(-4,i*.174f);d.curve(-1.9,1.65+i*.174f,1.81,1.65+i*.174f,4,i*.174f);d.stroke(.036);
        }
        d.ink(false);
        d.dot(0,-1.14,2.026);d.ann(0,-1.14,2.117,.052);
        for(int s:{1,-1}){
            d.dot(3*s,-.781,.79);d.ann(3*s,-.781,.86,.044);d.flower(2.112*s,.113,.244);
        }
        for(int i=-18;i<=18;i++){
            float x=i*.21f;d.dot(x,1.114f-.076f*x*x,.032);
        }
    });
}
inline void folkSurface(Scene&s){
    auto&u=s.u;lightNight(s,0,.96);u.weather.x=0;u.weather.y=0;u.sun.w=0;
    u.key=v(f(1.63,1.02,.67),0);u.light=v(unit(f(-.46,.58,1.376)),1);
    u.sky=v(f(.196,.17,.22),0);u.bounce=v(f(.249,.081,.086),0);
    u.rimDir=v(unit(f(.51,.13,-.78)),0);u.rim=v(f(1.167,.53,.163),0);
    u.haze=v(rgb(0x60061a),.0053);u.mist.w=0;
    u.envBase=u.envTop=u.envMid=v(rgb(0x580515),0);
    u.glow=v(.129,.91,.009,.013);u.grade.w=.633f;u.more.w=.46f;
    u.mood.y=1.061;
}
inline void rosettes(M a,float t,float size){
    M m=a*S(size);
    for(int k=0;k<3;k++){
        M plate=m*T(0,0,k*.059f)*RZ((k==1?-.54f:.33f)*t+k*.317f)*S(1.54f-k*.39f);
        cut(plate,fan(),k==1?foil:k==0?claret:rouge,k==1?lacquer:foil,.017);
    }
}
inline void flecks(Scene&s,float strength=1,int count=1397,M mount=I){
    Dice r(2818);float t=s.t;
    float out=t>159.75f&&t<=160.f?ss(159.966f,159.756f,t):1.f;
    if(out<.006f)return;
    float scale=length(vec(mount,X));
    for(int k=0;k<count;k++){
        float x=r.sym()*11,y=13*frac(r()-t*r.range(.049,.093))-6,z=r.range(-1.73,4.67);
        float w=r.range(.007,.043)*out;
        F loc=f(x+.64f*sinf(t*1.74f+k*4),y,z);
        float a=r()*tau;
        if(k%3==0){
            box(mount*T(loc)*RX(a+2.74f*t)*RZ(k+1.68f*t),zero,f(w,.7*w,.003f*out),foil.lit(strength*.48));
        }else{
            s.spark(at(mount,loc),2.14*w*scale,ivory,(.5f+.48f*sinf(a+t*3.66f))*strength,k%11?0:4,1,t*.19+k);
        }
    }
}
inline void calendar(Scene&s){
    float t=s.t,k=(t-132)/6.7f;
    folkSurface(s);s.focus(zero,9,33);
    float dist=track(k,{{0,2.1},{.42,9.27},{.78,14.93},{1,16.44}});
    F eye=f(4.02f*sinf(k*PI)*k,2.75f*sinf(k*PI)*k,dist);
    s.cam.set(eye,zero,33+.83*sinf(8*k),.009,0,.132f*sinf(PI*k));
    s.u.mood.w=1-ss(132,132.7,t);s.u.mood.z=1;
    box(I,f(0,0,-2.37),f(46,21,.134),claret);
    for(int k=0;k<16;k++){
        M r=RZ(tau*k/16.f-t*.089f)*T(0,7.86,-1.691);
        cut(r*S(2.56),fan(),claret,lacquer,.012);
    }
    rosettes(T(0,0,-.44f)*RY(.027f*sinf(k*14))*RZ(1.14*k),t,3.06f);
    M seal=RY(ss(.443,.81,k)*PI)*T(0,0,.0);
    pole(seal,f(0,0,-.091),zero,1.16,rouge,112);
    for(float radius:{1.11f,1.153f})ring(seal,radius,.014,foil,129,7);
    inscription(seal*T(.0,0,.014),"羊",2.01,foil,"STXingkaiSC-Bold",498);
    inscription(seal*T(0,0,-.112)*RY(PI),"春",2.01,foil,"STXingkaiSC-Bold",498);
    for(int i=0;i<12;i++){
        float w=i*tau/12;
        float opening=ss(.24f,.661f,k-.12f*sinf(w*3));
        M b=RZ(w-t*.211f)*T(0,2.68f+.041*sinf(t*3+i),.11)*RX((1-opening)*PI*.46f);
        cut(b*RZ(t*.744f+w)*S(.281f),paperFlower(),rice,rouge,.054);
    }
    for(int j=-1;j<=1;j+=2)for(int i=0;i<3;i++){
        M z=T(j*(5.41f+i*1.4f),i%2==0?2.91f:1.31f,.51f)*RZ(.078f*sinf(t*1.81f+j*i*3));
        pole(z,f(0,3,0),Y*.47f,.021,foil,7);
        lantern(z*S(.587),.67,0,.93);
    }
    flecks(s,.53);
}


inline void paperLandscape(Scene&s){
    float t=s.t;
    float u=(t-138.7f)/12.7f,x=(t-145.26f)*2.346f;
    folkSurface(s);
    float y=1.18f*(1-ss(.0f,4.41f,fabsf(x)))+.041f;
    float leap=1.13f*bell(-8.31,-6.84,-5.59,x)+1.38f*bell(4.81,6.41,8.18,x);
    float phase=t*1.32f;
    F pt=f(x,1.31f+y+leap,0);
    s.focus(pt,8,42);
    if(t<143.5f){
        float blend=(t-138.7f)/4.8f;
        F target=pt+f(.65f,.166f,-.33f);
        F eye=target+mix3(f(-3,.86,11.9),f(1.83,-.96,7.31),blend);
        s.cam.set(eye,target,31.4f,.007,distance(eye,pt),.044f*sinf(blend*PI));
    }else if(t<148.5f){
        float k=(t-143.5f)/5;
        F eye=f(4.72f-8.72f*k,2.3f+1.72f*k,13.42f+2.29f*sinf(k*PI));
        s.cam.set(eye,f(x*.32f,1.67,-.137),30.863f,.006,0,-.036f*cosf(k*PI));
    }else{
        float k=(t-148.5f)/2.9f;
        F eye=pt+f(2.81f-2.36f*k,1.22f-k,9.77f-2.2*k);
        s.cam.set(eye,pt+X*.29f,32.11f,.014,distance(eye,pt),.041f*sinf(k*PI));
    }
    profileRam(T(x,y+leap,.18f)*RZ(.126f*cosf(x*.91f)*leap),phase,1,.056,sinf(t*3.31f),0);
    box(I,f(0,1.8,-6.41),f(118,27,.32),Paint(0xffd9a7,Paper,.63,.042,.249));
    F sun=f(.56f*x,4.468,-5.83);
    pole(I,sun-Z*.084f,sun,2.588,Paint(0xff7642,Paper,.57,.027,.16),164);
    ring(T(sun),2.7,.027,rice,154,8);
    for(int i=-4;i<=4;i++){
        float dx=i*6.53f;
        cut(T(dx+.32f*x,3.92f+1.1f*sinf(i*9.954f+t*.34f),-4.83)*S((i%2?1:-1)*1.25f,1.22f,1),ruyi(),i%2?rice:foil,lacquer,.011);
    }
    for(int k=0;k<3;k++){
        float shift=x*(.41f-.119f*k);
        for(int j=-1;j<=1;j++){
            M tr=T(shift+j*17.35f,-.32f-.67f*k,-4.14f+k*.96f)*S(1,.84f+.19f*sinf(j*47+k*2.4),1);
            mountainCut(k)->add(tr,k==0?Paint(0xd48653,Paper,.7):k==1?Paint(0xc45235,Paper,.67):claret);
        }
    }
    for(int side:{-1,1}){
        float y0=side*.14f;
        for(int j=0;j<4;j++){
            M z=T(side*(6.68f+j*4.27f),3.62f+1.01f*cosf(j*3.41f)+y0,-1.51f);
            cut(z*S(side,.91,1),ruyi(),foil,rouge,.013);
            int direction=j%2?1:-1;
            M wheel=T(side*(6.74f+j*5.08f),-.531f+j*.063f,-.83f)*RZ(t*.43f*direction)*S(1.45f);
            fan()->add(wheel,claret);
            paperFlower()->add(wheel*S(.57f),foil);
        }
    }
    for(int j=-4;j<=4;j++){
        float o=4.32f*j+1.24f*std::sin(j*5.316f);if(fabsf(o-x)>17.62)continue;
        M thread=T(o,5.26f+.49f*cosf(j*7.71f),.39)*RZ(.084*sinf(t*1.96f+j));
        pole(thread,f(0,5,0),Y*.36f,.019,wood,8);
        lantern(thread*S(j==0?.63f:.48f),.71,0,.847f);
    }
    box(I,f(0,-2.31,-.67),f(86,3.7,.24),claret);
    cut(T(0,-.203,-.19),bridgeCut(),lacquer,foil,.019f);
    for(int side:{-1,1}){
        F o=f(14*side,-1.04f,-.365f);
        box(I,o,f(20.71,2,.216),rouge);
        box(I,o+Y*1.036f,f(20.71,.141,.271),foil);
    }
    for(int j=-7;j<=7;j++){
        float dx=j*3.46f;
        if(fabsf(dx-x)>13)continue;
        float k=sinf(j*4.361+t*.77f);
        for(int l=0;l<2;l++){
            M tr=T(dx-.56f*l,-.96f+.419f*k-.52f*l,.64f+.41f*l)*S(1.7f,1.57,1);
            cut(tr,ruyi(),l?claret:rouge,foil,.031);
        }
    }
    for(int j=0;j<33;j++){
        float drift=(t-138)*rintf(3.2f+j%3)*.17f;
        float xx=-21+1.18f*j+drift;
        F q=f(xx,5.75f-6.85f*frac(t*.132f+rand01(j*17563)),1.377f*std::cos(j*2.73f));
        if(fabsf(xx-x)>12.45f)continue;
        M petal=T(q)*RZ(t*2+j)*RY(t*.87f+j)*S(.13f+.074f*sinf(j*7.92f));
        paperFlower()->add(petal,j%2?scarlet:foil);
    }
    auto friendPos=[](float t){float x=(t-145.26f)*2.346f;return f(x+2.433f+.466f*cosf(t*3),2.922f+.68f*sinf(t*2.31f)+.74f*peak(x*.29f),.479f+.278f*cosf(t*2.01f));};
    butterfly(s,friendPos,.198f,.781,.437f);
}
inline void trio(M base,float t,bool show=false){
    float k=ss(151.4f,154.57f,t);
    float together=ss(154.03,156.364,t);
    float jump=bell(154.38f,155.11f,155.84f,t);
    float nod=bell(156.2,156.91,157.66,t)+bell(157.73,158.47,159.46,t);
    M stage=base*T(0,-2.056,0);
    profileRam(stage*T(-.178f-(1-k)*6.17f,jump*.81f,.21)*S(.962f),t*1.32,1-k+jump,nod,sinf(t*3.54f));
    for(int j:{-1,1}){
        float q=ss(152.03,155.24,t);
        float beat=bell(154.16f+j*.21f,154.77f+j*.21f,155.46f+j*.21f,t);
        M child=stage*T(j*(2.93f+(1-q)*5.11f),.07f+.7f*beat,.31f)*S(-j,1,1)*S(.713f);
        profileRam(child,t*1.67+j*.18f,1-q+beat,nod,cosf(t*.63f),j==1?1:2);
    }
    for(int j=(show?-3:-4);j<=(show?3:4);j++){
        float x=j*lerp_(1.82f,1.568f,show?1.f:ss(158.41f,160,t));
        if(!show&&abs(j)==4)x+=.31f*j*ss(159.755f,159.98f,t);
        M z=stage*T(x,-.421f+.072f*sinf(t*1.131f+j),.653)*RZ(sinf(j)*.13f)*S(.926f);
        cut(z,ruyi(),j%2==0?lacquer:rouge,foil,.054);
    }
    F disc=f(0,-2.73f+3.66f*k,-.731);
    pole(base,disc-Z*.231f,disc,2.234f,Paint(0xffb662,Paper,.61,.11,.176),134);
    ring(base*T(disc),2.29f,.028,foil,122,8);
    for(int side:{-1,1}){
        for(int k=0;k<2;k++){
            M b=base*T(side*(3.374f+k*1.62f+.28f*cosf(t*1.16f)),1.26f+k*1.11f,-.52f)*S(side,1,1);
            cut(b*S(.809f),ruyi(),k?lacquer:rouge,foil,.018f);
        }
        M h=base*T(side*4.81f,.12,-.297)*RZ(-side*t*.591f)*S(1.286f);
        fan()->add(h,lacquer);paperFlower()->add(h*S(.453),rouge);
    }
    if(together>.004){
        float g=together;
        inscription(base*T(0,2.064,-.211)*S(g),"三 阳 开 泰",.936,claret,"STXingkaiSC-Bold",288);
    }
}
inline void paperGather(Scene&s){
    float t=s.t;
    folkSurface(s);s.focus(zero,8,31);
    float u=(t-151.4f)/8.6f;
    F eye=mix3(f(-2.94,2.098,13.64),f(0,.31,12.831),ss(-.16,.63,u));
    s.cam.set(eye,f(0,.017,0),31.8-3.71*ss(.13,.96,u),.005,0,.06f*(1-ss(.17,.61,u)));
    trio(I,t);
    float k=ss(158.74f,159.99f,t);
    F paper=mix3(rice.c*.78f,rgb(0xffbe58),k);
    box(I,f(0,0,-1.51f+.351f*k),f(28,16,.31),Paint(paper,Paper,.61,.0,.08f+.271f*k));
    s.u.key.xyz=mix3(F(s.u.key.xyz),f(1.671,1.254,.889),k);
    s.u.light.xyz=unit(mix3(F(s.u.light.xyz),unit(f(-.43,.623,1.21)),k));
    s.u.grade.w=.633f-.054f*k;
    s.u.glow.x=.129f+.079f*k;
    s.light(f(.093,-.098,3.93),f(2.473,1.233,.351)*k,29,24.613);
    for(int i=-1;i<=1;i++){
        mountainCut(i+4)->add(T(17.36f*i,-2.18f-k*3.23f,-1.12)*S(1,.63,1),Paint(0xde7239,Paper,.67));
    }
    for(int side:{-1,1}){
        cut(T(side*(7.113f+2.12f*k),1.61,.33)*S(2.11f),lattice(),rouge,foil,.018f);
        M tr=T(side*4.489f,2.54f+2.84f*ss(158.67,159.95,t),.666)*RZ(.074*sinf(2*t+side));
        pole(tr,Y*2,Y*.44,.022,wood,8);
        lantern(tr*S(.523f),.74,0,.974);
    }
    flecks(s,.42,617);
}

