#pragma once
#include "percussion.hpp"
namespace orchestra {
struct Foley:Pit {
    using Pit::Pit;
    void wind(float t,float end,float power,float speed=1,float tilt=1){
        CL_EMITTER(Wind);
        float len=end-t;
        if(!mix.hear(t,len))return;
        for(float side:{-1.f,1.f}){
            Dice r(frames(t)+int(423+side*126));
            float phase=r();
            Low low(159*tilt),high(2361*tilt),gust(1.7f*speed),dc(43);
            Resonant howl(218*tilt,114),drifts(652*tilt,383),air(1254*tilt,541);
            float longFade=std::min(len*.43f,2.47f);
            mix.paint(t,len,.836f*side,power*.052f,.27,[&](int i,float w){
                float coeff=.71f+.171f*sine(phase+speed*w*.0671f)+.181f*sine(w*speed*.214f+.3f*phase);
                float x=r.sym();
                float g=std::clamp(132.f*gust(x),-.77f,.63f);
                float slide=1+.421f*coeff+.251f*g;
                if(i%155==0){
                    howl.tune(197*tilt*slide,116);
                    drifts.tune(521*tilt*slide,419);
                }
                float sound=(low(x)-dc(x))*4.117f+.133f*howl(x)+.127f*drifts(x)+.037f*air(x)+high(x)*.18f;
                return sound*(coeff+.25f*g)*gate(0,longFade,len-longFade,len,w);
            });
        }
    }
    void rush(float t,float duration,float strength,float pan0,float pan1,float frequency=1,float grit=.21){
        CL_EMITTER(Pass);
        float at=t-duration*.531f;
        if(!mix.hear(at,duration))return;
        Dice r(frames(t)+933);
        Low rumble(174*frequency),dc(45),near(3971);
        Resonant edge(861,492),air(1194,817),wide(783,134);
        Wave pressure;
        float q=r();
        mix.moving(at,duration,.167f*strength,.416f,[&](int i,float w){
            float u=w/duration;
            float fly=ease(.16,.886,u);
            float cross=1.159f-.574f*fly;
            float weight=.613f*gauss((u-.525f)*6.42f)+.387f*sq(sine(.5f*u));
            if(i%71==0){
                edge.tune(frequency*cross*(416+741*weight),frequency*(291+448*weight));
                air.tune(frequency*cross*(1681+953*weight),1632);
                wide.tune(frequency*cross*(218+437*weight),147);
            }
            float x=r.sym();
            float s=(rumble(x)-dc(x))*4.623f+edge(x)*.233f+wide(x)*.16f+air(x)*.131f*grit;
            s+=near(x)*grit*.7f*weight+.114f*pressure.step((85+32*weight)*cross*frequency*dt);
            float a=weight*(.861f+.124f*sine(q+w*5.17f)+.091f*sine(w*11.7f)) *gate(0,.12,.91,1,u);
            return place(blend(pan0,pan1,fly),a*s);
        });
    }
    void glitter(float t,float length,float gain,int n,float left,float right,int base=81,bool descending=false){
        CL_EMITTER(Spark);
        Dice r(frames(t)+1483);
        int set[]={0,2,4,7,9};
        for(int i=0;i<n;i++){
            float k=(i+r())/n;
            int rank=int(8*(descending?1-k:k)+3*r());
            float key=base+12*(rank/5)+set[rank%5]+.14f*r.sym();
            float pan=blend(left,right,k);
            float gain0=gain*r.between(.026f,.121f)*(.371f+.629f*sine(.47f*k));
            float len=r.between(.214f,1.513f);
            chime(t+length*k,key,gain0,pan+r.sym()*.171f,len,Glass,.986);
        }
    }
    void wing(float t,float duration,float power,float p,float q){
        CL_EMITTER(Moth);
        if(!mix.hear(t,duration))return;
        Low hiss(3981);
        Resonant rf(756,746),flutter(3466,2966);
        Dice r(frames(t)+1821);
        mix.moving(t,duration,power*.021f,.57,[&](int i,float w){
            float u=w/duration,flap=sq(sine((t+w)*3.056f+.065f*sine(.817f*w)));
            float x=r.sym();
            float y=.35f*rf(x)+.673f*hiss(x)+.076f*flutter(x);
            return place(blend(p,q,u),y*sq(flap)*gate(0,.23,.71,1,u));
        });
    }
    // A hoof stroke has a cushioned impact, a high edge and a cluster of breaking crystals.
    void steps(float t,float strength,float pan,bool snow,float speed=1){
        CL_EMITTER(Hoof);
        float duration=(snow?.287f:.236f)/speed;
        if(!mix.hear(t-.02,duration))return;
        Dice r(frames(t)+417);
        float tone=r.between(.81,1.231)*speed;
        Resonant body(tone*(snow?127:214),113),snap(tone*952,541),soft(2775,1876);
        Low thick(579),thin(4812);
        Wave knock;
        Partial tap[3];
        tap[0].setup(tone*431,0,.64,.027);tap[1].setup(tone*721,.316,.48,.018);tap[2].setup(tone*1343,.157,.21,.011);
        float drop=1,tick=1;
        float decay=expf(-dt*speed/.068f),click=expf(-dt*speed/.013f);
        mix.paint(t-.006f,duration,pan,strength*.213f,.161,[&](int i,float w){
            float x=r.sym(),q=w*speed;
            float grain=.33f+.67f*sq(sine(46.3f*w+.76f*sine(5.172f*w)));
            float sound=(1.739f*thick(x)+.381f*body(x)+.173f*knock.step(dt*tone*(96+68*drop)))*drop;
            float trans=snap(x)*.22f*tick;
            float grit=soft(x)*.136f+thin(x)*.827f;
            float noise=snow?grit*grain*.81f*ease(.016,.071,q)*drop:0;
            float block=snow?0:(tap[0].tick()+tap[1].tick()+tap[2].tick())*ease(0,.007f,q);
            drop*=decay;tick*=click;
            return (sound+noise+trans+block)*gate(.0,.004f,duration*.781f,duration,w);
        });
        if(snow){
            for(int k=0;k<13;k++){
                float offset=r.between(.003,.154)/speed;
                float freq=r.between(1643,6930),sub=r.between(.044,.137);
                float len=r.between(.003f,.013f);
                Dice pop(k+frames(t));
                Low filter(freq);
                mix.paint(t+offset,len,pan+.04f*r.sym(),strength*sub*ease(.214f,0,offset),.169f,[&](int,float w){
                    return filter(pop.sym())*gate(0,.00041f,.0006,len,w);
                });
            }
        }
    }
    void breathe(float t,float strength,float time,float pan){
        CL_EMITTER(Voice);
        if(!mix.hear(t,time))return;
        Dice r(frames(t)+561);
        Low warmth(1158),h(2668);
        Resonant exhale(783,319),nose(1943,742);
        mix.paint(t,time,pan,.016f*strength,.389,[&](int,float w){
            float n=r.sym(),u=w/time;
            float v=.63f*warmth(n)+.54f*h(n)+.37f*exhale(n)+.177f*nose(n);
            return v*arch(0,.296,1,u)*(.784+.216*sine(9.45f*w));
        });
    }
    void rustle(float t,float span,float strength,float pan){
        CL_EMITTER(Leaf);
        if(!mix.hear(t,span))return;
        Dice r(frames(t)+6061);
        Low a(461),b(7142);
        Resonant paper(2461,1148);
        mix.paint(t,span,pan,.043f*strength,.28,[&](int,float w){
            float x=r.sym();
            float flutter=.71f+.311f*sine(17.7f*w+.27f*sine(3.81f*w));
            float sound=b(x)-a(x)+.321f*paper(x);
            if(r()<.004f)sound*=2.42f;
            return sound*flutter*arch(0,span*.394f,span,w);
        });
    }
    void droplet(float t,float strength,float pan,float pitch=1342,float duration=.193){
        CL_EMITTER(Drop);
        if(!mix.hear(t,duration))return;
        Wave water,second;
        Dice r(frames(t)+1717);
        float env=1,fade=expf(-5.74f*dt/duration),v=r.between(.111,1.06);
        Resonant ring(pitch,561);
        mix.paint(t,duration,pan,strength*.133f,.683,[&](int,float w){
            float x=w/duration;
            float delta=dt*pitch*(1+.244f*ease(.0,.95,x)+.119f*v*ease(.0,.237,x));
            float sound=water.step(delta)+.238f*second.step(delta*2.076f)+.227f*ring(r.sym())*sq(env);
            env*=fade;return sound*env*gate(0,.0027f,duration*.637f,duration,w);
        });
    }
    void splash(float t,float strength,float pan,float duration=.87f,int count=47){
        CL_EMITTER(Drop);
        if(!mix.hear(t,duration+.417f))return;
        Dice r(frames(t)+6309);
        Low a(1017),b(6317),lower(147);
        Resonant hollow(516,337),hiss(3654,2712);
        mix.paint(t,duration,pan,strength*.19f,.483,[&](int,float w){
            float x=r.sym(),u=w/duration;
            float flow=.57f*hollow(x)+a(x)*.714f+.461f*lower(x);
            float spray=b(x)*.447f+hiss(x)*.17f;
            return gate(0,.016,0,1,u)*(flow*sq(1-u)+spray*(.581+.389*sine(4.27*u)));
        });
        for(int i=0;i<count;i++){
            float w=r(),gain=strength*r.between(.042f,.153f)*(1-.81f*w);
            float at=t+.006f+duration*w;
            float p=pan+r.sym()*.26f;
            float pitch=blend(374.f,3271.f,sq(r()));
            float len=r.between(.024f,.211f);
            droplet(at,gain,p,pitch,len);
        }
    }
    void stream(float t,float end,float strength){
        CL_EMITTER(Stream);
        if(!mix.hear(t,end-t))return;
        for(float p:{-.72f,.62f}){
            Dice r(frames(t)+uint32_t((p+1)*2816));
            Low bed(681),air(4967);
            Resonant water(1247,689),wash(271,214);
            mix.paint(t,end-t,p,.029f*strength,.418,[&](int,float w){
                float x=r.sym();
                float swell=.63f+.29f*sine(p*.384f+w*.341f)+.13f*sine(w*1.017f);
                float flow=bed(x)+.62f*air(x)+.131f*water(x)+.19f*wash(x);
                return flow*swell*gate(0,1.81f,end-t-2.3f,end-t,w);
            });
            for(float time=t+.7f;time<end-1.f;time+=r.between(.64,2.7)){
                splash(time,strength*r.between(.061,.21),p,r.between(.31,.89),13);
            }
        }
    }

