#pragma once
#include "overture.hpp"
namespace orchestra {
struct FoleySecond:Booth{
    using Booth::Booth;
    void perforations(){
        // Scrapes sound once per perforation. The velocity uses the same
        // clutch/brake curve as the 3D roller, measured in frames/second.
        float from=35.744f,rise=1.567f,flat=4.915f,fall=2.123f;
        float powered=.5f*rise+flat+.5f*fall;
        float speed=(3.5f*6.24f-1.217f+10*6.24f-4.517f)/powered;
        for(int j=1;j<155;j++){
            float u=(.52f*j-.136f)/speed;
            float t=0;
            if(u>powered)break;
            if(u<.5f*rise)t=sqrtf(2*u*rise);
            else if(u<.5f*rise+flat)t=u+.5f*rise;
            else t=rise+flat+fall-sqrtf(2*(powered-u)*fall);
            float pos=.531f*cosf(t*.814f);
            float a=.154f+.351f*arch(2.649,3.498,4.911,t);
            ratchet(from+t,a*(j%12?1:1.637f),pos,.693f+.02f*(j%5),.57f);
        }
    }
    void booth(){
        wind(20.07,35.93,.861f,.66f,.861f);
        for(int j=0;j<18;j++){
            float t=20.951f+.2457f*j;
            if(t>22.537f&&t<23.511f)continue;
            float side=(j%2?-.341f:.361f);
            steps(t,.467f,side,false,1.172f);
            ratchet(t+.009f,.274f,side,1.194f);
        }
        for(float t:{21.63f,23.618f,24.821f}){
            rush(t-.371,.89,.43,-.614,.43,1.372,.471);
            if(t<24.6f)glitter(t-.094,.83,.38,17,-.823,.314,81);
        }
        rush(22.514,1.742,.93,-.583,.656,.72);
        rustle(24.737,1.471,.971,-.217f);
        detune(25.128,.596f,-.14,688,109,.742,.56);
        for(int i=0;i<7;i++)steps(24.962+i*.148,.777f-i*.047f,i%2?.31:-.19,false);
        for(int i=0;i<24;i++){
            float q=i*.2143f;
            ratchet(25.126+q,.267f-.138f*q/5.f,.763f-.114f*q,.457+.057f*i,.52f);
        }
        boom(26.892,.571f,.419,3.113,56);
        rush(26.761,2.642,.631,-.43,.61,.617,.136);
        detune(27.36,.329,.43,84,44,1.833);
        breathe(26.524,1.417,1.117,-.284);
        rustle(30.048,.937,.621,.373);
        glitter(30.894,2.911,.41,21,.286,-.423,86);
        wing(31.443,4.289,1.162,.336,-.491);
        breathe(31.62,1.173,.81,-.031);
        rustle(33.411,1.011,.71,-.163);
        rush(33.247,1.731,.671,.419,-.771,1.367,.461);
        latch(35.551,.847,.361);
        wind(35.241,47.81,.629,.72,.621);
        motor(35.73,44.138,.461,.281,.673);
        perforations();
        detune(35.714,.37,-.26,56,97,2.372,.21);
        rush(36.441,2.531,.76,.679,-.661,.84,.66);
        rush(38.662,1.674,1.173,-.423,.561,1.667,.817);
        rush(40.429,3.574,.651,-.393,.813,.76,.56);
        for(int j=0;j<16;j++){
            float t=36.739f+.411f*j;
            steps(t,.364,j%2?-.179:.231,false,1.303);
        }
        wing(41.956,5.028,.971,-.357,.134);
        detune(43.21,.327,.316,157,53,1.086,.92);
        latch(44.333,.83,-.024);
        breathe(44.749,1.477,1.341,.251);
        rush(45.617,2.383,.686,.234,-.124,1.129,.87);
        glitter(46.411,1.747,.392,16,.277,-.389,86,true);
        jingle(47.059,81,.219,-.061);
        rush(55.267,.611,.33,-.419,.171,1.371,.741);
        glitter(65.827,1.883,.321,14,-.721,-.176,81);
        rush(69.26,1.293,.426,-.63,.817,.913);
    }
    void winter(){
        wind(79.361,100.946,.691,1.191,.756);
        for(int i=0;i<38;i++){
            float t=79.977+i*.4106f;
            float v=.41f-.319f*gate(85.61,88.1,92.98,93.32,t);
            steps(t,v,.186f,true,1.351);
            steps(t+.101f,v*.774f,-.184f,true,1.131);
            if(i%3==1)chime(t+.034f,81+i%2*5,v*.173f,.276f,1.33f,Glass,.591);
        }
        wing(80.17,4.89,.863,.413,-.636);
        rush(80.373,1.441,.417,-.887,.884,.873);
        rush(82.744,1.371,.527,.716,-.754,1.61);
        rustle(84.119,1.143,.711,.17);
        rush(84.828,4.059,.947,-.573,.731,.84,.714);
        glitter(85.862,3.794,.598,39,-.413,.417,81);
        boom(88.303,.353f,-.431f,2.641f,71.63f);
        rush(90.817,3.074,.596f,.719f,-.53f,.653f);
        wing(93.03,3.359,.954,.521,-.511);
        steps(95.237,.829,-.213,true,.84);
        rush(95.277,3.464,1.213,-.681,.811,.691,.483);
        glitter(95.217,2.774,.531,25,-.752,.397,86);
        rush(97.718,2.516,.716,.776,-.615,.837,.643);
    }
    void cutting(){
        rush(109.537,1.117,.493,-.477,.381,.917);
        for(int i=0;i<4;i++){
            float t=119.651+i*.977;
            rush(t,.874,.49,i%2?.84:-.78,i%2?-.617:.817,1.326,.451);
        }
        rush(122.61,2.718,.79,-.57,.633,.661);
        glitter(123.597,4.23,.511,43,-.763,.373,81,true);
        jingle(124.825,86,.573,-.173);
        // Stock, scissors and a folding card are three bands of shaped noise.
        for(int i=0;i<16;i++){
            float t=123.273+i*.314;
            float p=-.683f+i*.087f;
            rustle(t,.331,.374f+.347f*sine(.025f*i),p);
            ratchet(t+.088,.311,p,1.311f+.032f*(i%3),.47);
        }
        rush(126.314,2.778,.513,-.793,.619,1.681,.742);
        rustle(129.88,1.818,.636,.216);
        rush(134.631,2.314,.417,-.61,.21,1.163,.463);
        jingle(134.892,81,.314,-.237);
        rustle(137.773,1.241,.571,.116);
    }
};
struct Cue{
    float dest,original,end,up,down,gain;
};
inline void spliceTakes(Mix&bus,bool notes,bool effects){
    static const Cue edits[]={
        // Each source is another performance of the synthesiser in this process.
        {46.58f,17.18f,55.73f,1.244f,.531f,1},
        {55.232f,29.232f,70.193f,.51f,.486f,1},
        {69.726f,47.726f,80.276f,.478f,.553f,1},
        {98.356f,87.856f,110.163f,.499f,.361f,1},
        {109.863f,104.363f,122.813f,.383f,.648f,1},
        {131.908f,131.908f,174.317f,.078f,.613f,1}};
    double from=301.,end=0;
    for(auto& e:edits)if(bus.hear(e.dest,e.end-e.dest)){
        from=std::min(from,e.original-7.);
        end=std::max(end,double(e.original+e.end-e.dest+1.36));
    }
    if(end<=from)return;
    Mix original(std::max(0.,from),std::min(300.,end));
    if(notes){
        Score m(original);
        m.prologue();m.runAndLeap();m.flyingCarp();m.paperOpera();m.moonlitTown();
    }
#ifdef CHUNLING_HEADPHONES
    original.head.enabled=true;original.head.prior=true;
#endif
    if(effects){Foley f(original);f.perform();}
#ifdef CHUNLING_HEADPHONES
    fprintf(stderr,"Spatial emitters in source memories: %d\n",original.head.objects);
#endif
    Room().render(original);
    for(auto& e:edits){
        int i0=frames(e.dest)-bus.first,i1=frames(e.end)-bus.first;
        int length=i1-i0,offset=frames(e.original)-original.first;
        for(int i=std::max(i0,0);i<std::min(i1,bus.number);i++){
            int j=i-i0;
            float power=ease(0,e.up,j*dt)*ease(0,e.down,(length-j)*dt);
            float amount=e.gain*sqrtf(power);
            int idx=j+offset;
            if(idx>=0&&idx<original.number)bus.dry[i]+=original.dry[idx]*amount;
        }
    }
}
}

