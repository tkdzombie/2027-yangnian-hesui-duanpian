#pragma once
#include "percussion.hpp"
namespace orchestra {
// The score uses numbered notation. 1 is D4. Capitals are an octave below
// the figures and lowercase letters an octave above. Hyphen = hold, dot = rest.
// ~ for a scoop or bridge bend, ' for a grace note, ! for a strong attack.
inline int pitch(char key){
    constexpr int major[]={0,2,4,5,7,9,11};
    if(key>='1'&&key<='7')return 62+major[key-'1'];
    if(key>='A'&&key<='G')return 50+major[key-'A'];
    if(key>='a'&&key<='g')return 74+major[key-'a'];
    return 0;
}
enum Chord {D,A,Bm,G,Em,Fm,Ac,Ds,Gb,Open,C,Am,Bs,Fs};
struct Voicing{int bass;int tones[5];};
inline Voicing sound(Chord chord){
    switch(chord){
        case D:return  {38,{50,57,62,66,69}};
        case A:return  {33,{45,52,57,61,64}};
        case Bm:return {35,{47,54,59,62,69}};
        case G:return  {31,{43,50,55,59,66}};
        case Em:return {40,{47,52,59,62,67}};
        case Fm:return {42,{49,54,57,61,69}};
        case Ac:return {37,{49,52,57,64,69}};
        case Ds:return {42,{50,54,57,62,69}};
        case Gb:return {35,{47,50,55,62,67}};
        case Open:return {33,{45,52,57,62,64}};
        case C:return  {36,{48,55,60,64,67}};
        case Am:return {33,{45,52,57,60,67}};
        case Bs:return {35,{47,54,61,66,69}};
        case Fs:return {42,{49,54,58,61,69}};
        default:return {38,{50,57,62,66,69}};
    }
}
enum Style {Mist,Breath,Travel,Fanfare,Flight,Cutout,RiverSong,Round,Procession,Harvest,Ending};
struct Composer:Pit {
    using Pit::Pit;
    static float wetness(Instrument i){
        return i==Zheng?.567f:i==Dizi?.678f:i==Pipa?.35f:i==Erhu?.587f:i==Xiao?.81f:i==Glass?.857f:.467f;
    }
    // Time is stored in absolute seconds. Each phrase can choose a different pulse.
    float line(Instrument inst,float start,float tick,string score,float volume,float pan=0,
               int transpose=0,float sustain=.918f,float depth=-1,float looseness=.012f){
        Dice r(frames(start)+uint32_t(inst)*4123+744978);
        if(depth<0)depth=wetness(inst);
        score.erase(std::remove_if(score.begin(),score.end(),[](char ch){return ch==' '||ch=='|'||ch=='\n';}),score.end());
        int cursor=0;
        bool attack=false,ornament=false,bent=false;
        float previous=0;
        for(int i=0;i<score.size();i++){
            char key=score[i];
            if(key=='!'){attack=true;continue;}
            if(key=='~'){bent=true;continue;}
            if(key=='\''){ornament=true;continue;}
            if(key=='.'){cursor++;continue;}
            if(key==' '||key=='|'||key=='\n')continue;
            int value=pitch(key);
            if(!value){fprintf(stderr,"unknown note %c at %.2f\n",key,start);exit(1);}
            int span=1;
            while(i+1<score.size()&&score[i+1]=='-'){i++;span++;}
            float at=start+cursor*tick+(cursor?r.sym()*looseness:0);
            float tone=value+transpose;
            float touch=volume*(attack?1.123f:cursor%4==0?1.021f:.927f)*r.between(.944f,1.061f);
            float duration=tick*span*sustain;
            bool wire=inst>=Harp&&inst<Chimes;
            if(inst>=Chimes)duration+=inst==Glass?1.677f:2.213f;
            if(wire)duration+=inst==Pipa?.061f:inst==Qin?.463f:.227f;
            if(inst==Dizi||inst==Xiao)duration=std::max(.036f,duration-.037f);
            float slide=0;
            if(bent){
                if(wire)slide=(span>=3?1.846f:1.19f);
                else slide=std::clamp(previous>0?previous-tone:-2.f,-2.39f,2.07f);
            }
            if(ornament){
                float pickup=std::min(.077f,tick*.281f);
                float from=tone+((key=='3'||key=='c'||key=='7')?1:2);
                note(inst,at-pickup*.97f,from,pickup*.744f,touch*.619f,pan,depth);
            }
            note(inst,at,tone,duration,touch,pan+r.sym()*.041f,depth,slide);
            previous=tone;
            attack=bent=ornament=false;cursor+=span;
        }
        return start+tick*cursor;
    }
    void cascade(float t,float run,float base,float power,float pan0=-.53f,float pan1=.3f,bool down=false,int count=12,Instrument inst=Zheng){
        Dice r(frames(t)+count);
        int penta[]={0,2,4,7,9};
        for(int i=0;i<count;i++){
            float k=(i+.5f)/count;
            int m=down?count-1-i:i;
            float pitch=base+12*(m/5)+penta[m%5];
            float time=t+run*(.641f*k+.359f*k*k);
            float a=power*(.391f+.61f*sine(k*.411f+.04f))*r.between(.87f,1.13f);
            note(inst,time,pitch,inst==Glass?1.766f:.693f,a,blend(pan0,pan1,k),.721f);
        }
    }
    void chord(Instrument inst,Chord name,float t,float len,float level,float pan,int trans=0,int first=0,int total=4,float strum=.016f,float depth=.441f){
        auto c=sound(name);Dice r(frames(t)+int(inst));
        for(int i=first;i<first+total&&i<5;i++){
            int pitch=c.tones[i]+trans;
            float tone=level*(i==4?.71f:i<2?.973f:.903f);
            float place=pan+.073f*((i*3+1)%5-2);
            note(inst,t+strum*(i-first),pitch,len*r.between(.923f,1.047f),tone,place,depth);
        }
    }
    void bed(float start,float bar,std::initializer_list<Chord> names,Style style,float from,float to,int transpose=0){
        int index=0;Dice r(frames(start)+71351);
        for(Chord n:names){
            int i=index++;
            float t=start+bar*i,beat=bar*.25f;
            float p=blend(from,to,float(i)/std::max(1,int(names.size())-1));
            auto c=sound(n);
            int bass=c.bass+transpose;
            bool bright=style==Flight||style==Fanfare||style==Round||style==Procession||style==Harvest||style==Ending;
            bool pulse=style==Travel||style==Round||style==Procession||style==Harvest||style==Cutout;
            int top=(i%4==1||i%4==2)?1:0;
            if(style==Mist){
                chord(Pad,n,t-.041f,bar*.964f,.236f*p,-.063,transpose,0,4,.043,.739f);
                note(Bass,t+.066,bass,bar*.913,.246f*p,.0,.38);
                note(Strings,t+.336,c.tones[3+top]+transpose,bar*.749,.143f*p,.107,.762);
                continue;
            }
            if(style==Cutout){
                note(Bass,t,bass+12,beat*.684,.241f*p,.034,.293);
                chord(Sheng,n,t+.03f,bar*.766f,.142f*p,-.093f,transpose,1,3,.012,.431);
                for(int j=0;j<4;j++){
                    if(j%2)chord(Pipa,n,t+j*beat,beat*.411,.248f*p,.37f,transpose,1,3,.011,.39);
                    else note(Qin,t+j*beat,c.tones[j]+transpose,beat*.683,.47f*p,-.33,.379f);
                }
                continue;
            }
            if(style!=Travel){
                chord(Strings,n,t-.117,bar*(pulse?.887f:.974f),p*(bright?.246f:.197f),-.04f,transpose,0,4,.023,.551);
                if(bright){
                    note(Strings,t-.074,c.tones[4]+transpose,bar*.948,.168f*p,.209,.531);
                    note(Corno,t-.034,c.tones[0]+transpose,bar*.853,.278f*p,-.34,.54);
                    note(Corno,t+.043,c.tones[2]+transpose,bar*.807,.257f*p,-.23,.593);
                }else{
                    note(Pad,t,c.tones[4]+transpose,bar*.947,.161f*p,.16,.701);
                }
            }else chord(Strings,n,t-.087,bar*.863,.16f*p,-.138,transpose,0,3,.014,.412);
            if(style==Fanfare||style==Ending||style==Harvest){
                chord(Sheng,n,t-.116,bar*.821f,.147f*p,.31f,transpose,1,3,.024,.431);
            }
            note(Bass,t,bass,bar*(pulse?.37f:.941f),(bright?.566f:.404f)*p,0,.157f);
            if(pulse){
                note(Bass,t+2*beat,bass,beat*1.573f,.371f*p,.027,.233);
                int order[]={0,1,2,1,0,2,3,2};
                for(int j=0;j<8;j++){
                    float mark=t+beat*.5f*j+r.sym()*.011f;
                    int key=c.tones[order[j]]+transpose;
                    if(style==Round||style==Harvest)key+=j%4==3?12:0;
                    float g=(j==0?.476f:j==4?.39f:j%2?.208f:.273f)*p;
                    note(Bow,mark,key,beat*.381f,g,-.393,.242);
                    if(style==Procession||i%2==0){
                        note(j%2?Pipa:Yangqin,mark+.017,key+12,beat*.418f,g*.68f,.363,.381);
                    }
                }
                if(style==Travel||style==Harvest){
                    note(Bow,t+.74*beat,bass+12,beat*.24,.29*p,-.143,.239);
                    note(Bow,t+3.5f*beat,bass+12,beat*.281,.326*p,-.123,.34);
                }
            }else if(style==Flight||style==Fanfare){
                int seq[]={0,1,2,3,4,3,1,2,4,3,2,1};
                for(int j=0;j<12;j++){
                    if(style==Fanfare&&j%3==2)continue;
                    int pitch=c.tones[seq[j]]+transpose+(j>=6?12:0);
                    float time=t+bar*(j/12.f)+.007*r.sym();
                    note(j>=6?Harp:Zheng,time,pitch,beat*1.3,p*(j%3?.196f:.28f),j>=6?.481f:-.431f,.554);
                }
            }else if(style==Breath||style==RiverSong){
                int seq[]={0,1,2,4,3,2,1,3};
                int count=style==Breath?4:8;
                for(int j=0;j<count;j++){
                    if((style==Breath&&j==2)||(style==RiverSong&&(j==3||j==6)&&i%2))continue;
                    int key=c.tones[seq[(j+(i%2?1:0))%8]]+transpose;
                    float at=t+bar*j/count+.019*r.sym();
                    note(style==Breath?Harp:Qin,at,key,beat*1.74,(j==0?.331f:.213f)*p,.417f-.076f*j,.583);
                }
            }else if(style==Ending)chord(Zheng,n,t,bar*.747f,.314f*p,.41f,transpose,0,5,.095,.631);
        }
    }
    void beats(float t,float bar,int bars,int variant,float level){
        Dice r(frames(t)+31685);
        for(int i=0;i<bars;i++){
            float start=t+i*bar;
            float strength=level*blend(.839f,1.f,(i+1.f)/bars);
            const char* low=variant==0?"X.......x....o..":variant==1?"X..o..o.x...o.o.":variant==2?"X...o...x..o..o.":variant==3?"X.....o.x..o....":"X..o..o.x...x.o.";
            const char* high=variant==0?"....x......o..o.":variant==1?".o..x..o..o.X..o":variant==2?"..o.x..o..o.x.oo":variant==3?"....o..o..o.oo..":"..o.Xo.o..o.X..o";
            for(int j=0;j<16;j++){
                float tick=start+bar*j/16.f+(j?r.sym()*.0084f:0);
                if(low[j]!='.'){
                    float a=low[j]=='X'?.846f:low[j]=='x'?.62f:.309f;
                    float pitch=low[j]=='o'?94.2f:65.41f;
                    drum(tick,a*strength,pitch,r.sym()*.16f,j%8==0?1.12f:.477f,.29);
                }
                if(high[j]!='.'){
                    float p=r.sym()*.469f;
                    float a=high[j]=='X'?.541f:high[j]=='x'?.39f:.18f;
                    drum(tick+.009,a*strength,high[j]=='o'?187.61f:144.38f,p,.397,.368);
                    if(variant==1||variant==2||variant==4)wood(tick+.003f,a*strength*.792f,r.between(721,1102),-p,.16);
                    if(high[j]!='o'&&variant!=0)metal(tick+.016,.216f*strength,-p,.413,1);
                }
                if(j%4==2&&variant!=0&&variant!=3)
                    metal(tick+.013,.173f*strength,r.sym()*.72f,.144f,1);
            }
            if(i%4==3){
                roll(start+bar*.744f,bar*.238f,.327f*strength,154,7);
            }
            if(i%3==0&&variant>0)metal(start+.023,.361f*strength,-.45f,1.716);
        }
    }
};
}

