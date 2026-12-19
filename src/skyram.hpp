#pragma once
// The constellation over the city. A running animal is built in its own
// coordinate system (forward X, up Y). Its sampling remains stable across the
// gait cycle. The very same points will take their places in the year.
namespace outbreak {
constexpr int stars=26894;
struct Ember {F point,norm;float energy,hue;};
struct Mount {
    M matrix;
    float phase,leap,spin;
    F origin;
};
inline Mount mount(float t){
    float v=(t-267.118f);
    float gallop=v*1.267f;
    float slow=ss(269.611f,271.461f,t);
    gallop-=slow*std::max(0.f,1.131f*(t-270.044f));
    float phase=tau*gallop;
    float leap=window(269.856,270.632,271.613,272.737,t);
    float y=(.081f*sinf(phase+.067f)+.034f*cosf(phase*2))*(1-leap);
    float pitch=track(t,{{266.33,.271},{267.81,.141},{268.67,.007},{269.814,-.081},
        {270.542,.321},{271.271,.094},{271.97,-.214},{272.51,.103},{273.41,.284}})+.076f*cosf(phase)*(1-leap);
    F origin=path(t,{{266.36,f(-21,23,-52)},{267.55,f(-14,31,-46)},{268.766,f(-6.1,33.56,-37)},
           {269.661,f(-1.121,31.89,-32.2)},{270.41,f(4.02,37.422,-29.12)},{271.012,f(7.466,40.743,-26.561)},
           {271.827,f(11.39,37.66,-23.527)},{272.35,f(13.32,34.466,-22.9)},{273.7,f(15.91,36.624,-24.8)}});
    float yaw=track(t,{{266,-.897},{267.91,-.42},{268.671,-.687},{269.99,-.283},{270.827,-.181},{271.896,-.626},{273.137,-1.208}});
    float scale=track(t,{{266.41,4.834},{268.297,7.026},{269.824,7.216},{271.12,7.447},{273.138,6.617}});
    M tr=T(origin)*RX(.462f)*RY(yaw)*S(scale)*T(0,y,0)*RZ(pitch)*T(0,-1.28,0);
    return {tr,gallop,leap,pitch,origin};
}
struct SkyRam {
    Scene& s;
    const float t;
    Mount a;
    M body;
    float run,leap,awake,glint,drift;
    vector<Ember> dust;
    int seed=89261;
    // 0 dark lacquer and constellation flecks, 1 flute gold, 2 scarlet,
    // 3 jet black, 4 pure fire, 5 pale peach.
    Paint gold=Paint(0xffb03d,DustGold,.241,.737,.563,v(1,0,0,0));
    Paint mane=Paint(0xe48b36,DustGold,.391,.338,.122,v(0,0,0,0));
    Paint silk=Paint(0xee1012,DustGold,.394,.249,.152,v(2,0,0,0));
    Paint black=Paint(0x0e080d,DustGold,.227,.837,.018,v(3,0,0,0));
    Paint fire=Paint(0xffe471,DustGold,.263,.527,2.145,v(4,0,0,0));
    Paint pale=Paint(0xffebb3,DustGold,.266,.197,.32,v(5,0,0,0));
    explicit SkyRam(Scene& view):s(view),t(view.t),a(mount(t)),body(a.matrix),run(a.phase),leap(a.leap){
        awake=ss(266.723,267.813,t);glint=window(267.13,267.81,271.644,272.672,t);
        drift=ss(271.216,273.627,t);
        s.u.filmGate.y=awake*ss(272.693f,271.673f,t);
        dust.reserve(stars*2);
    }
    void panel(M tr,Mesh m,Paint c,int nodes,float strength=1){
        m->noShadow=true;
        m->add(tr,c);
        int n=int(m->vert.size());
        int step=741;
        Dice d(seed++);
        for(int j=0;j<nodes;j++){
            int v=std::min(n-1,int((j+d())*n/nodes));
            const Vertex& q=m->vert[v];
            F pos=at(tr,q.p);
            F normal=unit(vec(tr,q.n));
            dust.push_back({pos,normal,strength*d.range(.3f,1.46f),c.custom.x});
        }
    }
    void volume(M tr,F center,F radius,Paint c,int nodes,float gesture=1){
        Mesh m=repo.moving();
        skin(m,40,24,[&](float u,float b){return center+radius*sph(tau*u,PI*(.9999f*b-.49995f));},true);
        panel(tr,m,c,nodes,gesture);
    }
    template<typename Fn,typename W>
    void vein(M tr,Fn line,W width,Paint c,int nodes,float energy=1,float squash=1,int res=46,int n=14,F up=Z){
        Mesh m=repo.moving();
        sweep(m,res,n,line,width,squash,up);
        panel(tr,m,c,nodes,energy);
    }
    template<typename Fn>
    void wire(M tr,Fn line,float width,Paint c,int nodes=48,float energy=1){
        vein(tr,line,[&](float q){return width*(.169f+.831f*powf(std::max(.0f,sinf(q*PI)),.46f));},c,nodes,energy,1,42,7);
    }
    void torso(){
        // A rising brisket, pronounced shoulders, narrow waist and powerful quarters.
        auto shape=[&](float u,float w){
            float x=-1.056f+2.028f*u;
            float s=sqrtf(std::max(.00001f,4*u*(1-u)));
            float h=powf(s,.71f)*(.444f+.144f*peak((x-.476f)*2.78f)+.095f*peak((x+.714f)*4.44f));
            float b=powf(s,.756f)*(.346f+.062f*peak((x-.517f)*5.f)+.092f*peak((x+.643f)*3.667f));
            float y=1.194f+.029f*cosf(.918f+x*3.7f)-.034f*peak((x+.136f)*4.21f);
            float k=cosf(tau*w);
            return f(x,y+k*h,sinf(tau*w)*b);
        };
        Mesh torso=repo.moving();
        skin(torso,97,54,shape,true);panel(body,torso,mane,4321,.593f);
        auto neck=[&](float u){return curve(f(.419,1.219,0),f(.791,1.33,0),f(.773,1.764,0),f(1.052,1.935,0),u);};
        vein(body,neck,[](float u){return .366f-.127f*u+.094f*sinf(u*PI);},mane,2361,.579f,.856f,48,41);
        for(float side:{-1.f,1.f}){
            // Sinuous decorative inlays run with the muscles.
            for(int k=0;k<8;k++){
                wire(body,[&](float u){
                    float w=.021f+.0476f*k+.026f*sinf(5*u+k*.731f);
                    w+=.019f*cosf(12*u-k*.441f);
                    F x=shape(.027f+.886f*u,w*side);
                    x.z+=side*.007f;
                    return x;
                },k%3==1?.011f:.0054f,k%3==1?gold:pale,71,.771f);
            }
            for(int k=0;k<2;k++){
                wire(body,[&](float q){
                    float ang=q*1.37f*tau-.8f;
                    float radius=(1-q)*.211f;
                    return shape((k?.732f:.229f)+radius*cosf(ang)*.647f,side*(.185f+.413f*radius*sinf(ang)))+side*Z*.011f;
                },.0081f,fire,53,.61f);
            }
        }
        Dice r(172);
        for(int k=0;k<31;k++){
            float a=r.sym(),z=a*.198f;
            float phase=r()*tau,span=.311f+.307f*r();
            auto lock=[=,this](float u){
                float y=.038f*std::sin(4*u+t*12+phase);
                return curve(f(.94,1.843,z*.56),f(.794,2.041+y,z*1.193),
                     f(.67-span,1.657+sin(phase)*.147,z*1.481),f(.537-span,1.717+.107f*cosf(phase+8*t),.962f*z),u);
            };
            vein(body,lock,[](float u){return .029f*(1-u*.973f);},k%5?mane:gold,37,.834f,.673,16,7);
        }
        // Tufted tail. Two lines of motion separate at the tip.
        for(int j=0;j<14;j++){
            float a=tau*j/14.f;
            auto draw=[&](float u){
                F p=curve(f(-.916,1.319,0),f(-1.187,1.427,.051),f(-1.277,1.339+.119*cosf(7*t),0),
                      f(-1.462,1.517+.169*cosf(7*t+.84),.174*cosf(4*t)),u);
                return p+f(0,.106f*cosf(a),.092f*sinf(a))*sinf(PI*u);
            };
            vein(body,draw,[](float u){return .031f*(1-.97f*u);},j%4?pale:gold,36,.843f,.73,22,7);
        }
    }
    void legs(bool fore,float side){
        float ph=frac(run+(fore?0:.491f)+(side>0?0:.127f));
        float z=side*.235f;
        F top=f(fore?.572f:-.592f,1.286f,z*.861f);
        F upper,path0,low,toe;
        // Contact and flight are keyed separately. The near legs lead as
        // in a transverse gallop. The knees fold in opposite directions.
        if(fore){
            upper=path(ph,{{0,f(.534,.856,z)},{.27,f(.326,.816,z)},{.58,f(.574,1.008,z)},{.81,f(.774,.958,z)},{1,f(.534,.856,z)}});
            low=path(ph,{{0,f(.814,.544,z)},{.23,f(.533,.438,z)},{.43,f(.321,.518,z)},{.607,f(.996,.808,z)},{.796,f(1.224,.799,z)},{1,f(.814,.544,z)}});
            toe=path(ph,{{0,f(1.021,.133,z)},{.07,f(.765,.084,z)},{.254,f(.146,.127,z)},{.431,f(-.094,.409,z)},
                  {.584,f(.589,.513,z)},{.742,f(1.281,.419,z)},{.851,f(1.482,.497,z)},{1,f(1.021,.133,z)}});
            upper=mix3(upper,f(.806,.991,z),leap);
            low=mix3(low,f(1.186,1.037+side*.118,z),leap);
            toe=mix3(toe,f(side>0?1.632f:1.436f,.891f+side*.276f,z),leap);
        }else{
            upper=path(ph,{{0,f(-.263,.861,z)},{.27,f(-.481,.79,z)},{.55,f(-.652,.916,z)},{.807,f(-.167,.923,z)},{1,f(-.263,.861,z)}});
            low=path(ph,{{0,f(-.457,.48,z)},{.21,f(-.904,.511,z)},{.419,f(-1.17,.656,z)},{.625,f(-1.114,.611,z)},{.836,f(-.487,.626,z)},{1,f(-.457,.48,z)}});
            toe=path(ph,{{0,f(-.148,.137,z)},{.104,f(-.516,.071,z)},{.27,f(-1.123,.142,z)},{.437,f(-1.61,.513,z)},{.573,f(-1.423,.326,z)},
                   {.75,f(-.493,.31,z)},{.89,f(.022,.364,z)},{1,f(-.148,.137,z)}});
            upper=mix3(upper,f(-.661f,1.031,z),leap);
            low=mix3(low,f(-1.163,.864f+side*.082f,z),leap);
            toe=mix3(toe,f(-1.583,.687f+side*.166f,z),leap);
        }
        F ankle=mix3(low,toe,.811f);
        volume(body,top+f(0,-.072,.017*side),fore?f(.269,.341,.19):f(.35,.382,.217),mane,581,.412f);
        auto sinew=[&](float u){
            return path(u,{{0,top},{.329,upper},{.686,low},{.927,ankle},{1,toe}});
        };
        auto breadth=[&](float u){
            return track(u,{{0,fore?.241f:.292f},{.231,fore?.142f:.214f},{.34,fore?.139f:.162f},{.532,.077},{.689,.082f},{.837,.049f},{.94,.061f},{1,.042f}});
        };
        vein(body,sinew,breadth,mane,891,.748f,.843f,58,18);
        for(float k:{-1.f,1.f})wire(body,[&](float u){
            float q=.172f+.801f*u;
            return sinew(q)+f(k*.65f,.016f,side*.658f)*breadth(q);
        },.0078f,gold,64);
        M boot=body*T(toe)*along(ankle-toe);
        for(int h:{-1,1})volume(boot,f(.024,-.021,h*.032),f(.095,.077,.041),gold,57,1.72f);
        for(float b:{.041f,.067f,.104f}){
            ring(boot*T(0,b,0)*RX(PI*.5f),.059,b<.07?.011f:.005f,b<.05?fire:gold,26,7);
        }
        F shoe=at(boot);
        s.spark(shoe,.942f,candle,glint*.616f,2);
        s.spark(shoe,.321f,butter,glint*.844f,4,1,t*.464f+side);
        Dice r(948+(fore?191:0)+(side>0?567:0));
        for(int j=0;j<221;j++){
            float u=frac(t*r.range(.621f,1.357f)+r());
            F star=shoe+vec(body,f(-u*.931f,-u*u*.687f,0)+r.ball()*.133f*u);
            float k=glint*ss(1,0,u)*r();
            s.spark(star,r.range(.011,.064),butter,k*2.32f);
        }
    }