    void boom(float t,float amount,float pan,float length,float bass){
        if(!mix.hear(t,length))return;
        Dice r(frames(t)+73);
        Resonant chest(bass,61),echo(bass*1.74f,116),roll(bass*.73f,43);
        Wave fundamental,top;
        Low small(2167),bright(5384),body(334),sub(90);
        float x0=1,a=expf(-dt/.032f),x1=1,b=expf(-dt/.177f);
        mix.paint(t,length,pan,.311f*amount,.768,[&](int,float w){
            float air=r.sym();
            float y=(small(air)*.81f+bright(air)*.41f+top.step(bass*4.31f*dt*(1+2.01f*x0))*.122f)*x0;
            y+=(.266f*fundamental.step(bass*dt*(.657f+.843f*x1))+.61f*body(air)+.636f*echo(air))*x1;
            y+=(.427f*chest(air)+.491f*roll(air)+sub(air)*1.81f)*sq(1-w/length)*(.71f+.29f*sq(sine(w*5.37f)));
            x0*=a;x1*=b;
            return y*gate(0,.00161f,length*.864f,length,w);
        });
    }
    void firework(Burst b,int id){
        CL_INDEXED(Pyrotechnic,id);
        float d=std::sqrt(sq(b.x)+sq(b.y-8.f)+sq(b.z+7.f));
        float lag=d/343.4f;
        float pan=std::clamp(b.x*.021f,-.786f,.786f);
        float strength=(.373f+.768f*sat(b.r/18.f))*(.741f+.219f*sat((70.f-d)/32.f));
        float when=b.t+lag;
        float span=ascentTime(b);
        if(!mix.hear(when-span,span+5.63f))return;
        Dice r(7162+751*id);
        float onset=when-span;
        // A narrow and gently sliding whistle precedes the report.
        if(b.t<262.47||b.t>=266.47){
            Wave w1,w2;
            Resonant hiss(2830,1684);
            float fc=r.between(673.f,1307.f);
            float vol=id%3==0?.079f:.041f;
            mix.moving(onset,span,vol*strength,.774f,[&](int,float w){
                float u=w/span;
                float k=gate(.0,.139,.74,.989,u);
                float phase=w*7.36f+.021f*sine(w*2.1f);
                float h=dt*fc*(.63f+.46f*ease(.0,.761,u)-.317f*u+.0047f*sine(phase));
                float tone=w1.step(h)*.22f+.093f*w2.step(h*2.003f);
                float air=hiss(r.sym())*.221f;
                return place(pan*(.624f+.376f*u),(tone+air)*k*(.66f+.28f*sine(u*.5f)));
            });
            boom(onset,.237f*strength,pan*.684f,.63,133);
        }
        strength*=b.t>262.47f&&b.t<266.47f?.293f:1.f;
        float len=b.r*.057f+1.017f;
        float f=123.6f-std::min(62.f,3.671f*b.r);
        boom(when,strength,pan,len,f);
        boom(when+r.between(.063,.163),strength*.324f,-.671f*pan,len*.843f,f*.792f);
        int crackles=b.pattern==Crown?89:b.pattern==Willow?133:b.pattern==Salute?82:39;
        for(int j=0;j<crackles;j++){
            float u=r(),offset=.074f+u*(b.pattern==Willow?2.76f:1.53f);
            float at=when+offset,wide=r.sym()*(.29f+.47f*u);
            float gain=r.between(.09f,.467f)*strength*sq(1-.411f*u);
            if(b.pattern==Crown&&u>.74f)gain*=1.31f;
            Low snap(r.between(1764,6219));
            Resonant pop(r.between(274,2541),761);
            float sec=r.between(.013,.084);
            float tone=1,fade=expf(-dt*5.6f/sec);
            Dice g(id*6113+j+731);
            mix.paint(at,sec,pan+wide,.237f*gain,.714,[&](int,float w){
                float x=g.sym();tone*=fade;
                return (snap(x)+.761f*pop(x))*tone*gate(0,.00049,sec*.765f,sec,w);
            });
        }
    }
    void race(){
        auto distance=[](double t){
            if(t<54)return (t-48)*4.83;
            if(t<58)return 28.98+(t-54)*1.23;
            if(t<69.5)return 33.9+(t-58)*5.32;
            double u=(t-69.5);return 95.08+5.32*u-1.6121212*u*u;
        };
        for(double t=48;t<71.1;t+=.0005){
            for(float offset:{0.f,.142f,.47f,.612f}){
                double now=distance(t)/2.59375+offset;
                double before=distance(t-.0005)/2.59375+offset;
                if(floor(now)==floor(before))continue;
                float w=gate(53.979,54.07,57.97,58.11,t);
                float pan=offset==.142f||offset==.612f?-.31f:.31f;
                float scale=offset==0||offset==.47f?.936f:.496f;
                steps(t,(.671f+.52f*w)*scale,pan,true,1.1f-.531f*w);
                if(offset==.47f){
                    float pitch=int(now)%2?88:93;
                    chime(t+.037f,pitch,.061f+.11f*w,pan*.581f,.671f+.517f*w,Chimes,.537f);
                }
            }
        }
    }
    void opening(){
        wind(.0,14.617,.651f,.614f,.761f);
        wind(12.1,51.33,.469f,.631f,1.112f);
        rush(2.26,3.537,.34,.86,-.46,1.23,.347);
        glitter(1.63,3.714,.571,27,.79,-.59,86);
        rush(6.562,1.941,.617,-.711,.413,.761,.731);
        glitter(6.818,4.794,.44,22,.66,-.73,81,true);
        wing(12.38,6.14,.72,.376,-.29);
        breathe(15.081,1.18,1.78,-.11);
        breathe(17.66,1.37,1.31,.194);
        wing(18.193,2.334,1.37,.49,.013);
        rustle(18.02,.714,.29,-.263);
        chime(19.817,93,.141,.126,1.321,Glass,.71);
        breathe(20.03,1.617,.421,.06);
        wing(20.91,2.94,1.17,-.016,.46);
        rustle(21.181,.611,.351,.127);
        steps(22.631,.73,.211,true,.83);
        steps(23.247,.663,-.231,true);
        jingle(23.517,81,.191,-.169);
        wing(24.017,5.331,1.06,-.27,.79);
        glitter(25.761,3.614,.266,17,.661,.12,86,true);
        rush(29.453,.71,.176,.51,-.17,2.116,.774);
        wing(29.374,2.227,1.393,.44,.016);
        rush(31.385,1.861,.614,.0,-.53,.761);
        glitter(31.31,1.467,.614,24,-.14,.77,81);
        rush(33.967,2.137,.47,-.571,.539,1.098,.39);
        for(int j=0;j<5;j++){
            rustle(34.537+j*.637,.473,.171+j*.041f,.467-.213*j);
            droplet(35.237+j*.694,.111,.357-.184*j,1351+137*j,.117);
        }
        glitter(36.521,2.31,.353,31,-.623,.291,86);
        rush(39.331,1.876,.57,.157,-.723,.849,.147);
        glitter(38.872,4.19,.639,42,-.867,.719,81);
        wing(42.176,4.811,.843,-.623,.73);
        rustle(44.63,.81,.317,-.32);
        steps(46.871,.81,-.43,true);
        steps(47.39,.81,.23,true);
        rush(47.873,1.178,.51,-.78,.616,1.761,.618);
    }
    void crossing(){
        race();
        wind(47.31,71.984,.91,1.38,1.49);
        wind(69.673,94.632,.87,.64,.69);
        wind(89.14,132.447,.766,1.473,.814);
        for(float t:{50.76f,53.61f,58.367f,60.983f,63.57f,65.127f,67.287f})rush(t,.677,.31,-.873,.864,1.457);
        glitter(54.482,3.176,.331,22,.06,-.619,86);
        rush(54.29,2.087,.397,-.442,.716,.791);
        rush(64.567,2.611,.49,.11,.73,.763);
        rush(70.223,1.791,.647,.071,-.63,1.351,.891);
        rustle(69.731,1.814,1.216,-.26);
        for(int i=0;i<11;i++)steps(69.678+.127*i,.713f-.046f*i,i%2?.31:-.17,true,.676);
        glitter(70.231,1.673,.524,16,.731,-.721,81,true);
        rush(73.967,3.221,.691,.761,-.717,.614,.117);
        breathe(77.411,1.678,.941,.027);
        chime(78.723,81,.274,-.13,2.237);
        breathe(79.881,1.87,.913,-.07);
        steps(80.709,.894,-.2,true);steps(81.767,.781,.26,true);
        steps(82.267,1.06,.08,true,.791);
        rush(82.589,2.743,1.04,-.431,.69,.891,.696);
        glitter(82.417,2.77,.517,27,-.71,.396,86);
        rush(86.87,3.517,.893,.693,-.728,.831,.966);
        rush(88.71,2.776,.59,-.49,.491,.713,.53);
        rush(92.141,3.353,.88,-.716,.4,.62,.54);
        boom(94.301,.566,.073,1.786,72);
        glitter(94.236,3.831,.571,38,-.78,.739,81);
        jingle(94.339,81,.349,.217);
        for(float t:{95.737f,98.397f,102.776f,105.32f,108.77f,110.74f}){
            float side=cosf(t*3.21f)*.83;
            rustle(t-.311,1.31,.716,side*.71f);
            rush(t,1.442,.51,side,-side,1.172,.461);
        }
        for(int i=0;i<5;i++){
            float at=119.37f+1.62f*i;
            rush(at,1.743,.639,i%2?.619:-.631,i%2?-.816:.764,.783,.621);
            glitter(at-.416,1.17,.344,13,-.71,.734,86);
        }
        rush(126.629,1.983,.611,-.692,.394,.678);
        glitter(127.042,3.61,.632,31,.818,-.761,81);
        rush(131.71,2.73,.72,.381,-.68,1.183,.897);
    }

