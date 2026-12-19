#pragma once
#include "upright.hpp"
// The lobby stills use a separate stage. A rotating strip of exposed
// negatives is bent along a spatial curve, with the hero clear of its rim.
namespace lobby {
struct Frame {
    bool tall;
    float ratio;
    float depth=18.f;
    float t=16.f;
    Frame(bool vertical):tall(vertical),ratio(vertical?2.f/3:16.f/9){}
    float span(float z)const {return 10*(1-z/depth);}
    F point(float u,float w,float z=0)const{
        float h=span(z);
        return f((u-.5f)*h*ratio,(.5f-w)*h,z);
    }
    void dial(Scene&s){
        float x=tall?.533f:.727f;
        float y=tall?.596f:.449f;
        float R=tall?.319f:.468f;
        float z=-2.19f;
        float r=span(z)*R;
        F source=point(x,y,z);
        M base=T(source)*RY(-.236)*RX(.059)*S(r);
        auto gold=Paint(0xffb845,Ore,.278,.73,.413);
        auto baseGold=Paint(0xb5662f,Ore,.317,.833,.131);
        auto lacquer=Paint(0x780815,Silk,.573,.17,.142);
        auto ink=Paint(0x0a1923,Ore,.377,.489,.046);
        auto moon=Paint(white,Votive,.53,.111,1);
        auto lamp=Paint(f(1,.657,.328),Fire,.53,.111,4.726);
        splice::wheel(base,1.041f,.041f,128,12,1);
        pole(base,.036f*Z,.091f*Z,.957f,ink,246);
        pole(base,.087f*Z,.099f*Z,.834f,lacquer,239);
        for(float k:{.936f,.911f,.843f,.779f,.736f,.721f,.698f,.671f})
            ring(base*T(0,0,.108),k,k==.721f?.016f:.006f,k==.671f?lamp:k<.736f?gold:baseGold,283,9);
        auto lunar=repo.moving();
        grid(lunar,262,27,[](float u,float t){
            F q=f(cosf(tau*u),sinf(tau*u),0)*t;
            return Vertex{.673f*q+Z*.111f,Z,v(q.x,q.y,1,0)};
        });
        lunar->add(base,moon);
        for(int j=0;j<120;j++){
            M spoke=base*RZ(tau*j/120.f);
            bool major=(j%10)==0;
            float arm=major?.067f:.019f;
            box(spoke,f(0,.911f-arm*.51f,.111),f(major?.0081:.0041,arm,.0091),gold);
            if((j%5)==0){
                M star=spoke*T(0,.801f,.123)*RZ(.784);
                box(star,zero,f(.014,.014,.006),gold);
                if(major){
                    paperFlower()->add(spoke*T(0,.799,.124)*S(.042),gold);
                    orb(spoke,f(0,.802,.131),.0071,lamp,12);
                }
            }
            if(j%10==1){
                F v=at(spoke,f(0,.937,.111));
                s.spark(v,r*.017,butter,1.37f,4,1,j);
                s.spark(v,r*.083,butter,.371f,2);
            }
            if(j%4==2){
                M mark=spoke*T(0,.753,.116)*S(.011);
                box(mark*RZ(.785),zero,f(1,1,.41),gold);
            }
        }
        // A second, lighter wheel rises into the trim at each side.
        splice::wheel(T(point(tall?1.01f:1.041f,tall?.831f:.771f,-7.8))*RY(-.437)*RX(.163),
                      tall?3.474f:5.98f,.116,93,8,2);
        splice::wheel(T(point(tall?-.142f:.144f,tall?.681f:1.068f,-12.51))*RY(.333)*RX(.43),
                      tall?3.793f:6.261f,.383,81,8,1);
        splice::wheel(T(point(tall?.911f:.971f,tall?.463f:.081f,-11.569))*RY(-.411)*RX(-.21),
                      tall?1.813f:3.326f,.576,63,7,1);
    }
    void negative(Scene&s,int layer){
        // Unit distance in the image plane occupies one frame and its two
        // perforated strips. Foreground and returning coils have different stock.
        Mesh slides=repo.moving(),film=repo.moving();
        float cell=layer?(tall?.167f:.089f):(tall?.347f:.197f);
        float center=layer?.49f:(tall?.533f:.472f);
        auto atU=[&](float a){
            float u=center+cell*a/splice::pitch;
            float y,z;
            if(!layer){
                y=tall?.866f-.079f*cosf(u*4.477f+.71f)-.097f*u:
                       .918f-.131f*u+.061f*sinf(2.77f+5.317f*u)+.028f*sinf(11.75f*u-.31f);
                z=tall?3+2.93f*sinf(2.984f*u+.311f):3.217f+2.436f*sinf(u*4.337f+1.497f);
            }else{
                y=tall?.727f+.137f*sin(4.169f*u-.82f):.767f+.124f*cos(3.37f*u-.57f);
                z=-6.31f+7.476f*sinf(5.83f*u-.026f);
            }
            return point(u,y,z);
        };
        auto twist=[&](float a){
            float u=center+cell*a/splice::pitch;
            float z=atU(a).z;
            float size=span(z)*ratio*cell/splice::pitch;
            F x=unit(atU(a+.002f)-atU(a-.002f));
            F y=unit(cross(Z,x));
            float angle=layer?.317f+.751f*sinf(u*6.36f):
                tall?-.339f+.381f*sinf(u*5.83f):-.371f+.671f*cosf(5.378f*u+2.386f);
            return axes(x,y,cross(x,y),atU(a))*RX(angle)*S(size);
        };
        int pics[]={107,157,300,77,134,272,230,75,300,148,110,65,124,303,275,103,143,300,158,65,128,273,43,230,88};
        int picks[]={104,123,150,75,109,300,42,229,146,261,300,65,117,42,130,156,74,301,109,243,75,220,300,74,117};
        int draw=tall?5:8;
        for(int j=-draw;j<=draw;j++){
            int id=layer?picks[j+10]:(tall?pics[j+10]:pics[j+9]);
            if(!layer&&j==-1)id=300;
            if(!layer&&j==0)id=157;
            if(!layer&&j==1)id=619;
            if(!layer&&j==-2&&!tall)id=65;
            if(!layer&&j==2&&!tall)id=43;
            splice::expose(slides,film,67,6,id,twist,[](float,float){return 0.f;},false,splice::pitch*j);
        }
        slides->add(I,splice::print(-1,layer?.631f:.957f,layer?.471f:.076f,.121f));
        film->add(I,splice::backing(layer?.667f:1.141f,rgb(0x2a1b19)));
    }
    void wind(const Anchors& a){
        F knot=gift::missing(a);
        for(int j=0;j<2;j++){
            Mesh m=repo.moving();
            float h=span(knot.z);
            auto flap=[&](float x,float u){
                float stripe=x*2-1;
                float g=u-.037f*(1-fabsf(stripe))*ss(.847f,1,u);
                float dist=(j?.834f:1.f)*g;
                F mid=curve(knot,knot+f(.247,.124,.012)*h,
                     point(tall?.786f:.957f,tall?.683f:.393f,.841f),
                     point(tall?1.07f:1.06f,tall?.414f:.112f,1.527f),dist);
                float w=.0253f*(tall?.803f:1.136f)*(.617f+.437f*u)*h;
                float t0=u*8.73f+j*1.57f;
                mid.y+=(-.051f*j*u+.024f*sinf(t0+.927f))*u*h;
                return mid+w*(stripe*f(.447f*cosf(t0),.791f+.167f*sinf(t0),.453f*sinf(t0))+.117f*Z*stripe*stripe);
            };
            skin(m,17,93,flap);
            m->add(I,Paint(0xe2101a,Silk,.477,.173,.137,v(.19,1.17,1,0)));
            for(float seam:{.023f,.967f})line(I,foil.lit(.44),131,7,[&](float u){return flap(seam,u);},.006f);
        }
    }
    void shine(Scene&s,F tip){
        guide(T(tip)*RY(.371)*RZ(-.411),tall?.249f:.361f,.913,.28);
        s.light(tip,f(2.81,1.351,.281),3.67,.53);
        auto trace=[&](float tt){
            float u=sat(t-tt);
            if(u<.57f)return curve(tip,point(tall?.38:.527,tall?.813:.728,1.137),
                 point(tall?.991:.934,tall?.823:.772,.774f),
                 point(tall?.853:.881,tall?.817:.782,5.411),u/.57f);
            return curve(point(tall?.853:.881,tall?.817:.782,5.411),
                 point(tall?.796:.766,tall?.84:.914,5.61),
                 point(tall?-.36:.21,tall?.72:.65,6.192),
                 point(tall?-.093:-.079,tall?1.24:.72,3.57),(u-.57f)/.43f);
        };
        goldenTrail(trace,t,1,tall?.126f:.177f,.847f,.971f,true,butter,2972,631);
        Dice r(7161);
        for(int i=0;i<4687;i++){
            float z=r.range(-4.1,7.7),w=r.range(-.1,1.1),u=r.range(-.12,1.12);
            if(tall?(w<.276&&u>.14&&u<.861):(w<.678&&u>.085&&u<.453))continue;
            float size=r.range(.0004,.0031)*span(z);
            F pos=point(u,w,z);
            float alpha=sq(r())*ss(.0,.526,w)*.71f;
            s.spark(pos,size,butter,alpha,i%31?0:4,1,4*r());
        }
    }
    void hero(Scene&s){
        float z=2.333f;
        float sz=tall?.19f:.281f;
        F root=point(tall?.577:.742,tall?.787:.744,z);
        Performance m;
        m.root=T(root)*RY(tall?-.63f:-.714f)*RZ(.104)*RX(-.061f)*S(span(z)*sz);
        m.time=6.823f;m.yaw=.143;m.tilt=.119;m.pitch=.16;
        m.lookX=-.613;m.lookY=.331;m.wind=1.1;m.run=.652;m.cycle=.633;
        m.joy=.937;m.wonder=.337;m.soar=.772;m.step=.716;
        m.toe[0]=f(-.061f,.274f,.137f);m.toe[1]=f(.041f,.019f,.083f);
        m.toe[2]=f(-.041f,.027,-.114f);m.toe[3]=f(.017,.182f,-.134f);
        m.toeRoll[0]=.529f;m.toeRoll[1]=-.241f;m.toeRoll[2]=.541f;m.toeRoll[3]=.214f;
        m.chime=-.713;m.luster=.875;m.ear=.29;
        auto a=lamb(m);
        F forehead=at(a.head);
        s.light(forehead+f(-2.67,2.56,2.81),f(2.669,1.577,.726),6.81,1.33);
        s.light(root+f(.27,.07,3.4),f(.227,.296,.624),6.913,1.381);
        wind(a);
    }

