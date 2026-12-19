#pragma once
#include "theatre.hpp"
const Paint tile(0x143142,Roof,.52,.13,.009,v(28,9,0,0)),turquoise(0x16877e,Cedar,.53,.086);
const Paint carmine(0x97161b,Cedar,.48,.073), vermillion(0xc52b18,Cedar,.46,.09);
const Paint railstone(0x927e70,Clay,.76),slate(0x354053,Road,.71,.07,0,v(4,3,0,0));
inline float lightsAt(F p,float t){
    float radius=sqrtf(sq(p.x)+sq(p.z)*.67f+sq(p.y-4)*.21f);
    float phase=.12f*sinf(p.x*2.11f+p.z*1.74f+p.y*3);
    return ss(217.54f,218.31f,t-radius*.211f+phase);
}
inline Paint windowLight(float k,float phase=0){
    float flicker=.968f+.029f*sinf(4.17f*scene.t+phase)+.016f*cosf(7.7f*scene.t+phase*2);
    F dim=mix3(rgb(0x15263a),rgb(0xf8872d),k);
    return Paint(dim,Ember,.56,.059,.21f+flicker*1.342f*k);
}
inline void smallCoin(M frame,float radius,Paint c,int corners=18){
    pole(frame,-Z*.021,Z*.025,radius,c,corners);
}
inline void beam(M tr,float span,float ht,float depth,Paint dye){
    box(tr,zero,f(span,ht,depth),dye);
    for(float i:{-1.f,1.f})box(tr,f(0,.39f*ht*i,depth*.504),f(span,.087f*ht,.014),brass);
}
inline F roofFace(float x,float r,float ridge){
    float k=std::abs(x),h=.438f*powf(std::max(1-r,.0f),1.71f)+.125f*powf(k,4.6f)*std::max(0.f,r*r*r)+.029f*(1-r);
    return f(x*lerp_(ridge,1.f,r),h,r);
}
inline void roof(M tr,float width,float depth,float height,int detail,bool finial=false,float glow=.0f){
    M a=tr*S(width,height,depth);
    float ridge=finial?.033f:.332f;
    int n=detail==0?64:detail==1?29:13;
    int steps=detail==0?18:detail==1?11:6;
    string key=std::to_string(n)+(finial?"tc":"st");
    static const Paint blue(0x12445a,Roof,.43,.23,.021,v(40,12,0,0));
    Paint lips=brass.lit(.058+glow*.234f);
    Mesh canopy=repo.cached("roof"+key,[&](Mesh q){
        for(int i=0;i<4;i++){
            M r=RY(i*.5f*PI);
            skin(q,n,steps,[&](float u,float w){
                float x=2*u-1;
                F pos=roofFace(x,w,ridge);
                if(i%2)pos=f(x*w,pos.y,lerp_(ridge,1.f,w));
                if(!detail)pos.y+=.0043f*cosf(32*tau*u);
                return at(r,pos);
            },true);
        }
    });
    canopy->add(a,blue);
    Mesh seams=repo.cached("finial"+key,[&](Mesh m){
        for(int i=0;i<4;i++){
            M q=RY(i*PI*.5f);
            sweep(m,n,6,[&](float t){return at(q,roofFace(t*2-1,1,ridge));},[](float){return .0126f;});
            F corner=f(i==0||i==3?1:-1,1,i<2?1:-1);
            if(i==1)corner=f(-1,1,1);
            if(i==2)corner=f(-1,1,-1);
            if(i==3)corner=f(1,1,-1);
            sweep(m,steps+5,7,[&](float t){
                float z=t*1.108f;F p=roofFace(1,z,ridge);
                p.y+=.019f+.116f*ss(.86f,1.13f,z);
                return p*corner;
            },[](float t){return .024f*(1-.83f*ss(.89f,1.f,t));});
        }
    });seams->add(a,lips);
    if(detail<2){
        Mesh fascia=repo.cached("fascia"+key,[&](Mesh q){
            for(int i=0;i<4;i++){
                M r=RY(i*PI*.5f);
                skin(q,n,1,[&](float u,float w){
                    return at(r,roofFace(2*u-1,1,ridge)-Y*(.073f*w)-Z*.004f);
                });
            }
        });fascia->add(a,carmine);
        for(int i:{-1,1})for(int k:{-1,1}){
            F o=at(a,f(i*1.073,.297,k*1.075));
            orb(I,o,width*.016f,lips,12);
            if(!detail){
                F hanger=at(a,f(i*.943,.058,k*.945));
                pole(I,hanger,hanger-Y*width*.09f,width*.004f,gilt,6);
                orb(I,hanger-Y*width*.093f,.026f*width,brass,10);
            }
        }
    }
    pole(a,f(-ridge,.469,0),f(ridge,.469,0),.036f,lips,detail?8:14);
    if(!finial&&detail<2){
        for(int j:{-1,1}){
            F o=f(j*ridge,.466,0);
            orb(a,o,.049,brass,13);
            pole(a,o,o+Y*.112f,.012,gilt,8);
            orb(a,o+Y*.119f,.021,lips,10);
        }
    }
}
// Window grille bars share geometry within each level of detail.
inline Mesh windowBars(int mode){
    return repo.cached("screen"+std::to_string(mode),[&](Mesh q){
        auto bar=[&](float x,float y,float w,float h,float z=0.f,float phi=0.f){
            M a=T(x,y,z)*RZ(phi)*S(w*.5f,h*.5f,.012f);
            auto src=boxmesh();unsigned k=q->vert.size();
            for(auto v:src->vert)q->vert.push_back({at(a,v.p),unit(vec(a,v.n)),v.attr});
            for(auto i:src->ind)q->ind.push_back(k+i);
        };
        for(int j:{-1,1}){
            bar(.496*j,0,.038,1);bar(0,j*.49,1,.037);
        }
        if(mode>1){bar(0,0,.028,.99);return;}
        bar(0,.27,.99,.031);bar(0,-.276,.99,.031);
        for(int j:{1,-1}){
            bar(.24*j,0,.025,.959);
            bar(.388*j,0,.012,.541);
            bar(.319*j,0,.014,.966);
        }
        for(int i=0;i<4;i++){
            float a=tau*i/4;bar(.11*sinf(a),.115*cosf(a),.21,.018,0.f,-a);
            bar(.098*sinf(a+PI*.25),.098*cosf(a+PI*.25),.204,.014,.003,-a-PI*.25);
        }
        if(!mode){
            for(int side:{-1,1})for(float y:{.39f,-.38f}){
                bar(.117f*side,y,.176,.014);bar(.12f*side,y,.012,.191);
                bar(.412*side,y,.141,.017);
            }
        }
    });
}
inline void windowPane(M tr,float w,float h,float k,Paint frame,int lod=0){
    box(tr,f(0,0,-.044f),f(w,h,.042f),windowLight(k,at(tr).x));
    windowBars(lod)->add(tr*S(w,h,1),frame);
    if(k>0.017f&&lod<2)scene.spark(at(tr,Z*.022f),w*.98f,candle,k*.33f,2,.74);
}
inline void balcony(M tr,float width,int n,float k,int detail){
    box(tr,f(0,.07,0),f(width,.14,.68),wood);
    box(tr,f(0,.141,.319),f(width,.044,.044),gilt);
    for(int j=0;j<=n;j++){
        float x=width*(float(j)/n-.5f);
        box(tr,f(x,.39,.241),f(.084,.68,.084),carmine);
        if(j%2==0&&detail<2)orb(tr,f(x,.782,.241),.065,brass,9);
    }
    box(tr,f(0,.64,.241),f(width+.089,.068,.119),carmine);
    if(!detail)box(tr,f(0,.27,.242),f(width,.048,.078),carmine);
}
inline void brackets(M tr,float size,int detail){
    M local=tr*S(size);
    box(local,f(0,-.07,.21),f(.27,.16,.551),turquoise);
    box(local,f(0,.041,.313),f(.71,.121,.27),carmine);
    box(local,f(0,.13,.319),f(.89,.086,.41),brass);
    if(!detail)for(int j:{-1,1}){
        box(local,f(.33*j,.0,.447),f(.079,.177,.31),turquoise);
        orb(local,f(.33*j,0,.614),.046,foil,10);
    }
}
inline void canalHouse(M frame,int variant,int floors,int detail,float twilight){
    Paint wall=Paint(variant%3==0?0xb86d48:variant%3==1?0xe0ba8e:0x8e4636,Paper,.74);
    Paint timber=variant%2?carmine:darkwood;
    box(frame,f(0,.16,0),f(6.83,.362,5.48),slate);
    float ht=2.735f;
    for(int j=0;j<floors;j++){
        M atfloor=frame*T(0,.27+j*ht,0);
        float glow=lightsAt(at(atfloor),scene.t)*(.81f+rand01(variant*64771+j*4591)*.19f);
        float k=std::max(glow,twilight*.22f*(.7f+.3f*sinf(j*4.1f+variant)));
        box(atfloor,f(0,1.303,-.09),f(6.296,2.72,4.66),timber);
        box(atfloor,f(0,1.359,.064),f(6.15,2.384,4.43),wall);
        M front=atfloor*T(0,0,2.348);
        for(int slot=0;slot<4;slot++){
            float x=(slot-1.5f)*1.485f;
            float lum=k*(.65+.34*rand01(slot*991+j*13+variant));
            if(!j&&slot==1){
                box(front,f(x,1.13,-.06),f(1.43,2.26,.22),wood);
                windowPane(front*T(x,1.53,.098),1.19,1.191,lum,timber,detail);
                if(detail==0){
                    M tag=front*T(x,.79,.103);
                    box(tag*RZ(PI*.25f),zero,f(.64,.64,.047),rouge);
                    inscription(tag*T(0,0,.037),"福",.491,foil,"STKaitiSC-Black",112);
                }
            }else windowPane(front*T(x,1.335,0),1.251,1.827,lum,timber,detail);
        }
        for(int i=-2;i<=2;i++){
            float x=i*1.487f;
            box(front,f(x,1.31,.081),f(.133,2.681,.206),timber);
            if(detail<2)brackets(front*T(x,2.416,.096),.73,detail);
        }
        box(front,f(0,2.37,.067),f(6.433,.165,.315),timber);
        if(j>0&&detail<2)balcony(front*T(0,-.031,.33),6.37,14,glow,detail);
        if(j==0){
            for(int side:{1,-1}){
                M hanger=front*T(side*2.67,1.986,.694);
                pole(hanger,Y*.47f,zero,.021,gilt,8);
                lantern(hanger*RZ(.074*sinf(1.73*scene.t+variant+side)) *S(.357),glow+.051f*twilight,detail==0?0:1,1.091,variant%4==0?1:0);
            }
        }
        if(detail<2){
            for(int side:{1,-1}){
                M end=atfloor*T(3.172f*side,0,0)*RY(PI*.5f*side);
                for(int j=0;j<2;j++)windowPane(end*T((j-.5f)*2.11,1.27,0),1.78,1.4,k*.76f,timber,2);
            }
        }
        bool highest=j==floors-1;
        roof(atfloor*T(0,highest?2.701:2.514,0),highest?3.956:3.76,highest?3.426:3.06,highest?(3.06f+(variant%4)*.314f):1.62f,detail,false,glow);
    }
    if(!detail){
        M sign=frame*T(-.74,2.61,2.933);
        static const string labels[]={"春和","茶","如意","花灯","长乐","酒","福满","迎春"};
        box(sign,zero,f(1.683,.69,.16),brass);
        box(sign,f(0,0,.091),f(1.567,.596,.056),Paint(0x21142a,Cedar,.49));
        inscription(sign*T(0,0,.14),labels[variant%8],.537,foil,"STXingkaiSC-Bold",128);
        for(int side:{-1,1}){
            M strip=frame*T(-.74+side*.766,1.437,2.571);
            box(strip,zero,f(.124,2.09,.056),rouge);
            for(int k=0;k<9;k++)box(strip*T(0,(k-4)*.209,.036)*RZ(PI*.25),zero,f(.056,.056,.013),foil);
        }
    }
}
inline void tower(M frame,int floors,int lod,float baseGlow){
    float height=.44;
    box(frame,Y*.21,f(9.301,.62,9.302),slate);
    for(int j=0;j<floors;j++){
        M a=frame*T(0,height,0);
        float radius=3.22f-.236f*j;
        float h=2.61f-.116f*j;
        float glow=std::max(baseGlow,lightsAt(at(a),scene.t));
        box(a,Y*(h*.5f),f(radius*2,h,radius*2),carmine);
        for(int side=0;side<4;side++){
            M face=a*RY(side*.5f*PI)*T(0,0,radius+.041f);
            for(int k=-1;k<=1;k++){
                M m=face*T(k*radius*.591f,.538f*h,0);
                windowPane(m,radius*.502f,h*.647f,glow,wood,lod==0?1:2);
            }
            if(lod<2)balcony(face*T(0,.024,.153),2*radius+.74,8,glow,1);
            for(int k:{-1,1}){
                box(face,f(k*radius*.949,.493*h,.062),f(.142,h,.141),vermillion);
                if(!lod)brackets(face*T(k*radius*.94,h*.927,.13),.94,0);
            }
        }
        for(int x:{-1,1})for(int z:{-1,1}){
            F hanger=f(x*(radius+.694),h-.227,z*(radius+.694));
            pole(a,hanger,hanger+Y*.773f,.018,brass,6);
            lantern(a*T(hanger)*S(.29f-.012f*j),glow,1,.878);
        }
        roof(a*T(0,h,0),radius+1.409,radius+1.409,2.89f-j*.12f,lod,true,glow);
        height+=h+1.119f-j*.036f;
    }
    float gl=std::max(baseGlow,lightsAt(at(frame,Y*height),scene.t));
    pole(frame,Y*height,Y*(height+3.16f),.044,brass);
    for(int k=0;k<7;k++)ring(frame*T(0,height+k*.231,0)*RX(PI*.5f),.626f-.072f*k,.046f,brass.lit(.1+gl*.72),36,6);
    orb(frame,Y*(height+2.01f),.338f,brass.lit(.13+gl*1.02),22);
    scene.spark(at(frame,Y*(height+2.15f)),1.98f,butter,gl*1.27,4,1,scene.t*.346);
}


