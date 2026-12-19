#pragma once
#include "arrival.hpp"
#include "cues.hpp"
inline constexpr auto& peal=answerTime;
inline constexpr float firstLight=celebration;
inline float springHop(float t,float length){float u=sat(t/length);return 4*u*(1-u);}
inline Anchors bridgeActor(int role,int lod=0){
    float t=scene.t,side=role==1?-1:1;
    float note=t-peal[role];
    float call=bell(-.324,.082,.739,note);
    float dancing=window(218.78,220.26,250,252,t);
    float early=ss(218.01,219.21,t),k=ss(209.01,215.21,t);
    float bend=window(200.46f+.31f*role,205.61f+.17f*role,207.87,210.34,t);
    float strain=bell(215.08,216.164,216.671,t);
    float leap=springHop(t-216.54f,1.01f);
    float bounce=bell(217.491,217.709,218.31,t);
    float secondHop=bell(220.12f+.26f*role,220.619f+.26f*role,221.117f+.26f*role,t);
    float y=.749f*leap+.33f*secondHop;
    float angle,x,z;
    float reactive=bell(192.41,192.799,193.49,t);
    float start=role==1?193.63f:194.39f,arrival=start+4.56f;
    float entry=ss(start,arrival,t);
    Performance m;
    m.time=t+role*.84f;m.friendID=role;m.lod=lod;
    if(scene.u.filmGate.w>.9f&&!role)m.scarfLength=.149f;
    if(role){
        float end=role==1?1.585f:1.492f;
        float span=6.181f,travel=span*(1-entry);
        x=side*(end+travel);
        z=.067f+side*.137f+.211f*ss(200,202.81,t)+.164f*cosf(t*2.2f)*4*entry*(1-entry);
        angle=-side*(.627f+(.5f*PI-.627f)*ss(.995,.764,entry)+.128f*bend-.461f*early);
        m.run=window(start,start+.92f,arrival-1.07f,arrival,t);
        m.cycle=(span-travel)/1.193f+role*.263f;
        m.tilt=side*(.189f*cosf(t*2.07f+role)+.155f*bend);
        m.yaw=side*(.27f*bell(197.4,198.2,199.1,t)-.23f*bell(198.96,199.814,201.279,t)+.224f*bend+.36f*call-.373f*k+.37f*early);
        m.pitch=track(t,{{193,.221},{195,.346},{197.82,.193},{199,.04},{201,-.049},{204,-.48},{205.693,-.62},{208,-.54},{211,-.326},{212.94,-.046},{214.21,.013}});
        m.sway=.083f*bend*side;
        m.wonder=.71f*window(195,197.1,199.73,201.21,t);
        m.joy=.62f*bell(197.713f,198.94f+role*.297f,200.53f,t);
    }else{
        x=.104f-.078f*ss(186,189,t);
        z=-.197f-.37f*ss(193.9,197.07,t)+.256f*ss(198.2,202.73,t);
        angle=.061f+2.793f*ss(187.13,189.71,t)*(1-ss(193.83,197.18,t));
        float turn=window(187.46,188.213,189.271,189.761,t)+window(193.949,194.43,196.751,197.178,t);
        m.yaw=track(t,{{182.6,.718},{183.33,.786},{184.259,.186},{184.921,-.54},{185.314,-.602},{186.319,.214},{187.63,.819},{189.319,.3},{191.13,.224},{192.63,-.12},{194.39,.462},{195.973,.421},{196.76,-.131},{197.633,-.842},{198.481,-.64},{199.291,.72},{200.145,.583},{201.136,.039},{203.48,-.126},{205.73,-.1},{208.47,-.127},{209.461,-.491},{210.67,-.61},{211.761,.48},{212.47,.432},{213.028,.161},{214.06,.0}});
        m.pitch=track(t,{{182.6,.411},{183.81,.293},{184.867,.19},{185.446,.288},{186.219,.198},{187.39,.205},{189.17,.396},{191.141,.566},{192.599,.47},{193.77,.531},{195.76,.396},{196.62,.211},{198.09,-.157},{200.25,.062},{201.94,-.09},{203.86,-.538},{205.41,-.671},{207.6,-.694},{209.73,-.376},{210.97,-.214},{212.01,-.218},{213.623,-.24},{214.91,.091}});
        m.run=.31f*turn;m.cycle=(t-187)*1.274f;m.step=.21f*turn;
        m.tilt=.093f*sinf(t*2.73f)-.222f*bell(184.143,184.94,185.88,t)+.191f*bell(197.73,198.56,199.136,t);
        m.wonder=.74f*ss(184,183,t)+.92f*window(187.1,188.32,191.64,192.36,t)+.85f*bell(198.2,199.1,199.67,t);
        m.joy=.619f*bell(184.813,185.76,186.79,t)+.663f*bell(197.736,199.628,200.674,t);
    }
    float released=ss(-.153,.415,note);
    m.fold=.389f*bend+.411f*bell(-.573,-.19,.13,note)+.67f*strain+.52f*bounce;
    m.soar=leap+secondHop*.553f;
    m.chime=.13f*sinf(t*3.617f+role)*m.run+1.282f*sinf(note*9.63f+.41f)*window(-.26,.014,.316,1.609,note)
          +window(215.91,216.47,217.84,218.89,t)*sinf((t-firstLight)*8.24f+.333f);
    m.luster=.088f+.073f*cosf(2.61f*t+role)+.24f*released+1.153f*call+.267f*k+1.06f*leap;
    m.tilt+=-.213f*call+.079f*sin(t*4.718+role)*k+.11f*strain;
    m.pitch+=-.131f*strain+.293f*leap+.284f*bell(-.18,.28,1.203,note)+.409f*early;
    m.ear=-.48f*bend+.643f*call+.13f*sinf(2*t+role)+.67f*leap;
    m.shut=std::max({eyelids(t,2.127f*role+.39f),.966f*strain,.89f*call,reactive,
        bell(207.008f+.129f*role,207.63f+.146f*role,208.703f+.16f*role,t),bounce});
    m.wind=.14f+.103f*sinf(1.301f*t)+reactive*.59f+.81f*m.run+.844f*leap+.37f*bounce;
    m.lookX=m.yaw*.681f+.42f*cosf(1.82f*t+role);
    m.lookY=std::clamp(m.pitch*1.81f,-.958f,.873f);
    m.wonder+=.781f*window(213.907,214.581,215.454,216.13,t)+.963f*window(217.689f,218.263,219.488,220.411,t);
    m.joy+=released*.64f+leap*.34f+.36f*early;
    m.sway+=.087f*dancing*sinf((t-219)*4.883f+role*.41f);
    if(t>218.84){
        float move=ss(218.84f,220.06f,t);
        m.pitch=lerp_(m.pitch,.411f+.159f*sinf(1.59f*t+role*.893f),move);
        m.yaw=lerp_(m.yaw,(role?-side:.883f)*.471f*sinf(t*1.13f+.86f*role),move);
        m.lookX=.762f*cosf(t*1.3f+role*.31f);m.lookY=.58f;
        m.shut=std::max(m.shut,secondHop);
        m.step=.671f*secondHop;
    }
    float scale=role?(role==1?.866f:.781f):1;
    if(t>265.61f){
        float step=ss(265.77f+role*.273f,267.076f+role*.273f,t);
        angle+=(role==1?1:-1)*PI*step;
        m.cycle=step*1.27f;m.run=.376f*sinf(PI*step);
        m.step=.58f*sinf(PI*step);
    }
    m.root=T(x,deckY(x)+y,z)*RZ(-.076f*x)*RY(angle)*S(scale);
    return lamb(m);
}
struct Company {
    Anchors cast[3];
    F head(int j=0){return at(cast[j].head);}
    F eye(int j=0){return at(cast[j].head,f(0,-.066,.463));}
    F bellPt(int j=0){return at(cast[j].medal);}
    F torso(int j=0){return at(cast[j].body);}
    void draw(int lod=0){
        cast[0]=bridgeActor(0,lod);
        if(scene.t>=193.16f)for(int j=1;j<3;j++)cast[j]=bridgeActor(j,lod);
    }
};
inline void blueLight(Scene &s,float strength=1){
    float t=s.t;float k=ss(207.937f,217.58f,t);
    s.light(f(-1.51,6.264,2.161),strength*f(2.079,1.437,.986),7,1.613);
    s.light(f(1.47,6.273,2.753),strength*f(.653,.986,1.934),6,2.441);
    s.light(f(.613,6.137,-1.92),strength*f(1.031,1.53,2.16),5,1.39);
    s.u.grade.w=.84f-.061f*k;
    s.u.glow.x=.186f-.033f*k;
    s.u.rim.xyz*=1.316f;s.u.sky.xyz+=f(.036,.021,.011)*strength;
}
inline F ascension(float t){
    return path(t,{{207.11,f(-.09,3.665,1.244)},{209.832,f(-.09,3.665,1.244)},{211.92,f(-.09,3.693,1.244)},
              {213.78,f(-.07,3.731,1.24)},{214.38,f(.09,4.053,1.18)},{215.3,f(.097,4.973,1.201)},
              {216.366,f(-.659,5.192,.961)},{217.14,f(.062,5.728,1.12)},{217.81,f(.441,6.487,.131)},
              {218.73,f(-.26,7.863,-2.461)},{219.21,f(.176,8.69,-3.32)},{219.863,f(.714,8.83,-2.691)},
              {221.43,f(-1.72,9.17,-1.993)},{223.48,f(-3.17,12.439,1.502)},{224.81,f(-5.731,16.51,2.87)}});
}
inline void answer(Scene&s,Company &c){
    float t=s.t;
    if(t<207.93f){
        float rest=ss(203.91,205.36,t);
        float power=warmthOfWings(t);
        butterfly(s,returningSpirit,.169f,power,.741f,.253f,rest);
    }else{
        float start=ss(212.9,215.316,t);
        float last=1-ss(221.711,224.714,t);
        float power=.011f+.146f*ss(209.612,210.187,t)+.191f*ss(211.82,212.614,t)+.593f*start+.186f*ss(216.937,217.51,t);
        butterfly(s,ascension,.169f+.039f*start,power*.783f*last,.268f+.583f*start,.183f+.283f*start,1-ss(213.719,215.051,t));
    }
    if(t<208.6)return;
    for(int j=0;j<3;j++){
        F o=c.bellPt(j);
        float w=t-peal[j];
        F hue=j==1?f(.14,1,.85):j==2?f(1,.241,.076):butter;
        float intensity=window(-.272,.04,.353,1.438,w);
        float gl=ss(-.13,.114,w)+.517f*intensity;
        resonance(o,w,.914f,1.136f,.427f,hue,RX(.27)*RY(.261));
        if(gl>0){
            F hub=o+f(0,.0,.081);
            s.spark(hub,.677f,hue,gl*.553f,2);
            s.spark(hub,.451f,hue,intensity*.617f,4,1,t*.61);
            s.light(hub,hue*.139f*gl,1.85,.22);
        }
        if(w>.012f&&w<1.887f){
            auto melody=[=](float time){
                float u=sat((time-peal[j])/.927f);
                F dest=ascension(time);
                return curve(o,o+f(-.12,.21,.713),dest+f(j==1?-.645f:.646f,.634,.317),dest,u);
            };
            F head=melody(t);
            wisp(head,bell(.01,.474,1.33,w)*.274f,hue);
            goldenTrail(melody,t,.663,.092,.514f*window(.012,.12,1.01,1.68,w),.74,true,hue,304,918+j);
            resonance(ascension(peal[j]+.927f)-.021f*Y,w-.869f,1.41f,1.01f,.618f,hue);
        }
    }
    if(t>214.43f&&t<218.986f){
        float k=window(214.43,215.81,217.63,218.986,t);
        for(int j=0;j<3;j++){
            auto song=[=](float q){
                float a=(q-215.003f)*4.21f+tau*j/3;
                float h=track(q,{{214.12,.16},{215.681,.61},{216.21,.78},{217.29,1.56},{218.931,3.87}});
                float r=track(q,{{214.34,.054},{215.427,.814},{216.483,2.07},{217.43,2.67},{218.79,1.231}});
                return f(r*cosf(a),h+3.719f+.218f*sinf(a*2),.226f+r*.71f*sinf(a));
            };
            F hue=j==1?f(.21,1,.77):j==2?f(1,.32,.081):butter;
            goldenTrail(song,t,1.042,.163,k*.964,1,true,hue,829,431+j);
            wisp(song(t),k*.52f,hue);
        }
    }
    for(int i=0;i<3;i++)resonance(f(0,3.677,0),t-firstLight-.213f*i,12.24f,2.731f-i*.154f,1.14f-i*.15f,butter,RX(PI*.5));
}
inline void reunion(Scene &s){
    float t=s.t;
    moonTown(s);s.u.ripples.w=(t>188&&t<200.4f)?1:0;
    float dark=window(192.84,196.073,206.889,210.217,t);
    float close=1-.26f*dark;
    Company c;
    c.draw((t>=187.987f&&t<200.4f)?1:0);
    F eyes=c.eye(),h=c.head(),body=c.torso();
    F wing= t<207.93?returningSpirit(t):ascension(t);
    F scroll=at(jewelFrame(t),f(0,0,3.791));
    blueLight(s,close);
    if(t<187.987f){
        float k=(t-182.6f)/5.387f;
        F a=path(k,{{0,f(1.746,4.549,3.41)},{.35,f(.623,5.011,3.493)},{.66,f(-1.14,4.963,3.456)},{1,f(-1.816,4.753,3.611)}});
        F center=mix3(h,wing,.194f*ss(.073,.45,k))-.142f*Y;
        s.cam.set(a,center,35.7f-5.024f*sinf(k*PI),.013,distance(a,mix3(eyes,wing,window(184.661,185.621,186.01,186.697,t)*.546f)));
        s.focus(h,4.3,45);
    }else if(t<192.21f){
        float u=(t-187.987f)/4.223f;
        F eye=path(u,{{0,f(-2.39,4.452,2.331)},{.39,f(-1.086,4.965,2.738)},{.78,f(-.579,5.484,2.411)},{1,f(-.077,5.943,2.393)}});
        F target=mix3(h+f(.183,.234,0),scroll-f(.537,.666,0),ss(.068,1.13,u));
        F plane=mix3(h,scroll,ss(.049,.789,u));
        s.cam.set(eye,target,38.361f+2.08f*sinf(u*PI),.0116,distance(eye,plane),.058f*sinf(PI*u));
        s.focus(plane,5.3,47);
        s.u.sun=v(unit(f(.457,.516,-1)),.078);
    }else if(t<195.16f){
        float u=(t-192.21f)/2.95f;
        F eye=path(u,{{0,f(1.871,8.372,-.251)},{.43,f(.91,7.51,-.135)},{.74,f(.066,6.51,.863)},{1,f(-.63,6.164,1.16)}});
        F mark=mix3(scroll,wing,.439f+.561f*ss(.082,.76,u));
        s.cam.set(eye,mark,33.4f,.014,distance(eye,wing),-.081f*sinf(u*PI));
        s.focus(wing,4.281,41);
        float on=bell(192.26,192.81,193.69,t);
        s.light(scroll+Z*.41f,f(1.52,.614,.144)*on,3.74,.681f);
        resonance(scroll+Z*.127f,t-192.71f,1.493f,1.241,.61,butter,I);
    }else if(t<200.4f){
        float k=(t-195.16f)/5.24f;
        F eye=path(k,{{0,f(2.57,7.23,10.21)},{.429,f(.059,6.521,8.76)},{.84,f(-1.131,5.761,5.7)},{1,f(-1.07,5.293,4.927)}});
        F center=mix3(h+f(.13,-.226,0),wing,ss(.17,.87,k)*.28f);
        s.cam.set(eye,center,35.91f+4.77f*sinf(k*PI),.008,distance(eye,center),.027*sinf(k*PI));
        s.focus(h,6.49,56);
    }else if(t<204.677f){
        float k=(t-200.4f)/4.277f;
        F eye=path(k,{{0,f(-.16,4.648,2.33)},{.57,f(.411,4.166,2.213)},{1,f(.277,3.691,2.159)}});
        F center=mix3(c.eye(),wing,.382f+.618f*ss(.141,1.17,k));
        s.cam.set(eye,center,57.6f-24.62f*ss(.09,.938,k),.017,distance(eye,mix3(eyes,wing,ss(.04,.817,k)))-.039f,.041f*sinf(k*PI));
        s.focus(center,4.77,42);
    }else if(t<208.56f){
        float k=(t-204.677f)/3.883f;
        F eye=path(k,{{0,f(-.816,3.886,2.217)},{.53,f(-.394,3.743,2.196)},{1,f(.112,3.751,2.318)}});
        F center=mix3(wing+Y*.014,eyes,ss(.46,1.081,k)*.517f);
        F plane=mix3(wing,eyes,ss(.43,.929,k));
        s.cam.set(eye,center,30.26f+12.383f*k,.022,distance(eye,plane));
        s.focus(wing,2.464,36);
        s.u.grade.w*=.98f-.17f*bell(205.34,207.769,208.91,t);
    }else if(t<215.02f){
        int role=t<210.736f?1:t<212.99f?2:0;
        float u=(t-peal[role]+.63f)/2.25f;
        int side=role==1?-1:1;
        F bell=c.bellPt(role);
        F face=c.eye(role);
        float follow=ss(.379,.991,u);
        F target=mix3(bell+Y*.09f,face-Y*.096f,follow);
        F eye=mix3(c.torso(role),f(.107,4.386,0),.176f)+f(role?-side*(.997f-u*.29f):.095f-.541f*u,.211f-.213f*u,2.293f+.136f*u);
        eye.z=2.16f+.127f*u;
        s.cam.set(eye,target,(role==1?31.73f:role==2?37.69f:28.83f)+12.76f*follow,.019,distance(eye,mix3(bell,face,follow))-.06f,-.037f*side*sinf(PI*u));
        s.focus(target,3.743,45);
    }else{
        float k=(t-215.02f)/3.21f;
        F eye=path(k,{{0,f(.07,5.826,4.316)},{.41,f(.209,5.533,5.123)},{.81,f(-.17,5.477,6.04)},{1,f(-.31,5.414,6.88)}});
        F target=mix3(f(.02,4.761,.12),wing,.181f)+Y*.31f*springHop(t-216.54f,1.01f);
        s.cam.set(eye,target,34.507f+4.36f*ss(.12,.98,k),.0093,distance(eye,h)-.13);
        s.focus(target,6.514,57);
    }
    answer(s,c);
    walkingLantern(s,true);lanternTown(s,1,true);banks(s,true,false);
    snowfall(s,f(0,5,0),9.134,10,3757,.716,.69,.087+.183*ss(208,218,t));
}
