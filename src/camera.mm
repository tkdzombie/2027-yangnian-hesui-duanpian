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
#include "oneSheet.hpp"
struct Packet { Buf a,b,inst; size_t vo,io,offset; unsigned n,count;bool casts; };
struct Geometry { Buf a,b; };
static void save(const string& name,int w,int h,const void *bytes,double quality=.96){
    CGColorSpaceRef srgb=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    CGDataProviderRef provider=CGDataProviderCreateWithData(nullptr,bytes,w*h*4,nullptr);
    CGImageRef cg=CGImageCreate(w,h,8,32,w*4,srgb,kCGImageAlphaNoneSkipLast,provider,NULL,false,kCGRenderingIntentDefault);
    NSURL *url=[NSURL fileURLWithPath:ns(name)];
    CGImageDestinationRef exportImage=CGImageDestinationCreateWithURL((__bridge CFURLRef)url,([url.pathExtension isEqualToString:@"png"]?CFSTR("public.png"):CFSTR("public.jpeg")),1,NULL);
    NSDictionary *opt=@{(__bridge NSString *)kCGImageDestinationLossyCompressionQuality:@(quality)};
    CGImageDestinationAddImage(exportImage,cg,(__bridge CFDictionaryRef)opt);
    if(!CGImageDestinationFinalize(exportImage))throw std::runtime_error("image file write failed "+name);
    CFRelease(exportImage);CGImageRelease(cg);CGDataProviderRelease(provider);CGColorSpaceRelease(srgb);
}
#include "exhibit.hpp"
struct Engine {
    Calligrapher type;
    id<MTLDevice> device;
    id<MTLLibrary> lib;
    id<MTLCommandQueue> queue;
    vector<Geometry> geometry;
    vector<Packet> calls;
    PSO psShadow,psMain,psFX;
    CSO csLight,csLens,csAcc,csUp,csDown,csFinish,csPhoto,csYuv,csVol,csMist,csWater;
    id<MTLDepthStencilState> testSun,testGeom,testDust;
    Tex mat,norm,param,depth,shade,blurred,acc,image,grain,perlin,vol,distT,mirror;
    Tex maps[2],filmstock,framescan,positive;
    static constexpr int levels=7;
    Tex py[levels],larger[levels];
    // Three copies of mutable GPU inputs. The same ordered command queue owns
    // the render targets, including the running, per-pixel floating-point sum.
    struct Flight { Buf memory,view,reflection; Cmd cmd=nil; };
    static constexpr int depthInFlight=3;
    Flight flight[depthInFlight];
    Buf arena,pixels,uniforms,inverseView;size_t used=0;int W,H,SW;
    void settle(Flight &f){
        Cmd cmd=f.cmd;if(!cmd)return;
        [cmd waitUntilCompleted];
        if(cmd.status!=MTLCommandBufferStatusCompleted){
            checkerr(cmd.error);throw std::runtime_error("an incomplete Metal command buffer");
        }
        gpuStart=std::min(gpuStart,cmd.GPUStartTime);
        gpuEnd=std::max(gpuEnd,cmd.GPUEndTime);
        f.cmd=nil;
    }
    uint64_t triangles,objects;
    double gpuStart=0,gpuEnd=0;
    Tex make(int w,int h,MTLPixelFormat type=MTLPixelFormatRGBA16Float,bool render=false,bool depthTex=false){
        auto a=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:type width:w height:h mipmapped:NO];
        a.storageMode=MTLStorageModePrivate;
        a.usage=MTLTextureUsageShaderRead|(depthTex?0:MTLTextureUsageShaderWrite)|(render?MTLTextureUsageRenderTarget:0);
        Tex t=[device newTextureWithDescriptor:a];if(!t)throw std::runtime_error("texture");return t;
    }
    Buf buffer(const void *src,size_t bytes){
        auto b=src?[device newBufferWithBytes:src length:bytes options:MTLResourceStorageModeShared]:[device newBufferWithLength:bytes options:MTLResourceStorageModeShared];
        if(!b)throw std::runtime_error("buffer");return b;
    }
    size_t append(const void *src,size_t bytes){
        size_t start=used;used+=((bytes+255)/256)*256;
        if(used>arena.length)throw std::runtime_error("dynamic data exceeds limit");
        memcpy((char*)arena.contents+start,src,bytes);return start;
    }
    CSO kernel(NSString *name){
        NSError *e=nil;auto fn=[lib newFunctionWithName:name];
        if(!fn)throw std::runtime_error(utf(name));
        auto ps=[device newComputePipelineStateWithFunction:fn error:&e];checkerr(e);return ps;
    }
    PSO pipe(NSString *vert,NSString *frag,int count,bool blend){
        NSError *e=nil;auto desc=[MTLRenderPipelineDescriptor new];desc.vertexFunction=[lib newFunctionWithName:vert];
        if(frag)desc.fragmentFunction=[lib newFunctionWithName:frag];
        for(int i=0;i<count;i++){
            auto a=desc.colorAttachments[i];a.pixelFormat=MTLPixelFormatRGBA16Float;
            if(blend){a.blendingEnabled=YES;a.sourceRGBBlendFactor=MTLBlendFactorOne;a.destinationRGBBlendFactor=MTLBlendFactorOneMinusSourceAlpha;a.sourceAlphaBlendFactor=MTLBlendFactorOne;a.destinationAlphaBlendFactor=MTLBlendFactorOneMinusSourceAlpha;}
        }
        desc.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
        auto ps=[device newRenderPipelineStateWithDescriptor:desc error:&e];checkerr(e);return ps;
    }
    id<MTLDepthStencilState> tester(bool less,bool write){
        auto d=[MTLDepthStencilDescriptor new];d.depthCompareFunction=less?MTLCompareFunctionLess:MTLCompareFunctionGreaterEqual;d.depthWriteEnabled=write;
        return [device newDepthStencilStateWithDescriptor:d];
    }
    Tex emulsion(const char *path,int width,int height,int slices,bool active){
        if(!active)width=height=slices=1;
        auto td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:width height:height mipmapped:YES];
        td.textureType=MTLTextureType2DArray;td.arrayLength=slices;
        td.storageMode=MTLStorageModeShared;td.usage=MTLTextureUsageShaderRead;
        Tex result=[device newTextureWithDescriptor:td];if(!result)throw std::runtime_error("plate texture allocation");
        FILE *in=active?fopen(path,"rb"):nullptr;
        if(active&&!in)throw std::runtime_error(string("Run bash src/run.sh stock to expose ")+path);
        vector<uint8_t> frame(width*height*4);
        for(int j=0;j<slices;j++){
            if(in && fread(frame.data(),1,frame.size(),in)!=frame.size())throw std::runtime_error("truncated negative");
            [result replaceRegion:MTLRegionMake2D(0,0,width,height) mipmapLevel:0 slice:j withBytes:frame.data() bytesPerRow:width*4 bytesPerImage:frame.size()];
        }
        if(in)fclose(in);
        if(active){
            auto b=[queue commandBuffer];auto op=[b blitCommandEncoder];
            [op generateMipmapsForTexture:result];[op endEncoding];[b commit];
        }
        return result;
    }
    Engine(int w,int h,int sw,bool loadMovie=false,bool loadPositive=false):W(w),H(h),SW(sw){
        device=MTLCreateSystemDefaultDevice();
        if(!device)throw std::runtime_error("Metal GPU unavailable");
        queue=[device newCommandQueue];
        filmstock=emulsion("build/memory.rgba",archive::width,archive::height,archive::images,loadMovie);
        positive=emulsion("build/positive.rgba",384,216,archive::thumbnails,loadPositive);
        framescan=emulsion("build/plates.rgba",archive::heroWidth,archive::heroHeight,archive::plates,loadMovie);
        NSError *e=nil;NSString *hdr=[NSString stringWithContentsOfFile:@"src/shared.h" encoding:NSUTF8StringEncoding error:&e];checkerr(e);
        NSString *code=[NSString stringWithContentsOfFile:@"src/film.metal" encoding:NSUTF8StringEncoding error:&e];checkerr(e);
        lib=[device newLibraryWithSource:[hdr stringByAppendingFormat:@"\n%@",code] options:nil error:&e];
        if(!lib)checkerr(e);
        if(e)fprintf(stderr,"%s\n",utf(e.localizedDescription).c_str());
        type.setup(device,lib);psShadow=pipe(@"castShadow",nil,0,false);psMain=pipe(@"geom",@"paint",3,false);psFX=pipe(@"fxvert",@"fxfrag",1,true);
        csLight=kernel(@"lighting");csLens=kernel(@"defocus");csAcc=kernel(@"accumulate");csUp=kernel(@"up");csDown=kernel(@"down");csFinish=kernel(@"finish");csYuv=kernel(@"yuv10");csPhoto=kernel(@"photo");
        csWater=kernel(@"canal");csVol=kernel(@"skyMist");csMist=kernel(@"drift");
        testSun=tester(true,true);testGeom=tester(false,true);testDust=tester(false,false);
        for(auto &t:maps)t=make(sw,sw,MTLPixelFormatDepth32Float,true,true);
        mat=make(w,h,MTLPixelFormatRGBA16Float,true);norm=make(w,h,MTLPixelFormatRGBA16Float,true);param=make(w,h,MTLPixelFormatRGBA16Float,true);
        depth=make(w,h,MTLPixelFormatDepth32Float,true,true);
        shade=make(w,h,MTLPixelFormatRGBA16Float,true);blurred=make(w,h);
        acc=make(w,h,MTLPixelFormatRGBA32Float);image=make(w,h,MTLPixelFormatRGBA16Float,true);
        mirror=make(w,h,MTLPixelFormatRGBA16Float,true);
        vol=make((w+2)/3,(h+2)/3);distT=make((w+2)/3,(h+2)/3,MTLPixelFormatR32Float);
        auto cloudDesc=[MTLTextureDescriptor new];cloudDesc.textureType=MTLTextureType3D;cloudDesc.pixelFormat=MTLPixelFormatR8Unorm;cloudDesc.width=cloudDesc.height=cloudDesc.depth=128;
        cloudDesc.storageMode=MTLStorageModeShared;cloudDesc.usage=MTLTextureUsageShaderRead;
        perlin=[device newTextureWithDescriptor:cloudDesc];
        vector<unsigned char> volumeData(128*128*128);
        for(unsigned i=0;i<volumeData.size();i++)volumeData[i]=mash(19183*i+127)>>24;
        [perlin replaceRegion:MTLRegionMake3D(0,0,0,128,128,128) mipmapLevel:0 slice:0 withBytes:volumeData.data() bytesPerRow:128 bytesPerImage:128*128];
        int pw=w,ph=h;
        for(int j=0;j<levels;j++){pw=std::max(1,pw/2);ph=std::max(1,ph/2);py[j]=make(pw,ph);larger[j]=make(pw,ph);}
        for(Flight &slot:flight){
            slot.memory=buffer(nullptr,256*1024*1024);
            slot.view=buffer(nullptr,sizeof(View));
            slot.reflection=buffer(nullptr,sizeof(View));
        }
        pixels=buffer(nullptr,size_t(w)*h*4);
        auto td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:512 height:512 mipmapped:YES];
        td.usage=MTLTextureUsageShaderRead;td.storageMode=MTLStorageModeShared;grain=[device newTextureWithDescriptor:td];
        vector<unsigned> randData(512*512);for(unsigned i=0;i<randData.size();i++)randData[i]=mash(i*51629);
        [grain replaceRegion:MTLRegionMake2D(0,0,512,512) mipmapLevel:0 withBytes:randData.data() bytesPerRow:2048];
        auto c=[queue commandBuffer];auto b=[c blitCommandEncoder];[b generateMipmapsForTexture:grain];[b endEncoding];[c commit];
        fprintf(stderr,"Chunling  •  %s  •  %d × %d  •  shadows %d\n",device.name.UTF8String,W,H,SW);
    }
    void prep(){
        used=triangles=objects=0;calls.clear();
        memcpy(uniforms.contents,&scene.u,sizeof(View));
        for(auto &ptr:repo.all){
            Shape &m=*ptr;
            if(m.ins.empty()||m.ind.empty())continue;
            Packet p={};p.casts=!m.noShadow;
            size_t a=m.vert.size()*sizeof(Vertex),b=m.ind.size()*sizeof(uint32_t);
            if(m.transient){p.a=p.b=arena;p.vo=append(m.vert.data(),a);p.io=append(m.ind.data(),b);}
            else{
                if(!m.gpuID){geometry.push_back({buffer(m.vert.data(),a),buffer(m.ind.data(),b)});m.gpuID=geometry.size();}
                auto &g=geometry[m.gpuID-1];p.a=g.a;p.b=g.b;
            }
            p.inst=arena;p.offset=append(m.ins.data(),m.ins.size()*sizeof(Obj));
            p.n=m.ind.size();p.count=m.ins.size();calls.push_back(p);
            triangles+=uint64_t(p.n/3)*p.count;objects+=p.count;
        }
    }
    void raster(Cmd cb,int index){
        auto d=[MTLRenderPassDescriptor renderPassDescriptor];bool shadow=index>=0;
        d.depthAttachment.texture=shadow?maps[index]:depth;d.depthAttachment.loadAction=MTLLoadActionClear;d.depthAttachment.storeAction=MTLStoreActionStore;d.depthAttachment.clearDepth=shadow?1.:0.;
        if(!shadow){int loc=0;for(Tex t:{mat,norm,param}){auto r=d.colorAttachments[loc++];r.texture=t;r.loadAction=MTLLoadActionDontCare;r.storeAction=MTLStoreActionStore;}}
        Draw enc=[cb renderCommandEncoderWithDescriptor:d];
        [enc setRenderPipelineState:shadow?psShadow:psMain];[enc setDepthStencilState:shadow?testSun:testGeom];
        [enc setVertexBuffer:uniforms offset:0 atIndex:2];
        if(shadow)[enc setVertexBytes:&index length:4 atIndex:3];
        else{[enc setFragmentBuffer:uniforms offset:0 atIndex:0];[enc setFragmentTexture:grain atIndex:0];[enc setFragmentTexture:filmstock atIndex:1];[enc setFragmentTexture:framescan atIndex:2];[enc setFragmentTexture:positive atIndex:3];}
        for(auto& p:calls){
            if(shadow&&!p.casts)continue;
            [enc setVertexBuffer:p.a offset:p.vo atIndex:0];[enc setVertexBuffer:p.inst offset:p.offset atIndex:1];
            [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:p.n indexType:MTLIndexTypeUInt32 indexBuffer:p.b indexBufferOffset:p.io instanceCount:p.count];
        }
        [enc endEncoding];
    }
    void particles(Cmd cb){
        if(scene.fx.empty())return;
        auto d=[MTLRenderPassDescriptor renderPassDescriptor];
        d.depthAttachment.texture=depth;d.depthAttachment.loadAction=MTLLoadActionLoad;d.depthAttachment.storeAction=MTLStoreActionStore;
        auto r=d.colorAttachments[0];r.texture=shade;r.loadAction=MTLLoadActionLoad;r.storeAction=MTLStoreActionStore;
        auto enc=[cb renderCommandEncoderWithDescriptor:d];
        [enc setRenderPipelineState:psFX];[enc setDepthStencilState:testDust];
        size_t offset=append(scene.fx.data(),scene.fx.size()*sizeof(Flare));
        [enc setVertexBuffer:arena offset:offset atIndex:0];[enc setVertexBuffer:uniforms offset:0 atIndex:1];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4 instanceCount:scene.fx.size()];[enc endEncoding];
    }
    void run(Cmd cb,CSO ps,std::initializer_list<Tex> textures,int w,int h,Buf buf=nil,const void *data=nullptr,size_t size=0){
        auto c=[cb computeCommandEncoder];[c setComputePipelineState:ps];int j=0;for(Tex t:textures)[c setTexture:t atIndex:j++];
        if(data)[c setBytes:data length:size atIndex:0];else if(buf)[c setBuffer:buf offset:0 atIndex:0];
        [c dispatchThreads:MTLSizeMake(w,h,1) threadsPerThreadgroup:MTLSizeMake(16,16,1)];
        [c endEncoding];
    }
    void render(int i,int total,bool still){
        Flight &slot=flight[i%depthInFlight];
        settle(slot);
        arena=slot.memory;uniforms=slot.view;inverseView=slot.reflection;
        prep();
        Cmd cmd=[queue commandBuffer];
        raster(cmd,0);raster(cmd,1);
        bool reflecting=scene.u.ripples.w==1;
        if(reflecting){
            View vr=scene.u;
            vr.proj=vr.proj*S(1,-1,1);
            vr.eye.y*=-1;vr.dir.y*=-1;vr.right.y*=-1;vr.up.y*=-1;
            vr.ripples.w=2;
            memcpy(inverseView.contents,&vr,sizeof(vr));
            std::swap(uniforms,inverseView);std::swap(shade,mirror);
            raster(cmd,-1);
            run(cmd,csLight,{mat,norm,param,depth,maps[0],maps[1],shade},W,H,uniforms);
            particles(cmd);
            std::swap(uniforms,inverseView);std::swap(shade,mirror);
        }
        raster(cmd,-1);
        run(cmd,csLight,{mat,norm,param,depth,maps[0],maps[1],shade},W,H,uniforms);
        if(reflecting)run(cmd,csWater,{mat,depth,mirror,shade},W,H,uniforms);
        if(scene.u.world.z>.0001f) {
            run(cmd,csVol,{perlin,vol,distT},vol.width,vol.height,uniforms);
            run(cmd,csMist,{vol,distT,depth,shade},W,H,uniforms);
        }
        particles(cmd);
        if(scene.cam.blur>0)run(cmd,csLens,{shade,depth,blurred},W,H,uniforms);
        P k={float(i),1.f/total};run(cmd,csAcc,{scene.cam.blur>0?blurred:shade,acc},W,H,nil,&k,sizeof(k));
        if(i==total-1){
            Tex t=acc;for(int j=0;j<levels;j++){
                run(cmd,csDown,{t,py[j]},py[j].width,py[j].height,nil,&j,4);t=py[j];
            }
            for(int j=levels-2;j>=0;j--){run(cmd,csUp,{py[j],t,larger[j]},py[j].width,py[j].height);t=larger[j];}
            run(cmd,csFinish,{acc,t,image},W,H,uniforms);
            type.draw(device,cmd,image);
            run(cmd,still?csPhoto:csYuv,{image},still?W:W/2,still?H:H/2,pixels);
        }
        slot.cmd=cmd;[cmd commit];
        if(i==total-1)for(auto &old:flight)settle(old);
    }
};
inline float radical(int i,int base){float x=0,f=1;while(i>0){f/=base;x+=f*(i%base);i/=base;}return x;}
struct Sample {P pixel,aperture,lamp;};
static vector<Sample> quadrature(int n){
    // Stratify each dimension of a Halton sequence. Keep time, the pixel,
    // the optical aperture and the area light on independent dimensions.
    vector<Sample> pattern(n);
    auto axis=[&](int b){
        vector<int> ind(n);vector<float> vals(n);
        for(int i=0;i<n;i++){ind[i]=i;vals[i]=radical(i+1,b);}
        std::sort(ind.begin(),ind.end(),[&](int a,int b){return vals[a]<vals[b];});
        for(int i=0;i<n;i++)vals[ind[i]]=(i+.5f)/n;
        return vals;
    };
    auto disc=[&](float x,float y){
        if(n<5)return p(0,0);
        x=2*x-1;y=2*y-1;
        if(!x&&!y)return p(0,0);
        bool a=fabsf(x)>fabsf(y);
        float r=.058f*(a?x:y),theta=.25f*PI*(a?y/x:2.f-x/y);
        return p(cosf(theta)*r,sinf(theta)*r);
    };
    auto x=axis(2),y=axis(3),u=axis(5),v=axis(7);
    for(int i=0;i<n;i++){
        float angle=(i+.31f)*2.399963f,r=n<5?0:.058f*sqrtf(radical(i+1,3));
        pattern[i]={p(x[i]-.5f,y[i]-.5f),disc(u[i],v[i]),p(cosf(angle)*r,sinf(angle)*r)};
    }
    return pattern;
}
int main(int argc,char**argv) {
  @autoreleasepool{try{
    if(argc==2&&string(argv[1])=="exhibit"){
        album::geometry();album::frames();return 0;
    }
    if(argc<10){fprintf(stderr,"usage: cinema width height spp shadow fps shutter frame|reel|stock|contact ...\n");return 1;}
    int W=atoi(argv[1]),H=atoi(argv[2]),samples=atoi(argv[3]),sw=atoi(argv[4]),fps=atoi(argv[5]);
    float shutter=atof(argv[6]);string operation=argv[7];
    bool still=operation=="still"||operation=="frame",contact=operation=="contact",book=operation=="stock",newCut=operation=="frame"||operation=="reel"||contact;
    int first=still?0:atoi(argv[8]),count=still?(argc-8)/2:atoi(argv[9]);if(W<128||H<128||W%2||H%2||sw<128||fps<1||samples<1||count<1||first<0||shutter<0||shutter>1||argc%2||(!still&&!book&&!newCut&&operation!="movie"))return 2;
    if(book&&first+count>archive::plates+archive::images)return 2;
    const auto pattern=quadrature(samples);
    if(contact&&first+count>archive::thumbnails)return 2;
    Engine engine(W,H,sw,newCut,newCut&&!contact);double t0=now();
    for(int frame=0;frame<count;frame++)@autoreleasepool{
        double begin=now();engine.gpuStart=1.e100;engine.gpuEnd=0;
        float tm=contact?(first+frame+.491f)*.5f:book?archive::negativeTime(first+frame):still?atof(argv[8+2*frame]):(frame+first+.5f)/fps;
        float exposure=newCut?directExposure(tm,shutter/fps):exposureAt(tm,shutter/fps);
        for(int i=0;i<samples;i++)@autoreleasepool{
            float dt=exposure*((i+.5f)/samples-.5f);
            words.clear();scene.reset(tm+dt);
            if(book)archive::expose(scene,frame+first);else if(tm>=400)mobile(scene,tm+dt-400.f);else if(newCut&&tm>300.5f)lobby::Frame(tm>301.5f).paint(scene);else if(newCut)direct(scene,tm+dt);else story(scene);
            const Sample &q=pattern[i];
            scene.camera(W,H,sw,q.pixel.x,q.pixel.y,q.aperture,q.lamp);
            engine.render(i,samples,still||book||contact);
        }
        if(still)save(argv[9+frame*2],W,H,engine.pixels.contents);
        else if(fwrite(engine.pixels.contents,1,size_t(W)*H*((book||contact)?4:3),stdout)!=size_t(W)*H*((book||contact)?4:3))throw std::runtime_error("pipe closed");
        if(still||frame==0||frame%24==23||frame==count-1){
            double elapsed=now()-t0;
            fprintf(stderr,"%5d/%-5d  t=%7.3f   %5.1fM triangles %7llu objects %6lu lights  %4.0fms gpu %4.0fms all | avg %.2f fps | ETA %.1f s\n",frame+1,count,tm,engine.triangles*1e-6,engine.objects,scene.fx.size(),(engine.gpuEnd-engine.gpuStart)*1e3,(now()-begin)*1e3,(frame+1)/elapsed,elapsed*(count-frame-1)/(frame+1));
        }
    }
  }catch(const std::exception& e){fprintf(stderr,"ERROR: %s\n",e.what());return 1;}}
  return 0;
}