// The canal and the arch bridge meet at (0,0,0). The deck is walkable along X.
inline float deckY(float x){
    float u=sat(fabsf(x)/7.64f);
    return 1.361f+2.219f*(1-u*u);
}
inline void archBridge(float twilight,bool detailed=true){
    auto under=[](float x){return -1.162f+3.995f*sqrtf(std::max(0.f,1-sq(x/5.37f)));};
    static Mesh sidewall=repo.cached("archstone",[&](Mesh m){
        grid(m,168,4,[&](float u,float w){
            float x=(u-.5f)*15.28f;float y=lerp_(under(x),deckY(x),w);
            return Vertex{f(x,y,0),Z,v(u,w,1,0)};
        });
    });
    static Mesh deck=repo.cached("deck",[](Mesh m){
        skin(m,124,6,[](float u,float w){
            float x=(u-.5f)*15.28f;
            return f(x,deckY(x),(.5f-w)*4.94f);
        });
    });deck->add(I,Paint(0x9a7565,Road,.619,.16,0,v(19,11,0,0)));
    static Mesh vault=repo.cached("vault",[&](Mesh m){
        skin(m,81,4,[&](float u,float w){
            float x=(u-.5f)*10.77;
            return f(x,under(x),(.5f-w)*4.86f);
        });
    });vault->add(I,slate);
    float t=scene.t;
    for(float side:{-1.f,1.f}){
        M wall=S(1,1,side)*T(0,0,2.46);
        sidewall->add(wall,Paint(0x77554a,Road,.67,.16,0,v(23,3,0,0)));
        for(int j=0;j<3;j++){
            auto arch=[&](float u){float a=u*PI;return f(5.36f*cosf(a),-1.163f+(4.02f+j*.113f)*sinf(a),.04f);};
            line(wall,j==1?carmine:brass,92,8,arch,j==1?.064f:.046f);
        }
        for(int j=0;j<4;j++){
            auto curve=[&](float u){float x=15.32f*(u-.5f);return f(x,deckY(x)+(j==0?-.036f:j==1?.084f:j==2?.492f:.57f),0);};
            line(wall,j==3?brass:(j!=0?carmine:wood),94,9,curve,j==0?.111f:j==3?.021f:.061f);
        }
        for(int i=-13;i<=13;i++){
            float x=i*.576f;
            float glow=lightsAt(f(x,deckY(x),side*2.46f),t);
            float h=i%3==0?.846f:.589f;
            M a=wall*T(x,deckY(x),0);
            box(a,f(0,h*.5f,0),f(.109,h,.126),carmine);
            if(i%3==0){
                box(a,f(0,.062,0),f(.184,.167,.182),railstone);
                box(a,f(0,h-.091,0),f(.141,.056,.141),brass);
                orb(a,Y*h,.098f,gilt.lit(.112f+glow*.792f),14);
                if(detailed){
                    ring(a*T(0,h,.0)*RX(PI*.5),.104,.008,cinnabar,23,7);
                }
            }
            if(i%3==1||i%3==-1){
                M point=a*T(0,-.269,.13);
                smallCoin(point,.113f,brass,14);
                if(glow>0)scene.spark(at(point,Z*.046f),.649f,candle,.74f*glow,2);
            }
            if(i%4==0){
                M m=a*T(0,-.464,.326)*RZ(.111*sinf(t*1.54f+i));
                pole(m,Y*.392f,zero,.014,brass,6);
                lantern(m*S(.211f),glow,1,1);
            }
        }
        for(int k:{-1,1}){
            float x=k*4.63f;
            M t=wall*T(x,deckY(x),0);
            box(t,Y*1.78f,f(.148,3.64,.148),carmine);
            box(t,Y*.349,f(.281,.696,.29),slate);
            for(float step:{.68f,.79f,2.954f,3.35f})box(t,Y*step,f(.202,.064,.202),brass);
            box(t,f(-.157*k,3.276,0),f(1.072,.105,.158),darkwood);
            orb(t,f(0,3.721,0),.13,gilt,14);
            M lamp=t*T(-.585f*k,2.768,.026)*RZ(.093*sinf(scene.t*1.16+k*2+side));
            float light=lightsAt(at(lamp),scene.t);
            pole(lamp,Y*.515,Y*.236,.015,gilt,9);
            lantern(lamp*S(.378f),light,detailed?0:1,1.184f,0);
        }
    }
}
inline float selectTwilight(float t){return .69f-.51f*ss(165,173,t)+.16f*ss(183,205,t);}
inline void moonTown(Scene &s,float special=0){
    float t=s.t;
    float on=ss(218,231,t);
    float gl=selectTwilight(t);
    lightNight(s,0,.013+on*.041f);
    s.u.light=v(unit(f(-.52,.94,.43)),1);
    s.u.weather=v(1.35,.46,0,.094);
    s.u.sky=v(mix3(f(.052,.122,.227),f(.116,.161,.29),on),0);
    s.u.key=v(mix3(f(.161,.226,.458),f(.517,.294,.18),on),0);
    s.u.rimDir=v(unit(f(.32,.46,-.91)),0);s.u.rim=v(f(.421,.761,1.17),0);
    s.u.bounce=v(mix3(f(.031,.042,.103),f(.251,.082,.034),on),0);
    s.u.haze=v(mix3(rgb(0x102552),rgb(0x5a2130),on),.0147f);
    s.u.envBase=v(mix3(rgb(0x243269),rgb(0x6c3157),on),0);
    s.u.mist=v(.21,.041,.46,.372);
    s.u.ripples=v(0,0,0,1);s.u.more.y=.316f+.34f*on;
    s.u.grade.w=.756f;
    s.u.glow=v(.211f,1.11,.011,.061);
    s.u.sun=v(unit(f(.273,.379,-1)),.086f);
}
inline void garland(float z,float rise,float radius,int n,float twilight,int lod=1){
    auto point=[=](float u){
        return f((u-.5f)*18,rise+2.333f*sq(2*u-1),z+.33f*cosf(PI*u));
    };
    line(I,darkwood,47,6,point,.022);
    for(int i=0;i<n;i++){
        float k=(i+.5f)/n;
        F pos=point(k);
        float ht=(i%2?.5f:.33f)+.23f*cosf(i*2.37f);
        float lum=lightsAt(pos,scene.t);
        float r=radius*(i%2?.78:1.17);
        pole(I,pos,pos-Y*ht,.012,brass,6);
        M tr=T(pos-Y*(ht+r))*RZ(.087*sinf(scene.t*1.889f+z*.34f+i*.72f));
        lantern(tr*S(r),lum+.054f*twilight,lod,.99f,i%3?0:1);
        if(i%4==0)scene.spark(at(tr),r*2.62,candle,lum*.31,4,1,z);
    }
}
inline void lanternTown(Scene&s,int detail=1,bool strings=true){
    float t=s.t,k=selectTwilight(t);
    F eye=s.cam.eye;
    bool wide=detail>=2;
    // The water is shaded from the matching reflected camera.
    box(I,f(0,-.061,0),f(124,.122,151),Paint(0x12324c,River,.091,.74));
    mountains(f(0,-6,0),-2,2.74,.07,false,87);
    tower(T(0,1.48,-34.4)*RY(.14)*S(1.05f),6,1,k*.116f);
    tower(T(-23.9,1.17,-20.3)*RY(-.38)*S(.77f),5,2,k*.12f);
    tower(T(27.5,.13,-14.19)*RY(.33)*S(.88f),6,2,k*.091f);
    tower(T(1.7,1.09,42.6)*RY(-.41)*S(.91f),5,2,k*.11f);
    for(float sign:{-1.f,1.f}){
        box(I,f(22.41*sign,.036,0),f(33,2.62,93),Paint(0x414352,Road,.741,0,0,v(9,28,0,0)));
        box(I,f(6.42f*sign,1.311,0),f(1.41,.141,93),railstone);
        box(I,f(6.78f*sign,.62,0),f(2.15,1.34,93),Paint(0x503e4a,Road,.73,0,0,v(20,3,0,0)));
        for(int r=0;r<5;r++){
            box(I,f(5.671f*sign,.244f*r,0),f(.116,.036,89),darkwood);
            if(!wide)for(int j=-16;j<=16;j++)box(I,f(5.659f*sign,.122f+.244f*r,j*1.75f+.84f*(r%2)),f(.124,.24,.025),darkwood);
        }
        box(I,f(8.62f*sign,1.272,0),f(4.91,.19,93),Paint(0x9d7461,Road,.53,.09,0,v(41,6,0,0)));
        for(int i=-5;i<=5;i++){
            float z=i*7.52f+.41f*sign;
            int id=i+7+(sign>0?41:0);
            F pos=f(11.707f*sign,1.361,z);
            int levels=(i+2*int(sign)+1)%3==0?3:2;
            int lod=wide?2:std::abs(i)<=1?detail:std::abs(i)<=3?1:2;
            canalHouse(T(pos)*RY(-sign*PI*.5f),id,levels,lod,k);
            if(!i)continue;
            F b=f(6.244f*sign,1.342,z);
            if(!wide)stoneLight(b,.93f,.082f*k+.91*lightsAt(b,t));
            if(lod<2){
                for(int j=-2;j<=2;j++){
                    float dx=b.z+j*1.35f;
                    M tr=T(b.x,1.362,dx)*RY(-sign*PI*.5f);
                    box(tr,Y*.357f,f(.129,.721,.144),carmine);
                    box(tr,Y*.29f,f(1.386,.071,.094),carmine);
                    box(tr,Y*.648f,f(1.384,.06,.094),brass);
                }
            }
        }
        for(int m=0;m<4;m++)for(int i=-5;i<=4;i++){
            float z=(i+.56f)*8.04f;
            int q=(i+6)*265+m*39+sign*31;
            float height=rand01(q)*7.83f+5;
            F pos=f((17.8f+m*6.94f)*sign,1.34,z);
            M frame=T(pos)*RY(sign*.5*PI);
            box(frame,Y*height*.5f,f(7.37f,height,5.6),Paint(q%3==0?0x53222a:0x885345,Cedar,.75));
            roof(frame*T(0,height,0),4.21,3.84,3.74,2,false,lightsAt(pos,t));
            if(wide){
                float gl=lightsAt(pos,t);
                for(int k=0;k<4;k++)windowPane(frame*T((k-1.5f)*1.31,height-1.47,2.879),1.03,1.46,gl,carmine,2);
                for(int side:{-1,1}){
                    M flank=frame*T(3.696f*side,0,0)*RY(.5f*PI*side);
                    for(int j=0;j<(height>8?2:1);j++){
                        for(int i=-1;i<=1;i++)windowPane(flank*T(i*1.57,height-1.62f-j*2.6f,0),1.243,1.47,gl*(.46f+.38f*rand01(17*j+i+q)),wood,2);
                        box(flank,f(0,height-2.77f-j*2.61f,.127),f(5.714,.12,.393),carmine);
                    }
                }
            }
        }
    }
    for(float end:{-1.f,1.f}){
        box(I,f(0,.0,36.72*end),f(21,2.9,11.22),slate);
    }
    if(strings){
        for(float z:{-25.f,-18.f,-11.f,13.f,21.f,29.f})garland(z,7.32f+.78f*cosf(.6*z),.314,15,k,wide?2:1);
    }
    archBridge(k,!wide);
    if(t>217){
        float e=lightsAt(f(0,4,0),t);
        s.light(f(-2,6.51,1.33),f(4.23,1.31,.39)*e,8,2.93);
        s.light(f(2.91,5.26,-1.83),f(4.56,1.78,.239)*e,8,3.7);
    }
}

