#pragma once
#include "core.hpp"
// A miniature ram made of felt, lacquer, spun silk and beaten gold.
// Local axes: +Z muzzle, +Y crown, +X left side of the animal.
struct Performance {
    M root=I;
    float time=scene.t;
    float yaw=0,pitch=0,tilt=0;      // affirmative pitch raises the chin
    float shut=0,joy=0,wonder=0,lookX=0,lookY=0;
    float run=0,cycle=0,soar=0,fold=0,wind=0;
    float chime=0,luster=0,ear=0,sway=0,breath=1;
    float step=0,swift=0,worry=0;
    F toe[4]={};float toeRoll[4]={};float scarfLength=1;
    int friendID=0,lod=0;
    bool torn=false;
};
struct Anchors {M head,body,medal; F crown; F hooves[4]; F fringe[2];};
struct Crimp { F pos,scale; float seed; };
inline F crimpPos(Crimp c,F dir){
    float x=dir.x,y=dir.y,z=dir.z,a=c.seed*32;
    float w=1+.032f*sinf(5*x+2*y+a)*cosf(6*y+3*z+a)*cosf(4*z-a)+.014f*sinf(13*x-8*y+5*z+a);
    return c.pos+c.scale*dir*w;
}
inline void fleeceMesh(Mesh m,const vector<Crimp> &puffs,int quality,bool fibres){
    Dice r(7924);
    for(Crimp c:puffs){
        float d=std::max({c.scale.x,c.scale.y,c.scale.z});
        if(!fibres){
            int n=quality?12:(d>.31?48:26);
            grid(m,n,n/2,[&](float u,float w){
                F dir=sph(tau*u,(w-.5f)*PI);F pos=crimpPos(c,dir);
                return Vertex{pos,unit(dir/c.scale),v(u,w,.89+.12*w+.052*c.seed,1)};
            });
        }else{
            int h=std::min(26800,int((c.scale.x*c.scale.y+c.scale.z*c.scale.x+c.scale.y*c.scale.z)*17700));
            for(int i=0;i<h;i++){
                F dir=r.ball(); F start=crimpPos(c,dir);
                if(length_squared(start)<.145f*.145f)continue;
                F n=unit(dir/c.scale);
                F side=unit(cross(n,r.ball())); F up=cross(n,side);
                float l=r.range(.005,.015)*std::min(d*11,1.f);
                float w=r.range(.00057,.00155);
                F root=start-n*.002f;
                F mid=start+l*(n*.48f+up*.36f+side*.09f);
                F tip=start+l*(n*.72f+up*.70f+side*r.range(-.46,.46));
                float a=r.range(.83,1.17);
                unsigned v0=m->vert.size();
                F norm=unit(n+.26f*side*r.sym()-.17f*up);
                m->vert.push_back({root-w*side,norm,v(0,0,.83,a)});
                m->vert.push_back({root+w*side,norm,v(1,0,.83,a)});
                m->vert.push_back({mid-w*.66f*side,norm,v(0,.5,1,a)});
                m->vert.push_back({mid+w*.66f*side,norm,v(1,.5,1,a)});
                m->vert.push_back({tip,norm,v(.5,1,1.12,a)});
                quad(m,v0,v0+1,v0+3,v0+2);tri(m,v0+2,v0+3,v0+4);
            }
        }
    }
    if(fibres)m->noShadow=true;
}
inline void wool(M transform,int mode,F color,int lod){
    static Mesh chunks[4][3]{};
    int level=lod>=2?1:0;
    auto gen=[&](){
        vector<Crimp> puffs;Dice rng(3431+mode*13);
        auto puff=[&](F center,F s){puffs.push_back({center,s,rng()});};
        if(mode==0){
            puff(f(0,.01,-.036),f(.497,.468,.446));
            for(int i=0;i<92;i++){
                float y=1-2*(i+.33f)/92.f;
                F n=sph(2.399963f*i,asinf(y));
                if(n.z>.16f&&n.y<.74f&&fabsf(n.x)<.821f)continue;
                if(n.z>.43f&&n.y<.55f)continue;
                F pos=n*f(.408,.388,.361)+f(0,.025,-.022);
                float a=rng.range(.092,.146);puff(pos,f(a)*f(1,1.07,1));
            }
            for(int k:{-1,1}){
                float s=k;
                for(int i=0;i<4;i++){
                    float y=-.234+i*.125;
                    puff(f(s*(.407f-.036f*fabs(i-1.6f)),y,.132f-.005f*i),f(.087,.105,.1));
                }
                puff(f(.386*s,.141,.204),f(.114,.141,.122));
                puff(f(.32*s,.232,.256),f(.132,.154,.139));
                puff(f(.197*s,.308,.315),f(.15,.132,.141));
                puff(f(.179*s,.409,.184),f(.119,.10,.128));
            }
            puff(f(.005,.33,.331),f(.151,.139,.15));
            puff(f(-.071,.421,.214),f(.146,.115,.142));
            puff(f(.093,.46,.095),f(.111,.096,.112));
            puff(f(-.012,.502,.067),f(.079,.093,.093));
        }else if(mode==1){
            puff(zero,f(.402,.379,.58));
            for(int i=0;i<112;i++){
                F n=sph(2.399963f*i,asinf(1-2*(i+.5f)/112.f));
                float a=rng.range(.085,.149);
                puff(n*f(.332,.307,.511),f(a,a,a*1.12));
            }
        }else if(mode==2){
            puff(zero,f(.109,.145,.113));
            for(int j=0;j<11;j++)puff(rng.ball()*f(.067,.107,.065),f(rng.range(.044,.07)));
        }else{
            puff(zero,f(.157,.116,.153));
            for(int j=0;j<10;j++){F h=sph(j*tau/10,0);puff(h*.104f+Y*.022f*rng.sym(),f(.067,.083,.067));}
        }
        return puffs;
    };
    if(!chunks[mode][level]){Mesh m=repo.get();fleeceMesh(m,gen(),level,false);chunks[mode][level]=m;}
    chunks[mode][level]->add(transform,Paint(color,Wool,.77,0,0,v(3.9,0,0,0)));
    if(lod<1){
        if(!chunks[mode][2]){Mesh m=repo.get();fleeceMesh(m,gen(),level,true);chunks[mode][2]=m;}
        chunks[mode][2]->add(transform,Paint(color,Fur,.79,0,0,v(6,0,0,0)));
    }
}
inline void horn(M h,int side,const Performance &motion){
    // A ridged logarithmic scroll on either side of the crown.
    const int n=motion.lod>=2?56:184;const int m=motion.lod>=2?10:28;
    auto axis=[](float t){
        float r=.273f*(1-.756f*t);float a=1.03f+tau*1.033f*t;
        return f(.359f+.266f*(1-sq(1-t))+.018f*sinf(t*PI),.186f+r*sinf(a),-.009f+r*cosf(a))-ss(.161f,.0f,t)*f(.124,.109,.022);
    };
    auto radius=[](float t){float a=.107f*(1-.777f*t)+.018f*sinf(PI*t);return a*(1-.98f*ss(.954f,1,t));};
    M tr=h*S(side,1,1);
    Mesh shape=repo.cached("horn"+std::to_string(n),[&](Mesh q){
        sweep(q,n,m,axis,[&](float t){return radius(t)*(.976f+.032f*cosf(22*t*tau));},1.f,X);
    });
    shape->add(tr,Paint(motion.friendID==1?0xbb7954:0xd18b43,Enameled,.366,.43,.023,v(22,0,0,0)));
    for(float tt:{.096f,.121f,.263f,.453f,.469f,.67f,.84f,.876f}){
        float rr=radius(tt);
        M q=tr*T(axis(tt))*look(axis(tt+.001f)-axis(tt-.001f),X);
        auto band=tt==.453f||tt==.096f||tt==.84f?brass:gilt;
        ring(q,rr*.986f,rr*(tt==.263f?.063f:.085f),band,m==10?16:32,8);
    }
    orb(tr,axis(.989f),.022f,gilt,22);
}
inline void ear(M h,int side,const Performance &m,F cream){
    float t=m.time,wig=.117f*sinf(3.1f*t+side)+.21f*m.run*sinf(m.cycle*tau-.82f)+m.ear*.33f;
    wig+=.14f*sinf(t*24+side)*peak((frac(t*.26f+side*.16f)-.5f)*19);
    M tr=h*T(side*.39f,.008,.065)*S(side,1,1)*RZ(-.16f+wig)*RY(-.29f-.17f*m.wonder)*RX(-.05f);
    Mesh outer=repo.cached("ear",[](Mesh a){
        skin(a,40,22,[](float u,float w){
            F n=sph(u*tau,(w-.5f)*PI);
            return f(.211f*(n.x+1),.105f*n.y*(1-.265f*n.x)-.024f*n.x*n.x,.054f*n.z+.063f*n.x*n.x);
        });
    });
    outer->add(tr,Paint(cream,Wool,.73,0,0,v(4,0,0,0)));
    Mesh inside=repo.cached("earRose",[](Mesh a){
        skin(a,28,16,[](float u,float w){F n=sph(u*tau,(w-.5f)*PI);
            return f(.233f+.157f*n.x,.068f*n.y*(1-.32f*n.x)-.014f*n.x*n.x,.043f+.017f*n.z+.041f*n.x*n.x+.008f*n.x);
        });
    });
    inside->add(tr,Paint(0xee9683,Velvet,.71,0,0,v(7,0,0,0)));
    if(side>0){
        M z=tr*T(.282,-.091,.031)*RZ(-wig+.18f);
        ring(z,.037,.006,gilt,28,8);
        orb(z,f(0,-.045,0),.018f,Paint(0xf1321c,Glass,.26,.2,.06),16);
    }
}
inline float faceZ(float x,float y){
    return .154f+.393f*sqrtf(std::max(.001f,1.f-sq(x/.464f)-sq((y+.063f)/.388f)));
}
inline void bez(M tr,F a,F b,F c,F d,float r,Paint col,float taper=.75f,int n=18){
    stroke(tr,col,n,8,[=](float w){return curve(a,b,c,d,w);},[=](float w){return r*((1-taper)+taper*sqrtf(std::max(0.f,sinf(PI*w))));});
}
inline void eye(M h,int side,const Performance &m){
    float s=side;
    float blink=sat(m.shut),open=1-blink;
    float x=.192f,y=-.055f+.014f*m.joy;
    float wide=1+.115f*m.wonder;
    M a=h*S(s,1,1)*T(x,y,faceZ(x,y)-.011f)*RY(.377f)*S(wide,wide,wide);
    if(open>.085f){
        M z=a*T(.016*s*m.lookX,.018f*m.lookY,.003f)*S(1,open,.68f);
        ball(z,zero,f(.084,.103,.046),Paint(0x28121b,Clay,.44),40);
        ball(z,f(-.001,-.004,.008),f(.078,.098,.045),Paint(m.friendID==2?0x3a777e:0x824119,Iris,.18),52);
        ball(z,f(-.019*s,.037,.052),f(.019,.021,.006),Paint(white,Eyeshine,.2,0,2.73),18);
        orb(z,f(.018*s,.014,.054),.0076f,Paint(white,Eyeshine,.2,0,1.84),16);
        orb(z,f(.033*s,-.051,.043),.0057f,Paint(0xffc477,Eyeshine,.2,0,1.39),14);
    }
    float h0=.103f*open+(.031f*m.joy-.027f*(1-m.joy))*blink;
    M eyelid=a*T(.016*s*m.lookX,.018*m.lookY,.012)*S(1,1,.49);
    bez(eyelid,f(-.082,0,.004),f(-.072,h0*1.26f,.019),f(.061,h0*1.42f,.018),f(.096,.01,.001),.009f+.004f*blink,Paint(0x311820,Clay,.55),.74f);
    if(m.lod<2){
        bez(eyelid,f(.071,.039*open,.019),f(.086,.046*open,.012),f(.096,.049*open,.014),f(.103,.072*open,.001),.0057f*open+.0001f,coal,.92);
        float yb=.149f+.024f*m.wonder+.006f*sinf(2*m.time+side);
        bez(a,f(-.055,yb-.004+.031*m.worry,-.015),f(-.014,yb+.025+.008*m.worry,-.012),f(.022,yb+.023-.023*m.worry,-.018),f(.058,yb-.026*m.worry,-.024),.0106f,Paint(0x9b5736,Velvet,.69),.91);
    }
}
inline void huadian(M tr,float scale,int which){
    M a=tr*S(scale);
    Paint ruby=which==1?Paint(0x238e83,Glass,.31,.12,.09):Paint(0xcb2119,Glass,.34,.19,.08);
    for(int j=-1;j<=1;j++){
        M b=a*RZ(j*.85f);
        ball(b,f(0,.028,0),f(.013,.027,.007),ruby,18);
    }
    orb(a,zero,.014f,gilt,18);
}
inline void face(M h,const Performance &m){
    ball(h,f(0,-.063,.154),f(.464,.388,.393),Paint(0xffdfb8,Velvet,.72,0,0,v(1.45,1,0,0)),84);
    for(int i:{-1,1}){
        eye(h,i,m);
        for(int k=0;k<3;k++){
            float x=.279f+(k-1)*.036f,y=-.16f+((k%2)?-.014f:.006f);
            M a=h*T(i*x,y,faceZ(x,y))*RY(i*.57f)*RZ(.31f);
            ball(a,zero,f(.0049,.012,.004),Paint(0xf39670,Velvet,.77),12);
        }
    }
    M snout=h*T(0,-.155,faceZ(0,-.155))*RX(.232);
    Paint nose(0x672328,Clay,.38);
    Mesh q=repo.cached("nose",[](Mesh a){skin(a,32,18,[](float u,float w){F n=sph(tau*u,(w-.5f)*PI);return f(n.x*(1+.43f*n.y),n.y-.125f*peak(n.x*4)*ss(.5,1,n.y),n.z);});});
    q->add(snout*T(0,0,.006)*S(.043,.028,.021),nose);
    Paint linecol(0x642b27,Clay,.59);
    pole(snout,f(0,-.013,.006),f(0,-.047,.005),.0054,linecol,12);
    float smile=.9f+.38f*m.joy;
    for(int s:{-1,1}){
        M a=snout*S(s*smile,1,1);
        bez(a,f(0,-.042,.004),f(.018,-.073+.034f*m.worry,.002),f(.051,-.073+.027f*m.worry,-.003),f(.067,-.039-.01f*m.wonder-.032f*m.worry,-.006),.0063f,linecol,.58f);
    }
    if(m.joy>.27f||m.wonder>.77f){
        float g=std::max(ss(.27,1,m.joy),ss(.77,1,m.wonder)*.84f);
        ball(snout,f(0,-.058-.015*g,-.004),f(.033*g,.027*g,.005),Paint(0x6b2320),22);
        ball(snout,f(0,-.058-.029*g,.000),f(.023*g,.0118*g,.003),Paint(0xee6b62),18);
    }
    huadian(h*T(0,.087,faceZ(0,.087)+.002f)*RX(-.435),1.04,m.friendID);
}


