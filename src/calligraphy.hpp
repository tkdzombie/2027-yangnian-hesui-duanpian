#pragma once
struct Mask {
    vector<uint8_t> data;
    int w,h;
};
inline Mask inkMask(string text,string font,float spacing,float base=704){
    NSString *native=ns(text);
    float size=std::min(base,11040.f/(1+native.length*(1+std::max(0.f,spacing))));
    CTFontRef f=CTFontCreateWithName((__bridge CFStringRef)ns(font),size,nullptr);
    CFStringRef fn=CTFontCopyPostScriptName(f);
    bool wrong=!CFEqual(fn,(__bridge CFStringRef)ns(font));CFRelease(fn);
    if(wrong&&font.rfind("ST",0)==0){CFRelease(f);f=CTFontCreateWithName(CFSTR("STSongti-SC-Bold"),size,nullptr);}
    NSDictionary *attrs=@{(__bridge NSString*)kCTFontAttributeName:(__bridge id)f,
      (__bridge NSString*)kCTKernAttributeName:@(size*spacing),
      (__bridge NSString*)kCTForegroundColorFromContextAttributeName:@YES};
    auto attr=[[NSAttributedString alloc] initWithString:native attributes:attrs];
    CTLineRef line=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)attr);
    CGRect box=CTLineGetBoundsWithOptions(line,kCTLineBoundsUseGlyphPathBounds);
    int margin=std::max(15,int(size*.091));
    int w=std::max(1,(int)ceil(box.size.width)+2*margin);
    int h=std::max(1,(int)ceil(box.size.height)+2*margin);
    Mask mask;mask.data.resize(w*h);mask.w=w;mask.h=h;
    CGColorSpaceRef sp=CGColorSpaceCreateDeviceGray();
    CGContextRef cg=CGBitmapContextCreate(mask.data.data(),w,h,8,w,sp,kCGImageAlphaNone);
    CGContextSetGrayFillColor(cg,1,1);CGContextSetShouldAntialias(cg,true);
    CGContextSetTextPosition(cg,margin-box.origin.x,margin-box.origin.y);
    CTLineDraw(line,cg);
    CFRelease(cg);CFRelease(sp);CFRelease(line);CFRelease(f);
    return mask;
}
struct Calligrapher {
    std::unordered_map<string,Tex> textures;
    PSO ink;
    void setup(id<MTLDevice> device,id<MTLLibrary> lib){
        auto d=[MTLRenderPipelineDescriptor new];d.vertexFunction=[lib newFunctionWithName:@"letterVtx"];d.fragmentFunction=[lib newFunctionWithName:@"letterInk"];
        auto a=d.colorAttachments[0];a.pixelFormat=MTLPixelFormatRGBA16Float;
        a.blendingEnabled=YES;a.sourceRGBBlendFactor=MTLBlendFactorOne;a.destinationRGBBlendFactor=MTLBlendFactorOneMinusSourceAlpha;a.sourceAlphaBlendFactor=MTLBlendFactorOne;a.destinationAlphaBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
        NSError *e=nil;ink=[device newRenderPipelineStateWithDescriptor:d error:&e];checkerr(e);
    }
    void draw(id<MTLDevice> device,Cmd cb,Tex dst){
        if(words.empty())return;
        auto d=[MTLRenderPassDescriptor renderPassDescriptor];auto out=d.colorAttachments[0];
        out.texture=dst;out.loadAction=MTLLoadActionLoad;out.storeAction=MTLStoreActionStore;
        auto enc=[cb renderCommandEncoderWithDescriptor:d];[enc setRenderPipelineState:ink];
        for(auto &word:words){
            string key=word.text+word.font+std::to_string(word.kern);
            if(!textures.count(key)){
                Mask m=inkMask(word.text,word.font,word.kern);
                auto md=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR8Unorm width:m.w height:m.h mipmapped:NO];
                md.storageMode=MTLStorageModeShared;md.usage=MTLTextureUsageShaderRead;
                Tex k=[device newTextureWithDescriptor:md];
                [k replaceRegion:MTLRegionMake2D(0,0,m.w,m.h) mipmapLevel:0 withBytes:m.data.data() bytesPerRow:m.w];
                textures[key]=k;
            }
            auto tex=textures.at(key);
            float asp=float(tex.width)/tex.height;
            V box=v(word.pos.x,word.pos.y,word.pos.z*asp*.5f,word.pos.z*.5f);
            V rows[]={box,word.tint,word.options,v(word.pos.w,float(dst.height)/dst.width,0,0)};
            [enc setVertexBytes:rows length:sizeof(rows) atIndex:0];[enc setFragmentBytes:rows length:sizeof(rows) atIndex:0];
            [enc setFragmentTexture:tex atIndex:0];[enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        }
        [enc endEncoding];
    }
};

