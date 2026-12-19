#pragma once
// Cue sheet shared by the animation and the stereo synthesizer.
struct Burst {float t,x,y,z,r;int hue,pattern;};
enum { Peony,Willow,Wheel,Plum,Crown,Salute };
inline constexpr Burst displays[]={
 {253.55f,-3,38,-41,17.6f,0,Willow},
 {254.94f,-20,31,-35,8.74f,3,Wheel},{255.21f,19,32,-34,9.63f,2,Wheel},
 {255.82f,-26,44,-54,11.4f,1,Peony},{256.32f,23,47,-51,12.5f,5,Peony},
 {256.86f,-10,29,-28,6.71f,4,Plum},{257.12f,8,30,-29,6.1f,1,Plum},
 {257.58f,0,38,-32,12.1f,2,Crown},
 {258.71f,14,42,-21,7.51f,1,Wheel},{259.12f,-11,33,-28,9.4f,0,Willow},
 {259.63f,13,26,-26,7.8f,5,Plum},{260.16f,-2,42,-43,14.83f,4,Crown},
 {260.74f,-19,36,-33,7.8f,2,Wheel},{261.37f,12,37,-39,11.48f,3,Peony},
 {261.79f,-4,34,-27,9.11f,0,Salute},
 {262.66f,12,22,-26,8.62f,2,Peony},{263.33f,-15,26,-29,8.39f,3,Willow},
 {264.31f,8,34,-33,12.5f,1,Wheel},{264.81f,-19,20,-33,10.74f,5,Peony},
 {265.56f,-12,25,-31,9.91f,0,Plum},{266.17f,17,25,-32,9.76f,2,Willow},
 {266.88f,6,33,-34,14.41f,0,Crown},{267.69f,-14,29,-34,8.12f,3,Wheel},
 {267.89f,16,22,-29,7.42f,1,Wheel},{268.52f,-4,28,-25,9.84f,5,Peony},
 {269.21f,15,33,-36,9.53f,0,Peony},{269.55f,-17,35,-39,12.4f,4,Willow},
 {270.09f,3,38,-48,11.91f,0,Salute},
 {271.11f,-24,28,-36,8.94f,1,Plum},{271.23f,25,29,-36,9.43f,1,Plum},
 {272.11f,-31,41,-43,13.1f,3,Crown},{272.31f,31,43,-43,13.64f,4,Crown},
 {273.56f,0,63,-57,14.37f,0,Willow},
 {274.18f,-33,32,-49,10.61f,2,Wheel},{274.64f,32,30,-42,10.36f,2,Wheel},
 {275.02f,-16,24,-35,6.32f,0,Plum},{275.23f,14,24,-36,6.16f,0,Plum},
 {276.04f,-38,39,-48,13.42f,1,Willow},{276.32f,38,43,-47,13.32f,1,Willow},
 {276.93f,24,31,-32,7.46f,3,Peony},{277.11f,-25,30,-31,7.43f,5,Peony},
 {277.62f,-27,45,-55,14.2f,0,Crown},{277.72f,27,45,-55,14.29f,0,Crown},
 {278.16f,0,40,-41,24.31f,0,Willow}
};
inline bool skyClearance(Burst& b){
    if(b.t<266.7f||b.t>=272.01f)return true;
    if(b.x<0||b.t<268.7f)return false;
    b.z-=21;b.x+=18;b.r*=.76f;
    return true;
}
inline float ascentTime(Burst b){return 1.08f+.029f*b.r;}
inline constexpr float answerTime[]={213.62f,209.12f,211.37f};
inline constexpr float celebration=217.55f;
