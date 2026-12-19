#pragma once
#include "ringscore.hpp"
namespace orchestra {
struct Ear: FoleySecond{
    using FoleySecond::FoleySecond;
    void wool(float t,float len,float power,float pan,float tension=1.f){
        CL_EMITTER(Loose);
        if(!mix.hear(t,len))return;
        Dice r(frames(t)+191136);
        Low rough(4013),low(672);
        Resonant friction(805*tension,577),loose(3523,1478);
        Wave fibre(.26f),fibre2(.84f);
        mix.paint(t,len,pan,.0873f*power,.221,[&](int i,float time){
            float u=time/len;
            float speed=.219f+.714f*sq(sine(.51f*u))+.071f*sine(time*8.19f);
            float a=.114f+sq(.31f+.27f*fibre.step(dt*39*tension*speed)+.24f*fibre2.step(dt*73*tension*speed));
            float x=r.sym(),tip=rough(x),y=tip-low(tip);
            return gate(0,.111,.811,1,u)*a*speed*(friction(tip)*.71f+.51f*loose(y)+.76f*y);
        });
        int count=int(len*43)+5;
        for(int i=0;i<count;i++){
            float w=r();
            float freq=r.between(890,3341)*tension;
            Resonant tang(freq,freq*.096f);
            float co=(.341f+.51f*sq(sine(w*.521f)))*power*r.between(.17,.77);
            float time=r.between(.003,.019);
            mix.paint(t+w*len,time,pan+r.sym()*.076,.028f*co,.16,[&](int i,float v){
                return tang(r.sym()*ease(.003,0,v))*ease(time,.0,v);
            });
        }
    }
    void fall(){
        // As the view of the bridge contracts, so does the width of its sound.
        stream(173.744,176.417,.641);
        rush(173.904,2.548,.493f,-.37,.13,.574,.13);
        detune(174.213,.326,.142,431,83,1.737,.36);
        wind(175.1,181.319,.267,.471,.641);
        droplet(176.191,.153,-.24,1571,.251);
        breathe(177.764,1.376,.713,-.371);
        wool(178.421,.466,.43,-.276);
        detune(179.328,.164,.089,1464,317,1.341,.169);
        rush(179.721,1.498,.323,-.187,.113,1.41,.147);
        float d=timing::pearl;
        droplet(d,1.217,-.071,1011,.321);
        splash(d+.017,.492,.0,.573,23);
        boom(d+.051,.231,.0,1.077,96);
        droplet(d+.196,.63,.32,1729,.271);
        droplet(d+.333,.49,-.197,2209,.231);
        glitter(181.291,1.818,.426,18,-.311,.399,86);
        wing(181.462,4.171,1.463,.371,-.49);
        breathe(182.427,1.03,.717,.221);
        rush(182.57,1.942,.44,-.41,.557,1.277,.391);
        wool(184.377,.727,.947,-.411);
        wool(185.346,1.934,1.047,-.216,.74);
        chime(185.584,83,.131,-.294,1.421,Glass);
        wind(183.476,190.037,.314,.537,.89);
        detune(186.149,.219,-.387,227,519,.727,.197);
        wing(186.167,4.34,1.171,-.18,.66);
        breathe(186.904,1.017,.641,.074);
        steps(187.388,.49,-.213,false,.93);
        rush(187.29,2.273,.683,-.68,.821,.817,.441);
        glitter(188.474,2.647,.493,18,-.473,.687,86);
        rush(189.666,1.8,.415,.71,-.731,1.74,.43);
        wing(190.057,1.718,1.798,.619,-.376);
        wool(190.114,1.573,.777,.237,1.27);
    }
    void hooks(){
        wind(190.3,216.37,.341,.737,1.171);
        for(int i=0;i<17;i++){
            float p=i%2?.481:-.457;
            float t=timing::needle[i];
            float span=i<16?timing::needle[i+1]-t:1.1f;
            float a=.76f+.287f*ease(0,13,i);
            ratchet(t-.038f,a*.643f,p,.731f+i*.029f,.691);
            wood(t,a*.617f,593+(i%4)*41,p,.117);
            ratchet(t+.023f,a*.419f,p,1.291f,.597);
            wool(t-.041f,span*.62f,.631f*a,p,.86+.019f*i);
            if(i==16)break;
            float len=std::min(1.52f,span*.911f);
            rush(t+.076,len,.561f*a,p,-p,1.164f+.19f*sine(i*.47f),.431f);
            if(i<6)wing(t+.123f,span-.14f,.777f,p,-p);
            if(i%4==0&&i<12)glitter(t+.079f,len,.237,7,p,-p,86,true);
            if(i>6&&i%2==1)ratchet(t+.32f,.331f,p,.96,1.37);
        }
        motor(193.347,209.71,.327,.367,.611);
        rustle(194.771,1.166,.76,.31);
        rustle(196.871,1.474,.73,-.51);
        rush(199.981,2.874,.547,.746,-.51,.536);
        detune(201.531,.364,-.279,91,159,3.851,.273);
        rush(204.114,2.939,.631,-.81,.609,.731);
        ratchet(209.684,.876,.123,.684);
        steps(209.821,.593,-.223,false,.864);
        breathe(209.916,1.397,.541,-.279);
        wool(209.945,.843,1.117,.313);
        detune(210.027,.517,-.151,121,221,.634,.711);
        steps(210.653,.837,-.23,false,.871);
        rustle(210.731,.974,1.121,-.291);
        breathe(210.861,1.129,.581,-.31);
        detune(210.914,.363,.077,93,351,1.339,.421);
        wool(211.429,.949,1.761,.227,1.717);
        rush(211.33,1.213,1.07,-.734,.136,.796,.84);
        rush(211.63,.964,.843,.687,-.127,.613,.74);
        // Both gears close on the very same tooth.
        float t=timing::lock;
        latch(t,1.131,-.181);
        latch(t+.028,.673,.413);
        boom(t+.018,.917,-.119,2.16,47);
        ratchet(t+.18,.311,-.47,.93);
        glitter(t+.007,2.07,.573,28,-.73,.79,86);
        wing(212.842,2.417,1.239,.417,-.319);
        for(int i=0;i<6;i++){
            float time=213.242+i*.094;
            wool(time,.494,.47,i%2?.387:-.32,1.21);
        }
        rush(213.03,1.727,.431,.647,-.413,1.163,.83);
        jingle(214.838,86,.274,-.317);
        rustle(215.373,1.514,.674,.391);
        rush(216.23,2.037,.661,-.63,.56,.667,.283);
    }

