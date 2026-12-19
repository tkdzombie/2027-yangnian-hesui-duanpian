#pragma once
#include "soundstage.hpp"
#include "ticks.hpp"

namespace orchestra {
struct NegativeMusic:SecondWind{
    using SecondWind::SecondWind;
    // A glass harmonica. As the camera reaches the exact perspective the
    // revolving, detuned partials slowly settle onto a single common pitch.
    void focus(float t,float travel,int midi,float strength,float pan,float fall=2.54f){
        if(!mix.hear(t-travel,travel+fall))return;
        Dice rng(frames(t)+1131);
        for(int j=0;j<8;j++){
            float freq=hz(midi+(j/4)*12+(j%4>1?7:0));
            int dir=j%2?1:-1;
            float h=rng.between(.82f,1.11f);
            float g=1/(1.4f+(j/4)*1.7f+(j%4>1?.83f:0));
            float phase=rng();
            Wave u(phase),higher(rng()),whisper(rng());
            Low air(1807);
            float drift=dir*(.024f+.077f*rng());
            mix.moving(t-travel,travel+fall,.047f*strength*h*g,.914f,[&](int i,float a){
                float approach=ease(.0,travel,a),shut=ease(travel+.013f,travel+fall,a);
                float rise=1-approach;
                float pitch0=dt*freq*(1+drift*sq(rise)+dir*.0016f+.0009f*sine(.91f*a+phase));
                float x=u.step(pitch0),y=higher.step(pitch0*2.0014f),z=whisper.step(3.0019f*pitch0);
                float grain=air(rng.sym());
                float level=sq(approach)*(1-shut)*(.91f+.091f*sine(phase+a*.77f));
                float point=blend(sine(.19f*a+phase)*.73f,pan+dir*.217f,approach);
                return place(point,level*(x+.184f*y+.083f*z+.154f*grain*x));
            });
        }
    }
    void drop(){
        // A lonely interval answered five seconds later by a single drop.
        focus(175.187,1.43,59,.523,-.271,3.67);
        note(Pad,174.276,47,4.97,.269,.143,.811);
        note(Strings,174.773,54,3.73,.231,-.33,.851);
        chime(175.698,83,.139,.511,4.617,Glass,.981);
        note(Xiao,176.173,69,1.29,.329,.17,.868,-.261);
        note(Erhu,177.532,66,1.723,.346,-.21,.871,2.116);
        note(Harp,178.738,59,1.909,.323,.391,.741);
        note(Harp,179.217,54,1.636,.209,-.531,.814);
        // No metrical pulse until the butterfly is born from the tear.
        chime(timing::pearl,74,.431,0,3.151,Glass,.827);
        chord(Harp,G,181.367,2.76,.193,-.183,0,0,5,.094,.831);
        note(Bass,181.59,43,2.491,.226,-.114,.482);
        chord(Pad,G,181.791,2.772,.296,.211,0,0,4,.111,.81);
        line(Xiao,182.336,.339f,"~1-~35 ~6-~5-",.384,.186,0,.866,.764);
        jingle(182.633,81,.247,.12);
        note(Qin,184.512,50,2.18,.491,-.183,.526);
        line(Zheng,184.83,.302f,".... 1-.3 '5--~3 2-..",.406,-.113);
        line(Kalimba,184.941,.302f,"3..5 ..6. 3--. ..5.",.271,.411,12);
        chord(Strings,D,185.117,3.082,.131,.061,0,0,4,.143,.797);
        note(Sheng,186.898,57,2.391,.34,.211,.622);
        chime(188.651,78,.194,-.316,2.413,Glass);
        bed(188.81,3.11,{Open},Breath,.647,.662);
        line(Dizi,188.956,.372,"1-2- 3-5-",.386,.133);
        cascade(190.373,1.426,50,.161,-.631,.764,false,11,Harp);
        metal(190.932,.141,.37,.966,0,true);
    }
    void shuttle(){
        // The seventeen eyelets rewrite the opening phrase. Time is indexed
        // by the position of the shuttle, so the accelerando cannot drift.
        constexpr int bellSong[]={62,66,69,71,69,66,64,62,66,69,71,74,76,74,71,69,74};
        constexpr Chord changes[]={D,Ds,G,Bm,D,Ds,Em,Open,D,Ds,G,G,Em,Open,A,A,D};
        float grow=0;
        for(int j=0;j<=16;j++){
            float t=timing::needle[j];
            float end=j<16?timing::needle[j+1]:210.821f;
            float span=end-t;int m=bellSong[j];
            float loc=j%2?.397f:-.411f;
            grow=ease(0,14,j);
            float amp=.863f+.247f*grow;
            chime(t+.002f,m+12,.188f*amp,loc,1.274f+.41f*span,Glass,.611);
            note(Yangqin,t,m,.786f*span+.286f,.587f*amp,loc*.63f,.56);
            note(Pipa,t+.006f,m-12,.621f*span,.54f*amp,-loc,.423);
            if(j<8||j%2==0){
                float duration=j>=8&&j<16?timing::needle[j+2]-t:span;
                auto ch=changes[j];auto bass=sound(ch);
                chord(Strings,ch,t-.09f,duration+.027f,.187f+.041f*grow,-.166f,0,0,4,.0091,.581);
                note(Bass,t,bass.bass,duration*.937f,.431f*amp,.027,.397);
                if(j<8)note(Erhu,t+.026f,m,span*.841f,.467f*amp,-.094,.632,j?bellSong[j-1]-m:-.167);
                drum(t,.369f+grow*.286f,j%3?99:68,-loc*.37f,.691);
            }else{
                drum(t,.397f,131,-loc*.81f,.44);
            }
            for(int n=1;n<4;n++){
                float u=n*.25f;
                auto chord=sound(changes[j]);
                float plink=amp*(n==2?.312f:.212f);
                int d=(n+2*j)%4;
                note(n==2?Harp:Zheng,t+span*u,chord.tones[d]+(n==2?12:0),span*.32f+.136f,plink,-loc+.047f*n,.58);
                if(n==2||j>8)wood(t+span*u,(n==2?.31f:.196f)*amp,660+(n==2?133:340)+41*(j%3),loc,.119f);
            }
        }
        note(Corno,191.887,50,4.317,.347,.22,.623);
        line(Xiao,192.684,.3775f,"3-~56 5-~3- ~1--- 2-~35",.401,.15,12);
        cascade(194.127,.814,57,.129,.53,-.63,true,10,Kalimba);
        roll(196.201,.821,.267,126,8);
        note(Corno,197.093,55,3.12,.369,.23,.617);
        line(Sheng,198.863,.351,"1-~35 6-~53 2153 2---",.337,.231,-12);
        metal(199.632,.213,-.33,.583,1,true);
        line(Dizi,200.243,.267,"5-~65 '3-2- 1---",.41,.12,12,.931,.684);
        cascade(202.891,1.217,50,.111,-.611,.527,false,13,Yangqin);
        line(Erhu,204.119,.3333,"3-~5- 6-~a- b--a ~6-5-",.621,-.116);
        line(Sheng,204.111,.3333,"1-~3- 5-~6- 6-~5- 2---",.397,.24);
        line(Dizi,204.13,.1667,"!35'65 ~3-21 356a '65~a- b-~ab ~a-65 65~32 5---",.431,.127);
        roll(208.106,1.43,.524,137,16);
        gong(209.639,.399,45,-.441,1.886,-1);
        note(Bass,209.754,33,2.521,.462,-.173,.61);
        chord(Bow,Bs,210.12,1.719,.231,.17,0,0,3,.046,.371);
        chord(Sheng,Open,211.391,.863,.213,.067);
        roll(211.279,1.007,.441,93,16);
        metal(211.307,.429,-.247,.981,0,true);
        // The film locks. A broad, very slow cadence lets the knot finish tying.
        constexpr float t=timing::lock;
        impact(t,.897,-.047,38);
        gong(t+.033,.334,49.271,.391,2.973);
        chime(t+.071,74,.397,-.317,3.313,Temple,.747);
        bed(t,2.675,{D,G},Fanfare,.867,.674);
        line(Erhu,t+.041,.3344,"1-~35 6--5 ~3-5- ~1---",.671,-.244,0,.949,.771);
        line(Corno,t+.012,.6688,"1-35 6---",.574,.173,-12);
        line(Glass,t+.143,.3344,"3..5 ..~6. 5..2 .1..",.14,.317,12);
        cascade(216.384,1.543,50,.212,.739,-.511,false,13,Zheng);
    }

