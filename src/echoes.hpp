#pragma once
#include "lastfoley.hpp"

namespace orchestra {
// Headphone-only close detail. Let the on-screen physical picture and
// the location of its transient agree even on a rapidly moving camera.
struct InTheAisle: Ear {
    using Ear::Ear;
    void filigree(){
        for(int k=0;k<17;k++){
            CL_EMITTER(Shuttle);
            float center=timing::needle[k];
            // One high thread under tension. The shortened free length
            // over successive stitches is heard as a climbing pitch.
            int degree[]={0,2,4,7,9};
            float note=74+degree[k%5]+(k>=10?12:0);
            float span=std::min(.716f,.49f+.013f*k);
            float pitch=hz(note),v=k%2?.707f:-.672f;
            Wave fundamental,first,bright;Dice rand(k+376);
            Resonant snap(pitch*2.31f,2181.f);
            Low air(5231);
            mix.paint(center-.021f,span,v,.031f+.006f*(k%4==0),.351f,[&](int,float age){
                float u=age/span,phase=dt*pitch*(1+.22f*expf(-age*51.f)-.015f*u);
                float friction=.451f*air(rand.sym())+.227f*snap(rand.sym());
                float silk=fundamental.step(phase)+.63f*first.step(1.0067f*phase)+.3f*bright.step(phase*2.746f);
                return gate(0,.022f,.55f,.977f,u)*(.747f*friction*expf(-age*34)+.319f*silk*expf(-age*8.1f));
            });
        }
        {
            CL_EMITTER(Moth);
            for(float t:{32.303f,50.854f,54.311f,68.859f,95.531f,182.016f,183.214f,213.286f,243.623f,290.17f}){
                chime(t,90,.079f,.193f,1.23f,Glass,.47f);
                chime(t+.063f,93,.046f,-.323f,1.09f,Glass,.4f);
            }
        }
        // A clock tooth grazing the booth and the edge of the twisted strip.
        for(const float t:{17.221f,39.17f,86.841f,89.7f,98.476f,123.517f,240.089f}){
            CL_EMITTER(Roll);
            float duration=t<40?1.194f:1.531f;
            Dice r(frames(t)+5421);
            Resonant rustle(1394,1237),whip(4861,4917);
            Low env(381),silence(131);
            Wave flap;
            mix.paint(t,duration,.14f,.062f,.351f,[&](int i,float w){
                float x=r.sym(),u=w/duration;
                float detail=std::pow(.5f+.5f*flap.step(dt*(15.7f+21.76f*u)),5.f);
                float band=env(x)-silence(x);
                float air=.392f*rustle(x)+.097f*whip(x)+1.94f*band;
                return gate(.0,.28,.543,.99,u)*(.297f+.272f*detail)*air;
            });
        }
        // Three contacts resume the three sounds that were arrested in mid-air.
        for(int j=0;j<3;j++){
            CL_EMITTER(Bell);
            const float balance[]={0,-.624f,.627f};
            const int pitches[]={74,78,81};
            chime(250.07f+.048f*j,pitches[j],.131f,balance[j],1.571f,Chimes,.43f);
        }
    }
    // Draw the audio of the photographs from the same mix in memory. These
    // are not sampled instruments: the main synthesiser must already have
    // performed the first 174 s in this very run.
    void printed(){
        if(mix.first!=0||!mix.hear(218.,29.f))return;
        constexpr float stamps[]={219.14,219.931,220.654,221.729,225.437,226.573,
                                  227.311,228.38,232.094,232.981,234.157,235.218};
        for(int j=0;j<12;j++){
            CL_INDEXED(Photo,j);
            float time=stamps[j],source=.5f*(.491f+blocking::memory[j]);
            float len=j%3==0?.601f:.433f;
            int at=std::max(0,frames(source-len*.43f));
            Low cut(566),air(6397);
            float p=j%2?.787f:-.767f;
            float scale=(j<4?.176f:.129f);
            mix.paint(time,len,p,scale,.241f,[&](int i,float age){
                Stereo s=mix.dry[at+i];
                float v=.5f*(s.l+s.r);
                float a=age/len;
                return (air(v)-.846f*cut(v))*gate(0,.241,.434,1,a);
            });
        }
        // The sound missing between 04.18 and 05.18 is released inside
        // the zero. Both ends are tapered, but exactly 48,000 source samples
        // feed this voice and it is neither resampled nor time stretched.
        {
            CL_EMITTER(Clock);
            int first=frames(4.18);
            mix.paint(timing::release,1.f,0,.287f,.371f,[&](int i,float age){
                const auto& s=mix.dry[first+i];
                return (s.l+s.r)*.59f*gate(0,.014f,.944f,1.f,age);
            });
        }
    }
};
}