    void sheets(){
        // A passing card is heard as two short puffs with a bright, dry edge.
        // Their density is greatest between readable angles.
        for(int j=0;j<3;j++){
            float end=timing::tilt[j];
            float beg=j?j==1?225.024f:231.67f:218.231f;
            float to=j==1?.749f:-.817f;
            float len=end-beg;
            wind(beg,end,.391,1.017,.917);
            rush(beg+.117f,len*.94f,.687,-to,to,j==1?.637f:.837f,.64f);
            rush(beg+.716f,len-.811f,.543,to,-to,1.781f,.22f);
            Dice r(j+7658);
            for(int i=0;i<82;i++){
                float u=r();
                float g=.43f+.477f*arch(.06,.53,.891,u);
                float pan=to*(2*u-1)+r.sym()*.247f;
                float time=beg+len*(.5f+.5f*(2*u-1)*(.633f+.367f*sq(2*u-1)));
                float size=r.between(.14,.89);
                if(i%3==0)rustle(time,size*.736f,.211f*g,pan);
                ratchet(time,.163f*g*(.427f+size),pan,r.between(1.32f,2.09f),.49f*size);
            }
            glitter(end-1.029f,2.29f,.31f,21,-to,to,j%2?81:86);
            // A double click, with a much quieter mirror return.
            ratchet(end-.041f,.673f,.143,.719,1.373);
            ratchet(end,.897f,-.124,1.023,.874);
            ratchet(end+.171f,.317f,.391,1.11,.791);
            wood(end+.018f,.617f,449,.014,.341);
            boom(end,.489f,.031,1.473,61+j*4);
        }
        rush(238.36,3.516,1.111,.767,-.814,.681,.472);
        detune(238.77,.42,-.213,88,41,3.101,.536);
        rustle(239.116,.971,.627,-.542);
        rustle(239.671,.774,.493,.438);
        motor(240.67,243.316,.751,.21,.87);
        rush(240.98,2.33,.584,-.417,.576,1.137,.471);
    }
    void time(){
        for(float t:{241.313f,242.313f,243.313f}){
            latch(t,t<242?.312f:t<243?.61f:.91f,.11);
        }
        detune(243.294,.791,.116,241,61,.184,.773);
        wing(242.67,2.697,1.716,-.273,.171);
        ratchet(243.616,.483,.14,.66,.743);
        ratchet(243.891,.416,.19,.711,.62);
        wool(244.084,.426,.526,-.212,1.211);
        detune(244.143,.326,-.073,87,277,.534,.731);
        latch(244.682,1.072,-.18);
        rustle(244.683,.336,1.017,-.27);
        rush(244.623,.74,1.016,-.41,.17,1.336,.563);
        latch(timing::release,1.361,.13);
        boom(timing::release,.613,-.198,1.377,71);
        motor(245.113,249.77,.863,-.274,1.013);
        rush(245.32,1.634,.944,.773,-.617,.633,.417);
        for(int j=0;j<16;j++){
            float t=245.389+j*.0681;
            ratchet(t,.417,-.614f+.079f*j,.921f+.031f*j,1.163f);
        }
        glitter(245.587,1.749,.517,24,-.672,.811,81);
        wool(245.926,.96,.943,-.191);
        rush(246.114,1.11,1.017,-.581,.416,1.114,.616);
        steps(247.111,.91,.137,false,.831);
        steps(247.171,.613,-.03,false,.914);
        jingle(247.187,81,.393,.17);
        breathe(247.463,.976,.476,.164);
        rustle(247.894,.713,.613,-.24);
        steps(248.319,.944,-.181,false,1.021);
        rush(248.157,1.374,1.311,-.431,.497,.873,.727);
        glitter(248.69,1.317,.713,17,-.616,.631,81);
        float t=timing::spring;
        boom(t,.736,-.131,1.44,67);
        rush(t-.116,.684,.696,.641,-.481,1.237);
        wind(t,252.814,.574,.743,1.294);
        for(int i=0;i<3;i++){
            float contact=250.039f+i*.067f;
            float p=(i-1)*.431f;
            steps(contact,.961,p,false,.867f+i*.089f);
            steps(contact+.059f,.584,p+.07,false,1.04);
        }
        rustle(250.593,.719,.653,.316);
        breathe(250.896,1.241,.567,-.124);
        rush(251.571,1.613,.747,-.473,.61,.736);
    }
    void star(){
        int id=0;
        for(auto burst:displays){
            if(skyClearance(burst))firework(burst,id);
            id++;
        }
        rush(262.469,1.254,.574,.763,-.487,.796);
        breathe(264.447,1.678,.579,.132);
        for(int i=0;i<7;i++)steps(265.762+i*.184,.473,(i%3-1)*.431,false);
        glitter(266.873,2.017,.531,26,-.713,.471,88);
        rush(266.914,2.713,.917,-.737,.62,.613,.371);
        for(int j=0;j<4;j++){
            float t=267.513f+j/1.267f;
            float p=-.541f+j*.278f;
            for(int i=0;i<3;i++){
                float k=i==0?0:i==1?.136f:.294f;
                float amp=(i==0?.687f:i==1?.431f:.531f);
                drum(t+k,amp,i==0?59:89,p,.914,.583);
                wood(t+k+.024f,amp*.76f,429+63*i,p,.196);
                steps(t+k,amp*.712,p,false,.831f);
            }
        }
        boom(270.15,.63,.279,1.97,51);
        rush(269.956,2.457,.81,-.413,.684,.711,.346);
        jingle(270.392,88,.379,.094);
        rush(271.769,1.994,.961,.631,-.641,1.221,.774);
        glitter(271.814,2.874,.756,79,.719,-.897,88);
        rush(272.93,1.81,.694,-.38,.317,1.117,.714);
        boom(273.631,.51,.17,2.09,58);
        glitter(277.627,2.91,.53,37,.544,-.631,88,true);
        rush(279.456,2.47,.844,.61,-.39,.716,.641);
    }
    void knots(){
        wind(279.739,292.041,.564,.937,1.068);
        wing(280.439,5.67,1.213,.174,-.519);
        glitter(281.136,3.373,.41,21,-.61,.541,86);
        breathe(282.833,1.367,.514,-.047);
        wool(283.391,1.481,1.389f,-.167f,.763f);
        for(int j=1;j<=2;j++){
            float p=j==1?-.541f:.494f;
            float hop=284.989f+j*.137f;
            steps(hop,.691,p,true);
            steps(hop+.923,.841,p,true);
            float give=285.489f+(j-1)*.413f;
            rush(give,1.187,.476,p,.015,1.561,.43);
            wool(give,1.251,.897,p);
            glitter(give+.147f,1.307,.36,11,p,.11,86);
        }
        wing(286.294,3.131,.867,.626,.081);
        wool(286.713,1.103,.961,.147,1.34);
        wood(287.493,.371,851,0,.133);
        glitter(287.459,1.136,.319,13,-.173,.32,86);
        breathe(287.919,1.367,.37,.061);
        for(int i=0;i<3;i++)rustle(288.336+i*.13,.89,.396,(i-1)*.31f);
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
};
}

