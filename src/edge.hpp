#pragma once
#include "celluloid.hpp"
namespace splice {
constexpr float landing=.217f;
inline float jam(float t){
    float val=0;
    for(float k:{4.23f,4.56f,4.831f})val+=bell(k-.079f,k,k+.087f,t);
    return val;
}
inline float hinge(float t){return ease((t-15.21f)/4.37f);}
inline float flex(float t,float x){
    float def=0;
    for(float s:{10.13f,10.711f,13.53f}){
        float u=t-s;bool jump=s>12;
        float k=(u<0?0:sinf(u*(jump?14.44f:23.511f))*expf(u*(jump?-3.85f:-6.813f)));
        def-=peak((x+(jump?0:.226f))/(jump?1.16f:.368f))*(jump?.168f:.105f)*k;
    }
    return def;
}
inline float lip(float t){
    return -.183f+.25f*ss(5.371f,5.667f,t)+.15f*ss(5.78f,7.306f,t);
}
inline void gate(Scene &s,float t){
    float up=lip(t),down=2.672f-.691f*ss(5.86f,7.338f,t);
    float pull=ss(13.67,15.221,t);
    float z=.501f;
    if(t<15.224f&&t>5.f){
        M top=T(0,down+1+2.17f*pull,z+.187f*pull);
        box(top,zero,f(6.25,2,.061f),matte);
    }
    // The black border is an actual strip of spring steel which will buckle
    // under a landing, then fold away and become the edge of the emulsion.
    float retract=ss(13.673,15.02,t);
    float clearance=ss(16.85,19.19,t);
    if(clearance>.998)return;
    auto pt=[&](float x,float u){
        float w=(u-.5f)*6.24f;
        return f(w,up+flex(t,w),z+x*(.927f+retract*.153f));
    };
    auto mat=Paint(f(.00011f),VelvetBlack,1,0,1);
    auto steel=Paint(mix3(f(.00011f),rgb(0x342129),pull),Ore,.291,.374,.007);
    Mesh front=repo.moving();
    skin(front,162,1,[&](float u,float v){
        F a=pt(1,u);
        return a-Y*(v*(.028f+1.45f*(1-retract)));
    });front->noShadow=true;front->add(I,retract<.979?mat:steel);
    // The emulsion peels off at the contact point. Its boundary propagates
    // across the top and the lip at the speed of the bright edge wave.
    const Paint basePlate(0x231d2b,Ore,.382,.27,.013);
    float elapsed=t-13.53f;
    if(elapsed<=0||elapsed>=.651f){
        Mesh shelf=repo.moving();
        skin(shelf,162,1,[&](float u,float v){return pt(v,u);});
        shelf->noShadow=t<13.03f;
        shelf->add(I,elapsed<=0?mat:basePlate);
    }else{
        float r=elapsed/.193f;
        auto reach=[&](float v){
            float dz=(v-.724f)*(.927f+retract*.153f);
            return std::min(3.12f,sqrtf(std::max(0.f,r*r-dz*dz)));
        };
        auto point=[&](float x,float v){return pt(v,.5f+x/6.24f);};
        for(float side:{-1.f,1.f}){
            for(int piece=0;piece<2;piece++){
                Mesh g=repo.moving();
                grid(g,84,22,[&](float u,float v){
                    float d=reach(v);
                    float x=side*(piece?lerp_(d,3.12f,u):u*d);
                    float a=.5f+x/6.24f;
                    F along=pt(v,a+.000147f)-pt(v,a-.000147f);
                    F n=unit(cross(Z,along));
                    return Vertex{pt(v,a),n,::v(a,v,1,0)};
                });
                g->add(I,piece?mat:basePlate);
            }
            for(int i=0;i<70;i++){
                float v0=i/70.f,v1=(i+1)/70.f;
                float a=reach(v0),b=reach(v1);
                if(a*b<=0||a>=3.1199f)continue;
                float charge=ss(0,.059f,elapsed)*ss(.652f,.401f,elapsed);
                F from=point(side*a,v0)+Y*.003f,to=point(side*b,v1)+Y*.003f;
                s.streak(from,to,.0065f,butter,1.31f*charge,6);
                s.streak(from,to,.0381f,candle,.45f*charge,6);
            }
        }
    }
    for(int i=0;i<3;i++){
        float age=t-(i==0?10.13f:i==1?10.711f:13.53f);
        if(age<0||age>1.74f)continue;
        float x=i<2?-.265f:0;
        float force=(i==2?1.851f:1.f)*expf(-2.97f*age);
        float z0=i<2?.843f:1.175f;
        F o=f(x,up+flex(t,x),z0);
        s.light(o+Y*.138f,f(2.551f,1.481f,.47f)*force,1.58,.11);
        s.spark(o+Y*.033f,.583f,butter,force*1.13f,2);
        s.spark(o+Y*.012f,.176f,butter,force*2.121f,4,.86,.14f+t);
        for(float sign:{-1.f,1.f}){
            float end=sign>0?3.12f:-3.12f;
            for(int j=0;j<124;j++){
                float u=float(j)/123.f;
                float a=lerp_(x,end,u);
                float edge=abs(a-x);
                float amount=peak((age-edge*.193f)/.171f);
                float d=flex(t,a);
                s.spark(f(a,up+.008f+d,z+.929f+retract*.153f),.014f+.013f*force,butter,amount*force*1.201f);
            }
        }
        Dice dice(177+i*29);
        for(int j=0;j<(i==2?236:44);j++){
            float speed=i<2?.859f:1.53f;
            F a=o+f(dice.sym()*2.76f,dice.range(.36f,2.604f),dice.sym()*.723f)*age*speed-Y*(age*age*4.712f);
            if(a.y>up-.8f)s.spark(a,dice.range(.004f,.029f),butter,ss(up-.644,up+.031,a.y)*force*3.144f);
        }
    }
    for(int j=0;j<2;j++){
        if(pull<.001)break;
        float u=j?1:.012f;
        line(I,lightBrass.lit(.641f),62,7,[&](float w){return pt(u,w);},.0094f*pull);
    }
}
inline M trackway(float x,float t){
    float k=hinge(t);
    auto loc=[&](float x){
        float z=-1.059f;
        float y=landing+1.155f*cosf(k*PI*.5f);
        float u=std::max(0.f,fabsf(x)-3.141f);
        float positive=x<0?-1.f:1.f;
        float arc=ss(0,5.31,u)*(.923f*sinf(u*.305f)+.22f*sinf(u*.477f));
        float warp=ss(0,13.64,u)*(.251f*u+3.84f*sinf(u*.2f));
        return f(x,y+arc*positive,z-warp);
    };
    F tangent=unit(loc(x+.002f)-loc(x-.002f));
    F up=unit(cross(Z,tangent));
    float tilt=-PI*.5f*k+.263f*ss(3.36,9.2,fabsf(x))*sinf(.37f*x);
    return axes(tangent,up,cross(tangent,up),loc(x))*RX(tilt);
}
inline void timeline(Scene &s,float t){
    float edge=ss(11.67,16.71,t);
    float muted=ss(4.13,5.642,t);
    float frame1=.846f-.318f*muted;
    s.u.filmGate.x=.786f*jam(t);
    Mesh print1=repo.moving(),print2=repo.moving(),strip=repo.moving();
    auto fn=[&](float x){return trackway(x,t);};
    constexpr int index[]={10,16,308,42,52,71,307,108,123,131,304,165,300,241,246,250,250,262,272};
    for(int i=-12;i<=3;i++){
        if(!i||t>13.314f)
            expose(i?print2:print1,strip,i?32:4,index[i+12],fn,false,i*pitch);
    }
    print1->noShadow=strip->noShadow=print2->noShadow=true;
    print1->add(I,print(-1,frame1,.981f*muted,.064f*muted));
    print2->add(I,print(-1,.699f,.257f,.33f));
    strip->add(I,backing(.617f*edge));
}
inline Performance runner(float t){
    Performance m;
    m.time=t;
    float stall=ss(3.74,4.13,t);
    m.time=std::min(t,3.96f)+ss(4.74,5.35,t)*(t-3.96f);
    float up=hop(t,3.332,4.249f);
    if(t>3.84f&&t<5.23f)up=.965f;
    if(t>=5.23f)up=1-sq(sat((t-5.23f)/.386f));
    float land=bell(5.596,5.742,6.06,t);
    float jump=hop(t,12.68f,13.53f),ahead=ss(12.641,13.556,t);
    float spring=bell(12.237,12.604,12.766,t),hit=bell(13.492,13.657,14.023,t);
    float x=.078f*ss(9.131f,9.631f,t)*ss(12.986f,12.459f,t);
    float y=.487f*up+landing*ahead+.543f*jump+flex(t,0.f)*ss(13.501,13.57,t);
    float z=.02f+ahead*.977f+.078f*window(8.62,9.48,11.6,12.84,t);
    float yaw=track(t,{{4.23,0},{6.05,.02},{6.53,-.412},{7.22,-.41},{7.68,.339},{8.28,.336},{8.79,0},{14.573,0},{15.782,-.89},{16.88,-1.11},{17.94,.066},{19.384,1.28},{20.25,1.57}});
    m.root=T(x,y,z)*RY(yaw)*RX(-.118f*jump+.045f*spring);
    m.soar=up*.802f+.73f*jump;
    m.fold=.523f*land+.157f*bell(9.38,10.723,11.757,t)+spring*.698f+hit*.611f;
    m.wind=.267f+.364f*up+.77f*jump;
    m.tilt=track(t,{{4.71,.096},{5.53,0},{6.69,.185},{7.36,.143},{7.842,-.181},{8.38,-.216},{8.81,.182},{9.37,.051},{10.16,-.121},{10.36,-.083},{10.69,-.21},{11.51,.275},{12.47,-.063},{13.63,0},{14.51,-.151},{15.42,-.052},{16.84,.247},{18.594,-.169},{19.94,0}});
    m.yaw=track(t,{{5.725,0},{6.291,-.972},{7.142,-.93},{7.637,.992},{8.14,1.01},{8.614,0},{9.06,0},{9.547,-.19},{10.874,-.217},{11.414,.059},{13.571,0},{14.343,-.315},{15.649,-.896},{16.261,-.731},{17.681,.588},{18.867,.328},{20,-.018}});
    m.pitch=track(t,{{4.74,.321},{5.21,-.192},{5.7,-.377},{6.282,.201},{7.834,.184},{8.535,.081},{8.911,.051},{9.554,-.624},{10.188,-.621},{10.322,-.37},{10.732,-.581},{11.623,.151},{12.474,-.09},{12.907,.262},{13.432,-.186},{13.65,-.24},{14.19,.213},{15.295,.381},{16.061,.133},{16.89,.39},{18.056,.447},{19.38,.092},{20.697,.178}});
    float pull=window(9.24,9.85,10.997,11.496,t);
    m.toe[0]=f(-.061,.435,.432)*pull+Y*(-.218f*(bell(9.853,10.149,10.349,t)+bell(10.464,10.716,10.964,t))+flex(t,-.261));
    m.toeRoll[0]=pull*.487f;
    m.sway=-.067f*pull;
    m.shut=std::max({bell(4.81,4.896,5.086,t),land,hit,spring*.69f,bell(8.302,8.37,8.541,t),bell(10.679,10.741,10.886,t),bell(14.826,14.931,15.046,t),bell(17.278,17.374,17.567,t)});
    m.chime=.451f*jump-.391f*land+.026f*sinf(7*t);
    m.lookX=m.yaw;
    m.lookY=std::clamp(m.pitch*2.411f,-1.f,1.f);
    m.joy=ss(5.073f,4.768f,t)*.953f+.894f*window(11.31,11.758,13.14,13.72,t)+ss(18.33,19.78,t)*.581f;
    m.wonder=window(4.623,5.136,11.28,11.823,t)*.817f+.87f*window(13.582,14.22,18.874,20.202,t);
    m.ear=-.633f*bell(5.46,5.833,6.198,t)+.342f*sinf(t*7.48f)*ss(5.821,6.289,t);
    m.luster=.11f+.066f*cosf(t*4.18f)+.629f*bell(10.582,10.767,11.447,t)+.561f*bell(13.226,13.673,14.544,t);
    return m;
}
inline void jailbreak(Scene &s){
    float t=s.t;
    float aft=ss(12.09f,17.184f,t);
    auditorium(s,aft);
    float jolt=jam(t);
    Performance m=runner(t);
    auto actor=lamb(m);
    F origin=at(m.root,Y);
    float r=ss(13.774f,15.381f,t);
    s.focus(origin,5.684,43);
    F eye=path(t,{{3,f(0,1.34,6.58)},{3.876,f(0,1.345,6.08)},{5.4,f(0,1.345,6.08)},{7.581,f(0,1.167,5.931)},{9.22,f(0,1.077,5.551)},{10.454,f(0,.796,5.373)},{11.294,f(0,.895,5.491)},{12.581,f(0,1.042,5.761)},{13.594,f(.018,1.007,5.837)},{14.57,f(-.534,1.284,6.48)},{15.642,f(-4.456,1.872,5.881)},{16.727,f(-7.843,3.482,2.093)},{17.88,f(-7.52,5.663,3.372)},{18.91,f(-5.136,7.886,9.934)},{19.761,f(-1.611,8.74,12.711)},{20.711,f(2.229,7.2,11.144)}});
    F target=path(t,{{3,f(0,1.475,0)},{3.91,f(0,1.423,0)},{5.382,f(0,1.394,0)},{6.3,f(0,1.096,0)},{8.748,f(0,1.075,0)},{9.84,f(0,.937,0)},{10.621,f(0,.797,.174)},{11.592,f(0,1.052,.287)},{12.581,f(0,1.021,.351)},{13.152,f(0,1.61,.776)},{13.671,f(0,1.129,1)},{14.58,f(0,1.226,1)},{15.878,f(0,1.263,.291)},{17.124,f(.063,1.243,-.619)},{18.59,f(.131,1.173,-.446)},{19.741,f(1.34,1.29,-.35)},{20.711,f(3.26,1.396,-.317)}});
    float vf=track(t,{{3,24.68},{5.05,24.36},{8.7,24.13},{9.68,23.7},{10.46,23.14},{11.621,23.55},{12.68,24.73},{13.656,28.165},{14.792,28.896},{16.813,32},{18.233,35.49},{19.977,39.661}});
    float slip=ss(13.49,13.533,t)*ss(14.07,13.55,t);
    eye.y+=.037f*jolt+.061f*slip*cosf(20.31f*t);
    float bank=track(t,{{13.931,0},{15.893,.096},{16.989,.227},{18.93,-.147},{20.721,-.083}});
    s.cam.set(eye,target,vf,.0054f+.0031f*ss(14,16,t),length(eye-at(actor.head)),bank-.016f*jolt);
    float freeze=ss(4.1,5.681,t);
    s.u.grade.w=.834f;
    s.u.glow.y=.787f+aft*.508f;
    s.u.key.xyz*=.851f;
    s.u.rim.xyz=mix3(f(.859,.449,.227),s.u.rim.xyz,aft);
    s.u.sky.xyz*=.658f;
    s.light(origin+f(-1.67,1.371f,1.272f),mix3(f(1.986,.881,.257),f(.071,.552,1.23),freeze),5,1.621);
    s.light(origin+f(1.263,.741f,1.084f),f(.834,.442,.163),5,1.537);
    timeline(s,t);
    gate(s,t);
    if(t>13.509){
        archiveHall(s,t,aft);
        motes(s,f(0,2,-1),23,r,3542);
    }
}
}