// The bell's split slot is raised lacquer to preserve a true silhouette in macro.
inline void jingle(M b,float t,float glow){
    Paint gold=Paint(0xffbb42,Ore,.224,.87,.048f+.59f*glow);
    Paint lip=Paint(0xffdc7e,Ore,.172,.91,.08f+.84f*glow);
    Paint dark=Paint(0x46151a,Clay,.55);
    ring(b*T(0,.111,0),.028,.0086,lip,36,10);
    ball(b,zero,f(.108,.102,.108),gold,64);
    ring(b*T(0,.007,0)*RX(PI*.5),.109,.0058,lip);
    ring(b*T(0,.021,0)*RX(PI*.5),.106,.0021,brass);
    for(int j:{1,-1}){
        M a=b*S(j,1,1);
        line(a,dark,30,8,[](float q){float w=.639f*q;return f(0,-.102f*cosf(w),.108f*sinf(w));},.0038);
    }
    for(float q:{0.f,PI}){
        M a=b*RY(q);
        F dotpos=f(0,-.046,.0968);
        ball(a*T(dotpos)*RX(.46),zero,f(.015,.015,.0036),dark,22);
        line(a,dark,16,8,[](float t){float w=.46f+.74f*t;return f(0,-.102f*sinf(w),.108f*cosf(w));},.0041);
    }
    for(int i=0;i<8;i++){
        M a=b*RY(tau*(i+.5)/8)*T(0,.051,.094)*RX(-.53);
        for(int j=0;j<5;j++)ball(a*RZ(tau*j/5),f(0,.009,0),f(.004,.008,.0028),lip,10);
    }
    if(glow>.001f){
        scene.spark(at(b),.41,f(1,.37,.052),glow*1.9,2);
        scene.spark(at(b,f(0,.033,.101)),.083,f(1,.82,.41),glow*2.1,4,1,.26+t*.23);
        scene.light(at(b,Z*.128f),f(3.42,1.21,.27)*glow,.84,.046f);
    }
}
inline M collar(M body,const Performance &m,float swing,F *fringe=nullptr){
    float t=m.time,g=swing;
    M a=body*T(0,.246,.395)*RX(.145f);
    Paint cloth(m.friendID==1?0x187e79:(m.friendID==2?0xff7831:0xc30b17),Silk,.47,.052,.01);
    Mesh c=repo.cached("scarf",[](Mesh q){
        skin(q,96,30,[](float u,float w){
            float a=u*tau,r=.066f*cosf(tau*w);
            return f((.402+r)*sinf(a),.093f*sinf(w*tau)+.021f*sinf(3*a)+.024f*sinf(a)-.024f*cosf(a),(.339f+r)*cosf(a));
        },true);
    });
    c->add(a,cloth);
    for(float s:{-1.f,1.f}){
        line(a,gilt,82,7,[=](float u){
            float a=u*tau,r=.049f;
            return f((.405+r)*sinf(a),s*.065f+.021f*sinf(3*a)+.024f*sinf(a)-.024f*cosf(a),(.346f+r)*cosf(a));
        },.0047f);
    }
    M knot=a*T(-.408,.011,-.038);
    ball(knot,zero,f(.099,.094,.115),cloth,26);
    ball(knot*RZ(.42),zero,f(.104,.097,.049),cloth.tone(1.17),26);
    M attachment=knot*RX(-.146f);
    float wind=sat(.26f+m.run*.7f+m.wind*.54f+m.soar*.56f);
    for(int id=0;id<2;id++){
        Mesh m0=repo.moving();
        auto pos=[&](float u,float w){
            float h=(u-.5f)*2;
            float length=(id?.74f:1.04f)*m.scarfLength;
            float s=w*length-.073f*ss(.88f,1.f,w)*(1-fabsf(h));
            float k=sin(t*(3.31+wind*4.78)-w*7+id*2);
            float b=.088f*(id?.73f:1)*(1.f-.21f*w+.14f*sinf(PI*w));
            float lift=s*(.26f+.35f*wind)*(id?-.39f:.37f);
            float twist=.3f+.39f*cosf(w*7-t*3.41f+id)+.65f*id;
            float side=-.187f*s-.086f*w*k-.048f*ss(.0,.35,w);
            float drop=-(.29f-wind*.26f)*s+.137f*k*s+.26f*wind*s*s;
            float height=lift+drop+b*h*cosf(twist);
            if(m.torn){
                k=sinf(3.17f*t-3.12f*w+id);
                float tail=w*length-.034f*ss(.74f,1.f,w)*(1-fabsf(h));
                float x=-.121f*w+.027f*w*k+.034f*h*(id?.893f:.518f);
                float y=(id?-.07f:.011f)*w-.041f*w*w+.053f*h+.016f*k*w;
                return f(x,y,-tail+.014f*h*h+.021f*k*w);
            }
            return f(side+b*h*sinf(twist),height,-s+.019f*h*h+.037f*k*s);
        };
        if(m.torn){
            Dice yarn(2765+id);
            for(int i=0;i<53;i++){
                float u=(i+yarn())/53;
                F a=pos(u,.987f);
                float length=yarn.range(.048f,.146f)*(.86f+.131f*cosf(22.74f*u));
                float phase=yarn()*tau;
                float w=yarn.range(.00049f,.00161f);
                bool yellow=(u<.132&&u>.063)||(u>.844&&u<.921);
                auto color=yellow?gilt:Paint(i%3?0xd50813:0xf02421,Silk,.481,.083,.167);
                line(attachment,color,21,5,[&](float v){
                    float b=sin(4.38f*t+u*1.92f+v*2.41f+id);
                    float q=6.27f*v+phase;
                    return a+v*length*f(-.519f+.189f*cosf(q)+.213f*b,
                                -.213f-.591f*v+.127f*sinf(q)+.091f*b,
                                -.816f+.199f*v+.092f*cosf(q)+.083f*b);
                },w);
            }
        }
        if(fringe)fringe[id]=at(attachment,pos(.93f,1.f));
        skin(m0,8,48,pos);m0->add(attachment,cloth.mod(v(.29,1.27,1,0)));
    }
    M bellAxis=a*T(0,-.033,.406)*RX(-.19f+.20f*sinf(t*3.12f)*m.run-.19f*m.soar+m.chime*.35f)*RZ(g);
    ring(bellAxis*T(0,-.015,0),.026,.007,gilt,32,10);
    orb(bellAxis,f(0,-.036,0),.018f,cinnabar);
    M bellTr=bellAxis*T(0,-.154,0);
    jingle(bellTr,t,m.luster);
    return bellTr;
}
inline F limb(M root,M body,int side,int front,const Performance &m){
    bool fore=front>0;float s=side;
    F socket=f(.214*s,-.044,fore?.352:-.327);
    F hip=at(body,socket);
    float w=m.cycle+(fore?.47:0)+(s>0?0:.142f);
    float ph=frac(w);
    float contact=.32f-.061f*m.swift;
    float q=sat((ph-contact)/(1-contact));
    float delta=(ph<contact?.415f-.83f*ph/contact:-.415f+.83f*(.5f-.5f*cosf(PI*q)))*m.run*(contact/.32f);
    float up=m.run*(.226f*sinf(PI*q)+.088f*sinf(2*PI*q));
    delta+=m.soar*(front*(.36f+.051f*s)+.05f*s);
    up+=m.soar*(fore?.21f+.06f*s:.13f-.04f*s);
    float restZ=fore?.27f+.028f*m.swift:-.46f-.034f*m.swift;
    float step=m.step*(fore&&side<0?1.f:0.f);
    F foot=f(s*(.222f+.042f*m.fold),.116f+up+.15f*step-.021f*m.swift,restZ+delta+.149f*step+front*.069f*m.fold);
    int index=(side>0?1:0)+(fore?0:2);
    foot+=m.toe[index];
    F diff=foot-hip;float d=length(diff);
    F rr=unit(cross(diff,X));
    float bend=sqrtf(std::max(0.f,.279f*.279f-.25f*d*d));
    F joint=(hip+foot)*.5f+rr*std::min(.24f,bend)*(fore?.73f:-1.f);
    float angle=(fore?.39f:-.24f)*m.soar+.37f*m.run*sinf(PI*q)+.24f*m.fold;
    Paint leg(0xe1b28b,Velvet,.76,0,0,v(1.3,0,0,0));
    capsule(root,hip,joint,.096f,leg,18);
    F ankle=foot+Y*.028f;
    orb(root,ankle,.0705f,leg,18);
    scene.occlude(at(root,foot-Y*.022f),length(vec(root,X))*.093f);
    stroke(root,leg,9,18,[=](float t){return mix3(joint,ankle,t);},[](float t){return .095f-.025f*ss(0,1,t);});
    M cuff=root*T(mix3(hip,joint,.39))*along(hip-joint)*S(.795f);
    wool(cuff,3,rgb(0xffedce),m.lod);
    M hoof=root*T(foot)*RX(angle+m.toeRoll[index]);
    ball(hoof,f(0,-.028f,.013),f(.084,.062,.095),leg,18);
    for(float a:{-1.f,1.f}){
        M tip=hoof*T(a*.032f,-.046,.025)*RY(-a*.041f);
        ball(tip,zero,f(.055,.064,.094),Paint(0x4a2528,Clay,.42,.12),20);
    }
    ring(hoof*T(0,-.003,0)*RX(PI*.5),.076,.008,brass,24,7);
    return at(root,foot-Y*.116f);
}
inline Anchors lamb(Performance m){
    const float t=m.time,c=tau*m.cycle;
    float bob=.097f*cosf(c+1.83f)*m.run+.013f*m.breath*sinf(2.52f*t);
    float sway=.029f*sinf(2.12f*t)+m.sway;
    float g=.094f*sinf(t*3.11f)+.243f*sinf(c-.41f)*m.run+.449f*m.chime;
    M body=T(0,.702f+bob-.332f*m.fold,-.09f)*RX(.104f*m.run*sinf(c)-.077f*m.soar)*RZ(sway*.57f);
    F woolcol=rgb(m.friendID==1?0xffdeb1:m.friendID==2?0xfff1e0:0xffedd0);
    M torso=m.root*body;
    scene.occlude(at(torso),length(vec(torso,X))*.419f);
    wool(torso,1,woolcol,m.lod);
    M tail=torso*T(0,.131,-.593)*RX(-.55f)*RZ(.37f*sinf(t*5.37)+.42f*sinf(c)*m.run);
    wool(tail,2,woolcol,m.lod);
    Anchors refs{};refs.body=torso;
    for(int i=0;i<4;i++)refs.hooves[i]=limb(m.root,body,i&1?1:-1,i&2?-1:1,m);
    float pitch=m.pitch+.025f*sinf(t*2.4f)+m.run*.057f*cosf(c)-.156f*m.fold;
    M h=torso*T(0,.418f-.142f*m.fold,.492f)*RY(m.yaw)*RX(-pitch)*RZ(m.tilt+.028f*sinf(1.97f*t)-.033f*m.run*sinf(c))*T(0,.205,.072);
    refs.head=h;scene.occlude(at(h),length(vec(h,X))*.46f);refs.crown=at(h,Y*.569f);
    ball(torso,f(0,.352,.348),f(.324,.367,.297),Paint(woolcol,Wool,.78),36);
    refs.medal=collar(torso,m,g,refs.fringe);
    wool(h,0,woolcol,m.lod);
    for(int s:{-1,1}){
        ear(h,s,m,woolcol);
        horn(h,s,m);
    }
    face(h,m);
#ifdef CHUNLING_BLOCKING
    if(m.friendID>=0 && m.friendID<=2){
        acousticMark(1+m.friendID,at(refs.medal),.135f,1);
        for(int j=0;j<4;j++)acousticMark(4+m.friendID*4+j,refs.hooves[j],.082f,1);
    }
#endif
    return refs;
}
inline float eyelids(float t,float off=0){
    float c=frac((t+off)*.1427f)*7.0077f;
    return std::max({bell(.7,.782,.926,c),bell(3.52,3.612,3.75,c),.87f*bell(3.893,3.976,4.078,c)});
}

