#pragma once
// The last button. The friends offer the loose ends of their two scarves.
// The two coloured wings remain attached for the bows, even as feet leave the stage.
namespace gift {
inline M neck(const Anchors &a){return a.body*T(0,.246,.395)*RX(.145f);}
inline M rosette(const Anchors &a){return neck(a)*T(0,-.038,.524)*RX(-.18f);}
inline F missing(const Anchors &a){return at(neck(a),f(-.439,.021,-.042));}
inline Anchors actor(int j,bool card){
    float t=scene.t,side=j==1?-1.f:1.f;
    float scale=j?j==1?.811f:.744f:1;
    float tm=t-j*.137f;
    float bow=card?bell(293.91,294.644,295.39,tm)+.913f*bell(295.57,296.318,297.211,tm):0;
    float kneel=card?0:window(282.736f,283.569f,284.671f,285.557f,t);
    float down=kneel*(j?.46f:1.f);
    float in=ss(284.98,286.254,tm);
    float snuggle=card?0:window(288.113,289.116,290.253,291.08,tm);
    float distance=card?1.223f:1.598f-.279f*in-.124f*snuggle;
    float bounce=card?springHop(tm-292.278f,.821f)+.61f*springHop(tm-297.41f,.681f):
                             (j?springHop(tm-284.989f,.923f):0);
    float land=card?bell(293.046f,293.217f,293.61f,tm)+bell(298.031f,298.208f,298.59f,tm):
                          (j?bell(285.91,286.079,286.48,tm):0);
    float present=card?0:(j?bell(285.81,286.52,287.56,tm):0);
    float listen=bell(286.134f,287.357f,288.474f,t);
    float surprised=bell(287.147,288.03,288.72,t);
    float easeIn=ss(285.03,286.46,tm);
    float x=j?side*distance:0;
    float z=j?(card?-.219f:-.31f+.218f*easeIn):.107f;
    float angle=j?-side*(.293f+.217f*snuggle+.091f*down):.023f-.184f*down;
    F root=f(x,(card?.276f:.231f)*bounce,z);
    if(!card)root+=f(.421,snowY(.421f+x,z),0);
    else root+=f(1.796,.0,-.117);
    Performance m;
    m.root=T(root)*RY(angle)*S(scale*(card?.913f:1.f));
    m.time=t+j*.934f;m.friendID=j;
    m.scarfLength=j?.317f:.149f;
    m.torn=!j;
    m.fold=.419f*bow+.106f*snuggle+.41f*land+.32f*down+.094f*listen;
    m.soar=bounce*.73f;
    m.chime=.63f*bounce+.373f*bow*sinf(7.134f*t)+.23f*present*side+.27f*cosf(12.417f*t)*surprised;
    m.luster=.391f+.881f*bounce+.53f*bow+.078f*sinf(3.61f*t+j)+1.831f*surprised+.474f*snuggle;
    m.step=bounce*.56f+.43f*present;
    m.shut=std::max({eyelids(t,.291f+j*.919f)*(1-std::max(surprised,listen)),bow,.995f*snuggle,.96f*land});
    m.joy=.821f+.112f*cosf(2*t+j)+.124f*snuggle-(j?.421f:.937f)*kneel- .482f*listen;
    if(!j)m.joy-=.498f*bell(284.592,285.53,286.914,t);
    m.worry=(j?.131f:.807f)*kneel;
    m.wonder=surprised*.68f;
    m.ear=.287f*sinf(3.73*t+j)+.427f*bounce-.827f*down+ .566f*surprised+(j?-.121f:.933f)*snuggle;
    m.sway=.032f*cosf(3.262f*t+j)+.128f*bounce*side+side*.109f*snuggle;
    m.wind=.221f+.124f*sinf(t*1.69f);
    m.tilt=.041f*cosf(2.791f*t)+.053f*cosf(1.31f*t+j*1.51f);
    if(card){
        m.pitch=.058f+.031f*sinf(2.11f*t+j)-.752f*bow+.11f*bounce;
        m.yaw=(j?.111f*side:0)+.061f*sinf(t*1.771f+j);
        m.lookX=(j?.639f*side:0)+.161f*cosf(t*2.24f);
        m.lookY=.231f-.622f*bow;
        m.tilt+=j?side*.082f:.024f;
    }else if(!j){
        m.yaw=track(t,{{280,.113},{282,-.114},{283.637,-.574},{284.94,-.517},{285.55,-.377},{286.385,.34},{286.961,.071},{288.931,-.019},{290.627,.084},{291.45,.252}});
        m.pitch=track(t,{{280,.367},{282,.416},{282.728,.114},{283.88,-.156},{284.911,-.072},{285.435,.108},{286.31,.139},{286.99,.081},{287.86,.342},{289.297,.391},{290.731,.237},{291.47,.29}});
        m.lookX=sat(.5f+m.yaw*.977f)*1.92f-.881f;
        m.lookY=.493f-.929f*down-1.271f*listen;
        m.tilt+=.17f*down-.164f*surprised-.12f*snuggle;
    }else{
        m.yaw=-side*(.066f+.317f*kneel+.163f*present+.167f*snuggle+.22f*listen)+.071f*cosf(t*1.78f+j);
        m.pitch=.31f+.057f*sinf(t*2.513f+j)-.307f*down+.187f*bounce-.133f*present+.093f*snuggle-.171f*listen;
        m.tilt+=side*(snuggle*.319f-.087f*present+.123f*down);
        m.lookX=side*(.266f-.879f*kneel-.933f*present-.743f*listen);
        m.lookY=.514f-.821f*present-.731f*down;
    }
    return lamb(m);
}
inline void stream(Scene&s,const Anchors &a,const Anchors &b,int side){
    float t=s.t;
    float v=(t-285.49f)-(side>0?.413f:0);
    float offer=ss(0,1.178f,v);
    auto base=neck(b),dim=rosette(a);
    float scale=length(vec(a.body,Y));
    M tie=base*T(-side*.217f,-.021f,.356f)*RZ(-.22f*side);
    Paint cloth(side<0?0x048b83:0xff691d,Silk,.485,.096,.075,::v(.67,1.6,.0,0));
    Paint weave(side<0?0x72f2c0:0xffb647,Silk,.473,.107,.171);
    Paint stitch(0xffcb64,Ore,.32,.623,.471);
    ball(tie,zero,f(.074,.076,.067),cloth,28);
    F start=at(tie),finish=at(dim,f(.012f*side,-.002,.0));
    float arc=sin(PI*offer);
    float close=ss(286.727,287.473,t);
    float tug=bell(287.196,287.496,288.146,t);
    float rest=ss(287.28,288.36,t);
    float breath=.021f*cosf(4.631f*t+side);
    float slope=std::max(.024f,(length(finish-start)-1.011f)*.67f);
    auto point=[&](float u){
        F hanging=at(tie,f(-side*(.259f*u+.071f*sinf(PI*u)),.216f*u*u-.623f*u+.061f*sinf(t*5.138f+4.221f*u)*u,
                            .361f*u+.081f*u*cosf(u*4.17f+t*2.714f)));
        F p=mix3(start,finish,u);
        float shape=sinf(PI*u);
        float dip=(.293f-.097f*tug-.097f*sat(slope*4)+.079f*rest-breath);
        // A slack catenary with a proper attachment on each animated collar.
        p.y+=(-dip+.039f*cosf(t*6.148f-7*u))*shape;
        p.z+=shape*(.214f+.191f*arc+.040f*cosf(4.736f*t+4.94f*u));
        p.x+=shape*side*.027f*cosf(t*3.241f+4.364f*u);
        auto x=mix3(hanging,p,offer);
        x+=f(side*.16f,.187f+.073f*sinf(t*6.14f-u*3.741f),.54f)*u*arc;
        return x;
    };
    auto textile=[&](float u,float w){
        float k=(w-.5f)*2;
        float r=.067f*scale*(.929f+.127f*sinf(PI*u)+.073f*u);
        F tangent=unit(point(u+.00071f)-point(u-.00071f));
        F up=unit(Y-tangent*tangent.y);
        F n=unit(cross(tangent,up))*-side;
        float a=(.21f+.29f*sinf(u*7.431f+t*4.161f)+arc*2.75f*sinf(u*4.212f-.583f)+.53f*cosf(5*u+t*1.679f))*sinf(u*PI);
        return point(u)+r*(up*(k*cosf(a))+n*(k*sinf(a)+.207f*(1-k*k)));
    };
    auto mesh=repo.moving();skin(mesh,100,12,textile);mesh->add(I,cloth);
    for(float h:{.045f,.956f,.114f,.885f}){
        line(I,(h>.07f&&h<.914f)?weave:stitch,109,6,[&](float u){return textile(u,h);},(h>.07f&&h<.914f?.00127f:.00281f)*scale);
    }
    for(int i=0;i<13;i++){
        float u=.06f+i*.0734f;
        F pt=textile(u,.5f);
        F p0=textile(u-.013,.5f),p1=textile(u+.013,.5f);
        F p2=textile(u,.641f),p3=textile(u,.359f);
        for(F p:{p0,p1})for(F q:{p2,p3})pole(I,p,q,.0021f*scale,stitch,6);
        orb(I,pt,.0047f*scale,stitch,7);
    }
    F tip=point(1);
    float shine=window(285.414f,286.144f,287.22f,287.71f,t-(side>0?.217f:0));
    if(shine>.001){
        s.spark(tip,.134f,side<0?f(.175,.978,.819):f(1,.347,.057),shine,2);
        s.spark(tip,.068f,butter,.81f*shine,4,1,1.47f*t);
    }
    // Two very different widths. The satin is pinched at the knot and
    // fans out into a pair of wings. The lower halves have notched ends.
    float g=ss(286.936f,287.579f,t);
    float spin=1.51f*PI*(1-close);
    M local=axes(X,Y,Z,tip)*RZ(side*spin)*S(scale*(.166f+.834f*g))*RY(-side*.26f);
    float flap=.213f*cosf(21.31f*t)*tug+.057f*sinf(3.65f*t);
    for(int j:{0,1}){
        float sy=j?-1:1;
        auto fold=[&](float u,float w){
            float b=2*w-1;
            float y=.079f*sy*sinf(.84f*PI*u);
            float x=side*(.209f*u-.047f*(1-fabsf(b))*ss(.771,1,u));
            if(!j){
                x=side*(.207f*sinf(PI*u)+.017f*u);
                y=.061f*sinf(PI*u)+.051f*sinf(2*PI*u)+.041f;
            }else{
                y-=.116f*u;
            }
            float width=j?.017f+.032f*sinf(.607f*PI*u):.016f+.048f*sinf(PI*u);
            float d=j?.01f+.061f*sinf(PI*u):.062f+.063f*sinf(PI*2*u);
            return f(x+.033f*b*(j?.61f:1)*sinf(PI*u)*side,y+b*width,d+flap*sinf(PI*u)*.44f+.008f*cosf(PI*b));
        };
        Mesh ribbon=repo.moving();skin(ribbon,78,12,fold);ribbon->add(local,cloth);
        for(float w:{.039f,.956f}){
            line(local,stitch,88,6,[&](float u){return fold(u,w);},.00281f);
        }
    }
    if(side<0&&g>.013f){
        M knot=dim*T(0,0,.068)*S(g*(1+.26f*tug))*RZ(.173f*sinf(9*t)*tug);
        ball(knot,zero,f(.073f,.079f,.065f),Paint(0xd10514,Silk,.42,.137,.071),32);
        ring(knot*T(0,0,.049),.0521f,.00761f,stitch,47,9);
        for(int i=0;i<5;i++){
            ball(knot*RZ(tau*i/5),f(0,.022,.062),f(.013,.023,.0091f),foil,16);
        }
        orb(knot,Z*.0731,.012f,Paint(0xffefc1,Nacre,.217,.21,.191),23);
        s.light(at(knot,Z*.121f),f(.519,.261,.087)*tug,.38,.046);
        s.spark(at(knot,Z*.08f),.181f,butter,tug*1.37f,4,1,t*.781f);
        s.spark(at(knot,Z*.08f),.347f,butter,tug*.349f,2);
    }
}
inline Anchors company(Scene&s,bool portrait){
    Anchors a=actor(0,portrait);
    Anchors b=actor(1,portrait);
    Anchors c=actor(2,portrait);
    stream(s,a,b,-1);
    stream(s,a,c,1);
    return a;
}
}

