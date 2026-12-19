#pragma once
#include "pyro.hpp"
// Return the three bells and the butterfly to the plum tree in the opening shot.
inline F homeward(float t){
    return path(t,{{279.4,f(3.11,6.66,-5.67)},{280.56,f(2.148,5.141,-3.89)},{281.42,f(1.37,3.91,-.83)},
        {282.236,f(.021,3.961,.712)},{283.79,f(-1.774,2.841,.186)},{284.807,f(-.678,2.31,.757)},
        {285.831,f(1.083,2.036,1.269)},{286.749,f(2.031,1.381,1.071)},{287.74,f(1.094,1.549,1.446)},
        {288.43,f(.438,1.803,1.261)},{289.242,f(.414,1.967,.84)},{290.176,f(.361,1.997,.851)},
        {290.836,f(.753,2.256,1.272)},{291.5,f(1.744,2.431,1.681)}});
}
inline Anchors springFriends(int id,bool portrait=false){
    float t=scene.t;float side=id==1?-1:1;
    float base=id==1?.811f:id==2?.744f:1;
    float local=t-.134f*id;
    float bow=portrait?bell(293.91f,294.644f,295.39f,t)+.913f*bell(295.57f,296.318f,297.211f,t):0;
    float nuzzle=bell(287.671f,289.14f,290.62f,t-.113f*id);
    float skip=springHop(local-285.823f,.881f);
    float bounce=springHop(local-292.278f,.821f)+.61f*springHop(local-297.41f,.681f);
    float settle=bell(286.668f,286.889f,287.361f,local)+bell(293.046f,293.217f,293.61f,local)+bell(298.031f,298.208f,298.59f,local);
    float lift=portrait?bounce:skip;
    float x=id?side*(portrait?1.207f:1.431f-.164f*nuzzle):0;
    float angle=id?-side*(.371f+.16f*nuzzle):.023f;
    float z=id?(portrait?-.223f:-.133f):.107f;
    float d=portrait?.271f:.354f;
    F root=f(x,d*lift,z);
    if(!portrait)root+=f(.421,snowY(x+.421,z),.0);
    else root+=f(1.796,.0,-.117);
    Performance m;
    m.root=T(root)*RY(angle)*S(base*(portrait?.913f:1.f));
    m.time=t+id*.93f;m.friendID=id;
    m.fold=settle*.43f+.43f*bow+.156f*nuzzle;
    m.soar=lift*.791f;
    m.chime=lift*.673f+.43f*bow*sinf(t*7.134);
    m.luster=.37f+.73f*lift+.69f*bow+.127f*sinf(t*3.44f+id);
    m.step=lift*.529f;
    m.shut=std::max({eyelids(t,.291f+id*.919f),bow,.989f*nuzzle,.94f*settle});
    m.joy=.881f+.11f*cosf(2*t+id);
    m.ear=.237f*sinf(3.7*t+id)+.447f*lift;
    m.sway=.034f*cosf(t*3.264f+id)+.123f*lift*side;
    m.wind=.374f+.131f*sinf(t*1.7f);
    m.tilt=.043f*cosf(2.791f*t)+.081f*cosf(1.31f*t+id*1.51f);
    if(portrait){
        m.pitch=.039f+.031f*sinf(2.11f*t+id)-.761f*bow+.11f*lift;
        m.yaw=(id?.143f*side:0)+.061f*sinf(t*1.771f+id);
        m.lookX=(id?.766f*side:0)+.161f*cosf(t*2.24f);
        m.lookY=.241f-.633f*bow;
        m.tilt+=id?side*.089f:.0f;
    }else{
        m.yaw=track(t,{{280,.114},{282,-.16},{283.73,-.657},{285,-.291},{286.52,.527},{287.36,.366},{288.627,.065},{290.673,-.03},{291.46,.377}});
        m.pitch=track(t,{{280,.346},{282.3,.456},{284.92,.316},{286.617,.092},{287.87,.164},{289.021,.323},{290.116,.157},{291.5,.19}});
        if(id){
            m.yaw=m.yaw*.633f-side*nuzzle*.181f;
            m.pitch+=.089f-.038f*id;
            m.tilt+=side*nuzzle*.23f;
        }
        m.lookX=.641f*m.yaw;
        m.lookY=.693f*sinf(1.66*t);
    }
    return lamb(m);
}
#include "gift.hpp"
inline void drape(Scene&s){
    // The travelling seam of one wide piece of embroidered silk is the final wipe.
    float t=s.t;
    if(t<290.367f||t>292.73f)return;
    F fwd=s.cam.forward(),right=s.cam.lateral(),up=cross(right,fwd);
    float hh=tanf(s.cam.fov*rad*.5f);
    s.cam.blur*=1-.954f*window(290.49,291.13,291.82,292.376,t);
    s.u.grade.w=lerp_(s.u.grade.w,.682f,window(290.58,291.17,291.846,292.36,t));
    float r=s.cam.roll;
    M frame=axes(right*cosf(r)+up*sinf(r),up*cosf(r)-right*sinf(r),-fwd,s.cam.eye+fwd*.617f)*S(.617f*hh);
    float y=(t-291.4416f)*4.721f;
    auto field=[=](float u,float w){
        float x=(u-.5f)*5.481f;
        float fold=sinf(2.41f*x+w*1.67f-t*3)+.271f*sinf(x*7.42f-t*8+w*2);
        return f(x,y+(w-.5f)*5.121f+.39f*sinf(x*1.64f+t*2.3f)+x*.13f,.108f*fold);
    };
    Paint ink(0xc41418,Silk,.411,.073,.593,v(2,2,3,0));
    Mesh silk=repo.moving();
    skin(silk,152,43,field);
    silk->add(frame,ink);
    for(float edge:{.013f,.031f,.971f,.989f}){
        line(frame,foil.lit(.81),154,6,[=](float u){return field(u,edge)+Z*.008f;},.011f);
    }
    for(int j=-4;j<=4;j++){
        float u=.51f+.111f*j;
        for(float w:{.093f,.911f}){
            M tr=frame*T(field(u,w)+Z*.041f)*RZ(.29f*cosf(t*2.f+j))*S(.144f);
            paperFlower()->add(tr,foil.lit(.72));
        }
    }
}
inline void homecoming(Scene&s,bool second=false){
    float t=s.t;
    float k=ss(280,288,t);
    lightNight(s,.841f+.159f*k,.31);
    s.u.light=v(unit(f(-.324,.62,.437)),1);
    s.u.key=v(f(1.271,.821,.539),0);
    s.u.rimDir=v(unit(f(.531,.341,-.81)),0);
    s.u.rim=v(f(2.74,1.623,.85),0);
    s.u.sky=v(f(.404,.413,.63),0);
    s.u.bounce=v(f(.318,.14,.124),0);
    s.u.haze=v(rgb(0xe09a86),.0134);
    s.u.envTop=v(rgb(0x364577),0);s.u.envMid=v(rgb(0xf16f5a),0);s.u.envBase=v(rgb(0xffc66c),0);
    s.u.weather=v(.07,.448,.0,.07);s.u.mist.w=.184;
    s.u.mood.z=.976f;s.u.mood.w=1-ss(280,281.21,t);
    s.u.glow.x=.21;
    s.u.grade.w=.653f;
    Anchors hero=second?gift::company(s,false):springFriends(0);
    if(!second){springFriends(1);springFriends(2);}
    F head=at(hero.head),face=at(hero.head,f(0,-.02,.44));
    F wing=homeward(t);
    if(second&&t>283.5333f){
        M a=gift::rosette(hero);
        if(t<284.9333f){
            float q=ss(283.533f,284.933f,t);
            F red=gift::missing(hero);
            F eye=red+f(-.557f+q*.103f,-.086f-q*.017f,-.314f+q*.178f);
            F center=mix3(hero.fringe[0],red,.212f+.09f*q)-Y*.069f;
            s.cam.set(eye,center,39.17f+.996f*q,.0046f,length(eye-center)-.017f,-.061f+.026f*q);
        }else if(t<286.93333f){
            float q=ss(284.933f,286.9333f,t);
            F eye=f(-1.39f+q*2.32f,1.613f-.366f*q,4.876f-.837f*q);
            F center=f(.334f+q*.098f,1.111f-.091f*q,.413f);
            s.cam.set(eye,center,34.71f-2.36f*q,.0093f,length(eye-center)-.179f,.027f-.049f*q);
        }else{
            float q=ss(286.931f,288.17f,t);
            float back=ss(287.841f,289.519f,t);
            F target=at(a,f(0,-.013f,.038));
            F eye=target+f(.386f-.311f*q,-.128f+.223f*q,1.431f-.113f*q);
            eye=mix3(eye,path(t,{{287.76,f(-.391,1.124,3.984)},{289.273,f(-.312,1.519,4.238)},{291.44,f(1.624,1.683,4.651)}}),back);
            F center=mix3(target,f(.431,1.047,.171),back);
            s.cam.set(eye,center,25.311f+10.876f*back,.0081f+.0041f*back,length(eye-center)-.287f*back,-.053f*(1-q)-.027f*back*cosf(2*t));
        }
        s.u.sun=v(unit(f(.35,.218,-1)),.094);
        s.focus(head,4.71f,43);
    }else if(t<285.07f){
        float u=(t-280)/5.07f;
        F eye=path(u,{{0,f(-1.616,2.981,2.413)},{.291,f(.621,3.033,4.781)},
          {.76,f(3.471,2.139,8.261)},{1,f(3.173,1.371,8.45)}});
        F aim=mix3(wing,f(0,1.861,.011),ss(.126,second?.721:.928,u));
        s.cam.set(eye,aim,32.63f-3.46f*ss(.2,1,u),.0081,distance(eye,mix3(wing,f(0,1.31,0),ss(.317,.881,u))),.061f*(1-u));
        s.u.sun=v(unit(f(.279,.287,-1)),.109);
        s.focus(f(.32,1.604,.0),6.12,43);
    }else{
        float u=(t-285.07f)/6.3716f;
        F eye=path(u,{{0,f(-2.019,1.297,4.046)},{.39,f(-.47,1.221,4.113)},
                      {.716,f(1.391,1.719,3.887)},{1,f(2.163,1.544,4.981)}});
        F target=mix3(f(.413,1.14,0),face,.19f)+Y*.297f*bell(285.62,286.34,286.941,t);
        s.cam.set(eye,target,37.16f-.972f*cosf(PI*u),.0121,distance(eye,face)+.33f,-.023f*sinf(tau*u));
        s.u.sun=v(unit(f(.35,.218,-1)),.094);
        s.focus(head,5.16,43);
    }
    garden(s,1.21f);
    plumTree(T(3.363,-.41,-2.317)*RY(-1.79)*S(1.321),1.217f,1,false,.181);
    for(int i=0;i<4;i++){
        F pos=i==0?f(-2.69,2.014,-.087):i==1?f(-1.103,2.698,-.481):i==2?f(3.094,2.16,-1.121):f(2.47,3.18,-1.29);
        pole(I,pos,pos+Y*.914,.012,gilt,6);
        lantern(T(pos)*RZ(.133*sinf(t*2.246f+i))*S(i%2?.186f:.284f),.943,0,1.023f);
    }
    petals(s,f(.613,-.83,.116),441,3.88,5.363,second?1-.941f*window(283.364f,283.531f,288.04f,288.971f,t):1,.0467,t*.81f);
    butterfly(s,homeward,.171f,.43f,.76,.27,window(288.66,289.34,290.19,290.75,t));
    resonance(at(hero.medal),t-288.873f,3.447f,2.63,.37,butter);
    drape(s);
}

