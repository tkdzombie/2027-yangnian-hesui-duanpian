#pragma once
#include "filmB.hpp"
namespace shears {
// Positive X is the nose. The silhouette matches the saddle and outline of
// the articulated fish before the cut. The negative spaces are real holes.
inline Mesh body(){
    return sheet("good fortune carp",f(3.916,1.64,0),194,[](Die& d){
        d.move(-3.663,.211);
        d.curve(-2.16,.42,-1.452,1.26,-.269,1.291);
        d.curve(1.96,1.729,3.183,.913,3.309,.166);
        d.curve(3.356,-.081,3.026,.019,3.167,-.118);
        d.curve(3.278,-.39,2.037,-1.301,.446,-1.079);
        d.curve(-1.974,-.882,-2.217,-.14,-3.657,-.143);
        d.fill();
        d.ink(false);
        for(int i=0;i<8;i++){
            float x=1.298-.481f*i;
            float width=.936f-.071f*i;
            for(int j=-2;j<=2;j++){
                float y=.173f+.397f*j+(i%2?.164:0);
                if(fabsf(y-.14f)>.944f*width)continue;
                float u=x-.131f*y;
                d.move(u,y-.166);
                d.curve(u-.381,y-.04,u-.326,y+.131,u,y+.159);
                d.stroke(.043);
                d.leaf(u-.074f,y,.052,.104,-1.452f);
            }
        }
        d.move(1.911,1.167);d.curve(1.413,.713,1.297,-.194,2.076,-.685);d.stroke(.059);
        d.move(2.008,1.08);d.curve(1.639,.61,1.642,-.019,2.119,-.46);d.stroke(.027);
        d.spiral(2.459,-.352,.329,.441,1.68,.052,1);
        d.dot(2.396,.466,.304);
        d.ann(2.396,.466,.374,.028);
        d.dots(2.396,.466,.437,.032,18);
        d.move(2.821,.726);d.curve(3.123,.492,3.161,.082,2.924,.017);d.stroke(.052);
        d.dot(2.989,.279,.049);
        d.move(-3.217,.171);d.curve(-2.47,.289,-1.621,.922,-.733,1.103);d.stroke(.041);
        d.move(-3.277,-.037);d.curve(-2.738,.007,-1.573,-.557,-.98,-.633);d.stroke(.035);
        for(int j=0;j<12;j++){
            d.dot(1.636f-j*.152f,1.209f+.035f*sinf(.33*j),.033f);
            d.dot(1.69f-j*.18f,-.841f-.079f*sinf(.37*j),.031f);
        }
        d.flower(2.851,.833,.108,6);
    },.047f);
}
inline Mesh tail(){
    return sheet("flame tail",f(3.91,2.14,0),176,[](Die&d){
        d.move(.26,.231);
        d.curve(-1.13,.48,-1.32,1.64,-3.421,1.807);
        d.curve(-2.579,1.48,-2.329,.461,-1.813,.333);
        d.curve(-2.34,.42,-2.487,.221,-2.681,.037);
        d.curve(-1.771,-.164,-1.213,-.241,.281,-.127);
        d.fill();
        d.ink(false);
        for(int i=0;i<6;i++){
            float a=i*.152;
            d.move(.063f-i*.091f,.188f-.047f*i);
            d.curve(-.853f-.25f*a,.141f-.41f*a,-1.589f-.04f*a,1.576f-1.14f*a,-2.778f+.934f*a,1.582f-1.79f*a);
            d.stroke(.041f);
        }
        d.dots(-1.27,.431,.105,.031,9);
    });
}
inline Mesh fin(){
    return sheet("phoenix fin",f(2.436,1.596,0),180,[](Die& d){
        d.move(.216,.118);
        d.curve(-.648,.346,-1.223,-.044,-2.041,-1.263);
        d.curve(-1.513,-1.092,-.619,-1.447,.016,-.55);
        d.curve(.183,-.297,.284,-.133,.216,.118);
        d.fill();
        d.ink(false);
        for(int i=0;i<6;i++){
            float v=i/6.f;
            d.move(-.211f+.21f*v,.019f-.181f*v);
            d.curve(-.777f+.42f*v,-.117f-.433f*v,-1.127f+.984f*v,-.347f-.301f*v,-1.641f+1.218f*v,-1.041f+.17f*v);
            d.stroke(.038f);
        }
        d.flower(-.536,-.56,.222,5);
    });
}
inline Mesh sail(){
    return sheet("fin back",f(2.421,1.414,0),147,[](Die& d){
        d.move(1.594,.211);d.curve(.396,.288,.711,1.101,-.417,1.203);
        d.curve(-.694,1.331,-1.51,.53,-2.348,.37);
        d.curve(-1.526,.113,-.628,-.017,1.426,-.383);d.fill();
        d.ink(false);
        for(int i=0;i<12;i++){
            float u=.82f-.19f*i;
            float y=.53f+.493f*sinf(PI*i/12);
            d.leaf(u,y*.56f,.039f,y*.463f,-.53f);
        }
    });
}
inline void carp(M frame,float t){
    float phase=t*2.27f;
    M body0=frame;
    cut(frame*T(-1.143,.791,-.083)*RZ(.254+.062*sinf(phase)),sail(),verm,foil,.039);
    for(int sign:{-1,1}){
        M fluke=frame*T(-3.341,.006,-.071)*RZ(.084f*sinf(phase+sign))*S(1,sign,1);
        cut(fluke,tail(),sign>0?scarlet:rouge,foil,.028);
        M whisker=frame*T(3.144,-.15f,.081);
        F h=f(.661,.171*sign,-.061);
        F j=f(.883,-1.241f+.317f*sign,.046);
        F end=f(.377,-1.06f+.074f*sign+.142*sinf(phase+sign),.031);
        bez(whisker,zero,h,j,end,.021,foil,.276f,41);
        orb(whisker,end,.041f,foil,9);
    }
    cut(body0,body(),rouge,foil,.014);
    // Ink knots, embossed glass eye and a small carved rosette on the gill.
    orb(frame,f(2.396,.466,.017),.247,claret,42);
    orb(frame,f(2.393,.464,.166),.161,Paint(0x220815,Ore,.291,.524,.03),32);
    orb(frame,f(2.449,.541,.303),.055,rice.lit(.617),19);
    ring(frame*T(2.396,.466,.084),.317,.027,foil,73,8);
    cut(frame*T(.946,-.231,.103)*RZ(.196*sinf(phase)),fin(),scarlet,foil,.046f);
    cut(frame*T(-1.803,-.37,.041f)*RZ(.194+.176*sinf(phase+1))*S(.53,.617,.814),fin(),verm,foil,.061);
    for(int i=0;i<20;i++){
        float k=i/19.f;
        F o=f(1.395f-3.67f*k,1.169f+.136f*cosf(k*3.584f)-.519f*sq(k),.027f);
        ball(frame,o,f(.029,.029,.021),foil,9);
    }
    cut(frame*T(-.293,.219,.076)*RZ(t*.217f)*S(.437f),paperFlower(),foil,claret,.106f);
}
}

