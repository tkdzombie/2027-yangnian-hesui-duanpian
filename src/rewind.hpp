#pragma once
#include "movements.hpp"
#include "foley.hpp"
namespace orchestra {
struct Booth:Foley{
    using Foley::Foley;
    void ratchet(float t,float a,float pos,float tune=1.f,float size=1){
        CL_EMITTER(Wheel);
        Dice r(frames(t)+622374);
        Resonant body(1470*tune,199*tune),nut(3630*tune,214*tune);
        Low air(6216*tune);
        float len=.117f*size;
        mix.paint(t,len,pos,.106f*a,.24f,[&](int,float v){
            float x=v/size;
            float pulse=expf(-x*340)+.44f*gauss((x-.0084f)*537)+.27f*gauss((x-.0271f)*212);
            float q=air(r.sym())*pulse;
            return (.81f*body(q)+.627f*nut(q)+.55f*q+sine(428*x*tune)*expf(-94*x)*.15f)*ease(len,len*.78f,v);
        });
    }
    void motor(float t,float end,float amount,float pan,float speed){
        CL_EMITTER(Motor);
        if(!mix.hear(t,end-t))return;
        Dice r(frames(t)+831);
        Low grain(3117),sub(413);
        Resonant ring(771,123),ring2(2466,431);
        mix.paint(t,end-t,pan,.028f*amount,.31f,[&](int,float v){
            float h=v*speed;
            float frame=h*23.976f+.024f*sine(h*1.357f);
            float off=frame-floorf(frame);
            float flap=gauss((off-.131f)*9.37f)+.671f*gauss((off-.471f)*16);
            float q=grain(r.sym());
            float body=.477f*sine(frame*2)+.37f*sine(frame*3.77f)+.13f*sine(frame*9.016f);
            return gate(0,.42f,end-t-.431f,end-t,v)*(.43f*sub(q)+body*.219f+.71f*ring(q*flap)+.45f*ring2(q*flap)+.971f*q*flap);
        });
    }
    void detune(float t,float a,float pan,float high,float low,float length,float resonance=.5){
        if(!mix.hear(t,length))return;
        Wave fund(0),vib(.21f),grain(.41f);
        Low scratch(917);
        Dice r(frames(t)+183053);
        mix.paint(t,length,pan,.071f*a,.28f,[&](int,float v){
            float u=v/length;
            float fr=blend(high,low,1-sq(1-u))*(1+.022f*sine(9*v));
            float q=fund.step(fr*dt);
            float h=vib.step(fr*dt*2.007f);
            float g=grain.step(fr*dt*3.653f);
            return gate(0,.018,.601,1,u)*(q+.38f*h+.11f*g+resonance*scratch(r.sym()*q));
        });
    }
    void latch(float t,float power,float pan){
        CL_EMITTER(Wheel);
        ratchet(t-.027f,power*.748f,pan,.651,1.62f);
        wood(t,power*.78f,487,pan,.148f);
        ratchet(t+.007f,power*1.42f,pan,.879f,.781f);
        ratchet(t+.034f,power*.73f,pan-.093f,1.051f);
        metal(t+.014f,power*.219f,pan,.319f);
        drum(t,power*.472f,118,pan,.39,.23);
    }
    void first(){
        motor(0,4.17,1.27,-.271,1);
        for(int i=0;i<3;i++){
            float t=i+.161f;
            float pan=i==0?-.18f:i==1?.17f:0;
            latch(t,1.17f,pan);
            rustle(t-.139f,.251f,.653f,pan);
            ratchet(t+.65,.43f,pan+.097f,1.181f);
            rush(t+.483f,.681f,.577f,-.79f,.42f,.651f,.56f);
        }
        rush(2.391,1.573,.858,.41,-.51,.644,.793);
        boom(3.364,.463f,-.12f,1.71f,71.f);
        glitter(3.412,.574,.881,12,.43,-.35,88);
        jingle(3.547,81,.464f,.0f);
        detune(3.967,.96,.026,339,43,.286,.931);
        for(int i=0;i<3;i++){
            float t=i==0?4.213f:i==1?4.529f:4.801f;
            float v=i==0?1.f:i==1?.81f:.66f;
            ratchet(t-.027f,v,.106,.643f,.57f);
            latch(t,.789f*v,-.086f);
            detune(t-.014f,v*.889f,0,255-i*37,62,.137f,.67f);
        }
        rustle(5.37,.43,.931,.04);
        steps(5.603,1.18,-.03f,false,.971);
        steps(5.681,.684f,.12f,false,.817);
        jingle(5.657f,81,.274f,-.181);
        breathe(5.79,1.3,.356,.041f);
        rustle(6.141,.57,.47,-.42);
        rustle(7.206,.609,.617,.363);
        breathe(7.805,.931,.776,.041f);
        wind(6.138,13.337,.177,.31,.852);
        rustle(8.461,.473,.326,.031);
        rustle(9.256,.671,.64,-.067);
        for(auto t:{10.13f,10.711f}){
            int v=t>10.52f;
            wood(t,1.031f,v?721:549,-.216f,.143f);
            drum(t,.36f,v?126:101,-.166,.481,.129);
            detune(t,.44,-.14,v?891:682,v?431:323,.171,.014);
            chime(t+.039f,v?81:78,.39f,-.171f,1.77,Glass,.961);
            glitter(t+.026f,.341f,.219f,5,-.127f,.791f,86);
        }
        breathe(11.237,1.21,.531f,.019f);
        rustle(12.173,.621,1.331,.119);
        steps(12.646,.737,.111,false);
        rush(12.481,1.482,1.16,-.328,.313,.947,.651);
        jingle(12.757,86,.49,.031);
        steps(13.542,1.27,-.131,false,.81);
        steps(13.597,.847,.143,false,.88);
        detune(13.529,.713f,.07f,261,64,.372f);
        glitter(13.536,1.612,.536,22,-.286,.724,76);
        wind(13.81,22.182,.887,.796,1.17);
        motor(14.472,24.716,.763,.406,.817);
        rush(14.116,3.167,.851,.731,-.861,.711,.318);
        rush(16.485,3.276,1.431,-.781,.88,.626,.734);
        ratchet(15.237,.656f,.32f,.647,1.3f);
        ratchet(15.379,.399f,.21f,.72,1.17f);
        metal(17.531,.153f,-.38f,1.927,0,true);
        for(int i=0;i<6;i++){
            float alpha=float(i)/5;
            ratchet(18.909f+.604f*alpha,.521f,.484f-.651f*alpha,.571f+.333f*alpha);
        }
        latch(19.397,.751f,-.29);
    }
};
struct Weave:Composer{
    using Composer::Composer;
    void first(){
        bed(.137f,1,{D,G,Open},Fanfare,.913,1.18);
        for(int i=0;i<3;i++){
            float t=.16f+i;
            drum(t,.913f+i*.117f,61+13*i);
            wood(t+.497f,.673f,756+123*i,.37f-i*.27f);
            chime(t,.0f+(i?i==1?78:81:74),.397f-i*.02f,.004f,1.364,Glass,.417);
            gong(t,.426f,45.7f+2.5f*i,.39f-.31f*i,.918,1);
        }
        line(Corno,.17,.25,"1--. 3--. 5--.",.813f,.17,-12);
        line(Zheng,.17,.125,"15-3 1-35 63-1 35~a5 !6-~35 ~a~b~a5",.583,-.374f);
        metal(2.417,.572,.17,.893,0,true);
        roll(2.342,.947,.873,112,16);
        impact(3.333f,1.171f,.11f);
        chord(Sheng,D,3.333,.981,.714,-.26,12,0,4,.012,.19);
        cascade(3.318,.613,50,.38,-.771,.473,false,15,Yangqin);
        // A tiny call in the empty room, then the same interval on a larger scale.
        note(Pipa,6.83,62,.497,.335,-.431);
        note(Pipa,7.875,66,.537,.292,.381);
        note(Qin,8.771,57,.431,.374,.01);
        note(Harp,9.377,71,.351,.161,.017);
        line(Xiao,10.991,.261,"'5-~65 ~3--.",.364,.25);
        chord(Pad,Open,11.121,2.291,.36,-.16,12,0,3);
        metal(12.337,.263f,.313f,1.203f,0,true);
        cascade(12.48,1.059,50,.227,-.22,.781,false,13,Zheng);
        impact(13.54,.899,.021);
        chime(13.553,74,.431,-.143,5.62,Temple,.817);
        bed(13.55,2,{Bm,G,Ds,Open},Flight,.873,1.032);
        line(Erhu,13.673,.25,"~3--5 6-~5- 3--- ~2-31   ~5--6 ~a-~65  ~3--5 2---",.574f,-.084f);
        line(Corno,13.673,.5,"1--- 3--- 5--6 2---",.493f,.219,-12);
        line(Sheng,14.543,.25,"...1 ~3-5- 6-~53 2--- 35-- ~6-~a- 5---",.396,.413);
        cascade(16.25,1.323,47,.224,-.72,.67,false,18,Harp);
        impact(17.574,.612,.12f);
        jingle(17.651,81,.571,.219f);
        drum(18.589,.487f,77,-.173);
        drum(19.528,.733,98,-.163);
    }
};
}

