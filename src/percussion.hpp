#pragma once
#include "timbre.hpp"
namespace orchestra {
struct Pit:Orchestra {
    using Orchestra::Orchestra;
    void jingle(float t,float n,float a,float pan){
        CL_EMITTER(Bell);
        chime(t,n,a*.729f,pan,3.97,Chimes,.814f);
        chime(t+.035f,n+12,a*.157f,pan+.09f,2.63,Chimes,.838f);
        chime(t+.061f,n-12,a*.224f,pan-.13f,3.161,Glass,.739f);
        chime(t+.254f,n+19,a*.064f,pan,1.71,Chimes,1.19);
    }
    void drum(float t,float a,float f=68,float pan=0,float len=.89f,float depth=.271f){
        if(!mix.hear(t,len))return;
        Wave sub,body,skin,harm;
        Low punch(716),noise(3163),bottom(134);
        Resonant shell(f*3.74f,f*1.17f);
        Resonant slap(1597,914),stick(3241,2180);
        Dice r(frames(t)+664);
        float mod=1,head=1,click=1,env=1;
        float m1=expf(-dt/.021f),m2=expf(-dt/(len*.118f)),m3=expf(-dt/.0134f),m4=expf(-dt/(len*.201f));
        float seed=r.sym()*.01f;
        mix.paint(t,len,pan,a*.568f,depth,[&](int,float w){
            float speed=dt*f*(.982f+seed+.761f*mod+.041f*head);
            float membrane=.937f*body.step(speed)+.229f*sub.step(speed*.73f);
            float side=.463f*skin.step(speed*1.58f)+.169f*harm.step(speed*2.149f);
            float white=r.sym();
            float transient=click*(.37f*slap(white)+.139f*stick(white)+.193f*noise(white)+.376f*punch(white));
            float shellTone=shell(white)*.187f*head;
            float bass=bottom(white)*head*.34f;
            float y=transient+shellTone+bass+membrane*env+side*head;
            env*=m4;mod*=m1;click*=m3;head*=m2;
            return y*gate(0,.00172f,len*.743f,len,w);
        });
    }
    void wood(float t,float power,float pitch=771.f,float pan=0,float len=.254){
        if(!mix.hear(t,len))return;
        Partial bars[6];
        float coeffs[]={1,1.154f,1.94f,2.47f,3.72f,6.14f};
        for(int j=0;j<6;j++)bars[j].setup(coeffs[j]*pitch,.083*j,1.f/(j+1),len/(5.76f+j*5.41f));
        Resonant knock(pitch*1.368f,pitch*.83f);
        Dice r(frames(t)+66);
        float q=1;
        mix.paint(t,len,pan,power*.247,.317,[&](int,float w){
            float v=0;for(auto&b:bars)v+=b.tick();
            q*=.994f;
            return (.382f*knock(r.sym())*q+v)*gate(.0,.00049,len*.74f,len,w);
        });
    }

    void metal(float t,float strength,float pan=0,float len=1.87,float type=0,bool reverse=false){
        if(!mix.hear(t,len))return;
        Dice r(frames(t)+84831);
        Low lo(3214),hi(13712);
        Resonant c1(5727,1884),c2(8703,3701),c3(4772,1263);
        Partial peaks[23];
        for(int i=0;i<23;i++){
            float pitch=(.381f+.831f*r())*(type>0?11236:5971);
            peaks[i].setup(pitch,r(),r.between(.011,.064),len*r.between(.114,.291));
        }
        mix.paint(t,len,pan,strength*.181f,.467f,[&](int,float w){
            float x=r.sym(),t0=reverse?len-w:w;
            float a=0;
            if(!reverse)for(auto&h:peaks)a+=h.tick();
            float noise=(hi(x)-lo(x))*.77f+.28f*c1(x)+.116f*c2(x)+.117f*c3(x);
            float s=t0/len;
            float power=expf(-5.731f*s)+.176f*expf(-2.27f*s);
            return (noise*power+a)*gate(0,.001f,len*(reverse?.993f:.751f),len,w);
        });
    }
    void gong(float t,float power,float midi=49,float pan=.27,float len=3.47f,int up=1){
        if(!mix.hear(t,len))return;
        float fc=hz(midi);
        Dice r(frames(t)+1141);
        float ratio[]={1,1.011f,1.019f,1.47f,1.72f,2.217f,2.567f,2.794f,3.851f,4.731f,5.381f,6.127f,8.623f,9.163f,10.23f,11.21f,14.2f,15.8f};
        float level[]={.461,.301,.186,.193,.13,.173,.193,.153,.086,.143,.081,.062,.068,.049,.044,.037,.029,.037};
        float phase[18]={},decay[18];
        for(int i=0;i<18;i++){
            phase[i]=r();decay[i]=expf(-dt*(4.1f+.45f*ratio[i])/len);
        }
        float glide=1,coef=expf(-dt/.182f);
        Resonant stop(fc*3.83,fc*4.1);
        mix.paint(t,len,pan,power*.323,.796,[&](int,float w){
            float d=dt*fc*(1-.128f*up*glide);
            float sample=0;
            for(int i=0;i<18;i++){
                phase[i]+=d*ratio[i];if(phase[i]>1)phase[i]-=1;
                sample+=level[i]*sine(phase[i]+.022f*sample*glide);
                level[i]*=decay[i];
            }
            float strike=stop(r.sym())*sq(glide)*.201f;
            glide*=coef;
            return (sample+strike)*gate(0,.0031,len*.76f,len,w);
        });
        metal(t+.003f,power*.38f,pan*.73f,len*.67);
    }
    void roll(float t,float len,float power,float pitch=107,int count=15,float spread=.36){
        if(!mix.hear(t,len+1))return;
        Dice r(frames(t)+883);
        for(int i=0;i<count;i++){
            float u=float(i)/count;
            float v=blend(u,1-sq(1-u),.55f);
            drum(t+len*v+r.sym()*.0041f,power*(.061f+.893f*u*u)*r.between(.76,1.08),pitch*r.between(.93,1.074),r.sym()*spread,.411f+r()*.144f,.54f);
        }
    }
    void impact(float t,float strength,float pan=0,float note=38){
        drum(t,strength,hz(note)*.826,pan,1.63,.532);
        drum(t+.013f,strength*.526,121,-pan,.824,.43f);
        drum(t+.032f,strength*.327,179,pan*.41f,.721f,.632f);
        metal(t,strength*.692f,pan-.23f,2.71f);
        chime(t+.023f,note+12,strength*.35f,pan+.12f,4.731f,Temple,.789f);
    }
    void crash(float t,float strength,float p=0){
        metal(t,strength,p,2.187);
        metal(t+.013f,strength*.714f,-p,1.713f,1);
        gong(t+.008f,strength*.773f,53.6,p,2.571,1);
    }
    void flourish(float t,float power=1){
        roll(t-1.37,1.297,power*.384,126,17);
        metal(t-1.74,power*.543,-.57,1.74,0,true);
        metal(t-1.23,power*.341,.472,1.23,1,true);
        impact(t,power*.84);
        crash(t+.017,power*.51,-.374);
    }
};
}