    void memory(){
        // First, one photograph. Then a hanging chord of thousands of them.
        note(Qin,218.077,47,3.711,.471,-.141,.823);
        chord(Pad,Bs,218.187,4.533,.246,.064,0,0,4,.369,.856);
        chime(218.716,71,.163,.348,3.576,Glass,.842);
        chime(219.878,78,.183,-.349,3.832,Glass,.873);
        chime(220.777,86,.135,.167,3.883,Glass,.816);
        line(Xiao,219.133,.477,"6-~5- 3-~2-",.391,.122);
        for(int shot=0;shot<3;shot++){
            auto t=timing::tilt[shot];
            float begin=shot==0?218.66f:(shot==1?225.137f:231.717f);
            float rise=t-begin;
            int m=shot==0?62:(shot==1?66:69);
            // The same three pitches as the countdown and three friends.
            Chord ch=shot==0?G:(shot==1?Bm:D);
            int root=sound(ch).bass;
            float size=.771f+.13f*shot;
            focus(t,rise,m,size*.867,shot==1?-.17f:.11f);
            focus(t,rise*.67f,m-12,size*.671,-.117f);
            focus(t,rise*.54f,m+12,size*.331,.151f);
            cascade(t-1.93,1.924,50,.123f+.018f*shot,shot==1?-.71:.71,shot==1?.68:-.68,shot==1,16,Glass);
            chime(t,m,.495f*size,-.09,4.326,Temple,.874);
            note(Bass,t-.033,root,shot==2?3.079:3.47,.607f*size,-.11,.546);
            note(Corno,t-.129,m-12,shot==2?2.893:2.626,.637f*size,.139,.634);
            chord(Strings,ch,t-.237,3.134,.331f*size,-.064,0,0,5,.037,.684);
            chord(Harp,ch,t,1.72,.281f*size,.243,0,0,5,.043,.757);
            chime(t+.129,m+12,.277f*size,.113,2.991,Glass,.73f);
            if(shot==0||shot==1){
                drum(t-.033,.66f*size,shot?57:54,.054,1.271,.461);
            }else{
                impact(t-.042,.863,.06,38);
                gong(t+.114,.379,52.9,.441,3.249,-1);
            }
        }
        // Two rotation arcs. On the second, low strings answer the solo above.
        line(Erhu,223.593,.368f,"1--3 ~5-6- ~5--- ~321-",.561,-.212,0,.968,.756);
        note(Harp,226.144,50,1.739,.481,.214,.701);
        chord(Pad,Ds,226.262,3.311,.294,-.12,0,0,4,.079,.813);
        line(Xiao,226.829,.32,".1-~35 ~6-5-",.428,.151,12,.932,.731);
        line(Erhu,229.748,.391,"3-~56 a-~b- ~a-65 ~3--2",.64,-.197,0,.966,.701);
        line(Corno,230.118,.39,"1--3 5--- 6-~53 2---",.478,.319,-12,.962,.753);
        chord(Bow,G,232.432,1.751,.236,.143,0,0,3,.011,.57);
        chord(Sheng,Open,234.153,2.26,.347,-.132,0,0,4,.049,.57);
        note(Bass,232.452,43,1.631,.318,.047);
        note(Bass,234.172,45,2.216,.473,.091);
        roll(234.746,1.586,.337,98,17);
        metal(235.059,.433,.389,1.316,0,true);
        line(Dizi,236.467,.328f,"5--6 ~a-~5-",.573,.16,0,.924,.721);
        chord(Zheng,D,237.413,2.12,.249,-.17,0,0,5,.087,.79);
        cascade(238.473,2.887,45,.173,.532,-.811,true,18,Kalimba);
        note(Pad,239.118,45,3.717,.271,.299,.894);
        note(Corno,239.473,50,2.783,.29,-.21,.851);
        note(Bass,239.51,33,2.429,.32,.077);
        note(Harp,241.693,45,1.281,.391,.041);
    }
    void restart(){
        // A last moment of held breath leaves a space for the broken latch.
        note(Qin,243.171,57,1.411,.173,.237,.534);
        note(Glass,244.143,81,2.011,.133,-.16,.799);
        float t=timing::release;
        drum(t,.843,62,-.086,1.044);
        chord(Harp,D,t+.063,1.566,.344,-.21,0,0,5,.043,.639);
        chime(t,74,.486,.17,3.181,Temple,.67);
        chord(Pad,D,t+.039,2.078,.227f,.13);
        cascade(t+.1,1.171,50,.193,-.47,.641,false,13,Zheng);
        note(Corno,245.466,50,1.467,.489,.31,.731);
        line(Erhu,245.593,.2387,"1--3 ~5---",.477,.094,0,.926,.71);
        drum(247.095,.544,94,.119,.496);
        chord(Pipa,G,247.131,.462,.362,-.277,0,0,4,.023);
        line(Kalimba,247.123,.142,"1356 5321",.219,.363);
        note(Sheng,247.247,59,.882,.349,-.11);
        roll(247.659,.78,.276,128,9);
        metal(247.967,.293,-.279,1.117,0,true);
        impact(248.321,.496,-.06,33);
        cascade(248.226,.927,57,.192,.37,-.531,false,10,Glass);
        float r=timing::spring;
        jingle(r,86,.643,.041);
        chime(r+.014,74,.427,-.081,2.211,Chimes,.734);
        impact(r,.916,.013,38);
        chord(Strings,D,r-.171,1.297,.287,-.139,0,0,5,.014,.66);
        line(Dizi,r+.043,.154,"1-35 6-~5-",.511,.088,0,.931,.643);
        note(Corno,r+.024,50,1.18,.53,-.124);
        // Three orchestral grace notes answer the three feet touching the deck.
        for(int i=0;i<3;i++){
            note(Zheng,250.039f+i*.067f,62.f+(i==1?4:i==2?7:0),.771,.51,.47f*(i-1),.527);
        }
        chord(Sheng,A,250.653,1.273,.391f,.116,2);
        note(Bass,250.636,35,1.307,.52,.018,.43);
        note(Strings,250.736,63,1.046,.41,-.177,.617);
        note(Erhu,250.718,66,1.171,.486,-.129,.591,-.739);
        cascade(250.726,1.272,52,.187,-.638,.677,false,14,Yangqin);
        roll(250.37,1.483,.463,131,19);
        metal(250.467,.523,.433,1.533,0,true);
    }
    void wishes(){
        Score town(mix);
        town.fireworks();
        town.sunrise();
        // A tiny motif that is played in isolation by two different hands
        // at 7 s returns in harmony as the two colours meet.
        note(Pipa,283.561,62,.691,.289,-.37);
        note(Pipa,284.198,66,.641,.219,.369);
        note(Qin,284.879,57,.933,.281,.017);
        note(Harp,285.593,62,1.216,.287,-.317,.69);
        note(Harp,286.014,66,1.216,.277,.317,.69);
        note(Harp,286.81,69,1.116,.234,.079,.69);
        chime(287.402,74,.319,-.061,2.39,Glass,.647);
        jingle(287.517,86,.197,.149);
        focus(289.143,1.661,62,.496,.146,1.43);
    }
};
}

