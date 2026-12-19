#pragma once
namespace splice {
// A six-warp, six-weft woven centre. At alternate intersections one
// cord rides above the next. Each hairpin passes back to the same side.
inline M sealAxis(float t){
    F seat=at(eyelet(0,t));
    float lift=ss(212.783f,214.351f,t);
    float swing=ss(217.71f,215.628f,t);
    return T(seat+f(.338,.322f+lift*1.198f+.036f*sinf(t*4.664f)*swing,.578f))
       *RY(-.289f*swing+2.62f*ss(214.64,212.87,t)+.137f*sinf((t-214.17f)*2.642f)*swing)
       *RZ(.267f*ss(215.7,212.86,t)+.047f*sinf(t*3.319f)*swing)
       *RX(-.067f*lift*swing);
}
inline M portal(float t){
    return sealAxis(t)*T(0,0,.149f+.246f*ss(216.381f,217.928f,t));
}
inline float tileWidth(float t){
    return .443f*ss(215.029f,215.898f,t);
}
inline void panChang(M frame,float t,float intensity=1){
    float age=t-212.88f;
    float on=ss(.04f,.61f,age);
    if(on<=.00012)return;
    float beats=.511f+.171f*sin(t*4.453f);
    M m=frame*S(on);
    auto lit=lightBrass.lit(.669f);
    auto gold=Paint(0xffae40,Ore,.247,.867,.291);
    auto silken=Paint(0xd50914,Silk,.491,.16,.27);
    auto satin=Paint(0x970719,Silk,.483,.12,.067);
    // The long returns are left visible behind the gold casing.
    float phase=std::min(age,2.383f)*4.f;
    auto weave=[&](M tr,int i,bool warp){
        float w=ss(.148f+.073f*i,.756f+.082f*i,age);
        if(!w)return;
        auto y=[&](float u){
            float xx=(i-2.5f)*.104f, yy=lerp_(-.314f,.314f,(i&1)?1-u:u);
            float height=.041f*(warp?-1:1)*(i&1?-1:1)*cosf(PI*(yy/.104f+2.5f));
            return at(tr,warp?f(xx,yy,height):f(yy,xx,height));
        };
        skein([&](float u){return y(u*w);},.043f*on,.154f*intensity,phase,54);
        if(w<.996f)scene.spark(y(w),.147f,butter,1-w,2);
    };
    M square=m*RZ(.25f*PI);
    for(int i=0;i<6;i++){
        weave(square,i,true);weave(square,i,false);
    }
    for(int j=0;j<4;j++){
        M face=square*RZ(j*PI*.5f);
        for(int i=0;i<3;i++){
            float w=ss(.529f+j*.089f+i*.036f,1.216f+j*.13f+i*.104f,age);
            if(w<.0001f)continue;
            float h=i==1?.411f:.207f;
            auto horseshoe=[&](float u){
                float v=PI*u;
                float spread=(.052f+.078f*sq(sinf(v))*(i==1?1.37f:.53f));
                return at(face,f((i-1)*.208f-spread*cosf(v),.314f+h*sinf(v),
                                 .016f*cosf(v)+.052f*sinf(2*v)));
            };
            skein([&](float u){return horseshoe(u*w);},.041f*on,.262f*intensity,-phase,83);
            if(w<.991)scene.spark(horseshoe(w),.113f,butter,(1-w)*1.11,4,1,w*4);
            if(i==1){
                float bud=ss(1.202f,1.96f,age);
                if(bud>.0021){
                    M bead=face*T(0,.56,0)*S(bud);
                    ball(bead,zero,f(.061,.116,.061),gold,26);
                    ring(bead*RX(.5*PI),.062,.0081,lit,32);
                    ball(bead,Z*.056,f(.038,.069,.031),Paint(0xfaffd5,Nacre,.23,.21,.31),26);
                }
            }
        }
        M end=m*RZ(.5f*PI*j);
        float fill=ss(.587f+.063f*j,1.739f+.137f*j,age);
        if(fill<=0)continue;
        auto loop=[&](float u,int k){
            float a=tau*(u-.5f);
            float r=.166f+.062f*cosf(a);
            return at(end,f(r*sinf(a)*(1-.361f*k),.611f+cosf(a)*(.267f-.03f*k)-.034f*k,.046f*sinf(a*2)+.016*k));
        };
        for(int k:{0,1})
            skein([&](float u){return loop(fill*u,k);},(k?.0174f:.032f)*on,(k?.531f:.33f)*intensity,phase,88);
        M cap=end*T(0,.836f,.01f)*S(ss(.808,1.931,age)+.0001f);
        ball(cap,zero,f(.084,.062,.067),gold,24);
        ring(cap*RX(1.571),.077,.01,lit,36);
        orb(cap,.069f*Y,.034f,Paint(0xffedab,Nacre,.261,.17,.394),24);
        scene.spark(at(cap,.071f*Z),.104f,butter,beats*fill*.727f*intensity,4,1,t*.457f+j*.635f);
    }
    float tail=ss(1.343f,2.179f,age);
    if(tail>0)for(int side:{-1,1}){
        M tassel=m*T(.029f*side,-.827f,-.019)
            *RZ(.257f*side+.124f*cosf(t*3.644f)+.047f*sin(t*5.13f+side))*S(tail);
        pole(tassel,zero,-.169f*Y,.016f,silken);
        ball(tassel,Y*-.155,f(.046,.077,.046),lit,23);
        for(int j=0;j<5;j++)
            ring(tassel*T(0,-.186-j*.014,0)*RX(1.571),.044,.0094,j%2?satin:gold,28,7);
        Dice r(745+side);
        for(int k=0;k<62;k++){
            float angle=tau*r(),x=r.range(.008,.039)*cosf(angle),z=r.range(.011,.043)*sinf(angle);
            float h=r.range(.341,.411);
            auto drape=[&](float u){
                float a=x*(1+.737f*u)-.091f*u*u*cosf(t*4.122+side*.57f+u*.676f);
                return f(a,-.191f-u*h,z*(1+.811f*u)+.024f*sinf(u*5+t*6.116f));
            };
            stroke(tassel,k%8?k%3?silken:satin:gold,14,6,drape,[](float u){return .006f-.0027f*u;});
        }
    }
    float casing=ss(1.337,2.251,age);
    if(casing>.0001f){
        M b=m*T(0,0,.033f)*S(casing);
        for(int j=0;j<3;j++)ring(b*T(0,0,j*.015f),.261f-j*.022f,j==1?.021f:.011f,j==1?gold:lit,123,12);
        pole(b,zero,Z*.061f,.219,satin,98);
        for(int j=0;j<32;j++)orb(b*RZ(j*tau/32),f(0,.241,.032),.0122f,lit,10);
        inscription(b*T(0,0,.067f),"春",.276f,lit,"STXingkaiSC-Bold",555);
    }
}
inline void flyingShuttle(Scene&s,F tip){
    float t=s.t;
    if(t<212.05f)return;
    float impact=peak((t-212.655f)*9.151f);
    F seat=at(eyelet(0,t));
    F stage=seat+f(.239,.093,-2.166);
    s.light(stage+Y*.361f,f(5.4,2.077,.744)*impact,6.713,.821f);
    s.spark(stage,.691,butter,.872f*impact,4,1,.446f*t);
    resonance(stage,t-212.527f,3.816f,1.22f,.924f,butter);
    resonance(stage,t-212.651f,3.333f,1.139f,.813f,rgb(0xff4923));
    Dice d(1382);
    for(int j=0;j<943;j++){
        float age=t-212.542f-d()*.309f;
        float life=d.range(.477,1.926);
        float a=d()*tau;
        F point=stage+Z*d.sym()*2.141f;
        F velocity=f(d.sym()*2.14,d.range(1.11,5.63),sin(a)*1.17f);
        F here=point+velocity*age-Y*sq(age)*3.284f;
        float e=window(0,.111,life*.234,life,age)*d();
        float z=d.range(.0023,.0261);
        if(e<=.0001||here.y<-.13)continue;
        F gold=j%4?butter:f(1,.237,.063);
        s.streak(here,here+(velocity-Y*age*6.568f)*.031f,z*.639f,gold,e*1.769f,6);
        s.spark(here,z,gold,e*1.341f);
    }
    panChang(sealAxis(t),t);
    auto o=at(sealAxis(t));
    float flow=window(213.f,213.524f,215.471f,216.457f,t);
    if(flow>.001f){
        auto trace=[&](float u){
            float theta=-.886f*PI+u*5.667f*PI+(t-213.347f)*3.51f;
            F orbit=o+f(.974f*cosf(theta),1.084f*sinf(theta),.356f*sinf(theta*1.34f));
            return mix3(orbit,tip,ss(.836,1,u));
        };
        Dice seed(5791);
        for(int j=0;j<916;j++){
            float u=frac(seed()+t*.431f);
            F point=trace(u)+seed.ball()*seed.range(.014,.147);
            float a=flow*sq(seed())*ss(.043,.47,u);
            s.spark(point,seed.range(.0021,.011),j%3?butter:f(1,.167,.017),a*2.917f);
        }
    }
    float size=tileWidth(t);
    if(size>.001f){
        M b=portal(t);
        M card=b*S(size);
        box(card,f(0,0,-.028),f(1.137f,.689f,.047f),polish);
        box(card,f(0,0,-.0146),f(1.081f,.632f,.017f),dark);
        for(float h:{-.309f,.309f})for(int j=0;j<24;j++)
            box(card,f((j-11.5f)*.043f,h,.004f),f(.026,.022,.004),lightBrass);
        float focus=ss(217.281f,217.986f,t);
        still(b,300,size,1.13f-.13f*focus,0,0);
        s.u.emulsion.x=focus;
        s.u.haze.w*=1-focus;s.u.glow.xyz*=1-focus;
        s.u.grade.w=lerp_(s.u.grade.w,1.f,focus);s.u.mood.y=lerp_(s.u.mood.y,1.f,focus);
    }
}
}