    void legend(Scene&s){
        if(tall){
            writeText("春铃",.487,.119,.147f,1,0,"STXingkaiSC-Bold",-.021f,1,-.077f);
            seal("未",.736f,.149f,.024f,1);
            writeText("2027  ·  丁未羊年",.5,.215,.025f,1,1,"STSongti-SC-Bold",.137f);
        }else{
            writeText("春铃",.24,.284,.298f,1,0,"STXingkaiSC-Bold",-.011f,1,-.076f);
            seal("未",.405,.351,.049f,1);
            yearMark(.24,.493,.063f,1);
            writeText("丁  未  羊  年",.241,.582,.039f,1,1,"STSongti-SC-Bold",.114f);
        }
    }
    void paint(Scene&s){
        s.t=t;
        splice::auditorium(s,.876f);
        s.u.light=v(unit(f(-.642,.783,.543)),1);
        s.u.key=v(f(1.324,.754,.536),0);
        s.u.rimDir=v(unit(f(.433,.491,-.783)),0);
        s.u.rim=v(f(2.74,1.641,.673),0);
        s.u.bounce=v(f(.299,.146,.128),0);
        s.u.haze=v(rgb(0x161633),.0093f);
        s.u.glow=v(.181,1.46,.016,.021);
        s.u.theater.y=.586f;
        s.u.grade.w=.767f;
        s.u.mood.y=1.061;
        s.cam.set(Z*depth,zero,2*atanf(5.f/depth)/rad,.0043f,depth-3.121f);
        s.focus(point(tall?.51:.676,.551,1.19f),8.117f,34);
        dial(s);negative(s,0);negative(s,1);
        for(int j=0;j<(tall?2:3);j++){
            float x=tall?(j?.928f:.079f):(.031f+j*.054f);
            float y=tall?(j?.093f:.161f):(.141f-.066f*j);
            float d=tall?.044f:(.061f-j*.014f);
            float z=j?-3.267f:-.726f;
            float radius=span(z)*d;
            M a=T(point(x,y,z))*RZ(.113f*(j%2?1:-1));
            pole(a,Y*radius,Y*5,radius*.042,foil,9);
            lantern(a*S(radius),.873f,0,.98f,j%2);
        }
        for(int j=0;j<3;j++){
            float u=tall?(j?.937f:.053f):(j?.31f:.091f);
            float v=tall?(j?.374f:.471f):(j?.69f:.637f);
            if(j==2){u=tall?.613f:.434f;v=tall?.419f:.078f;}
            F c=point(u,v,-11.16);
            float r=span(c.z)*(tall?.097f:.11f);
            openShell(s,Burst{t-(j==1?1.69f:1.211f),c.x,c.y,c.z,r,j==0?2:0,j?Plum:Willow},26+j);
        }
        hero(s);
        F tip=point(tall?.148:.412,tall?.498:.466,4.63);
        shine(s,tip);
        legend(s);
    }
};
}

