#pragma once
// Thin fixed brass meridians give the spectator parallax while the
// projector changes seats. Geometry sits well behind the photograph field.
inline void meridians(Scene&s,float fade){
    if(fade<.0001f)return;
    float t=s.t;
    using splice::motes;
    float cut=ss(240.32f,238.551f,t);
    float strength=fade*cut;
    if(strength<=.00001f)return;
    auto metal=Paint(0x986038,VelvetBlack,.352,.63,.319*strength);
    auto ribbon=Paint(0xd89259,VelvetBlack,.326,.72,.138*strength);
    auto chrome=Paint(0x9cb8c6,VelvetBlack,.428,.61,.196*strength);
    for(int h=0;h<3;h++){
        const Station& o=vantages[h];
        float distance=38.031f+h*3.28f,mag=(distance+o.distance)/o.distance;
        float r=(h==2?4.621f:h==1?4.395f:4.132f)*mag;
        M anchor=T(o.target()*mag-o.facing*distance)*o.axes3;
        auto gold=Paint(0xffb05b,VelvetBlack,.49,.561,.29*strength);
        float center=dot(unit(s.cam.eye),o.facing);
        if(center<.136f)continue;
        M a=anchor*RZ(.0473f*t);
        ring(a,r,.0186f,ribbon,381,6);
        ring(a,1.037f*r,.009f,gold,381,6);
        ring(a,1.046f*r,.023f,metal,381,6);
        ring(a,r*1.241f,.021f,chrome,412,6);
        ring(a,r*1.317f,.012f,ribbon,412,6);
        for(int i=0;i<180;i++){
            M b=a*RZ(i*tau/180.f);
            bool tall=i%15==0;
            box(b,Y*r*1.021f,f(tall?.037:.022,r*(tall?.062:i%3==0?.032:.019),.016),i%3?metal:gold);
            if(i%3==0)orb(b,Y*r*1.26f,.048,i%15?ribbon:gold,8);
            if(tall){
                M cap=b*T(0,r*1.113f,0);
                ring(cap,.249f,.024f,gold,44,6);
                box(cap*RZ(.785f),zero,f(.182,.182,.051),ribbon);
                s.spark(at(cap),.53f,candle,strength*.224f,2);
                line(b,metal,21,5,[&](float u){return f(0,(1.149f+.091f*u)*r,0);},.017f);
            }
        }
        for(int i=0;i<7;i++){
            float shift=(.134f*i+.037f*t);
            float angle=shift*tau;
            F point=at(a*RZ(angle),Y*(r*1.241f));
            s.spark(point,.162f,butter,.741f*strength,0);
            s.spark(point,.719f,candle,strength*.27f,2);
        }
    }
    for(int j=0;j<4;j++){
        M arc=RY(.972f*j+.638f)*RX(.511f*j+.094f);
        ring(arc,58.f,.017f,metal,440,5);
        ring(arc,57.92f,.007f,chrome,440,5);
        for(int i=0;i<233;i++){
            M a=arc*RZ(tau*i/233.f);
            F star=at(a,Y*58.f);
            s.spark(star,i%13?.046f:.137f,i%2?candle:ivory,strength*.822f,0);
        }
    }
}
constexpr float separation=7.53f;
constexpr float dialScale=.181f;
constexpr float clockDistance=dialScale*3.847f;
inline F dialSeat(){
    const auto& c=vantages[2];
    return c.fromFilm(sculpture().aperture,-separation);
}
constexpr float fullSize=4.271f;
constexpr F faceSeat={0,1.372f,-1.697f};
inline M wholeClock(){return T(faceSeat)*S(fullSize);}
// The same dial seen through the opening in the sculpture and above the
// bridge. Carry its camera and its lights together between coordinate systems.
constexpr float clearedZero=240.793f;
constexpr F startEye={1.201f,.223f,16.431f},sweepEye={.317f,.773f,15.14f};
inline float passage(float t){return ss(clearedZero,242.433f,t);}
struct ClockSpace { F center; M basis; float size; };
inline ClockSpace passageAt(float t){
    float u=passage(t);
    if(u>=1)return {faceSeat,I,fullSize};
    const auto& c=vantages[2];
    if(u<=0)return {dialSeat(),c.axes3,dialScale};
    M ax=simd_matrix4x4(simd_slerp(simd_quaternion(c.axes3),simd_quaternion(I),u));
    return {mix3(dialSeat(),faceSeat,u),ax,dialScale*powf(fullSize/dialScale,u)};
}
inline float second(float t){
    return .921f+.041f*ss(242.143f,243.21f,t)+.01f*bell(243.14,243.31,243.456,t)-.021f*bell(243.417,243.847,244.414,t)+.038f*ss(244.069f,244.697f,t);
}
inline void eyeOfClock(Scene&s,bool returned=false){
    float t=s.t;
    if(t<236.147f)return;
    float appear=ss(236.147f,237.94f,t);
    float open=ss(239.477f,242.698f,t);
    ClockSpace location=returned?ClockSpace{faceSeat,I,fullSize}:passageAt(t);
    float scale=location.size*(.001f+.999f*appear);
    F o=location.center;
    M basis=location.basis;
    M m=T(o)*basis*S(scale);
    float strain=ss(242.143f,243.21f,t);
    float beat=second(t);
    float time=3.09f+strain*.219f+1.34f*std::max(0.f,t-244.651f);
    s.u.light.xyz=vec(basis,unit(f(-.38,.61,.53)));
    s.u.rimDir.xyz=vec(basis,unit(f(.363,.435,-.72)));
    s.u.key.xyz=lerp_(.642f,.894f,open)*f(1.533,.896,.622);
    s.u.sky.xyz=lerp_(1.f,.59f,open)*f(.295,.491,.692);
    s.u.rim.xyz=(1+.338f*open)*f(2.214,.87,.37);
    s.u.grade.w-=.174f*open;
    s.u.emulsion.z*=1-ss(239.028,241.19,t);
    s.u.theater.z=ss(239.081f,241.063f,t);
    s.u.haze.w*=1-open;
    s.u.glow.x+=.046f*open;
    auto bulb=[&](F pt,F color,float range,float fall){
        s.light(at(m,pt),color*ss(236.227f,237.23f,t),range*scale,sq(scale)*fall);
    };
    bulb(f(1.576,.821,1.697),f(1.944f,.984f,.241f),5,1.159);
    bulb(f(-1.881f,-.692f,1.208f),f(.617,.737,1.218),5,.872);
    bulb(f(.336,.721f,-.593f),f(1.583,.561,.235),3,.771);
    s.focus(o,5*scale,29*scale);
    float flip=ss(244.678f,245.107f,t);
    splice::drive(m,t<=244.678f?1:0,t<=244.678f?1:flip,beat,time,true);
    float r=.047f+.953f*ss(238.946f,241.193f,t);
    // Fly between the two inner walls of zero. There is no mask or cut.
    const F origins[]={{-1.903,.873,-.681},{1.915,-.982,-.694},{1.88,1.171,-.712},{-1.622,-1.098,-.631},{0,0,-.351},{.31,.0,-1.331}};
    const float radii[]={1.326,1.441,.769,.671,1.456,2.611};
    const float rate[]={.66f,-.705f,1.37f,-1.27f,-.299f,.136f};
    const int teeth[]={72,78,40,36,96,116};
    const int style[]={1,2,0,1,1,1};
    for(int k=0;k<6;k++){
        splice::wheel(m*T(origins[k])*S(r),radii[k],time*rate[k],teeth[k],k==5?16:k==4?10:k==3?6:k==2?5:8,style[k]);
    }
    if(t>239.434f){
        float frame=ss(239.434f,241.692f,t);
        if(frame>.001f){
            for(int i=0;i<12;i++){
                float a=i*tau/12.f;
                M g=m*RZ(a)*T(0,5.31f,-2.217f-.447f*(i%2))*S(frame);
                splice::wheel(g,i%2?1.264f:1.381f,((i%2)?1:-1)*(t-239)*.231f,32,5,i%3);
            }
            ring(m*T(0,0,-2.62),7.28f,.026f*frame,splice::polish,211,7);
        }
    }
    float flare=window(236.711f,237.719f,238.611f,240.641f,t);
    s.spark(at(m,Z*.268f),.329f,butter,flare*.772f,4,1,t*.723f);
    s.spark(at(m,Z*.261f),.717f,candle,flare*.469f,2);
}
inline void transit(Scene&s){
    float t=s.t;
    const auto&c=vantages[2];
    F hole=sculpture().zeroPoint;
    float x=sat((t-238.56f)/(243.f-238.56f));
    float u=.24f*ease(x)+.76f*ss(0,1,x);
    float start=c.distance+separation;
    float dist=start*powf(clockDistance/start,u);
    float d=dist-separation;
    F eye=hole+(c.eye()-hole)*(d/c.distance);
    float wide=5.853f-.242f*ss(236.53,239.16,t);
    float near=2.f*tanf(rad*34.3f*.5f)*clockDistance;
    float h=wide*start/c.distance;
    h*=powf(near/h,u);
    P reveal=p(dot(hole,c.right),dot(hole,c.up));
    float align=ss(238.56f,240.487f,t);
    P shift=(c.offset+(reveal-c.offset)*align)*(dist/c.distance);
    if(t>=clearedZero){
        ClockSpace location=passageAt(t);
        float ratio=location.size/dialScale;
        // With the film off-axis, the principal ray points into the hollow
        // of the zero. Preserve that ray in the new (full size) space.
        F off=f(-shift.x,-shift.y,dist)*ratio;
        float splice=ss(242.584f,243.f,t);
        F tangent=startEye+(sweepEye-startEye)*((t-243.f)/.46f);
        off=mix3(off,tangent,splice);
        float angle=lerp_(lensAngle(h,dist),34.3f,splice);
        float gate=2.f*off.z*tanf(.5f*angle*rad);
        float focus=lerp_(off.z,length(off-Z*(.009f*fullSize)),splice);
        F position=location.center+vec(location.basis,off);
        aim(s,location.basis,position,off.z,gate,-off.xy,
            .00047f+.0118f*ss(239.221f,242.587f,t),focus);
        return;
    }
    aim(s,c.axes3,eye,dist,h,shift,.00047f+.0118f*ss(239.221f,242.587f,t),
        dist-separation*(1-ss(238.817f,240.439f,t)));
}