    void town(){
        for(int j=0;j<5;j++)rustle(132.472f+j*.82f,.797f,.617f,(j%2?1:-1)*.416f);
        rush(136.228,1.223,.683,.78,-.753,1.331,.513);
        rustle(135.332f,1.631,1.127,.171f);
        rustle(138.417,.931,.817,-.271);
        for(int i=0;i<23;i++){
            float t=138.93f+i*.547f;
            float pan=-.357f+i*.034f;
            wood(t,.174,513,pan,.127);
            wood(t+.142f,.121,687,pan+.034f,.109);
            rustle(t-.011f,.46f,.319,pan);
        }
        for(int i=0;i<3;i++)rush(151.463f+i*1.24f,1.433,.391,i%2?.59:-.61,i%2?-.72:.637,1.316f);
        for(float t:{154.37f,155.79f,156.9f,158.47f})rustle(t-.316,.731,.671,.13);
        rustle(159.127,1.641,.543,-.17);
        rush(161.483,3.317,.427,-.11,.871,.917,.28);
        wind(159.71,222.34,.447,.816,1.114);
        stream(164.731,183.617,.59);
        stream(182.36,200.1,.314);
        wing(163.73,4.83,1.331,.31,-.51);
        rush(167.27,1.713,.417,-.614,.347,1.621);
        chime(165.594,79,.089,-.391,1.303,Chimes,.841);
        rush(169.476,1.971,.418,.63,-.33,1.814,.51);
        wing(169.112,3.78,1.243,.271,-.157);
        splash(170.766,.466,-.226,1.18,52);
        droplet(170.794,.413,-.092,1134,.182);
        droplet(170.977,.258,.111,1588,.146);
        glitter(170.826,1.18,.48,18,-.347,.57,86);
        rush(174.29,2.37,.717,-.79,.39,.791,.49);
        rush(177.531,1.673,.493,-.516,.61,.911,.367);
        jingle(179.277,81,.229,.048);
        rush(179.71,1.819,.611,-.34,.77,1.14,.426);
        rush(180.696,1.947,.547,.63,-.176,.631,.691);
        steps(181.319,1.447,.161,false,.797);
        steps(181.411,.621,-.169,false,.87);
        wing(183.133,4.672,.894,-.644,.37);
        breathe(184.31,1.217,.713,-.086);
        for(int i=0;i<5;i++)steps(187.61+i*.41,.427,i%2?.181:-.138,false);
        wing(190.71,2.494,1.17,.693,.016);
        rush(192.763,1.092,.317,-.413,.391,1.58);
        rustle(192.71,.391,.611,.244);
        wing(193.011,2.71,1.41,.28,-.481);
        for(int id=1;id<3;id++){
            float start=id==1?193.63f:194.39f,side=id==1?-1:1;
            for(int j=0;j<17;j++){
                float u=(j+.13f)/17;
                float t=start+4.56f*(.5f-asinf(1-2*u)/pi);
                steps(t,.381f+(.11f*(j%2)),side*(.79f-.473f*u),false,1.21);
                if(j%4==0)chime(t+.016f,id==1?81:88,.069f,side*.716f,.59,Chimes,.416);
            }
        }
        wing(197.771,5.531,1.643,-.66,.211);
        wing(202.42,3.23,1.361,.19,.04);
        rustle(204.717,.731,.533,.131);
        breathe(205.376,.964,.637,.19);
        breathe(206.937,1.637,.913,-.16);
        for(int j=0;j<3;j++){
            float t=answerTime[j],p=j==1?-.43:j==2?.44:0;
            rustle(t-.24,.623,.61,p);
            rush(t+.163,1.012,.373,p,.0,1.617);
            glitter(t+.176,.879,.336,14,p,.01,86);
        }
        wing(213.671,3.482,1.383,.116,-.157);
        rush(215.673,1.537,.516,-.619,.573,1.236);
        steps(216.551,.723,.217,false);
        rush(216.677,1.047,.631,.736,-.534,1.331);
    }
    void joy(){
        for(int i=0;i<3;i++)steps(celebration+i*.044f,.661f,(i-1)*.41f,false,.847f+.18f*i);
        rush(217.613,2.631,1.141,-.417,.197,.731,.796);
        boom(217.63,.644f,.04f,1.814f,74);
        glitter(217.581,2.43,.781,41,-.67,.746,81);
        rush(219.216,1.496,.693,-.172,.641,1.331);
        glitter(219.731,3.72,.52,28,.58,-.71,86,true);
        rush(222.169,3.33,.73,.69,-.436,.681);
        wind(220.416,228.039,.64,1.314,1.417);
        rush(226.731,2.15,.674,.17,-.816,.951,.734);
        stream(226.52,239.769,1.36);
        for(int i=0;i<6;i++){
            float t=228.11f+i*.91f;
            float p=i%2?.67f:-.68f;
            splash(t,.402,p,.587f,39);
            rush(t+.807,1.386,.408,p,-p,1.613,.41);
            splash(t+1.609f,.49,-p,.793f,49);
        }
        rustle(233.811,1.563,.416,.098);
        splash(234.041,.313,-.061,.71,19);
        glitter(234.29,2.77,.42,23,.117,-.62,81);
        wind(235.233,253.496,.574,.84,1.17);
        for(float t:{237.111f,239.731f,241.29f,243.41f,245.73f,247.19f,249.27f}){
            float p=.764f*sinf(t*1.42f);
            rustle(t-.417,1.218,.416,p);
            rush(t,1.344,.331,p,-p,.81,.329);
        }
        glitter(244.837,5.57,.567,42,-.67,.63,86);
        for(int i=0;i<sizeof(displays)/sizeof(*displays);i++)firework(displays[i],i);
        rush(262.481,1.263,.56,.761,-.512,.786);
        breathe(264.699,1.67,.547,.113);
        for(int i=0;i<7;i++)steps(265.89+i*.18,.431,(i%3-1)*.429,false);
        glitter(270.338,2.843,.38,39,-.837,.711,88);
        rush(272.93,1.81,.694,-.38,.317,1.117,.714);
        glitter(277.627,2.91,.53,37,.544,-.631,88,true);
        rush(279.456,2.47,.844,.61,-.39,.716,.641);
        wind(279.739,292.041,.564,.937,1.068);
        wing(280.439,5.67,1.213,.174,-.519);
        glitter(281.136,3.373,.41,21,-.61,.541,86);
        for(int i=0;i<3;i++){
            steps(285.821+i*.134,.611,(i-1)*.41,true);
            steps(286.71+i*.134,.817,(i-1)*.41,true);
            rustle(288.336+i*.13,.89,.396,(i-1)*.31f);
        }
        wing(286.294,3.131,1.617,.616,.081);
        glitter(288.883,1.737,.336,16,-.511,.384,86);
        rush(291.094,1.714,.83,-.619,.78,.773,.867);
        rustle(290.618,1.41,1.031,.147);
        rush(291.97,1.776,.616,.531,-.347,1.113,.777);
        glitter(292.417,1.649,.421,23,-.771,.017,86);
        for(float t:{293.169f,294.537f,296.237f,298.113f}){
            rustle(t-.36f,.643,.657,.46);
            wind(t-.34f,t+.46f,.561,1.44,1.641);
        }
    }
    void perform(){opening();crossing();town();joy();}
};
}

