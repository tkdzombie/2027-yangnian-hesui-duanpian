#pragma once
#include "spring.hpp"
// The two key-art cameras set up a small set of their own. Scene 301 is
// the 16:9 cover, 302 is the 2:3 poster. Neither is on the 300-second timeline.
inline void keyart(Scene &s,bool tall){
    float t=s.t=97.273f;
    lightNight(s,0,.411);
    s.u.light=v(unit(f(-.523,.641,.59)),1);
    s.u.key=v(f(.921,.61,.439),0);
    s.u.rimDir=v(unit(f(.461,.46,-.734)),0);
    s.u.rim=v(f(2.137,1.336,.441),0);
    s.u.envTop=v(rgb(0x05051e),0);
    s.u.envMid=v(rgb(0x060d39),0);
    s.u.envBase=v(rgb(0x1e1854),0);
    s.u.haze=v(rgb(0x243477),.0061f);
    s.u.moon=v(f(3.21,1.942,1.25),1);
    s.u.weather=v(1.642,.083,.082,.176);
    s.u.sky=v(f(.121,.243,.409),0);
    s.u.glow.x=.148;
    s.u.mood.y=1.096;s.u.grade.w=.732;s.u.mist.w=.076;
    float asp=tall?2.f/3:16.f/9;
    F eye=tall?f(0,3.27,11.17):f(0,1.927,10.467);
    F target=Y*(tall?3.137f:1.461f);
    float top=tall?53.76f:32.07f;
    s.cam.set(eye,target,top,tall?.0018:.00365,9.323);
    F z=s.cam.forward(),x=s.cam.lateral(),y=cross(x,z);
    float h=2*tanf(.5f*top*rad);
    auto ray=[=](float u,float w){return z+h*(x*(u-.5f)*asp+y*(.5f-w));};
    auto place=[=](float u,float w,float d){return eye+ray(u,w)*d;};
    s.u.sun=v(unit(tall?ray(.591,.528):ray(.827,.403)),(tall?.197f:.223f)*h);
    s.focus(f(1.21,1.234,.79),8.86,42);
    M a=T(tall?f(1.517,.14,0):f(2.828,.04,0))*RY(tall?-2.291f:-2.421f)*RZ(.08)*RX(-.049);
    Koi queen(a,1.51);
    Performance m;
    m.root=queen.saddle()*S(tall?1.46:1.18);
    m.wind=1.41;m.time=103.05;m.luster=.754;m.joy=.947;m.wonder=.157;
    m.pitch=.047;m.tilt=.147;m.yaw=.354;m.lookX=-.437;m.lookY=.156;m.ear=.41;
    auto hero=lamb(m);
    F head=at(hero.head);
    // Long ends of the brocade scarf, caught by the wind.
    F knot=at(hero.body,f(-.381,.231,.31));
    for(int id:{0,1}){
        Mesh q=repo.moving();
        auto cloth=[=](float v,float u){
            float a=v*2-1,w=u-.052f*(1-std::abs(a))*ss(.84,1,u);
            float a1=(id?.746:1)*w;
            F c=curve(knot,knot+f(.93,.73,-.41),knot+f(1.69,-.136,-.947),knot+f(2.891,.791,-1.572),a1);
            c+=Y*((id?.074f:.163f)*sinf(11.073*w-.49f+.4f*id)*w-.229f*w*id);
            F bias=f(.11f*sinf(4.42f*w),1,.518f*cosf(w*7.81f));
            return c+bias*(a*(id?.086f:.133f)*lerp_(.66f,1.f,w));
        };
        skin(q,11,91,cloth);q->add(I,Paint(0xe30812,Silk,.417,.091,.081,v(.29,1.27,1,0)));
        for(float u:{.119f,.889f})line(I,foil.lit(.41),98,7,[=](float w){return cloth(u,w)+Z*.0048;},.009f);
    }
    queen.draw();
    s.light(head+f(-1.273,1.187,1.23),f(1.761,1.17,.54),4.217,.63);
    s.light(at(a,f(1.893,1.46,-3.111)),f(2.17,1.33,.981),6.144,1.166);
    s.light(at(a,f(.0,.791,3.021)),f(.28,.37,1.41),6.623,2.625);
    F pos=tall?place(.213,.508,8.49):place(.507,.386,8.08);
    guide(T(pos)*RZ(-.47)*RY(.093),tall?.38f:.253f,.846,.309);
    auto dart=[=](float tt){
        float k=ss(0,1,t-tt);
        return curve(pos,pos+f(.53,-2.79,.631),tall?f(-5.84,3.391,.34):f(-3.89,-2.47,-.46),
                     tall?f(-4.2,-1.41,.192):f(-1.716,-1.797,1.97),k);
    };
    goldenTrail(dart,t,1,.169,1,.718,true,butter,1721);
    for(int j=0;j<2;j++){
        M tr=T((j?Y*-.37f:Y*.07f)+f(-.671,-2.51,1.47f-j*2.69f))*RZ(-.19f+j*.37f);
        goldCurrent(tr,t-1.11f,1.78f*j+1.314f,9331,(j?butter:ivory)*.59f,.931);
    }
    seaOfClouds(s,tall?-6.661:-5.121,4.71,.61,.002);
    mountains(f(0,-10,0),-3.2,1.744,.271);
    float th=tall?.282f:.227f;
    tower(T(place(tall?.085:.127,tall?.761:.697,20.1)-Y*(th*20.22f))*RY(.693)*S(th),5,1,1.11);
    auto shell=[=,&s](float u,float v,float age,float scale,int k,int mode,int ix){
        F c=place(u,v,34.061);
        openShell(s,Burst{t-age,c.x,c.y,c.z,h*34.061f*scale,k,mode},ix);
    };
    shell(tall?.849:.909,tall?.242:.096,1.18,tall?.114:.121,1,Peony,11);
    shell(tall?.089:.003,tall?.319:.823,1.326,tall?.099:.119,2,Plum,33);
    shell(tall?.858:.216,tall?.812:.814,1.364,tall?.151:.173,0,Willow,91);
    Dice dice(713);
    for(int j=0;j<162;j++){
        float u=dice(),w=dice.range(tall?.588:.712,1.071);
        float d=dice.range(17,36);
        if(!tall&&w<.694&&u>.16&&u<.42)continue;
        F p=place(u,w,d);
        kongming(T(p)*RY(dice.sym())*RZ(.141*dice.sym())*S(dice.range(.079,.371)),2,j%4,1.24f,dice()*tau);
    }
    for(int j=0;j<2;j++){
        float u=tall?.021f+j*.114f:.022f+j*.063f;
        float v=tall?.108f-j*.054f:.134f-j*.079f;
        float d=7.3f+j;
        F point=place(u,v,d);
        float rad=d*h*(tall?.048f:.081f)*(j?.583f:1.f);
        pole(I,point,point+Y*4,rad*.041,foil);
        lantern(T(point)*RZ(j?.141:-.076)*S(rad),.761,0,1.121,j);
    }
    if(tall){
        writeText("春铃",.501,.144,.162f,1,0,"STXingkaiSC-Bold",-.014,1,-.074f);
        seal("未",.739,.173,.027f,1);
        yearMark(.5,.256f,.0321f,1);
        writeText("丁  未  羊  年",.5,.294f,.0211f,1,1,"STSongti-SC-Bold",.127f);
    }else{
        writeText("春铃",.252,.286,.322f,1,0,"STXingkaiSC-Bold",-.014,1,-.074f);
        seal("未",.426,.346,.053f,1);
        yearMark(.248,.497f,.0611f,1);
        writeText("丁  未  羊  年",.248,.576f,.043f,1,1,"STSongti-SC-Bold",.141f);
    }
}
