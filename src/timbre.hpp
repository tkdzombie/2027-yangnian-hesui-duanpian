#pragma once
#include "acoustics.hpp"

namespace orchestra {
enum Instrument {Dizi,Xiao,Erhu,Strings,Sheng,Corno,Bass,Bow,Pad,Harp,Zheng,Pipa,Qin,Kalimba,Yangqin,Chimes,Glass,Temple};
struct Color {
    static constexpr int n=4096;
    array<float,n+1> samples{};
    float lookup(float phase)const{
        float h=n*phase;int i=int(h);
        return blend(samples[i&(n-1)],samples[(i&(n-1))+1],h-i);
    }
    void make(Instrument instrument,int midi){
        auto&t=samples;
        float base=hz(midi);
        Dice r(12397+instrument*31);
        float energy=0;
        for(int k=1;k<=66;k++){
            float f=base*k;
            if(f>17500)break;
            float a=0;
            auto band=[&](float fc,float width){return gauss((f-fc)/width);};
            switch(instrument){
              case Xiao:a=(k==1?1:k==2?.197f:k==3?.121f:k==4?.045f:.161f/k)*expf(-f/7423);break;
              case Dizi:a=(k==1?1:k==2?.328f:k==3?.171f:k==4?.069f:.14f/k)*(.83f+.46f*band(2861,682))*expf(-f/13231);break;
              case Erhu:a=(.351f+1.124f*band(656,314)+.659f*band(1284,392)+.814f*band(2259,553)+.27f*band(3377,716))*powf(k,-.77f)*expf(-f/8231);break;
              case Bow:
              case Strings:a=(.463f+.57f*band(477,217)+.213f*band(881,417)+.589f*band(2430,969)+.197f*band(3663,731))*powf(k,instrument==Bow?-.747f:-.81f)*expf(-f/9270);break;
              case Sheng:a=(k%2?.836f:.591f)*(.681f+.841f*band(1130,553)+.363f*band(2580,721))*powf(k,-.967f)*expf(-f/6720);break;
              case Corno:a=(.391f+1.138f*band(476,219)+.346f*band(1334,576)+.228f*band(2241,441))*powf(k,-.91f)*expf(-f/3301);break;
              case Bass:a=(k==1?1:k==2?.397f:k==3?.166f:.442f/k)*expf(-f/1183);break;
              default:a=(k==1?.917f:k==2?.356f:k==3?.201f:.471f/k)*expf(-f/3537);
            }
            a*=r.between(.899f,1.134f);
            if(k==1&&instrument==Erhu)a+=.06f;
            energy+=a*a;
            float offset=(k==1?0:r());
            for(int i=0;i<n;i++)t[i]+=a*sine(float(i*k)/n+offset);
        }
        for(auto&x:t)x/=sqrtf(energy+.000001f);
        t[n]=t[0];
    }
};
inline const Color& waveTable(Instrument inst,float midi){
    static std::map<pair<int,int>,Color> tables;
    int note=std::clamp(int(roundf(midi/3)*3),21,96);
    auto [pos,fresh]=tables.try_emplace({int(inst),note});
    if(fresh)pos->second.make(inst,note);
    return pos->second;
}
struct Partial {
    float z=0,y=1,cs=1,sn=0;
    void setup(float freq,float phase,float level,float timeConstant){
        float phi=cycle*freq*dt;
        float pole=expf(-dt/timeConstant);
        z=level*cosf(cycle*phase);y=level*sinf(cycle*phase);
        cs=cosf(phi)*pole;sn=sinf(phi)*pole;
    }
    float tick(){
        float tmp=z*cs-y*sn;
        y=y*cs+z*sn;z=tmp;return y;
    }
};
struct Orchestra {
    Mix &mix;
    explicit Orchestra(Mix&m):mix(m){}
    void chime(float t,float note,float strength,float pan=0,float length=3.8,Instrument kind=Chimes,float moisture=.61){
        if(!mix.hear(t,length))return;
        float freq=hz(note);
        bool bell=kind==Chimes,deep=kind==Temple;
        const float tuned[]={1,2.001f,2.968f,4.112f,5.483f,6.712f,8.44f,9.384f};
        const float bronze[]={1,1.0031f,2.007f,2.566f,3.377f,4.671f,5.84f,6.76f,8.216f,9.27f};
        const float gong[]={.501f,1,1.007f,1.189f,1.506f,2.004f,2.543f,3.168f,3.61f,4.53f};
        float a[]={1,.239f,.218f,.168f,.138f,.086f,.043f,.04f,.023f,.011f};
        if(bell){
            float struck[]={.753f,.281f,.318f,.477f,.153f,.281f,.077f,.14f,.128f,.041f};
            std::copy(struck,struck+10,a);
        }
        Partial modes[10];
        int N=deep?10:bell?10:8;
        for(int i=0;i<N;i++){
            float k=deep?gong[i]:bell?bronze[i]:tuned[i];
            float l=a[i];
            if(deep){l=i==1?1:i==0?.516f:l;}
            float sound=std::min(1.f,7100.f/(freq*k));
            if(freq*k>15600)sound=0;
            float life=length*(i==0||deep&&i<3?.214f:.176f)/powf(k,.872f);
            modes[i].setup(k*freq,.019f*i+((i%3)?.024f:0),l*sq(sound),life);
        }
        Dice r(frames(t)+177);
        Resonant hit(freq*2.11f,2200);
        float tick=1,mult=expf(-dt/.006f);
        Partial clash[5];
        for(int j=0;j<5;j++)clash[j].setup(freq*r.between(.74f,3.834f),r(),r.between(.071f,.271f),r.between(.015f,.043f));
        int second=frames(.042f+.028f*r());
        Partial two[4];
        const float secondPartials[]={1.016f,2.02f,2.57f,4.673f};
        for(int i=0;i<4;i++)two[i].setup(secondPartials[i]*freq,r(),r.between(.089f,.19f),length/(5.7f+i*5));
        mix.paint(t,length,pan,strength*.227f,moisture,[&](int idx,float time){
            float y=0;for(int i=0;i<N;i++)y+=modes[i].tick();
            float hard=.213f*hit(r.sym())*tick;tick*=mult;
            if(bell&&time<.191f)for(auto&m:clash)y+=m.tick()*ease(.19,.128,time);
            if(bell&&idx>=second)for(auto&m:two)y+=.73f*m.tick()*ease(0,43,idx-second);
            return (y*ease(0,deep?.0054f:.0014f,time)+hard)*ease(length,length*.763f,time);
        });
    }
    void pluck(Instrument inst,float t,float note,float duration,float strength,float pan,float depth,float bend){
        bool pipa=inst==Pipa,qin=inst==Qin,zheng=inst==Zheng,yang=inst==Yangqin;
        bool key=inst==Kalimba;
        float release=pipa?.174f:qin?.579f:zheng?.469f:yang?.378f:key?.413f:.65f;
        float len=duration+release;
        if(!mix.hear(t,len))return;
        float f0=hz(note);
        Dice r(frames(t)+int(note*417));
        int n=std::min(20,int(14000.f/f0));
        float pick=(pipa?.127f:zheng?.189f:qin?.238f:.294f)+r.sym()*.031f;
        float tau0=(pipa?.239f:zheng?.781f:qin?.91f:yang?.53f:.682f)*powf(339/f0,.432f);
        float stiff=qin?.000024f:pipa?.000098f:.000057f;
        float damp=(pipa?.292f:zheng?.306f:qin?.537f:.362f);
        float excite=(pipa?.173f:zheng?.16f:qin?.053f:yang?.12f:.041f);
        float phase[20],step[20],level[20],decay[20];
        float e=0;
        for(int i=0;i<n;i++){
            float h=i+1;
            float k=h*sqrtf(1+stiff*h*h);
            if(key&&i==1)k=2.994f;
            if(key&&i==2)k=5.304f;
            float a=sinf(pi*h*pick)*powf(h,(qin||key)?-1.644f:(pipa||yang)?-.981f:-1.216f)*r.between(.81f,1.143f);
            a*=.931f+.217f*gauss((f0*k-1179)/661);
            if(key&&i>2)a*=.041;
            phase[i]=r.sym()*.171f;
            step[i]=k*f0*dt;
            float life=tau0/(1+i*damp+.019f*i*i);
            level[i]=a;decay[i]=expf(-dt/life);e+=a*a;
        }
        float gain=(pipa?.208f:zheng?.239f:qin?.226f:.182f)/sqrtf(.000001f+e);
        float onset=1,relax=expf(-dt/.028f);
        Resonant body(qin?381:661,pipa?315:227),attack(qin?1071:3527,1418);
        Wave after(0),index(.028);
        float touch=1,fade=expf(-dt/(qin?.026f:.011f));
        float slide=exp2f(bend/12)-1;
        float rise=qin?.0049f:pipa?.0013f:zheng?.0027f:.0031f;
        float resonance=qin?.176f:zheng?.124f:yang?.212f:.081f;
        float sub=1,subDecay=expf(-dt/(tau0*1.531f));
        mix.paint(t,len,pan,strength*gain,depth,[&](int i,float w){
            float factor=1+.0071f*onset+slide*gate(duration*.281f,duration*.57f,duration*.774f,duration+.19f*release,w);
            if(qin||zheng)factor+=ease(.17,.352,w)*.0021f*sine(4.739f*w);
            float y=0;
            for(int j=0;j<n;j++){
                phase[j]+=step[j]*factor;
                if(phase[j]>=1)phase[j]-=1;
                y+=sine(phase[j])*level[j];level[j]*=decay[j];
            }
            float sympat=after.step((yang?1.0036f:1.00143f)*f0*dt*factor)+.47f*index.step(2.0058f*f0*dt*factor);
            float white=r.sym();
            float hit=(.51f*body(white)+.92f*attack(white))*touch*excite;
            touch*=fade;onset*=relax;sub*=subDecay;
            float tail=ease(len,duration,w);
            return ((y+sympat*sub*resonance)*ease(0,rise,w)+hit*ease(0,.0007,w))*tail;
        });
    }
    void sustain(Instrument inst,float t,float note,float duration,float volume,float pan,float depth,float slip,int players){
        bool lead=inst==Dizi||inst==Xiao||inst==Erhu;
        bool flute=inst==Dizi||inst==Xiao;
        bool group=inst==Strings||inst==Pad||inst==Corno||inst==Sheng;
        int n=players>0?players:inst==Strings?7:inst==Pad?5:inst==Corno?3:inst==Sheng?3:inst==Bow?3:1;
        float onset=std::min(duration*.46f,inst==Pad?.683f:inst==Strings?.321f:inst==Corno?.214f:inst==Sheng?.117f:inst==Bow?.049f:flute?.046f:inst==Bass?.033f:.073f);
        float release=inst==Pad?.781f:inst==Strings?.386f:inst==Corno?.221f:inst==Sheng?.145f:inst==Bow?.124f:flute?.111f:inst==Erhu?.143f:.124f;
        float amp0=(flute?.11f:inst==Erhu?.121f:inst==Bass?.186f:inst==Bow?.156f:inst==Corno?.168f:.17f);
        float end=duration+release;
        if(!mix.hear(t,end+.04f))return;
        Dice rand(frames(t)+int(note*33));
        const auto &body=waveTable(inst,note);
        float spread=inst==Strings?.611f:inst==Pad?.764f:inst==Bow?.366f:.332f;
        float gain=volume*amp0/sqrtf(n);
        for(int id=0;id<n;id++){
            float rank=n==1?0:float(id)*2/(n-1)-1;
            float loc=pan+rank*spread+(n==1?.0f:.04f*rand.sym());
            float offset=id>0?rand.between(-.007,.017):0;
            float level=gain*rand.between(.946f,1.091f);
            float pitch=hz(note)*(1+rank*(inst==Pad?.0051f:.0036f)+.00049f*rand.sym());
            float pos=n>1?rand():.072f;
            float rate=rand.between(4.893f,6.047f);
            float angle=rand();
            float vib=inst==Erhu?.0092f:flute?.0047f:inst==Strings?.0041f:inst==Corno?.0031f:inst==Bass?.00042f:.0021f;
            float scoop=exp2f(slip/12)-1;
            float grace=std::min(.118f,duration*.387f);
            float bend=(flute?.024f:inst==Erhu?.013f:inst==Corno?.018f:.0053f)+.002f*rand();
            float bright=flute?.871f:group?.917f:.991f;
            float att=onset*rand.between(.841f,1.156f);
            Resonant hiss(2*pitch+169,1131),breath(inst==Dizi?2921:1854,1726);
            Low low(inst==Xiao?2261:inst==Bass?1102:inst==Erhu?5281:inst==Strings?6326:inst==Sheng?3824:4821);
            float turbul=flute?.036f:inst==Erhu?.016f:inst==Strings?.012f:.003f;
            float q=rand();
            mix.paint(t+offset,end,loc,level,depth,[&](int i,float time){
                float x=time/end;
                float modulation=sine(angle+rate*time+.083f*sine(.94f*time+q)+.036f*time*time);
                float loudness=gate(.0,att,duration-.009f,end,time);
                float push=1-.147f*ease(.53,.982,x)+.076f*sine(x*1.171f+q*.43f);
                if(group)push=.561f+.558f*sine(.473f*x+.018f);
                if(inst==Bow)push=.667f+.469f*ease(.193,0,time);
                float ripple=ease(.068f,.473f,time);
                float shift=modulation*vib*ripple+.00096f*sine(q+2.491f*time);
                float fall=lead?.0087f*ease(.621f,1,x):0;
                float scale=1+shift-bend*ease(att*1.33f,.0,time)-fall+scoop*ease(grace,.0,time);
                pos+=pitch*dt*scale;
                if(pos>=1)pos-=1;
                float white=rand.sym();
                float key=body.lookup(pos);
                float rough=(.661f*breath(white)+.692f*hiss(white))*turbul;
                float accent=gate(0,.012,.026,.101,time);
                float high=.0f;
                if(flute){
                    high=.108f*key*sine(5*pos+.017f*modulation)*bright;
                    if(inst==Dizi)high+=.038f*sine(4*pos+.13f*sine(7*pos));
                }
                float sample=low(key+high);
                return (sample*push*(1+.061f*ripple*modulation)+rough*(1+accent*1.426f))*loudness;
            });
        }
    }
    void note(Instrument instrument,float t,float midi,float duration,float strength,float pan=0,float depth=.43f,float slip=0,int players=0){
        if(midi<=0||duration<.01f||strength<=.00001)return;
        if(instrument>=Chimes){chime(t,midi,strength,pan,duration,instrument,depth);return;}
        if(instrument>=Harp){pluck(instrument,t,midi,duration,strength,pan,depth,slip);return;}
        sustain(instrument,t,midi,duration,strength,pan,depth,slip,players);
    }
};
}

