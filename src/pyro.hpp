#pragma once
#include "festival.hpp"
#include "skyram.hpp"
// Simulate a shell, a main break and a delayed inner break. All the visible
// train particles follow the same slowed ballistic path as their parent star.
inline F glowOf(int hue){
    switch(hue%6){
        case 0:return f(1,.532,.122);
        case 1:return f(1,.047,.019);
        case 2:return f(.061,1,.752);
        case 3:return f(1,.114,.39);
        case 4:return f(.32,.456,1.0);
        default:return f(1,.827,.49);
    }
}
inline F centreOf(Burst b){return f(b.x,b.y,b.z);}
inline void ascend(Scene&s,Burst b,int id){
    float launch=ascentTime(b);
    float age=s.t-b.t;
    if(age< -launch||age>.971f)return;
    F o=centreOf(b);
    float r=b.r;
    auto curve=[=](float age){
        float u=sat(1.f+age/launch);
        F x=f(.62f*b.x,6.98f,b.z+2.81f);
        float q=1-sq(1-u);
        return mix3(x,o,u*.51f+q*.49f)+f(.174f*sinf(u*24),.18f*cosf(u*26),.141f*cosf(u*18))*(1-u);
    };
    Dice random(id+1163);
    F c=glowOf(b.hue);
    float strength=ss(-launch,-launch+.161f,age)*ss(.042,0,age);
    F pos=curve(age);
    s.spark(pos,r*.063f,ivory,strength*5,4,1,age*.51f);
    s.spark(pos,r*.131f,c,strength*.823f,2);
    F before=pos;
    for(int i=1;i<=82;i++){
        float w=i/82.f,a=age-w*.92f;
        F next=curve(a);
        float flux=ss(-launch,-launch+.091f,a)*ss(.0,-.033,a)*sq(1-w);
        s.streak(before,next,r*.0063f,butter,flux*3.3,6);
        s.streak(before,next,r*.0364f,c,flux*.391,6);
        before=next;
    }
    for(int i=0;i<713;i++){
        float w=random(),a=age-w*.98f;
        F here=curve(a)+random.ball()*(.068f+.473f*w);
        here.y-=.8f*w*w;
        float g=random.range(.32,3.51)*ss(-launch,-launch+.061f,a)*ss(.0,-.003,a)*sq(1-w);
        s.spark(here,random.range(.014,.098),butter,g,i%7?0:4,1,i+tanhf(age));
    }
}
inline void openShell(Scene&s,Burst b,int id){
    float a=s.t-b.t;
    bool willow=b.pattern==Willow,crown=b.pattern==Crown,ringed=b.pattern==Wheel;
    float duration=willow?3.931f:crown?3.021f:b.pattern==Salute?1.742f:2.329f;
    if(a<0||a>duration+.748f)return;
    F o=centreOf(b);float R=b.r;
    float w=a/duration;F main=glowOf(b.hue);
    float ignite=expf(-a*6.13f);
    F hot=mix3(main,ivory,.31f);
    s.spark(o,R*.703f,hot,1.27*ignite,2);
    s.spark(o,R*.41,ivory,3.631*ignite,4,1,id*.194f);
    s.spark(o,R*1.8,main,.46f*ignite,9,1,0);
    s.spark(o,R*.856f,main,.153f*ss(.82,.04,w),2);
    Dice r(10594+id*9871);
    for(int i=0;i<31;i++){
        float f0=r();
        F smoke=o+r.ball()*(.066f+.529f*f0)*(R*ss(.0,1.333,a))+Y*a*.39f+X*.239f*a;
        float density=.047f*window(.044,.261,.57,1.12,w)+.065f*ignite;
        s.spark(smoke,R*(.112f+.294f*w),mix3(main,f(.267,.226,.281),w),density,10,.873+.427f*r(),r()*tau+a*.051f,r());
    }
    int n=willow?369:crown?319:ringed?243:b.pattern==Plum?343:312;
    for(int j=0;j<n;j++){
        float q=(j+.5f)/n;
        float seed=r(),phase=r()*tau;
        F direction=r.ball();
        float speed=.82f+.18f*sqrtf(r());
        bool inner=j%5==0;
        float area=1;
        if(inner){speed*=r.range(.36,.59);direction=r.ball();}
        if(ringed&&!inner){
            float angle=tau*q;
            float z=(j%2?.6f:-.32f)*sinf(angle);
            direction=unit(f(cosf(angle),sinf(angle)+.094f*cosf(angle),z))+.018f*r.ball();
            speed=(j%2?.781f:1.033f)+.019f*r();
        }
        if(b.pattern==Plum&&!inner){
            float angle=tau*q;
            float leaf=powf(.5f+.5f*sinf(angle*5+.16f),.37f);
            direction=f(cosf(angle),sinf(angle),.23f*sinf(angle)-.178f*cosf(angle));
            speed=.337f+.732f*leaf+.041f*r.sym();
        }
        if(crown&&!inner){
            float angle=floorf(q*18)*tau/18;
            direction=unit(f(cosf(angle),sinf(angle),.221f*sinf(angle)*sinf(5*angle))+.061f*r.ball());
            speed=r.range(.709,1.081);
        }
        float delay=inner?.177f+.023f*seed:.019f*seed;
        float age=a-delay;
        float life=duration*r.range(.729f,1.061f)*(inner?.731f:1);
        float drag=(willow?.992f:1.278f)*r.range(.873f,1.127f);
        float fall=willow?.091f:.097f;
        if(willow&&!inner)direction.y=direction.y*.93f+.11f;
        float width=R*r.range(.00367,.00847);
        F color=inner?glowOf((b.hue+2+id%2)%6):main;
        color=mix3(color,ivory,r.range(.0,.132));
        int sparks=willow?42:crown?19:15;
        float tail=(willow?1.167f:.493f)*r.range(.687,1.17);
        Dice traces(id*104137+398*j+11);
        if(age<0||age>life+tail)continue;
        auto trajectory=[=](float sec){
            float k=(1-expf(-drag*sec))/(1-expf(-drag*duration*.73f));
            float force=fall*sec*sec;
            F point=o+R*(speed*direction*k+f(.018*sec*sec,-force,0));
            point+=R*.0173f*sec*f(sinf(phase+sec*3.43f),.27f*cosf(phase+sec*4.8f),cosf(sec*3.1f+phase));
            return point;
        };
        auto flick=[=](float time){return ss(.0,.027,time)*ss(life,life*.627f,time)*(.587f+.413f*sq(cosf(phase+time*(12+5*seed))));};
        float flux=ss(.0,.036,age)*ss(life,life*.693,age);
        F at=trajectory(age);
        if(flux>.001f){
            s.spark(at,width*1.53f,mix3(color,ivory,.243f),flux*(4.211f+4.62f*flick(age)),0);
            s.spark(at,width*6.17f,color,flux*.52f,2);
            if(j%11==0)s.spark(at,width*6.84f,color,flux*2.352*flick(age),4,1,phase+age*.53f);
        }
        F prev=at;
        for(int k=1;k<=sparks;k++){
            float p=float(k)/sparks,d=tail*p;
            float clk=age-d;
            if(clk<0)break;
            F point=trajectory(clk)+Y*(-R*.049f*d*d);
            float grain=traces.range(.19,1.54f);
            float luma=flick(clk)*sq(1-p)*grain;
            float thick=width*(.744f-.32f*p);
            if(luma>.002f){
                F flare=mix3(color,candle,.74f*p);
                s.streak(prev,point,thick,flare,luma*(willow?2.341f:3.76f),6);
                if(k%3==1)s.streak(prev,point,thick*4.21f,flare,luma*.351f,6);
                F dust=point+traces.ball()*(p+.113f)*width*2.f;
                s.spark(dust,width*traces.range(.72,1.41),mix3(flare,ivory,.33),luma*4.1f,0);
            }
            prev=point;
        }
        if((crown||b.pattern==Salute)&&j%4==1){
            float when=life*.459f;
            float dt=age-when;
            if(dt>0&&dt<1){
                F anchor=trajectory(when);
                float power=ss(.0,.036,dt)*ss(.92,.337,dt);
                s.spark(anchor,width*11,hot,power*.613,2);
                for(int l=0;l<21;l++){
                    F ray=traces.ball()*traces.range(.064,.187);
                    auto point=[=](float w){return anchor+R*(ray*(1-expf(-3.41f*w))-Y*.119f*w*w);};
                    F spark=point(dt);
                    s.streak(point(std::max(.0f,dt-.15f)),spark,width*.64f,hot,power*1.79f,3);
                    s.spark(spark,width,ivory,power*4.17f,0);
                }
            }
        }
    }
}

