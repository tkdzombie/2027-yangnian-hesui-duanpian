#pragma once
#include "shears.hpp"
#include "ticks.hpp"
namespace splice {
constexpr float fall=179.31f,splash=timing::pearl;
inline void commonRoom(Scene&s,float mood=1){
    float t=s.t;
    auditorium(s,.91f);
    s.u.light=v(unit(f(.322,.811,.452)),1);
    s.u.rimDir=v(unit(f(-.392,.463,-.791)),0);
    s.u.rim=v(f(1.631,.826,.353),0);
    s.u.key.xyz=mix3(f(.644,.681,1.271),f(1.367,.814,.489),mood);
    s.u.sky.xyz*=.739f+.237f*mood;
    s.u.bounce.xyz*=.41f+.561f*mood;
    s.u.grade.w=.834f;
    s.u.haze.w=.0047f;
    s.u.glow.x=.152f;
}
inline void theatre(Scene &s,F pin,float mend=0,float charge=.718f,float mood=1){
    archiveHall(s,s.t,1,2);
    tornEnd(s,false,mend,charge);tornEnd(s,true,mend,charge);
    s.focus(pin,6.12,39);
    motes(s,rupture,24,.97,4326,62);
    s.light(pin+f(-1.543,1.121,.827),f(.079,.436,1.529),4.6,1.732);
    s.light(pin+f(1.031f,.827f,1.212f),f(.817,.381,.146)*mood,4.3,1.074);
}
inline Performance dewActor(float t){
    Performance m;
    m.time=t;
    float look=ss(181.31,187.14,t);
    float droop=ss(178.4,180.58,t);
    m.root=shoe(splitX-1.311f,t,-.031)*RY(1.267f-.433f*ss(182.727f,184.576f,t));
    m.pitch=track(t,{{174,.122},{176.7,.093},{178.26,.061},{179.333,-.147},{181.084,-.536},{181.876,-.579},{182.583,.083},{183.691,.197},{184.6,.052},{185.997,-.166},{187.9,-.018}});
    m.yaw=track(t,{{174,-.12},{177,-.057},{179,-.131},{181.731,-.23},{182.766,-.618},{183.887,-1.031},{184.53,-1.221},{187.48,-1.087}});
    m.tilt=track(t,{{174,.013},{177.991,.137},{178.63,.104},{180.773,-.127},{181.64,-.081},{182.844,.177},{183.698,-.084},{185.011,-.267},{187.013,.021}});
    m.lookY=.337f-.931f*droop+.727f*look;
    m.lookX=.263f-.487f*look;
    m.wonder=.64f-.57f*ss(177.321f,178.938f,t)+.61f*ss(181.311,182.2,t);
    m.shut=std::max({window(178.291f,178.81f,179.256f,179.686f,t),bell(181.26,181.386,181.688,t),bell(184.36,184.497,184.63,t)});
    m.wind=.238f+.641f*ss(182.12,184.787,t);
    m.fold=.198f*bell(178.06,179.316,180.051,t)+.246f*bell(180.281,181.549,182.372,t);
    m.sway=.012f*cosf(t*1.157f);
    m.luster=.019f+.245f*look;
    m.ear=-.419f+.163f*sinf(2.737f*t)+.771f*look;
    m.worry=1.037f*ss(182.836f,181.27f,t);
    m.joy=.11f*look;
    return m;
}
inline M pureHead(Performance m){
    float t=m.time;
    float bob=.013f*m.breath*sinf(2.52f*t);
    float sway=.029f*sinf(2.12f*t)+m.sway;
    M torso=m.root*T(0,.702f+bob-.332f*m.fold,-.09f)*RZ(sway*.57f);
    float pitch=m.pitch+.025f*sinf(t*2.4f)-.156f*m.fold;
    return torso*T(0,.418f-.142f*m.fold,.492f)*RY(m.yaw)*RX(-pitch)*RZ(m.tilt+.028f*sinf(1.97f*t))*T(0,.205,.072);
}
inline M drop(float t){
    float q=ss(176.79f,fall,t);
    M h=pureHead(dewActor(std::min(fall,t)));
    float x=-.236f+.011f*q,y=-.137f-.142f*q;
    float z=faceZ(x,y)+.046f;
    M lens=h*T(x,y,z)*RY(-.302f)*RX(.172f)*S(1-.193f*ss(177.39f,179.84f,t),1+.162f*q,1);
    if(t<=fall)return lens;
    float u=sat((t-fall)/(splash-fall));
    F tip=at(lens),site=at(shoe(splitX-.232f,t,-.36f),Y*.031f);
    F dest=tip+u*f(.106f,-.043f,.079f)+u*u*(site-tip-f(.106f,-.043f,.079f));
    return T(dest-tip)*lens*RZ(.191f*sin(5*u))*S(1,.96f-.171f*u,1);
}
inline F newMoth(float t){
    F site=at(drop(splash));
    return site+path(t,{{181.11,zero},{181.523,f(.0,.072,.0)},{182.23,f(-.273,.964,.21)},{182.762,f(-.431f,1.677,.811)},{183.446,f(-1.561,1.776,1.497)},{183.961,f(-2.267,1.145,.571)},{184.82,f(-2.614,.914,-.386)},{185.411,f(-2.619,1.313,-.184)},{186.719,f(-2.916,1.471,-.134)}});
}
inline void pearl(Scene&s){
    float t=s.t;
    float dim=ss(181.236f,183.144f,t);
    commonRoom(s,dim);
    Performance m=dewActor(t);
    Anchors actor=lamb(m);
    M a=drop(t);
    F tear=at(a),face=at(actor.head,f(.011,-.039,.333));
    F nose=at(actor.head,f(0,-.074,.522));
    if(t<179.668f){
        float q=t-174.f;
        float zoom=track(q,{{0,.1683},{.661,.2271},{1.63,.3435},{2.77,.611},{3.88,1.611},{5.667,2.996}});
        float open=track(q,{{0,17.367f},{1.49,25.667},{3.981,29.133},{5.66,31.437}});
        float f0=ss(.111f,1.72f,q);
        float h=ss(1.07,4.774,q);
        F front=unit(mix3(vec(a,Z),unit(f(1.573f,.141f,1.79f)),ss(2.517,5.38,q)));
        F aim=mix3(tear,face,ss(1.667,5.21,q)*.917);
        F eye=aim+front*zoom;
        float focus=lerp_(length(eye-tear)-.047f,length(eye-face)-.073f,ss(2.726,4.51,q));
        snowloop::faceCam(s,eye,aim,unit(mix3(vec(a,Y),Y,h)),open,.00078f+h*.0116f,focus,.013f*h);
        s.u.emulsion.x=1-ss(174.03,175.169,t);
        s.u.emulsion.y=ss(174.272,175.644,t);
        s.u.mood.y=1+.04f*f0;
        s.u.grade.w=1-.174f*f0;
        s.u.glow.x*=f0;s.u.glow.y*=f0;s.u.glow.z*=f0;
        s.u.haze.w*=f0;
    }else if(t<182.361f){
        float q=t-179.668f;
        F eye=tear+path(q,{{0,f(.551,-.061,1.332)},{.681,f(.471,-.076,1.212)},{1.319,f(.76,.056,1.417)},{1.861,f(.877,.267,1.786)},{2.693,f(1.716,.229,2.971)}});
        F aim=tear+f(-.073,.017f+.154f*ss(181.49,182.329,t),-.023f);
        if(t>181.483)aim=mix3(aim,newMoth(t),.667f*ss(181.631,182.37,t));
        s.cam.set(eye,aim,24.9f+4.11f*ss(181.061,182.23,t),.0187f,length(eye-aim),-.106f);
        s.u.emulsion.y=1;
    }else{
        float q=ss(182.36f,184.811f,t);
        F own=at(actor.body);
        F aim=mix3(nose,newMoth(t),.314f+.281f*q);
        F eye=own+mix3(f(3.467,1.451,2.552),f(-.14,.571,3.896),q);
        s.cam.set(eye,aim,31.773f,.0136f,length(eye-aim),.081f*q-.061f);
    }
    if(t<splash){
        float size=ss(splash,splash-.093f,t);
        float taper=window(177.563,178.91,179.652,180.229,t);
        Mesh surface=repo.moving();
        grid(surface,132,86,[&](float u,float w){
            F n=sph(tau*u,PI*(w-.5f));
            float f=1-taper*(.41f*n.y+.427f*ss(.51f,1.f,n.y));
            n.x*=f;n.z*=f;n.y+=taper*ss(-.12f,1,n.y)*.577f;
            return Vertex{n,n,v(u,w,1,0)};
        },true);
        surface->add(a*S(f(.071,.081,.058)*std::max(size,.001f)),Paint(white,Raindrop,.11,.223,.09f,v(ss(177.91,180.566,t),0,0,0)));
        float light=window(175.65,176.31,179.49,180.08,t);
        s.spark(tear+unit(vec(a,Z))*.067f,.121f,f(.627,.843,1),.289f*light,2);
        s.spark(at(a,f(-.026,.051,.048)),.046,ivory,light*.531f,4,.81,t*.559f);
        if(t>splash-.368f){
            // Light descends inside the droplet to the point of contact.
            float born=ss(splash-.368f,splash-.013f,t);
            F wick=tear+unit(s.cam.eye-tear)*.089f*size;
            s.spark(wick,.019f+.019f*born,butter,2.451f*born,4,.81f,t);
            s.spark(wick,.122f,candle,1.19f*born,2);
        }
    }
    F anchor=at(actor.body,Y*.17f);
    theatre(s,anchor,0,.572f,dim*.951f+.269f);
    s.u.rim.xyz*=.436f+.562f*dim;
    s.light(face+f(1.32,.861,1.239),f(.446,.691,1.471),3.7,1.312);
    if(t>splash-.114f){
        float q=t-splash;
        F o=at(drop(splash));
        F contact=at(shoe(splitX-.236f,t,-.36f))+.051f*Y;
        float opening=ss(.042f,.169f,q)*ss(.571f,.34f,q);
        float sheen=1-.63f*opening;
        resonance(contact,q,2.19,1.97,1.351f*sheen,butter,RX(PI*.5f));
        resonance(contact,q-.16,1.63,1.53,.72f*sheen,ivory,RX(PI*.5f));
        float kindle=ss(-.114f,.009f,q);
        s.light(contact+Y*.131f,ivory*2.4f*(peak(q*4.11f)*kindle),2.241,.584f);
        if(q<.41f){
            F seed=contact+Y*.014f;
            float arc=bell(-.039f,.041f,.347f,q);
            s.spark(seed,.303f,candle,.794f*arc,2);
            s.spark(seed,.144f,butter,1.031f*arc,4,1,t);
        }
        Dice r(2587);
        for(int i=0;i<217;i++){
            F dir=f(r.sym()*.97f,r.range(.274,2.241),r.sym()*.877f);
            float u=q-r.range(-.026f,.12f);
            float w=r.range(.006f,.021f);
            F point=o+dir*u-Y*sq(u)*3.744f;
            if(u>0&&point.y>o.y-.032f){
                // Leave a darker pocket of air around the unfolding wings.
                float radius=length((point-o)*f(1,.29f,1));
                float air=ss(.219f,.037f,radius);
                s.spark(point,w,butter,1.83f*(1-opening*(.24f+.607f*air)),0);
                if(i%4==0)orb(I,point,.471f*w,Paint(0xffe39a,Glass,.25,.162,.7),10);
            }
        }
        // The body lifts first and a tightly folded pair of wings opens
        // across the water. Join the free-flight pose with zero end velocity.
        if(q>.002f&&q<.291f){
            F pos=newMoth(t);
            M face=look(unit(s.cam.eye-pos));
            F vel=(newMoth(t+.02f)-newMoth(t-.02f))*25;
            float incline=std::clamp(dot(vel,vec(face,X))*.43f,-1.14f,1.14f);
            float spread=ss(.047f,.291f,q);
            float lift=ss(.0f,.139f,q);
            M axis=T(pos)*face*RZ(-incline+.321f*sinf(t*3.5))*RY(.321f*cosf(t*2.24))*RX(.274f+.176f*cosf(t*3.74f));
            float glow=ss(181.41,181.88,t)*.831f+.322f*bell(.016f,.139f,.291f,q);
            guide(axis*S(.061f+.939f*spread,1,1),.159f*lift,glow,t);
            goldenTrail(newMoth,t,.731f,.159f,ss(181.41,181.88,t)*.831f,1,true,butter,414);
        }else if(q>=.291f)butterfly(s,newMoth,.159f,ss(181.41,181.88,t)*.831f,.731f,.321f);
    }
}
}

