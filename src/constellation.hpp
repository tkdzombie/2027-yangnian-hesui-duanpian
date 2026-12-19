#pragma once
#include "stitch.hpp"
#include "lanternbox.hpp"
namespace cameraObscura {
// Solved once, in film-plane units. They are poses, not animation keys
// for the individual frames. The finished sculpture is a single static mesh.
constexpr Valve settings[3]={
    { .335910f,6.800000f,-.252849f, .103155f, .000000f, .000000f,.963110f},
    {-1.218520f,7.436579f,-.200547f, .005119f, .620028f,-.056055f,.911950f},
    {1.149213f,3.320604f,-.519827f,-.258514f,-.279219f, .437893f,.788000f}
};
const Station vantages[3]={{0,settings[0]},{1,settings[1]},{2,settings[2]}};
constexpr float spacing=.0546f;
struct Place {
    F position;
    int plane;
    float width;
    unsigned seed;
};
struct Crystal {
    vector<Place> print;
    vector<F> beads;
    F bridge,zeroPoint;
    P aperture;
    float closeup= .361f;
    static constexpr int n=224;
    using Count=array<uint8_t,n*n>;
    Crystal(){
        Masks masks;
        Dice rand(2710785);
        // A clear line through the counter of zero. Scan its actual letterpress;
        // different systems may have slightly different font metrics.
        auto& num=masks.maps[2];
        vector<pair<int,int>> series;
        bool on=false;
        for(int i=0;i<num.width;i++){
            bool next=num.ink[num.width*(num.height/2)+i];
            if(next&&!on)series.push_back({i,i});
            else if(next&&on)series.back().second=i;
            on=next;
        }
        int idx=0;
        float rank=90000;
        for(int i=1;i<series.size();i++){
            float u=.5f*(series[i-1].second+series[i].first)-num.width*.5f;
            if(fabsf(u+num.width*.123f)<rank){idx=i;rank=fabsf(u+num.width*.123f);}
        }
        aperture=p(idx?(.5f*(series[idx-1].second+series[idx].first+1)-num.width*.5f)/num.height:-.379f,0);
        zeroPoint=vantages[2].fromFilm(aperture,0);
        // Locate the returning frame on the frontmost layer near the vertical stroke.
        auto valid=[&](F point){
            for(int j=0;j<3;j++)if(masks.maps[j].sample(vantages[j].project(point))<0)return false;
            return true;
        };
        float best=-1.e4f;
        bridge=zero;
        for(int j=0;j<72410;j++){
            P uv=p(.046f*rand.sym(),.149f*rand.sym());
            float z=rand.range(-3.72f,4.433f);
            F at=vantages[0].fromFilm(uv,z);
            float quality=z-14*length(uv);
            if(quality>best&&valid(at)){best=quality;bridge=at;}
        }
        uint8_t density[3][n*n]={};
        struct Site{int k;int a,b;};
        vector<Site> order;
        auto address=[&](P uv,int j){
            auto& cam=vantages[j];
            int x=int(n/2+uv.x*cam.height*cam.scaleX/spacing);
            int y=int(n/2+uv.y*cam.height/spacing);
            return std::clamp(y*n+x,0,n*n-1);
        };
        for(int j=0;j<3;j++){
            for(int y=0;y<n;y++)for(int x=0;x<n;x++){
                auto&cam=vantages[j];
                P uv=p(x+.5f-n/2,y+.5f-n/2)*spacing/p(cam.height*cam.scaleX,cam.height);
                if(masks.maps[j].sample(uv)>=0)order.push_back({j,x,y});
            }
        }
        for(int i=int(order.size())-1;i>0;i--)
            std::swap(order[i],order[int(rand()*(i+1))]);
        // Recover a well-separated position along each missing sightline.
        for(auto q:order){
            int j=q.k,k=(q.k+1)%3,l=(q.k+2)%3;
            if(density[j][q.b*n+q.a]>=1)continue;
            auto& cam=vantages[j];
            P uv=p(q.a+.5f-n/2+rand.sym()*.219f,q.b+.5f-n/2+rand.sym()*.219f)*spacing/p(cam.height*cam.scaleX,cam.height);
            if(masks.maps[j].sample(uv)<0)continue;
            int candidate=-1;
            F where=zero;
            float score=1.e6f;
            float r=rand();
            for(int test=0;test<183;test++){
                float depth=9.6f*(frac(test*.618034f+r)-.5f);
                F point=cam.fromFilm(uv,depth);
                if(masks.maps[k].sample(vantages[k].project(point))<0 ||
                   masks.maps[l].sample(vantages[l].project(point))<0)continue;
                F a=point-bridge;
                if(a.z>-.197f&&length(a.xy)<.336f+.117f*std::max(a.z,0.f))continue;
                int d=0;
                for(int h:{k,l}){
                    int c=address(vantages[h].project(point),h);
                    d+=8*density[h][c]+density[h][c-n]+density[h][c-1]+density[h][c+n]+density[h][c+1];
                }
                float price=d+.007f*length_squared(point)+rand()*.77f;
                if(price<score){
                    score=price;candidate=test;where=point;
                }
                if(!d||price<2.f)break;
            }
            if(candidate<0)continue;
            bool tiny=rand()<.108;
            float w=tiny?rand.range(.065f,.091f):rand.range(.104f,.167f);
            if(j==0&&length(where-bridge)<1.12f)w*=1.31f;
            for(int i=0;i<3;i++){
                int a=address(vantages[i].project(where),i);
                ++density[i][a];
            }
            print.push_back({where,j,w,rand.seed});
        }
        fprintf(stderr,"Sculpture %zu frames, bridge %.3f %.3f %.3f  gate %.4f\n",
            print.size(),bridge.x,bridge.y,bridge.z,aperture.x);
    }
    void construct(Mesh frames,Mesh trim){
        frames->vert.reserve(4*print.size());frames->ind.reserve(6*print.size());
        trim->vert.reserve(16*print.size());trim->ind.reserve(24*print.size());
        int id=0;
        for(auto& card:print){
            F o=card.position;
            int j=card.plane;
            float w=card.width;
            Dice r(card.seed);
            F face=vantages[j].facing;
            F avg=vantages[(j+1)%3].facing+vantages[(j+2)%3].facing;
            F direction=unit(face+avg*.184f+r.ball()*.581f);
            M tr=T(o)*look(direction,vantages[j].up)*RZ(r.sym()*.772f)*S(w);
            int slot=400+int(r()*348);
            if(slot>747)slot=747;
            // Every tile holds one photograph from this very cut.
            grid(frames,1,1,[&](float u,float v0){
                F pt=at(tr,f(u-.5f,(.5f-v0)*.5625f,0));
                return Vertex{pt,direction,v(u,v0,1,slot)};
            });
            for(int edge=0;edge<4;edge++){
                auto p=[&](float u){
                    return edge==0?f(u-.5f,.28125f,0):edge==1?f(.5f,(.5f-u)*.5625f,0):
                           edge==2?f(.5f-u,-.28125f,0):f(-.5f,(u-.5f)*.5625f,0);
                };
                F n=unit(vec(tr,cross(Z,p(1)-p(0))));
                grid(trim,1,1,[&](float u,float k){
                    F pt=at(tr,p(u)*(1+.036f*k)+Z*((k-.5f)*.047f));
                    return Vertex{pt,n,v(u,k,.91f,0)};
                });
            }
            if((id%9)==0)beads.push_back(at(tr,f(-.499f,.269f,0)));
            id++;
        }
        trim->noShadow=frames->noShadow=true;
    }
};
inline Crystal& sculpture(){
    static Crystal work;
    return work;
}
inline const float heroFov=36.27f;
inline float lensAngle(float h,float d){
    return 2.f*atanf(.5f*h/d)/rad;
}
inline void aim(Scene&s,M axis,F eye,float d,float h,P shift,float aperture,float focal=0){
    snowloop::faceCam(s,eye,eye-vec(axis,Z)*d,vec(axis,Y),lensAngle(h,d),aperture,focal>.001f?focal:d);
    s.framing=-2*shift/p(h*(16.f/9.f),h);
}
#include "meridian.hpp"
inline void orbit(Scene&s){
    auto&work= sculpture();
    auto& a=vantages[0];auto& b=vantages[1];auto&c=vantages[2];
    float t=s.t;
    if(t>=238.56f){transit(s);return;}
    if(t<224.963f){
        float q=ss(218.43f,223.34f,t);
        float begin=work.closeup*.5625f*.5f/tanf(.5f*heroFov*rad);
        float end=a.distance-work.bridge.z;
        float slide=ss(220.19f,223.512f,t);
        float w=(.617f*q+.383f*slide);
        float lift=window(218.61f,220.16f,220.19f,222.862f,t);
        float u=sat((t-218)/5.457f);
        float pull=ss(0,1,u)*.77f+ease(u)*.23f+.009f*bell(0,.171,.39,u);
        float d=begin*powf(end/begin,pull);
        F drift=a.right*.262f+a.up*.154f;
        F eye=mix3(work.bridge,Z*work.bridge.z,slide)+Z*d+drift*lift;
        M tr=a.axes3*RY(.129f*lift)*RX(-.127f*lift)*RZ(-.144f*lift);
        float h0=work.closeup*.5625f;
        float wide=7.957f-.32f*ss(223.4f,225.481f,t);
        float h=h0*powf((wide*end/a.distance)/h0,pull);
        aim(s,tr,eye,d,h,a.offset*(slide*end/a.distance),.0084f*lift+.00047f*w,d+work.bridge.z*slide);
        return;
    }
    bool one=t<231.657f;
    const auto& from=one?a:b;
    const auto& to=one?b:c;
    float u=one?sat((t-224.963f)/4.634f):sat((t-231.657f)/4.796f);
    float q=ease(u);
    M ax=simd_matrix4x4(simd_slerp(simd_quaternion(from.axes3),simd_quaternion(to.axes3),q));
    float breathe=sq(sinf(u*PI));
    float d=from.distance-breathe*(one?3.82f:4.237f);
    float stop=8.391f-.33f*ss(229.491f,231.68f,t);
    float fromH=one?7.957f-.32f*ss(223.4f,225.481f,t):stop;
    float toH=one?stop:(5.853f-.242f*ss(236.53,239.16,t));
    float h=lerp_(fromH,toH,q)+breathe*(one?1.178f:2.763f);
    P shift=from.offset+(to.offset-from.offset)*q;
    F eye=vec(ax,Z)*d;
    aim(s,ax,eye,d,h,shift,.00047f+.0047f*breathe);
}
inline void gallery(Scene&s){
    auto&work=sculpture();
    float t=s.t;
    splice::auditorium(s,lerp_(.176f,.147f,passage(t)));
    orbit(s);
    s.focus(zero,9,54);
    float phase=ss(218.096f,219.883f,t);
    float distant=ss(219.11,222.671,t);
    s.u.haze.w=.00063f*distant;
    // At the splice this is the same flat print as the one in the knot.
    // The new lens only starts shading its corners as we pull back.
    s.u.glow=v(.106f*phase,1.721f*phase,.009f*phase,0);
    s.u.emulsion.x=1-phase;
    s.u.emulsion.z=phase;
    s.u.emulsion.w=distant;
    s.u.theater.y=phase;
    s.u.grade.w=1-.028f*phase;
    s.u.mood.y=1;
    s.u.key.xyz*=.642f;s.u.bounce.xyz*=.583f;
    if(t>=clearedZero){
        // The last brass frame is now behind the camera.
        eyeOfClock(s);
        return;
    }
    static Mesh slides=repo.get(),frames=repo.get();
    if(slides->ind.empty())work.construct(slides,frames);
    slides->add(I,splice::print(-1,1.22f,.107f,.041f));
    frames->add(I,Paint(0xed994e,Ore,.32,.677,.329));
    M front=T(work.bridge)*vantages[0].axes3;
    splice::still(front,300,work.closeup,1+.32f*phase,0,0);
    M card=front*S(work.closeup);
    box(card,f(0,0,-.028),f(1.137f,.689f,.047f),splice::polish);
    box(card,f(0,0,-.0146),f(1.081f,.632f,.017f),splice::dark);
    for(float h:{-.309f,.309f})for(int j=0;j<24;j++)
        box(card,f((j-11.5f)*.043f,h,.004f),f(.026,.022,.004),splice::lightBrass);
    for(int i=0;i<work.beads.size();i++){
        F p=work.beads[i];
        float amp=powf(.5f+.5f*sinf(t*3.02f+i*6.36f+dot(p,f(1,4,-2))*.861f),6.f)*phase;
        float radius=i%7?.011f:.063f;
        s.spark(p,radius,butter,1.36f*amp,i%7?0:4,1,.624f);
        if(i%7==0)s.spark(p,.241f,candle,amp*.294f,2);
    }
    splice::motes(s,zero,34.7f,phase*.621f*ss(241.497,239.446,t),5781,819);
    meridians(s,distant);
    eyeOfClock(s);
}
}

