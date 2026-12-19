#pragma once
#include "chase.hpp"
// The spine carries a local frame along the swimming arc. The rider and
// the embroidered fins are evaluated on the same moving surface.
struct Koi {
    M m;
    float phase;
    int lod;
    int variant;
    float seed;
    F tone;
    Koi(M tr,float w,int detail=0,int color=0,float key=0):m(tr),phase(w),lod(detail),variant(color),seed(key){
        tone=color==0?rgb(0xef2814):color==1?rgb(0x0dbdac):color==2?rgb(0xff7831):rgb(0xe0a237);
    }
    F spine(float u)const{
        return f(3.27f-6.84f*u,.17f*sinf(PI*u)+.13f*sinf(phase+u*3)*u,
                    .12f*sinf(phase+u*3)+(.14f+.54f*u)*sinf(phase-u*4.51f)*u);
    }
    float ry(float u)const{
        u=std::clamp(u,0.f,1.f);
        return 1.44f*sqrtf(std::max(.0f,1-sq(1-2*u)))*(.71f+.34f*cosf(u*PI))+.18f*ss(.86f,1,u);
    }
    M bone(float w)const{
        F x=unit(spine(w-.002f)-spine(w+.002f));
        F z=unit(cross(x,Y));
        return axes(x,cross(z,x),z,spine(w));
    }
    F surface(float u,float w)const{
        M l=bone(w);
        float a=tau*u;float r=ry(w);
        return at(l,f(0,cosf(a)*r,sinf(a)*r*(.76f-.16f*w)));
    }
    M saddle()const{
        float u=.316f;
        return m*bone(u)*T(0,ry(u)-.088f,0)*RY(PI*.5f);
    }
    void solid()const{
        Mesh body=repo.moving();
        skin(body,lod?22:86,lod==0?116:32,[&](float a,float w){return surface(a,w);});
        body->add(m,Paint(tone,ScaleFish,.397,.124,.069,v(0,variant==1,0,seed)));
        M front=m*bone(.142f);
        Paint edge=Paint(0xfeab26,Ore,.248,.74,.28f);
        Paint mouth=Paint(0x70101c,Clay,.54,.08);
        for(int k:{1,-1}){
            float s=k;
            M face=front*S(1,1,s);
            if(lod<2){
                M socket=face*T(-.037,.201,.713)*RY(.236)*RX(-.182);
                ball(socket,zero,f(.218,.194,.105),edge,lod?16:32);
                ball(socket,f(.018,0,.044),f(.187,.166,.104),Paint(0x5f2717,Iris,.23),lod?16:36);
                ball(socket,f(.061,.003,.095),f(.108,.117,.061),Paint(0x160f19,Glass,.12,.13),22);
                orb(socket,f(.111,.061,.144),.034f,fire(white,2.16),16);
                orb(socket,f(.027,.021,.157),.016f,fire(white,1.38),12);
                bez(socket,f(.32,.032,-.036),f(.093,.33,.011),f(-.079,.143,.067),f(-.423,.3,-.104),.032f,edge,.932f);
            }else orb(face,f(-.018,.176,.75),.135f,mouth,10);
            auto lip=[&](float u){return f(.961f-.424f*u*u,-.178f+.046f*u+.125f*sq(u),.621f*u);};
            stroke(face,Paint(0xf1883a,Silk,.41,.21,.153),15,7,lip,[](float u){return .073f*(1-.61f*u);});
            if(!lod){
                line(face,mouth,16,7,[&](float u){return lip(u)+f(.03,-.056,.033*u);},.028f);
                stroke(face,edge,21,9,[](float u){return curve(f(-.48,.674,.661),f(-1.03,.41,1.03),f(-1.02,-.64,.846),f(-.389,-.853,.341),u);},[](float t){return .034f*(.09f+.91f*sinf(t*PI));});
                for(float j:{-.6f,.6f}){
                    bez(face,f(-.43+j*.079,.609,.674),f(-.89,.38,.981),f(-.78-j*.1,-.44,1.03),f(-.22,-.71,.534),.017,edge,.97);
                }
            }
            if(lod<2){
                auto hair=[&](float u){return curve(f(.884,-.207,.249),f(1.44,-.357,.77),f(.62,-.91,2.336),f(-.4,-.626+.21f*sinf(phase+s),2.77),u)+Y*(u*.079f*sinf(phase+u*8));};
                stroke(face,gilt.lit(.73),lod?14:36,7,hair,[](float u){return .031f*(1-.87f*u);});
                F pos=at(face,hair(1));scene.spark(pos,length(vec(face,X))*.134f,butter,.989,4,1,phase+s);
            }
        }
        if(!lod){
            // A saddle of silk follows the dorsal curve.
            auto cloth=[&](float x,float w){
                float angle=(x-.5f)*.293f;
                float y=.316f+(w-.5f)*(.229f-.084f*sq(2*x-1));
                return surface(angle,y)+vec(bone(y),f(0,.028f*cosf(angle*tau),.023f*sinf(angle*tau)));
            };
            Mesh brocade=repo.moving();skin(brocade,42,18,cloth);
            brocade->add(m,Paint(0xa40d18,Silk,.423,.16,.066,v(.76,1.63,1,0)));
            for(float w:{.006f,.992f}){
                line(m,gilt,36,6,[&](float x){return cloth(x,w);},.019f);
                line(m,gilt,18,6,[&](float x){return cloth(w,x);},.019f);
            }
            M g=front*T(.36,.76,0)*RY(PI*.5f)*RX(-.76);
            huadian(g,3.26,1);
        }
    }
    template<typename G> void fin(M tr,G pos,F c,float segments,bool edges=true)const{
        int n=lod==0?38:10,m=lod==0?27:9;
        Mesh sheet=repo.moving();
        skin(sheet,n,m,pos);
        sheet->add(tr,Paint(c,Fin,.337,.132,lod?.37:.203,v(segments,0,0,0)));
        if(lod==0&&edges){
            for(int j=0;j<=segments;j++){
                float u=j/segments;
                stroke(tr,gilt.lit(.387),28,6,[&](float t){return pos(u,t);},[&](float k){return (j==0||j==segments?.021f:.008f)*(1-.57f*k);});
            }
        }
    }
    void appendages()const{
        float t=phase;
        for(float s:{1.f,-1.f}){
            M g=m*bone(.264f)*S(1,1,s);
            auto wing=[&](float x,float w){
                float a=-.77f*x;
                return f(a-2.12f*w*(.39f+x*.41f)-.46f*sq(w),
                          -.353f+.197f*x-.39f*sin(PI*w)+(.27f*sinf(t+1.45*w)+.067f*sinf(14*x+t))*(w+x*w),
                          .61f+.15*x+w*(2.35f-.66f*x+.39f*sinf(PI*x+1.1f))+.072f*w*sinf(4*PI*x));
            };
            fin(g,wing,tone*1.05f,11);
            if(lod<2){
                M b=m*bone(.62f)*S(1,.66,s*.64);
                fin(b,wing,tone*.93f,7,false);
            }
            auto tail=[&](float x,float w){
                float l=(1.28f+2.22f*powf(std::max(x,.0f),.861f)+.147f*sinf(17*x+t))*w;
                float y=s*(.149f*x+l*(.12f+.31f*x)+.46f*sinf(PI*w)*x+.18f*w*sinf(x*8+w*6+t));
                return f(-l,y,.038f*std::cos(x*8)+l*.24f*sinf(t-l*1.715f+1.73f*x)+.09f*sinf(11*x+w*3)*w);
            };
            M last=m*bone(.979f);
            fin(last,tail,mix3(tone,rgb(0xff8755),variant==0?.24f:.06f),14);
            if(lod==0){
                for(int i=0;i<6;i++){
                    float w=.51f+.43f*i/6;
                    F start=tail(w,1);
                    auto streamline=[&](float k){return start+f(-k*(1.33f+i*.31f),s*.21f*k*sinf(phase*.73f+5*k+i*.5f),.511f*k*sinf(phase-3*k+i));};
                    stroke(last,fire(butter,1.27),24,5,streamline,[](float t){return .009f*ss(1,.31,t);});
                }
            }
        }
        if(lod==0){
            auto dorsal=[&](float x,float w){
                float u=.457f+.411f*x;
                F a=surface(0,u);
                float h=(.09f+.66f*std::max(.01f,sinf(PI*x)))*w;
                return a+f(-.794f*w,h*(1+.109f*cosf(22*x)),.103f*sinf(x*14+phase)*h);
            };
            fin(m,dorsal,tone*1.23f,17);
        }
    }
    void draw()const{solid();appendages();}
};
inline void babyShimmer(M tr,float t,float scale,float gain){
    F origin=at(tr);F color=butter;
    for(int k=0;k<13;k++){
        float w=float(k)/13.f;
        F base=f(-1.1f-7.1f*w,.26f*sinf(t*3.47f-w*7),.19f*cosf(t*2.71f+w*6.21f));
        scene.spark(at(tr,base),.389f*scale,color,(1-w)*gain,k%2?0:4,1,4*t+w);
    }
    scene.spark(origin,5*scale,candle,gain*.52,2);
}

