#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <CoreGraphics/CoreGraphics.h>
#import <ImageIO/ImageIO.h>
#import <CoreText/CoreText.h>
#include "core.hpp"


using namespace std::chrono;
using Tex=id<MTLTexture>;
using Buf=id<MTLBuffer>;
using PSO=id<MTLRenderPipelineState>;
using CSO=id<MTLComputePipelineState>;
using Cmd=id<MTLCommandBuffer>;
using Draw=id<MTLRenderCommandEncoder>;
using Step=id<MTLComputeCommandEncoder>;
double now(){return duration<double>(steady_clock::now().time_since_epoch()).count();}
static NSString *ns(const string& s){return [NSString stringWithUTF8String:s.c_str()];}
static string utf(NSString *s){return string(s.UTF8String?:"unknown");}
static void checkerr(NSError *e){if(e)throw std::runtime_error(utf(e.localizedDescription));}
#include "calligraphy.hpp"
#include "blocking.hpp"
#define CHUNLING_BLOCKING 1

struct MicrophoneMarker{F point;float radius,amount;};
MicrophoneMarker active[blocking::tracks];
static void acousticMark(int id,F p,float radius,float amount){
    if(id>=0&&id<blocking::tracks&&amount>active[id].amount)active[id]={p,radius,amount};
}
#include "director.hpp"
static_assert(std::size(displays)<=blocking::tracks-31);
blocking::Pose observe(float tick){
    for(auto&slot:active)slot={};
    scene.reset(tick);words.clear();
    direct(scene,tick);
    scene.camera(3840,2160,4608,0,0,p(0,0),p(0,0));
    const auto& u=scene.u;
    if(tick>=266.7f&&tick<273.13f)acousticMark(16,outbreak::mount(tick).origin,6.1,1);
    if(tick>=174.f&&tick<181.51f)acousticMark(17,at(splice::drop(tick)),.096,1);
    if(tick>=218.f&&tick<240.2f){
        using namespace cameraObscura;
        acousticMark(18,dialSeat(),.171f,1);
        static auto prints=[](){
            array<MicrophoneMarker,12> result={};
            auto& art=sculpture();
            Mesh cards=repo.get(), trim=repo.get();
            art.construct(cards,trim);
            for(int j=0;j<12;j++){
                float best=-1.e6;
                for(size_t i=0;i<art.print.size();i++){
                    const auto& point=art.print[i];
                    int id=int(cards->vert[i*4].attr.w+.5f)-400;
                    if(id!=blocking::memory[j])continue;
                    // Select a real instance near the outermost stroke.
                    float score=dot(vantages[j/4].right,point.position)*(j%2?1.f:-1.f);
                    if(score>best){result[j]={point.position,point.width,1};best=score;}
                }
                if(result[j].amount==0)throw std::runtime_error("missing sound-bearing print");
            }
            return result;
        }();
        for(int i=0;i<12;i++)acousticMark(19+i,prints[i].point,prints[i].radius,1);
    }
    if(tick>=251.9f&&tick<280.f){
        int i=0;
        for(auto shot:displays){
            if(skyClearance(shot))acousticMark(31+i,f(shot.x,shot.y,shot.z),shot.r,1);
            ++i;
        }
    }
    blocking::Pose result;
    for(int j=0;j<blocking::tracks;j++){
        const MicrophoneMarker&m=active[j];if(!m.amount)continue;
        F from=m.point-u.eye.xyz;
        float d=std::max(.0001f,length(from));
        float x=dot(from,u.right.xyz),y=dot(from,u.up.xyz),z=dot(from,u.dir.xyz);
        float fH=std::max(.005f,u.up.w),fW=fH*(16.f/9);
        // Off-axis framing is part of the shot. Coordinates use half
        // screen-width/height at the focus plane, with depth kept intact.
        result.sound[j]={x/fW+z*scene.framing.x,y/fH+z*scene.framing.y,z,
                        m.radius/(d*fH),m.amount};
    }
    return result;
}
int main(int argc,char**argv){
  @autoreleasepool{
    const char* name=argc>1?argv[1]:"build/blocking.bin";
    FILE*f=fopen(name,"wb");if(!f)return 2;
    double begin=now();
    int a=0,b=blocking::total;
    if(argc>3){a=atoi(argv[2]);b=atoi(argv[3]);}
    for(int i=a;i<b;i++)@autoreleasepool{
        auto pose=observe((i+.5f)/blocking::fps);
        if(fwrite(&pose,sizeof(pose),1,f)!=1){perror(name);return 2;}
        if((i+1)%900==0||i==b-1)fprintf(stderr,"Blocking %d/%d positions, %.1fs\n",i+1,b,now()-begin);
    }
    return fclose(f)!=0;
  }
}
