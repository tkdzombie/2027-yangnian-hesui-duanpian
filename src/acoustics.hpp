#pragma once
// Offline stereo synthesizer. No MIDI, sample banks, streams or sound files as inputs.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <deque>
#include <filesystem>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "cues.hpp"
namespace orchestra {
using std::vector,std::string,std::array,std::pair;
constexpr int rate=48000;
constexpr float pi=3.14159265359f, cycle=2*pi;
constexpr float dt=1.f/rate;
inline int frames(double sec){return int(std::round(sec*rate));}
inline float sq(float x){return x*x;}
inline float sat(float x){return std::clamp(x,0.f,1.f);}
inline float blend(float x,float y,float k){return x+k*(y-x);}
inline float ease(float a,float b,float v){float q=sat((v-a)/(b-a));return q*q*(3-2*q);}
inline float arch(float a,float b,float c,float v){return ease(a,b,v)*ease(c,b,v);}
inline float gate(float a,float b,float c,float d,float v){return ease(a,b,v)*ease(d,c,v);}
inline float gauss(float a){return std::exp(-a*a);}
inline float ms(float x){return .001f*x;}
inline float hz(float midi){return 440*std::exp2((midi-69)/12);}
inline float amp(float db){return expf(.11512925465f*db);}
inline float db(float g){return log10f(std::max(1.e-10f,g))*20;}
inline uint32_t shuffle(uint32_t x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
struct Dice {
    uint32_t state;
    Dice(uint32_t id):state(shuffle(id+1)|1){}
    uint32_t bits(){uint32_t a=state;a^=a<<13;a^=a>>17;a^=a<<5;return state=a;}
    float operator()(){return (bits()>>8)*(1.f/16777216);}
    float sym(){return 2*(*this)()-1;}
    float between(float a,float b){return blend(a,b,(*this)());}
};
constexpr unsigned bufBits=14;
constexpr int tabN=1<<bufBits;
inline const array<float,tabN> sinTab=[](){
    array<float,tabN> t;for(int i=0;i<tabN;i++)t[i]=std::sin(M_PI*2*i/tabN);return t;
}();
inline float sine(float x){return sinTab[int(x*tabN)&(tabN-1)];}
struct Wave {
    uint32_t q;
    explicit Wave(float phase=0):q(uint32_t(int64_t(phase*4294967296.))){}
    float step(float delta){q+=uint32_t(int64_t(delta*4294967296.));return sinTab[q>>(32-bufBits)];}
    float value(float d)const{return sinTab[(q+uint32_t(int64_t(d*4294967296.)))>>(32-bufBits)];}
};
struct Low {
    float a=0,y=0;
    Low(float freq=100){tune(freq);}
    void tune(float freq){a=1-expf(-cycle*freq*dt);}
    float operator()(float x){y+=a*(x-y);return y;}
};
struct Resonant{
    float a,b,c,x1=0,x2=0;
    Resonant(float f=440,float width=166){tune(f,width);}
    void tune(float f,float width){
        float r=expf(-pi*std::max(4.f,width)*dt);
        a=2*r*cosf(cycle*f*dt);b=-r*r;c=sinf(cycle*f*dt)*sqrtf(2*(1-r*r));
    }
    float operator()(float x){float y=a*x1+b*x2+x*c;x2=x1;x1=y;return y;}
};
struct Stereo {
    float l=0,r=0;
    Stereo operator+(Stereo b)const{return {l+b.l,r+b.r};}
    Stereo operator-(Stereo b)const{return {l-b.l,r-b.r};}
    Stereo operator*(float k)const{return {l*k,r*k};}
    void operator+=(Stereo b){l+=b.l;r+=b.r;}
    float peak()const{return std::max(fabsf(l),fabsf(r));}
};
inline Stereo place(float pan,float vol=1){
    pan=std::clamp(pan,-1.f,1.f);
    return {vol*sqrtf(.5f*(1-pan)),vol*sqrtf(.5f*(1+pan))};
}
#ifdef CHUNLING_HEADPHONES
#include "headstage.hpp"
#else
#define CL_EMITTER(NAME)
#define CL_INDEXED(NAME,ID)
#endif
struct Mix {
#ifdef CHUNLING_HEADPHONES
    headstage::Head head;
#endif
    double from,to;
    int first,number,count=0;
    vector<Stereo> dry,wet;
    Mix(double a,double b):from(a),to(b),first(frames(a)),number(frames(b)-first),dry(number),wet(number){}
    bool hear(double t,float length)const{return t<to && t+length>from;}
    template<class G>void paint(double t,float len,float pan,float amount,float depth,G sample){
        if(!hear(t,len)||fabs(amount)<.000001)return;
        count++;
        int i0=frames(t)-first,stop=std::min(frames(len),number-i0);
#ifdef CHUNLING_HEADPHONES
        if(head.enabled){
            head.mix<false>(dry,wet,first,i0,stop,number,t,len,amount,depth,pan,sample);
            return;
        }
#endif
        Stereo angle=place(pan,amount),send=place(pan*.67f,amount*depth);
        int delay=roundf(pan*16);
        int L=std::max(delay,0),R=std::max(-delay,0);
        for(int i=0;i<stop;i++){
            float val=sample(i,i*dt);
            int off=i0+i;
            if(off>=0){
                if(off+L<number)dry[off+L].l+=val*angle.l;
                if(off+R<number)dry[off+R].r+=val*angle.r;
                wet[off]+=send*val;
            }
        }
    }
    template<class G>void moving(double t,float len,float amount,float depth,G sample){
        if(!hear(t,len)||fabs(amount)<.000001)return;
        count++;
        int i0=frames(t)-first,stop=std::min(frames(len),number-i0);
#ifdef CHUNLING_HEADPHONES
        if(head.enabled){
            head.mix<true>(dry,wet,first,i0,stop,number,t,len,amount,depth,0,sample);
            return;
        }
#endif
        for(int i=0;i<stop;i++){
            Stereo val=sample(i,i*dt)*amount;
            int off=i0+i;
            if(off>=0){dry[off]+=val;wet[off]+=val*depth;}
        }
    }
};
// A real-time modulated eight-line diffuse tail plus panned early reflections.
struct Room {
    struct Line{
        vector<float> buf;
        int index=0;
        float amount=0;
        Low damping{7100},bass{124};
        Wave turn;
        float freq=.323f;
        void init(int length,int id,float rt){
            buf.resize(length);freq=.237f+.056f*id;
            turn=Wave(id*.183);
            amount=powf(.001f,length/(rate*rt));
            damping.tune(5914-293*id);
        }
        float tap(){
            float d=4.51f+3.91f*turn.step(freq*dt);
            int k=index+int(d);
            if(k>=buf.size())k-=buf.size();
            int j=k+1>=buf.size()?0:k+1;
            float x=blend(buf[k],buf[j],d-int(d));
            return .942f*damping(x)+.058f*x-.059f*bass(x);
        }
        void push(float x){buf[index]=x;if(++index==buf.size())index=0;}
    } line[8];
    Room(){int lengths[]={1349,1571,1933,2161,2333,2647,2953,3263};
        for(int i=0;i<8;i++)line[i].init(lengths[i],i,2.73f);
    }
    void render(Mix&m){
        Low loL(162),loR(162),hiL(8900),hiR(8900);
        for(int n=0;n<m.number;n++){
            auto echo=[&](int distance){return n<distance?Stereo{}:m.wet[n-distance];};
            Stereo a=echo(954),b=echo(1474),c=echo(2231),d=echo(2935),e=echo(4163);
            float earlyL=.53f*a.l+.36f*b.r-.271f*c.l+.17f*d.r+.153f*e.l;
            float earlyR=.53f*a.r+.39f*c.l-.287f*b.r+.153f*e.r+.213f*d.l;
            float L=hiL(earlyL)-loL(earlyL),R=hiR(earlyR)-loR(earlyR);
            float x[8];for(int i=0;i<8;i++)x[i]=line[i].tap();
            float l=x[0]+x[4]+x[5]-x[7],r=x[1]+x[3]-x[2]+x[6];
            for(int bit=1;bit<8;bit*=2)for(int i=0;i<8;i++)if(!(i&bit)){
                float a=x[i],b=x[i+bit];x[i]=a+b;x[i+bit]=a-b;
            }
            float input[]={L+R,R,-L,L-R,-R,-L-R,L,-L+R};
            for(int i=0;i<8;i++)line[i].push(.35355339f*x[i]*line[i].amount+.417f*input[i]);
            m.dry[n]+=Stereo{.514f*L+.543f*l,.514f*R+.543f*r};
        }
    }
};
struct Comp {
    float a,r,v=0;
    Comp(float attack,float release){a=1-expf(-dt/attack);r=1-expf(-dt/release);}
    float follow(float x){v+=(x>v?a:r)*(x-v);return v;}
};
inline void master(Mix &m,float gain,float startFade=1.07f){
    vector<Stereo> &buf=m.dry;
    Comp rms(.092f,.751f),reduce(.034f,.241f);
    Low l1(25),l2(25),h1(9520),h2(9520),ll(177),rr(177);
    float maximum=0;
    for(int i=0;i<m.number;i++){
        float t=(i+m.first)*dt;
        auto in=buf[i];
        Stereo y={in.l-l1(in.l),in.r-l2(in.r)};
        y+=Stereo{y.l-h1(y.l),y.r-h2(y.r)}*.169f;
        y+=Stereo{ll(y.l),rr(y.r)}*.103f;
        float bias=gate(.0,startFade,296.94,299.964,t);
        y=y*gain;
        float level=rms.follow(.5f*(sq(y.l)+sq(y.r)));
        float amount=std::max(.0f,db(sqrtf(level))+14.87f);
        float comp=reduce.follow(amount*.582f);
        float response=amp(-comp)*bias;
        buf[i]=y*response;
        maximum=std::max(maximum,buf[i].peak());
    }
    std::deque<int> ahead;
    int last=0;
    float envelope=1,maxcut=0,pk=0;
    double sum=0,sqMid=0,sqSide=0;
    for(int i=0;i<m.number;i++){
        int goal=std::min(m.number,i+422);
        while(last<goal){
            float p=buf[last].peak();
            while(!ahead.empty()&&p>=buf[ahead.back()].peak())ahead.pop_back();
            ahead.push_back(last++);
        }
        while(!ahead.empty()&&ahead.front()<i)ahead.pop_front();
        float peak=buf[ahead.front()].peak();
        float target=std::min(1.f,.815f/std::max(1.e-7f,peak));
        envelope+= (target-envelope)*(target<envelope?.021f:.000123f);
        envelope=std::min(envelope,.862f/std::max(.0001f,buf[i].peak()));
        maxcut=std::max(maxcut,1-envelope);
        auto y=buf[i]*envelope;
        buf[i]=y;
        pk=std::max(pk,y.peak());sum+=.5*(sq(y.l)+sq(y.r));
        sqMid+=sq(y.l+y.r);sqSide+=sq(y.l-y.r);
    }
    fprintf(stderr,"Active voices %d | RMS %.2f dB | peak %.2f dB | limiter %.2f dB | side %.2f dB\n",m.count,db(sqrt(sum/m.number)),db(pk),-db(1-maxcut),db(sqrt(sqSide/sqMid)));
}
inline void file(const char*path,const vector<Stereo>&audio,int from,int count){
    FILE*f=fopen(path,"wb");if(!f){perror(path);exit(1);}
    auto u16=[&](unsigned x){putc(x&255,f);putc((x>>8)&255,f);};
    auto u32=[&](unsigned x){u16(x);u16(x>>16);};
    auto marker=[&](const char*s){fwrite(s,1,4,f);};
    unsigned size=count*6;
    marker("RIFF");u32(36+size);marker("WAVE");marker("fmt ");u32(16);u16(1);u16(2);u32(rate);u32(rate*6);u16(6);u16(24);
    marker("data");u32(size);
    Dice r(27);vector<uint8_t> block(6144*16);
    for(int start=0;start<count;start+=block.size()/6){
        int n=std::min(int(block.size()/6),count-start),q=0;
        for(int i=0;i<n;i++){
            Stereo y=audio[from+start+i];
            for(float x:{y.l,y.r}){
                int val=int(std::round(x*8388607+.5f*(r.sym()+r.sym())));
                block[q++]=val&255;block[q++]=(val>>8)&255;block[q++]=(val>>16)&255;
            }
        }
        fwrite(block.data(),1,n*6,f);
    }
    fclose(f);
}
}

