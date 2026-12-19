#pragma once
#include "return.hpp"
namespace splice {
// Timing marks are also struck on the hammered string track.
inline constexpr auto& needleBeats=timing::needle;
constexpr int closing=16;
inline float inches(float t){
    return .114f*ss(194.81f,201.24f,t)+.212f*ss(200.61f,209.517f,t)+.173f*ss(210.23f,212.24f,t)+.501f*ss(211.816f,212.65f,t);
}
inline float lean(float t){
    return .33f*bell(209.42,210.24,210.67,t)+.79f*bell(210.41,211.621,212.842,t)+.516f*bell(211.715,212.346,212.75,t);
}
inline Performance embroider(float t){
    Performance m=dewActor(t);
    float u=ss(184.51f,184.89f,t);
    float follow=ss(187.21f,191.131f,t);
    float effort=lean(t);
    float flop=bell(212.56f,212.849f,213.724f,t);
    float back=ss(209.442f,212.601f,t);
    float glance=ss(189.95,192.07,t);
    float across=ss(192.3,195.41,t);
    float g=1.706f*sin((t-191.3f)*2.321f);
    float pat=window(191.87,192.81,209.422,210.23,t);
    float towards=ss(213.27,214.897,t);
    float h=hop(t,212.39,212.833);
    float stride=bell(210.061,211.477,212.59,t);
    m.root=shoe(splitX-1.311f-.731f*back+.472f*towards,t,-.031f-.468f*follow-.539f*back+.268f*towards)
        *RY(.834f-.446f*ss(185.36,188.705,t)+.917f*ss(188.65,193.26,t)-.729f*ss(208.14,210.411,t)+.628f*towards)
        *T(0,.183f*h-.018f*flop,0)*T(0,0,-.374)*RX(-.195f*effort+.137f*flop)*T(0,0,.374);
    m.pitch=lerp_(m.pitch,track(t,{{184.91,0},{185.87,-.212},{186.672,-.092},{187.09,-.273},{187.687,.126},{188.827,.291},{189.836,.26},{190.604,.033},{191.997,-.416},{193.22,-.372},{194.94,-.085},{195.61,.26},{197.13,-.177},{199.321,.074},{209.52,-.387},{210.29,-.192},{212.35,.232},{212.89,-.323},{213.826,.372},{215.321,.476},{218,.239}}),u)+pat*.112f*sinf(g);
    m.yaw=lerp_(m.yaw,track(t,{{184.91,-1.20},{185.77,-1.411},{187.176,-1.39},{188.36,-1.031},{189.49,-.314},{190.491,.241},{191.936,-.683},{194.91,-.022},{199,.192},{209.65,-.612},{210.82,-.372},{212.586,-.348},{213.981,-.63},{216,-.285}}),u)+.093f*pat*cosf(g);
    m.tilt=lerp_(m.tilt,track(t,{{184.91,-.234},{185.947,-.023},{186.62,.162},{187.39,-.064},{189.936,.218},{192.48,-.116},{195,0},{210.75,-.114},{212.346,.171},{212.912,-.221},{214.161,.204},{216.773,0}}),u);
    m.scarfLength=1-.313f*ss(186.077,189.723,t)-.43f*ss(189.592,203.786,t)-.108f*ss(203.191,209.92,t);
    m.wind=.879f+.381f*ss(185.4,189.2,t)-.651f*glance;
    m.shut=std::max({m.shut,bell(186.922,187.104,187.459,t),bell(190.52,190.609,190.733,t),eyelids(t,.079f)*pat,window(210.534,210.971,212.895,213.482,t)});
    m.ear=.18f+.34f*cosf(t*2.11f)+.248f*follow-.716f*effort;
    m.joy=track(t,{{184.6,.11},{185.711,.014},{187.459,.633},{189.82,.832},{192.111,.173},{195.2,.67},{209.76,.24},{210.83,0},{213.1,.03},{213.886,1}});
    m.wonder=.812f-.512f*ss(186.7,188,t)+.529f*glance-.729f*ss(209.173,210.373,t)+.659f*towards;
    m.lookX=lerp_(-.617f,.381f,follow)-.616f*glance+.428f*across+.147f*pat*cosf(g);
    m.lookY=1.833f*m.pitch-.171f;
    m.shut=std::max(m.shut,ss(216.311f,216.791f,t));
    m.pitch-=.198f*ss(216.151f,216.927f,t);
    m.tilt+=.091f*ss(215.74f,216.993f,t);
    m.luster=.248f+.516f*follow+.153f*pat*cosf(5*t)+1.64f*towards;
    m.worry=.316f*bell(185,185.989,187.44,t)+.527f*ss(209.63,210.51,t)*ss(213.8,213.17,t);
    m.step=.971f*bell(186.2,187.08,188.46,t)+.764f*bell(190.61,191.792,193.511,t);
    m.chime=.311f*pat*sinf(t*3.2f)+effort*.728f+flop;
    m.fold=.131f*bell(186.228,187.05,187.73,t)+.174f*bell(191.1,192.22,193.42,t)+effort*.393f+.798f*flop;
    m.sway+=.063f*sinf(8.71f*t)*effort+.036f*pat*sinf(t*3.311f);
    m.run=.42f*stride+.34f*bell(213.19,214.24,214.89,t);
    m.cycle=2.43f*(1-back)+towards*1.47f;
    m.soar=.371f*h;
    float catchIt=window(208.11f,209.632f,212.499f,212.977f,t);
    m.toe[0]=f(-.09f,.324f+.063f*effort,.261f-.171f*effort)*catchIt;
    m.toeRoll[0]=.971f*catchIt;
    return m;
}
inline int stitchIndex(int i){return i<8?i:i<16?15-i:0;}
inline float stitchY(int j){return !j?-2.2032f:j==7?2.2032f:(j-3.5f)*.552f;}
inline M eyelet(int i,float t){
    int j=stitchIndex(i);
    float y=stitchY(j);
    float d=(j==0||j==7)?.26f:.796f;
    float x=splitX+(i&1?d:-d)+rag(y)*ss(.107f,.019f,d/pitch);
    return (i&1?after(x,t,inches(t)):before(x,t))*T(0,y,.0097f);
}
struct Pleat {
    F a,b,c,d;
    F offset;
    float flutter;
    F operator()(float u)const{
        float w=sq(4*u*(1-u));
        return curve(a,b,c,d,u)+offset*w*(.689f+.311f*cosf(9*u+flutter));
    }
};
inline Pleat stitchSpan(int i,float t){
    M a=eyelet(i,t), b=eyelet(i+1,t);
    F from=at(a),to=at(b);
    float tight=ss(needleBeats[i+1]-.082f,needleBeats[i+1]+1.893f,t)*.672f+.328f*ss(209.52,212.597,t);
    float loose=1-tight,sign=(i&1)?1:-1;
    float reach=length(from-to);
    float h=(.151f+reach*(.381f*loose+.063f))*sign;
    float ripple=loose*.824f*reach;
    return {from,from+vec(a,Z)*h,to+vec(b,Z)*(h*1.142f),to,
        f(.061,-.043*cosf(3.9f*t+i),.198f*sin(i+3.67f*t))*ripple,4*t-3.07f*i};
}
inline int needleIndex(float t){
    int i=-1;
    while(i<closing&&t>=needleBeats[i+1])i++;
    return i;
}
inline float pace(int i,float t){
    float u=sat((t-needleBeats[i])/(needleBeats[i+1]-needleBeats[i]));
    return .86f*u+.14f*ss(0,1,u);
}
inline F needleHead(F silk,float t){
    int i=needleIndex(t);
    F anchor=at(eyelet(0,t));
    if(i<0){
        float get=ss(184.659,185.547,t);
        F flutter=silk+f(-.029f,.023f,.051f);
        F target=rupture+path(t,{{185.92,f(-2.787,1.287,.184)},{186.31,f(-2.891,1.37,.638)},{186.98,f(-3.609,1.743,1.091)},
            {187.727,f(-3.876,1.767,1.68)},{188.687,f(-2.979,2.792,2.284)},{189.818,f(-1.036,2.81,2.857)},
            {190.613,f(.661,1.726,2.751)},{191.193,f(-.124,1.32,2.246)},{191.537,f(-.209,.878,2.211)},{191.93,f(-.26,0,2.2032)}});
        target=mix3(target,anchor+vec(eyelet(0,t),Z)*((needleBeats[0]-t)*2.26f),ss(191.167,191.749,t));
        return mix3(newMoth(t),mix3(flutter,target,ss(185.866,186.691,t)),get);
    }
    if(i==closing){
        return anchor+path(t,{{209.65,zero},{209.912,f(.211,-.744,.24)},{210.407,f(1.597,-.717,1.167)},{211.116,f(2.451,.21,1.749)},
              {211.911,f(1.687,1.112,.591)},{212.412,f(.548,.871,.338)},{212.85,f(.372,.916,.318)},{213.769,f(.891,1.941,.08)},
              {214.836,f(-.531,2.392,.081)},{215.813,f(-.111,3.12,0)},{217.874,f(.249,2.461,.086)}});
    }
    return stitchSpan(i,t)(pace(i,t));
}


inline Paint yarn(float gleam,float phase=0){
    return Paint(0xdb0314,Scarlet,.51f,.073f,gleam,v(phase,0,0,0));
}
template<class Fn>
void skein(Fn curve,float radius,float gleam,float phase=0,int n=96,bool trim=true){
    // Transport a pair of reference axes down the fibre. Measure turns
    // along arc length so the gold ply doesn't unwind on the bends.
    if(radius<.00025f)return;
    F old=curve(0),front=Z;
    Mesh m=repo.moving();
    float s=0;
    vector<F> threadA,threadB;
    for(int i=0;i<=n;i++){
        float u=float(i)/n;
        F c=curve(u);
        F y=unit(curve(std::min(1.f,u+.003f))-curve(std::max(0.f,u-.003f)));
        if(fabsf(dot(y,front))>.9981f)front=fabsf(y.x)>.9f?Z:X;
        F x=unit(cross(y,front)),z=cross(x,y);front=z;
        s+=length(c-old);old=c;
        for(int j=0;j<=14;j++){
            float w=j/14.f,a=w*tau;
            float h=3*a+s*71.925f+phase;
            float r=radius*(1+.066f*sinf(h));
            F normal=x*sinf(a)+z*cosf(a);
            m->vert.push_back({c+r*normal,normal,v(w,s*.54324f,1,0)});
            if(i<n&&j<14){
                unsigned k=i*15+j;
                quad(m,k,k+1,k+16,k+15);
            }
        }
        if(trim){
            float a=.417f-s*23.975f-phase/3;
            F side=x*sinf(a)+z*cosf(a);
            threadA.push_back(c+side*(radius*1.056f));
            threadB.push_back(c-side*(radius*.977f));
        }
    }
    m->add(I,yarn(gleam,phase));
    if(trim){
        auto braid=[&](const vector<F>& tr,float r,Paint c){
            line(I,c,n,6,[&](float q){float u=n*q;int i=std::min(int(u),n-1);return mix3(tr[i],tr[i+1],u-i);},r);
        };
        braid(threadA,radius*.144f,Paint(0xffb14d,Ore,.35,.638,.484f+gleam*.288f));
        braid(threadB,radius*.098f,Paint(0xff4830,Silk,.49,.128,.37f+gleam*.375f));
    }
}
inline void punch(Scene&s,int i,float t){
    float a=t-needleBeats[i],b=i==0?t-needleBeats[16]:-10.f;
    float flame=peak(a*6.62f)+peak(b*6.62f);
    float on=.078f+.635f*ss(-.16f,.04f,a)+.238f*ss(-.12f,.02f,b);
    M tr=eyelet(i,t);
    bool slot=i==0||i==7;
    for(int side:{-1,1}){
        M rim=tr*T(0,0,.016f*side);
        auto p=brass.lit(.138f+on*.293f+flame*1.34f);
        if(slot){
            auto rect=[](float u){return f(.151f*signedpow(cosf(u*tau),.45f),.216f*signedpow(sinf(u*tau),.45f),0);};
            line(rim,p,72,9,rect,.018f);
            line(rim*T(0,0,.021*side),lightBrass,72,6,rect,.0049f);
        }else{
            ring(rim,.122f,.032f,p,60,11);
            ring(rim*T(0,0,side*.032f),.116f,.0061f,polish,60,7);
            ring(rim,.168f,.0053f,copper,60,7);
            for(int j=0;j<14;j++)orb(rim*RZ(j*tau/14),f(.132,0,.029*side),.0071f,lightBrass,7);
        }
    }
    if(flame>.002){
        s.spark(at(tr)+vec(tr,Z)*.047f,.611f,candle,flame*.88f,2);
        s.spark(at(tr)+vec(tr,Z)*.083f,.252f,butter,flame*1.323f,4,1,t*.276f);
    }
    for(float age:{a,b}){
        if(age<-.096f||age>.947f)continue;
        Dice d(353+i);
        for(int j=0;j<112;j++){
            float u=age+d.sym()*.061f;
            float angle=d()*tau,mag=d.range(.41f,1.744f);
            F vel=f(mag*cosf(angle),mag*sinf(angle),d.range(-2.197,2.376));
            F o=at(tr,vel*std::max(0.f,u))-Y*u*u*2.33f;
            float k=window(-.031,.064,.139,.861,u)*d();
            s.spark(o,d.range(.0039,.0179),j%4?butter:f(1,.114,.06),3.346f*k,0);
        }
    }
}


inline void firstPly(Scene&s,F silk,F tip,Anchors& actor){
    float t=s.t,arrived=ss(190.137f,191.721f,t),effort=lean(t);
    auto a=eyelet(0,t);
    F root=silk;
    F end=needleIndex(t)<0?tip:at(a);
    float take=ss(185.473,186.043,t);
    if(take<.00001f)return;
    float tight=ss(209.72,212.632,t);
    float grow=ss(186.174,188.91,t);
    float across=ss(188.372,191.42,t);
    float lift=.187f+.703f*grow+.218f*cosf(t*3.077f)*grow;
    F start=silk;
    F p=start+mix3(f(-.639,lift,.436),f(-.79,.611,1.726),across)*take;
    F q=mix3(end+f(.192,-.072,.013),end+f(-.741f,-.643f,.163f),grow);
    q=mix3(q,end+f(-.574f,.71f+.48f*sinf(t*4.11f),.487f),across);
    q=mix3(q,end+vec(a,Z)*.577f+Z*.179f,arrived);
    p=mix3(p,start+f(-.171,.076,.821),.34f*effort+.66f*tight);
    q=mix3(q,end+vec(a,Z)*.31f+f(-.258,.11,.01),.67f*tight);
    F loose=Y*(.079f+.258f*grow)*sinf(4.251f*t)+X*.076f;
    Pleat yarn{start,p,q,end,loose*(take*(1-tight)),t*7.881f};
    if(t<208.05f)skein(yarn,(.0161f+.0178f*grow)*take,.361f,-t*2.86f,198);
    else if(t<213.031f){
        float held=ss(208.05f,209.63f,t);
        F hand=actor.hooves[0]+f(-.029f,.082f,.091f);
        float letGo=ss(212.618f,213.031f,t);
        F grabbed=hand+.028f*Y+f(-.036f,0,.013f);
        auto caught=[&](float u){
            F lead=curve(start,start+f(-.216,.084,.571),grabbed+f(-.293f,.123f,.106f),grabbed,sat(u/.456f));
            F hold=curve(grabbed,grabbed+f(.167,-.081,.012),end+f(-.163,.231,.06),end,sat((u-.456f)/.544f));
            return u<.456f?lead:hold;
        };
        auto fly=[&](float u){
            float w=lerp_(letGo,1.f,u);
            F loc=mix3(yarn(w),caught(w),held);
            return loc+f(-.367,.591,.468)*sin(letGo*PI)*(1-w)*3.73f;
        };
        skein(fly,.035f*(1-letGo*letGo),.461f,-t*3.16f,193);
        if(held>.014f){
            auto wrap=[=](float w){float a=w*tau*1.68f;return hand-Z*.086f+f(-.093*cosf(a),.074*sinf(a)-.049f*w,.107*sinf(a));};
            skein(wrap,.0287f*held*ss(212.704f,212.619f,t),.42f,0,73);
        }
    }
    Dice r(1921);
    float micro=window(185.311f,185.873f,187.497f,188.38f,t);
    if(micro>0)for(int j=0;j<38;j++){
        float a=r()*tau,k=r.range(.015f,.077f);
        F y=f(r.sym()*.61f,sinf(a),cosf(a));
        auto g=[&](float u){
            float w=sin(u*PI)*.421f+.651f*(1-u);
            return yarn(u)+y*w*(k+.017f*sin(9*u+t*8+a));
        };
        line(I,j%4?Paint(0xfb1311,Silk,.57,.124,.44):lightBrass,64,6,g,r.range(.00046,.0016)*micro);
        float w=frac(.851f*t+a);
        s.spark(g(w),r.range(.004f,.016f),butter,.783f*micro,0);
    }
}
inline void fillStitches(Scene&s,F silk,F tip,Anchors& actor){
    float t=s.t;
    int id=needleIndex(t);
    for(int i=0;i<16;i++)punch(s,i,t);
    firstPly(s,silk,tip,actor);
    for(int i=0;i<std::min(16,id+1);i++){
        float done=pace(i,t);
        if(done<.00001f)continue;
        auto seg=stitchSpan(i,t);
        float recent=ss(needleBeats[i+1]+1.16f,needleBeats[i+1],t);
        float bloom=.122f+recent*.417f+ss(209.41f,213.117f,t)*.291f;
        skein([&](float u){return seg(u*done);},.0468f,bloom,-3.52f*std::min(t,212.756f),std::max(8,int(212*done)),true);
        float u=frac(t*.739f+.621f*i);
        if(u<done){
            s.spark(seg(u)+Y*.034f,.231f,f(1,.246,.013),.479f,2);
            s.spark(seg(u)+Y*.044f,.097f,butter,.589f,4,1,.69f);
        }
    }
    if(id>=closing){
        F o=at(eyelet(0,t));
        F end=mix3(tip,o+f(.338,.709,.443),ss(212.351f,213.092f,t));
        F p=o+f(.012,-.621,.314)*ss(209.65f,209.914f,t);
        F q=end+path(t,{{209.65,zero},{210.28,f(-1.14f,-.65f,.583f)},{211.23,f(.026f,-1.373f,.81f)},{211.9,f(.212,-1.075,.726f)},{212.79,f(-.174f,-.336,.071f)}});
        skein([=](float u){return curve(o,p,q,end,u);},.039f,.29f,2.19,128);
    }
    auto pos=[&](float u){return needleHead(silk,u);};
    float d=1;
    for(float b:needleBeats)d=std::min(d,fabsf(t-b));
    float slip=1-ss(.022,.257,d);
    float size=.162f*(1-.676f*slip)+.078f*ss(196,203,t);
    float gain=.834f+.366f*slip;
    F dir=unit(s.cam.eye-tip);
    F dirV=unit(pos(t+.023f)-pos(t-.023f));
    M frame=look(dir);
    float bank=atan2f(-dot(dirV,vec(frame,X)),dot(dirV,vec(frame,Y)));
    float amount=ss(188.421,190.112,t)*ss(213.02,212.327,t);
    M b=T(tip)*frame*RZ(.316f*sinf(t*3.582f))*
      RZ(atan2f(sinf(bank),cosf(bank))*amount)*RY(.143f*cosf(t*3.69f))*RX(.144f+.168f*cosf(t*1.717f));
    guide(b,size,gain,t,1.009f);
    float color=window(186.171,188.787,212.34,214.21,t);
    goldenTrail(pos,t,.455f-.197f*amount,size*.86f,gain,.937f,false,mix3(butter,f(1,.247,.049),color),439,2532);
    if(amount>.008f){
        M dart=T(tip)*along(dirV)*S(amount);
        ball(dart,f(0,.027,0),f(.017,.172,.017),lightBrass.lit(2.51),20);
        s.spark(tip+dirV*.145f,.085f,butter,2.781f*amount,4,1,.314);
    }
}


}
#include "interlace.hpp"
namespace splice {
inline void tailCam(Scene&s,Anchors& actor,F silk,F tip){
    float t=s.t,close=inches(t);
    F head=at(actor.head,f(0,-.043,.26)),nose=at(actor.head,f(0,-.091,.52)),neck=at(actor.medal);
    F l=at(eyelet(0,t)),r=at(eyelet(1,t));
    F centre=mix3(at(eyelet(12,t)),at(eyelet(3,t)),.5f)-Z*.276f;
    if(t<186.8f){
        float q=(t-184.533f)/2.267f;
        F aim=mix3(silk,tip,.541f);
        F eye=mix3(aim,silk,.393f)+path(q,{{0,f(-1.136,.48,1.67)},{.46,f(-.373,.361,1.296)},{.68,f(.091,.31,1.36)},{1,f(.524,.577,2.826)}});
        s.cam.set(eye,aim,27.73f,.0112f,length(eye-aim),-.11f+.251f*q);
    }else if(t<190.266667f){
        float q=ss(186.8,190.267,t);
        F aim=mix3(head,tip,.343f+q*.152f)-Y*.139f;
        F eye=rupture+path(t,{{186.8,f(-1.878,1.713,4.671)},{187.916,f(-2.821,1.391,5.792)},{189.2,f(-1.623,1.812,7.67)},{190.29,f(1.764,3.427,7.941)}});
        float k=window(186.91,187.236,188.571,189.307,t);
        s.cam.set(eye,aim,29.81f+q*6.12f,.012f-.0046f*q,lerp_(length(eye-aim),length(eye-nose),k),.082f*cosf(4.2f*q));
    }else if(t<191.93333f){
        float q=(t-190.2667f)/1.66667f;
        F eye=l+path(q,{{0,f(2.811,1.522,3.104)},{.58,f(.981,1.121,2.469)},{1,f(-.176,.579,.933)}});
        F aim=mix3(tip,l,.251f+.206f*q);
        s.cam.set(eye,aim,38.771f,.0121f,length(eye-tip),-.124f+.064f*q);
    }else if(t<194.85f){
        float q=ss(191.933f,194.85,t);
        F offset=path(t,{{191.93,f(.384,-.693,.767)},{192.512,f(.681,-.91,1.935)},{193.334,f(.212,-1.072,4.13)},{194.324,f(-1.402,-1.827,2.769)},{194.867,f(-.971,-.971,.411)}});
        F eye=tip+offset;
        F aim=mix3(tip,mix3(l,r,q),.139f);
        s.cam.set(eye,aim,38.778f,.0091f,length(eye-tip),.064f-.529f*q);
    }else if(t<197.13334f){
        float q=ss(194.85f,197.133f,t);
        F eye=r+path(t,{{194.85,f(-.546,.479,1.012)},{195.263,f(-.813,1.195,2.331)},{196.086,f(-1.943,3.483,4.771)},{197.14,f(-4.147,3.852,5.987)}});
        F aim=mix3(tip,centre,.282f*q);
        s.cam.set(eye,aim,37.73f+q*6.883f,.0113f-.0041f*q,length(eye-aim),-.09f+q*.109f);
    }else if(t<200.23333f){
        float q=ss(197.1333,200.233,t);
        F eye=centre+path(t,{{197.13,f(-1.477,-3.417,8.961)},{198.39,f(-.955,-.934,10.817)},{199.623,f(1.144,1.611,9.742)},{200.24,f(2.52,3.341,8.62)}});
        F aim=mix3(centre,tip,.316f);
        s.cam.set(eye,aim,35.72f,.0068f,length(eye-aim),-.077f+.182f*q);
    }else if(t<209.65f){
        float q=sat((t-200.2333f)/9.41667f);
        float w=ss(.01,.96,q);
        float a=2.616f-3.992f*w;
        float distance=10.973f+1.093f*w;
        float k=ss(.221f,.936f,q);
        F eye=centre+f(cosf(a)*distance*(.883f-.812f*k),distance*(.699f+.348f*k),sinf(a)*distance*(.97f-.537f*k));
        F aim=mix3(centre,tip,.211f-.179f*k);
        snowloop::faceCam(s,eye,aim,unit(mix3(Y,-Z,.266f+.613f*w)),37.614f,.0061f,length(eye-aim),-.276f+.311f*w);
    }else if(t<211.58333f){
        float q=ss(209.65f,211.5833f,t);
        F eye=head+path(t,{{209.65,f(1.17,.066,2.833)},{210.24,f(.621,-.163,2.697)},{211.411,f(-.372,-.319,2.956)},{212.65,f(-.081,-.374,2.229)}});
        F aim=mix3(nose,neck,.597f)+f(-.211,-.033,.01);
        float j=peak((t-212.46f)*3.981f);
        s.cam.set(eye,aim,34.617f+q*3.181f,.0147f,length(eye-nose)+.173f,-.052f+.161f*q+.013f*sinf(t*33.f)*j);
    }else if(t<213.45f){
        float q=ss(211.58,213.45,t);
        F eye=centre+path(t,{{211.58,f(-1.21,9.376,6.213)},{212.33,f(1.187,8.076,5.093)},{212.663,f(1.418,7.552,5.066)},{213.48,f(1.793,5.231,5.671)}});
        float shock=bell(212.586f,212.657f,212.91f,t);
        F aim=centre+f(.452f-.61f*q,.187,.16f+.93f*q)+shock*f(.016,.11,.12);
        s.cam.set(eye,aim,37.093f+1.7f*shock,.007f,length(eye-aim),.051f*q-.07f+.017*shock);
    }else{
        F centre=l+f(.338f,1.344f,.538f);
        F base=centre+path(t,{{213.44,f(-.886,.711,5.386)},{214.72,f(-1.363,.181,4.586)},{215.967,f(-1.382,.109,4.014)},{217.93,f(-1.216,-.241,3.736)}});
        F aim=mix3(centre,head,.427f*ss(216.89,213.42,t));
        M tile=portal(t);
        float home=ss(216.83f,217.853f,t),zoom=ss(216.43f,218.f,t);
        float h=.443f*.5625f*.5f/tanf(36.27f*rad*.5f);
        F offset=mix3(base-aim,vec(tile,Z)*3.786f,home);
        aim=mix3(aim,at(tile),home);
        F eye=aim+unit(offset)*lerp_(length(offset),h,powf(zoom,1.226f));
        s.cam.set(eye,aim,36.27f,(.0124f+.017f*ss(215.497f,217.21f,t))*(1-zoom),length(eye-aim),.038f*ss(216,213,t));
    }
}


inline void repair(Scene&s){
    float t=s.t;
    float heal=inches(t);
    commonRoom(s,.988f);
    s.u.sky.xyz*=1.147f;
    Performance m=embroider(t);
    Anchors a=lamb(m);
    F silk=a.fringe[0];
    F tip=needleHead(silk,t);
    tailCam(s,a,silk,tip);
    F center=mix3(at(eyelet(0,t)),at(eyelet(7,t)),.5f);
    float w=window(190.34f,191.87f,209.65f,211.427f,t);
    F pin=mix3(at(a.body),center,w);
    s.focus(pin,6.912f,41);
    s.light(pin+f(-1.643,1.337,.899),f(.064,.471,1.719),6.8,1.653);
    s.light(pin+f(1.741f,1.83f,1.411f),f(1.23f,.532f,.238f),6.3,3.017);
    s.light(center+f(-1,-1.134,.83),f(.931,.211,.041),8,3.781);
    archiveHall(s,t,1,2);
    float charge=.213f+.278f*ss(209.37,212.19,t);
    tornEnd(s,false,heal,charge,true);tornEnd(s,true,heal,charge,true);
    motes(s,center,23.3,.911f,4647,62);
    fillStitches(s,silk,tip,a);
    flyingShuttle(s,tip);
}
}