inline void redStage(Scene&s,bool compact=false){
    float t=s.t;
    const Paint brocade(0xb40d1c,Silk,.58,.073,.187,v(2,1,2,0));
    const Paint scarlet(0xd82a1a,Silk,.42,.065,.081);
    const Paint wine(0x820816,Paper,.711,.086,.15);
    const Paint amber(0xffb346,Ore,.323,.61,.571);
    float slow=t-291.44f;
    box(I,f(0,1.091,-3.171),f(23,16,.23),brocade);
    M emblem=T(2.173,1.073,-1.911)*RX(.052);
    pole(emblem,Z*-.174,Z*.0,2.121,scarlet,142);
    for(int j:{-1,1}){
        M frame=emblem*RZ(slow*.051f*j)*T(0,0,j*.037);
        ring(frame,2.091f+j*.057f,j<0?.015:.027,amber,215,8);
        ring(frame,1.882f+j*.087f,.009,foil,180,6);
        for(int i=0;i<60;i++){
            M mark=frame*RZ(i*tau/60.f)*T(0,2.097f+j*.11f,.083);
            orb(mark,zero,i%5?.014:.029,i%5?foil:amber,9);
            if(!((i+j+1)%5)){
                M sprig=mark*T(0,-.111f,.034)*RZ(slow*.19f)*S(.076f);
                paperFlower()->add(sprig,amber);
            }
        }
    }
    M insert=emblem*T(0,0,.046)*RZ(-slow*.068);
    fan()->add(insert*S(1.741),Paint(0xac0d13,Paper,.47,.09,.17));
    pole(emblem,Z*.062,Z*.081,1.193,scarlet,128);
    ring(emblem*T(0,0,.116),1.189,.017,amber,121,8);
    if(!compact)for(int j:{-1,1}){
        for(int i=0;i<2;i++){
            float x=j*(4.57f-i*.651f);
            float y=i?3.397f:2.77f;
            M a=T(x,y,-.716)*RZ(.091f*sinf(t*1.612f+x+y));
            pole(a,Y*.39,Y*2.778,.024,foil,8);
            lantern(a*S(i?.274f:.399f),.862f,0,1.139f,1-i);
        }
    }
    // A low round lacquer plinth with gilded edges.
    M stage=T(1.749,0,0)*S(1.0,1,.74);
    for(int k=0;k<3;k++){
        float rad=2.17f+.113f*k;
        float y=-.168f*k-.151f;
        pole(stage,Y*y,Y*(y+.15f),rad,k==0?Paint(0xdc2a19,Silk,.603,.127,.072):wine,160);
        ring(stage*T(0,y+.114,0)*RX(.5f*PI),rad,.018,amber,154,7);
        ring(stage*T(0,y+.074,0)*RX(.5f*PI),rad,.008,foil,154,7);
    }
    for(int i=-2;i<=2;i++){
        F pos=f(2.457f*i+1.12f,-1.068f+.161f*cosf(3*t+i),-1.383f);
        cut(T(pos)*RZ(.027f*i)*S(.916f),ruyi(),wine,foil,.019);
    }
    for(int i=0;i<7;i++){
        F pos=f((i-3)*1.41f+.12f,-.781f+.083f*sinf(t*1.27f+i),.439f);
        float size=.736f+.029f*sinf(t+i);
        M tr=T(pos+Z*.21f*(i%2))*RY(.049f*cosf(i))*S(size);
        cut(tr,ruyi(),i%3==0?wine:scarlet,amber,.016);
    }
    for(int j=0;j<3;j++){
        M tr=T(-4.931f+j*.516f,3.103f+.177f*j,-1.516)*RZ(t*.073f-j*1.271)*S(1.116f-.261f*j);
        cut(tr,fan(),j%2?foil:scarlet,claret,.021);
    }
    for(float k:{-1.f,1.f}){
        for(int j=0;j<4;j++){
            M m=T(k*(3.91f-j*.147f),-.394f-.141f*j,.383f)*RZ(t*.143f+2.354f*j)*S(.53f-.051f*j);
            cut(m,paperFlower(),j%2?wine:scarlet,foil,.063);
        }
    }
    // The gold filaments and buds recall the branch in the first act.
    auto limb=[](float q){return curve(f(-4.732,2.488,-.129),f(-2.683,2.94,-.182),f(-3.073,3.198,-.269),f(-.669,3.27,-.173),q);};
    stroke(I,amber,57,6,limb,[](float q){return .036f*(1.12f-q);});
    for(int j=0;j<16;j++){
        float u=(j+.5f)/16;
        F start=limb(u),end=start+f(.12+.063f*cosf(j*2.71),.214f*sinf(j*4.21)+.087f,.097);
        pole(I,start,end,.012,gilt,7);
        plum(T(end)*RY(cosf(j)*.511)*RX(.226)*RZ(t*.134f+j)*S(.163f+.061f*sinf(j*1.362)),1,.46f+.451f*cosf(j),0,.71);
    }
    Dice r(4731);
    for(int i=0;i<2401;i++){
        float w=frac(t*r.range(.047,.122)+r());
        float x=r.sym()*5.311f,y=w*6.43f-1.72f,z=r.range(-2.45,1.81);
        float phase=tau*r()+.331f*t;
        F p=f(x+.411f*sinf(phase+9*w),y,z);
        float size=r.range(.004f,.041f);
        float alpha=window(0,.16,.83,1,w)*(.43f+.462f*cosf(phase+t*1.083f));
        if(x<-3.216f||x>-.417f||y<.093f||y>2.571f){
            s.spark(p,size,butter,alpha*.76f,i%21?0:4,1,phase);
        }
    }
}
inline void greetings(Scene&s,bool compact=false,bool second=false){
    float t=s.t,k=ss(291.44,299,t),out=ss(298.73,299.91,t);
    lightNight(s,.523,.572);
    s.u.key=v(f(1.471,1.085,.879),0);
    s.u.light=v(unit(f(-.873,1.04,1.977)),1);
    s.u.sky=v(f(.281,.273,.358),0);s.u.bounce=v(f(.36,.119,.076),0);
    s.u.rimDir=v(unit(f(.881,.566,-.891)),0);s.u.rim=v(f(1.463,.863,.243),0);
    s.u.envBase=s.u.envTop=s.u.envMid=v(rgb(0x7f0712),0);
    s.u.sun.w=0;s.u.weather=v(0,0,0,0);
    s.u.grade.w=.687f;s.u.glow=v(.148,.986,.014,.016);
    s.u.haze=v(rgb(0x740619),.011);s.u.mist.w=0;
    F eye=f(-.13f+.21f*k,1.721f-.33f*k,7.51f-.244f*k);
    s.cam.set(eye,f(.0,1.046,-.041),34.67f,.0041,7.471);
    s.focus(f(1.21,1,.11),6,18);
    s.u.mood.w=out;s.u.mood.z=0;
    Anchors a=second?gift::company(s,true):springFriends(0,true);
    if(!second){springFriends(1,true);springFriends(2,true);}
    s.light(f(2.213,2.84,1.411),f(.437,.291,.147),4,1.39);
    s.light(f(-2.111,1.33,-1.382),f(.773,.291,.082),5,1.49);
    redStage(s,compact);
    auto skipper=[](float t){return path(t,{{291.46,f(-4.09,-.59,1.13)},{292.614,f(-2.477,.197,1.541)},
               {293.64,f(-.266,1.716,.643)},{294.73,f(.248,2.31,.234)},{296.13,f(1.183,2.227,.284)},
               {297.619,f(2.029,2.301,.61)},{298.83,f(2.877,2.154,.516)},{300,f(3.366,2.427,.171)}});};
    butterfly(s,skipper,.123f,.567,.87,.21);
    float x=.287f;
    float opacity=ss(292.276,293.147,t)*(1-out);
    writeText("2027",x, .285f,.091,opacity,1,"BodoniSvtyTwoITCTT-Book",.211);
    for(float side:{-1.f,1.f}){
        writeText("✦",x+side*.096f,.285f,.025f,opacity,1,"ZapfDingbatsITC");
    }
    writeText("新春快乐",x,.457f,.182f,opacity,0,"STXingkaiSC-Bold",.001f,ss(292.36,293.957,t),-.049);
    writeText("丁未羊年  ·  岁岁安康",x,.638f,.047,ss(293.31,294.26,t)*(1-out),1,"STSongti-SC-Bold",.101);
    seal("春",.4707f,.526,.0481f,ss(293.71,294.147,t)*(1-out));
    drape(s);
}