inline void brightYear(Scene&s,bool zodiac=false){
    float t=s.t;
    if(t<(zodiac?266.68f:269.39f))return;
    std::unique_ptr<outbreak::SkyRam> ram;
    if(zodiac&&t<274.427f){
        ram=std::make_unique<outbreak::SkyRam>(s);
        ram->build();
    }
    // A moving formation of lights, with positions integrated in world space.
    static Mask digits=inkMask("2027","BodoniSvtyTwoITCTT-Bold",.129,326);
    static vector<P> points;
    if(points.empty()){
        for(int j=0;j<digits.h;j+=2)for(int i=0;i<digits.w;i+=2){
            if(digits.data[j*digits.w+i]>117)
                points.push_back(p((i-digits.w*.5f)/digits.h,.5f-float(j)/digits.h));
        }
    }
    Dice r(32987);
    float width=36.61f;
    float size=width*digits.h/digits.w;
    float fly=ss(277.71f,280.241f,t);
    F middle=f(0,32.83,-27.617);
    M plane=T(middle)*RX(.415f);
    for(int i=0;i<26894;i++){
        P unitPos=points[i%points.size()];
        F dest=at(plane,f(unitPos.x*size,unitPos.y*size,.11f*r.sym()));
        float seed=r(),delay=r();
        float when=t-269.56f-.747f*delay-.83f*(.52f+dest.x/width);
        float ready=ss(0,2.431f+seed*.51f,when);
        float tail=ss(277.64f+seed*.691f,280.3f,t);
        float phase=r()*tau+(1-ready)*3.17f;
        F delta=F{cosf(phase),sinf(phase),r.sym()}*(.718f+5.763f*r());
        F from=f(dest.x*1.73f,5.764f+seed*4,-31.18+6.57f*cosf(phase));
        F pos=mix3(from,dest,ready)+delta*sinf(PI*ready)+r.ball()*.042f;
        pos+=tail*(delta*1.838f+f(2.61f*seed,-4.47f,12.318f*delay))+(dest-middle)*tail*.471f;
        float power=window(-.083,.74,9.3,10.2,when)*ss(1,.1f,tail)
            *(.351f+.649f*sq(cosf(seed*8.8f+t*(2.76f+delay*2.72f))));
        float light=r.range(.043f,.12f);
        F color=mix3(f(1,.219,.016),ivory,seed*.61f+(.5f+unitPos.y)*.331f);
        if(ram){
            int index=(i*22871u+171u)%ram->dust.size();
            auto k=ram->dust[index];
            float lift=t-(266.34f+.539f*seed+.261f*delay);
            float decant=(t-271.62f-.467f*seed-.179f*delay-.263f*(.5f+dest.x/width));
            float floatUp=ss(0,1.136f+.247f*delay,lift);
            float plot=ss(0,1.437f+.427f*delay,decant);
            float ignite=ss(.044,.491,lift);
            F firework=f(-13.714,26.29,-42.18)+delta*.611f;
            F star=k.point+k.norm*.053f;
            F rising=mix3(firework,star,floatUp)+delta*(.571f*sinf(floatUp*PI));
            F flow=delta+f(-6.847f,3.711f,1.177f)*sin(float(i)*.22f);
            pos=mix3(rising,pos,plot)+flow*sinf(PI*plot);
            float alive=ss(.01f,.271f,decant);
            float a=(.382f+.618f*sq(sinf(seed*48+delay*2.3f+t*(3.947f+8.21f*delay))));
            float nv=sat(dot(unit(s.cam.eye-k.point),k.norm));
            float shine=.227f+1.02f*sq(1-nv);
            F pearl=k.hue>1.8f&&k.hue<2.5f?f(1,.027,.004):mix3(f(1,.261,.021),ivory,.812f*delay);
            float gleam=k.energy*a*shine*(k.hue<.1f?.67f:.886f);
            color=mix3(pearl,color,plot);
            light*=lerp_(.659f,1.f,plot);
            power=lerp_(lerp_(a*.807f,gleam,floatUp)*ignite,lerp_(a*.829f,power,plot),alive);
            ready=lerp_(.474f,ready,plot);
            if(plot>0&&plot<1&&i%4==0){
                float prior=ss(0,1.437f+.427f*delay,decant-.029f);
                F old=mix3(rising,dest,prior)+flow*sinf(PI*prior);
                s.streak(old,pos,.022f,color,sinf(plot*PI)*power*.686f,3);
            }
        }
        s.spark(pos,light,color,power*(1.37f+3.287f*ready),0);
        if(i%17==0)s.spark(pos,light*4.636f,color,power*1.62f,4,1,t*1.3f+phase);
        if(i%11==0)s.spark(pos,light*3.818f,color,power*.513f,2);
    }
    // A thin comet circles the four digits.
    for(int j=0;j<2;j++){
        float g=zodiac?window(273.31,274.42,275.86,277.47,t):window(271.f,272.43,275.86,277.47,t);
        if(g<=0)continue;
        auto arc=[=](float time){
            float a=(time-273.12f)*1.31f+j*PI;
            return at(plane,f(22.416f*cosf(a),6.841f*sinf(a)+.86f*cosf(a*3),-7.61f*sinf(a)));
        };
        auto color=j?butter:f(1,.336,.084);
        wisp(arc(t),g,color);
        goldenTrail(arc,t,.988,.291,g,.87,true,color,1382,771+j);
        s.spark(arc(t),1.367,color,g*1.891f,4,1,.976f*t);
    }
}
inline void inHerEyes(Scene&s,Company&c){
    float t=s.t;
    for(int j=0;j<3;j++){
        float blink=eyelids(t,2.127f*j+.39f);
        float scale=j==0?1:j==1?.866:.781;
        F look=f(.016f*.762f*cosf(t*1.3f+j*.31f),.018f*.58f,0);
        for(float side:{-1.f,1.f}){
            M eye=c.cast[j].head*S(side,1,1)*T(.192,-.041,faceZ(.192,-.041)-.011)*RY(.377)
                *T(look.x*side,look.y,.003)*S(1.0,1-blink,.68);
            int id=0;
            for(auto b:displays){
                float w=t-b.t;
                id++;if(w<0||w>1.84)continue;
                float flux=window(.0,.14,1.07,1.84,w)*ss(.81,.31,blink);
                F center=f(side*b.x*.00121f,.021f*cosf(id*2.61f)-.017f,.035f);
                auto glass=[&](F point){
                    float theta=sq(point.x/.079f)+sq(point.y/.098f);
                    point.z=.014f+.049f*sqrtf(std::max(.001f,1-theta));
                    return at(eye,point);
                };
                F hue=glowOf(b.hue);
                for(int i=0;i<37;i++){
                    float a=tau*(i/37.f);
                    F d=f(cosf(a)*side,sinf(a),0);
                    float radius=(1-expf(-2.73f*w))*(.0132f+.0107f*rand01(i*379));
                    F end=center+d*radius-Y*sq(w)*.0063f;
                    F p0=glass(end-d*.0054f);
                    F p1=glass(end);
                    s.streak(p0,p1,.00131f*scale,hue,flux*2.38f,3);
                    s.spark(p1,.0026f*scale,hue,flux*2.187f,0);
                }
                s.spark(glass(center),.02f*scale,hue,.287f*flux,2);
            }
        }
    }
}
inline F firelight(float t){
    F spill=zero;
    for(auto b:displays){
        float w=t-b.t;
        float flux=window(-.067,.062,.13,1.61,w);
        spill+=glowOf(b.hue)*(b.r*.061f)*(.77f*flux+.367f*peak((w-.047f)*5));
    }
    return spill;
}
inline void gala(Scene&s,bool zodiac=false){
    if(zodiac)s.u.filmGate.w=1;
    float t=s.t;
    moonTown(s);
    F fill=firelight(t);
    s.u.sky.xyz+=fill*.216f;
    s.u.envTop=v(rgb(0x07071c)+fill*.011f,0);
    s.u.envMid=v(rgb(0x110e34)+fill*.039f,0);
    s.u.envBase=v(rgb(0x421339)+fill*.061f,0);
    s.u.haze=v(rgb(0x45192c)+fill*.054f,.00747);
    s.u.weather=v(.716,.19,0,.021);
    s.u.rim.xyz+=fill*1.311f;
    s.u.grade.w=.746f-.084f*sat(length(fill));
    s.u.glow=v(.23,1.31,.011,.046);
    s.u.sun=v(unit(f(-.494,.557,-1)),.049);
    int detail=2;
    s.u.ripples.w=0;
    if(t<257.67f){
        float k=(t-252)/5.67f;
        F eye=path(k,{{0,f(3.818,18.296,2.164)},{.42,f(-1.98,16.411,7.31)},{1,f(-5.781,16.283,13.77)}});
        F target=mix3(f(-1.719,19.36,-40.098),f(.214,35.184,-39.61),ss(-.182,.422,k));
        s.cam.set(eye,target,43.71f+5.58f*k,.00361f,0,-.028f*(1-k));
        s.focus(f(0,13,-11),22,93);
        s.u.ripples.w=1;
    }else if(t<262.47f){
        float k=(t-257.67f)/4.8f;
        F eye=path(k,{{0,f(8.62,25.46,1.934)},{.339,f(10.331,32.866,-8.453)},{.739,f(-4.91,38.79,-10.39)},{1,f(-11.875,37.611,-7.517)}});
        F o=path(k,{{0,f(-1.21,38.93,-36)},{.338,f(5.109,38.026,-28.932)},{.71,f(-.71,33.621,-30)},{1,f(4.461,32.671,-30.517)}});
        s.cam.set(eye,o,57.63f+10.391f*k,.00171,0,.266f*sinf(k*tau)-.074f);
        s.focus(f(0,6,-16),22,92);
        box(I,f(0,.691,-68.9),f(182,1.473,54),Paint(0x412035,Clay,.86));
        s.u.glow.x=.216f;s.u.sun.w=0;
    }else if(t<(zodiac?265.68f:266.47f)){
        float k=(t-262.47f)/(zodiac?3.21f:4.f);
        Company c;c.draw();
        F target=c.eye();
        F eye=mix3(at(c.cast[0].head,f(.147,.021,1.113)),f(-.219,5.26,2.268),ss(.041,.918,k));
        F face=mix3(at(c.cast[0].head,f(.16,-.041,.52)),target-Y*.038f,ss(.027,.72,k));
        s.cam.set(eye,face,21.4f+18.22f*ss(-.07,.87,k),.0121,distance(eye,face)-.029f,.051f*(1-k));
        s.focus(target,2.883,51);
        inHerEyes(s,c);detail=1;
        s.light(f(-.921,5.643,1.921),f(.551,.411,.328)+fill*2.431f,6,2.3);
        s.u.grade.w=.639f;
    }else if(zodiac&&t<268.32f){
        Company c;c.draw(0);
        float q=ss(265.681,268.317,t);
        float crane=ss(266.471f,268.771f,t);
        F eye=path(t,{{265.68,f(1.183,4.554,2.717)},{266.874,f(.284,5.554,4.114)},{268.344,f(-1.279,7.003,4.961)}});
        F aim=mix3(c.head()+Y*.18f,f(-13.737,33.747,-46.611),crane);
        s.cam.set(eye,aim,54.31f-9.762f*q,.0039f,length(eye-c.head())+41.f*ss(266.237,267.839,t),.071f-.108f*q);
        s.focus(f(0,4,0),7,58);detail=1;
    }else if(zodiac&&t<274.61f){
        F eye=path(t,{{268.32,f(1.831,14.33,5.943)},{269.68,f(5.126,19.05,4.311)},{270.816,f(7.371,24.77,7.881)},
            {271.939,f(8.894,25.199,12.22)},{273.8,f(.891,14.518,11.037)},{274.61,f(.203,14.79,11.192)}});
        auto ram=outbreak::mount(t);
        F digit=f(0,30.151,-28.731);
        F target=mix3(ram.origin+f(1.42f,.84,-.14),digit,ss(271.214f,273.853f,t));
        float vf=track(t,{{268.32,39.3},{269.71,37.6},{270.713,41.61},{271.286,45.72},{272.723,49.512},{274.61,43.31}});
        float k=(t-270.31f)/9.69f;
        float landing=ss(273.316f,274.506f,t);
        F stop=path(k,{{0,f(3.52,12.383,9.971)},{.417,f(.394,14.778,11.124)},{.688,f(-1.731,15.41,12.171)},{.817,f(-1.09,15.941,9.137)},{1,f(1.079,21.716,-2.32)}});
        eye=mix3(eye,stop,landing);
        vf=lerp_(vf,47.67f-5.362f*ss(.071,.378,k)+3.85f*ss(.58,.78,k),landing);
        s.cam.set(eye,target,vf,lerp_(.00376,.0024,landing),length(target-eye),lerp_(.071f*cosf(t*2.037f),.022f*cosf(k*PI),landing));
        s.focus(f(0,11-landing,-16),24-landing,93-11*landing);
        s.u.sun=v(unit(mix3(f(-.581,.747,-1),f(-.682,.727,-1),landing)),.043f-.0032f*landing);
        s.u.grade.w=.786f-.084f*landing;
        s.u.glow.x=.174f+.056f*landing;
    }else if(t<270.31f){
        Company c;c.draw(0);
        float k=(t-266.47f)/3.84f;
        F eye=path(k,{{0,f(1.87,4.417,2.329)},{.616,f(.15,4.826,3.474)},{1,f(-.082,6.177,3.731)}});
        F o=mix3(c.head()+Y*.271f,f(1.833,35.937,-39.621),ss(.177,1.57,k)*.61f);
        s.cam.set(eye,o,56.143f-7.23f*k,.003f,distance(eye,c.head())+19.41f*ss(.03,.734,k),.021);
        s.focus(f(0,4,0),7,58);detail=1;
    }else{
        float k=(t-270.31f)/9.69f;
        F eye=path(k,{{0,f(3.52,12.383,9.971)},{.417,f(.394,14.778,11.124)},{.688,f(-1.731,15.41,12.171)},{.817,f(-1.09,15.941,9.137)},{1,f(1.079,21.716,-2.32)}});
        F target=mix3(f(.0,30.151,-28.731),f(0,34,-27.38),ss(.61,1,k));
        s.cam.set(eye,target,47.67f-5.362f*ss(.071,.378,k)+3.85f*ss(.58,.78,k),.0024,0,.022f*cosf(k*PI));
        s.focus(f(0,10,-16),23,82);
        s.u.sun=v(unit(f(-.682,.727,-1)),.0398);
        s.u.grade.w=.702f;
        s.u.mood.z=.9761;s.u.mood.w=ss(279.02,280.01,t);
    }
    if(t<262.47f||t>=(zodiac?265.68f:266.47f)){
        int id=0;
        for(auto b:displays){
            if(zodiac&&!skyClearance(b)){id++;continue;}
            ascend(s,b,id);openShell(s,b,id++);
        }
        brightYear(s,zodiac);
    }
    paperSky(s,t<262.47f?.479f:1-ss(266.13f,271.04f,t)*.741f);
    walkingLantern(s,true);lanternTown(s,detail,true);banks(s,detail!=2,true);
    snowfall(s,f(0,9,0),24.163,23,4777,1.017,.791,.973);
}