    void crown(){
        float n=.036f*sinf(tau*run-.118f)*(1-leap);
        float pitch=.077f+.131f*sinf(t*3.31f)+.146f*leap+n;
        M face=body*T(1.041,1.941+n,.013)
             *RY(-.164f-.147f*bell(268.117,268.657,269.61,t))*RZ(pitch)*RX(.066f*cosf(t*3.344f));
        // Convex nasal bridge and under-jaw, centred between the curls.
        volume(face,f(.041,.002,0),f(.379,.319,.279),mane,1093,.646f);
        M muzzle=face*T(.281,-.083,0)*RZ(-.497f);
        volume(muzzle,f(.061,-.02,0),f(.356,.181,.196),mane,566,.513f);
        volume(muzzle,f(.163,-.113,0),f(.225,.122,.139),mane,193,.641f);
        volume(muzzle,f(.366,.029,0),f(.064,.086,.139),black,0);
        for(int side:{-1,1}){
            M b=face*S(1,1,side);
            M eye=b*T(.222,.046,.244)*RY(.431)*RZ(.113);
            volume(eye,zero,f(.089,.063,.023),gold,79,.381);
            volume(eye,f(.013,0,.014),f(.073,.052,.019),black,0);
            volume(eye,f(.013,.004,.027),f(.028,.041,.011),fire,19,1.317);
            volume(eye,f(.019,.007,.038),f(.021,.007,.008),black,0);
            s.spark(at(eye,f(.023,.013,.047)),.513f,butter,.453f*glint,4,1,.441f);
            for(int j=0;j<2;j++)wire(b,[&](float u){
                return curve(f(.31,.133,.159),f(.219,.19+.047*j,.238),f(.123,.073+.071*j,.293),f(.003,.142+.058*j,.296),u);
            },j?.014f:.007f,j?gold:fire,42);
            M mu=muzzle*S(1,1,side);
            wire(mu,[&](float w){return curve(f(.389,-.066,.062),f(.313,-.081,.157),f(.233,-.107,.157),f(.164,-.097,.176),w);},.012f,black,0);
            wire(mu,[&](float w){return curve(f(.421,.056,.064),f(.357,.126,.117),f(.264,.176,.124),f(.061,.152,.148),w);},.013f,fire,48);
            for(int j=0;j<9;j++){
                auto beard=[&](float w){
                    float dx=float(j)/8;
                    return curve(f(.243-dx*.151,-.164,.021*j*.7),f(.224f-dx*.18f,-.321,.061),
                         f(.016f-dx*.086f,-.4f+.056f*sinf(6*t+j),.14),f(-.084f-dx*.196f,-.464f+.11f*dx+.067f*sinf(t*8.f+j*.26f),.161),w);
                };
                wire(mu,beard,.023,j%3?mane:gold,37);
            }
            M ear=b*T(.0,-.027,.237)*RX(.31f*cosf(t*7.33f));
            vein(ear,[](float q){return curve(zero,f(-.134,.056,.28),f(-.316,-.031,.453),f(-.466,-.103,.399),q);},
              [](float u){return .126f*sinf(PI*u)+.004f;},silk,272,.747f,.32f,36,14,Y);
            wire(ear,[](float q){return curve(zero,f(-.143,.189,.262),f(-.338,.03,.478),f(-.466,-.103,.399),q);},.017,gold,75);
            auto horn=[](float q){
                float r=.475f*(1-.702f*q);
                float a=.674f+q*6.72f;
                float z=.178f+.299f*ss(.0f,.281f,q)+.134f*ss(.411f,1,q);
                return f(-.264f+r*cosf(a),.223f+r*sinf(a),z);
            };
            auto radius=[](float q){return .151f*(1-.834f*q)*ss(1.f,.92f,q)+.002f;};
            vein(b,horn,radius,gold,1461,.927f,1,154,31);
            for(int j=0;j<27;j++){
                float q=(j+.437f)/27.f;
                M c=b*T(horn(q))*look(horn(q+.01f)-horn(q-.01f),Z);
                ring(c,radius(q),radius(q)*.093f,j%4?mane:fire,28,8);
            }
            for(int j=0;j<4;j++){
                wire(b,[&](float q){
                    F v=unit(horn(q+.001f)-horn(q-.001f));
                    F y=unit(cross(v,Z));
                    F x=unit(cross(y,v));
                    float a=j*PI*.5f+2.173f*q;
                    return horn(q)+(cosf(a)*x+sinf(a)*y)*(radius(q)*1.031f);
                },.0091f,j%2?fire:pale,117,.946f);
            }
        }
        wire(face,[&](float u){return curve(f(.476,.001,.0),f(.363,.287,0),f(.136,.346,0),f(-.023,.297,0),u);},.017f,fire,161,1.13f);
        // A surviving piece of the same red wool, streamed out in the wind.
        M collar=body*T(.794,1.69,0)*RZ(-.487f)*RX(.5f*PI);
        for(int i=0;i<5;i++)ring(collar*T(0,0,.04f*i),.373f,i==0||i==4?.016:.049f,i==0||i==4?gold:silk,76,11);
        M talisman=body*T(1.094,1.354,.224)*RZ(-.414f+.317f*cosf(6.9f*t));
        volume(talisman,zero,f(.122,.133,.127),fire,271,.873);
        ring(talisman*RX(1.57f),.123,.014f,gold,46,9);
        s.spark(at(talisman),1.86f,candle,glint,2);
        for(float side:{-1.f,1.f}){
            float diff=side>0?0:1.34f;
            auto banner=[&](float u,float w){
                float m=2*u-1;
                float r=sin(w*7.43f-7.771f*t+diff);
                float y=1.574f+(.41f+.61f*w)*ss(0,.49,w)+(.057f+.237f*w)*r;
                float width=(.139-.061*w)*m*(.96f+.25f*sinf(PI*w));
                return f(.993f-w*(side>0?3.143f:2.77f)+.179f*(1-fabsf(m))*ss(.926,1,w),
                    y+width*(.69f+.321f*cosf(6.f*w-t*8.51f)),side*(.327f+.19f*sin(4.657*w)-.23f*w*w)+width*r*.686f);
            };
            Mesh ribbon=repo.moving();skin(ribbon,11,87,banner);
            panel(body,ribbon,silk,972,1.121f);
            for(float edge:{.027f,.927f})
                wire(body,[&](float u){return banner(edge,u);},.007f,gold,157,1.166f);
            Dice r(side>0?3179:72);
            for(int i=0;i<361;i++){
                float u=frac(r()+t*r.range(.671f,1.51f));
                float v=r();
                F point=banner(v,1.f)+f(-1,.317f*cosf(t*8-6*u),.17f*sin(t*7+u*4))*u+r.ball()*u*.163f;
                s.spark(at(body,point),r.range(.011,.099),i%3?f(1,.122,.013):butter,glint*sq(1-u)*r()*3.77f);
            }
        }
    }
    void build(){
        torso();
        for(float side:{-1.f,1.f}){
            legs(true,side);
            legs(false,side);
        }
        crown();
    }
};
}

