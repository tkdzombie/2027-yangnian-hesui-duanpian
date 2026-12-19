// C H U N L I N G    润色、灯光与镜头
constant float PI=3.14159265f,TAU=6.2831853f;
constant sampler edge(filter::linear,address::clamp_to_edge);
constant sampler repeatNoise(filter::linear,mip_filter::linear,address::repeat);
constant sampler depthCmp(coord::normalized,address::clamp_to_edge,filter::linear,compare_func::less_equal);
inline float sq(float x){return x*x;}
inline float sat(float x){return saturate(x);}
inline float ramp(float a,float b,float x){float k=sat((x-a)/(b-a));return k*k*(3-2*k);}
inline float gauss(float x){return exp(-x*x);}
inline float rand2(float2 p){float3 q=fract(p.xyx*float3(.1031,.1030,.0973));q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
inline float3 rand3(float2 a){float3 p=fract(a.xyx*float3(.1031,.1030,.0973));p+=dot(p,p.yxz+33.33);return fract((p.xxy+p.yzz)*p.zyx);}
inline float hash3(float3 p){p=fract(p*.1031f);p+=dot(p,p.zyx+31.32f);return fract((p.x+p.y)*p.z);}
inline float noi(float2 p){float2 a=floor(p),b=fract(p);b=b*b*(3-2*b);return mix(mix(rand2(a),rand2(a+float2(1,0)),b.x),mix(rand2(a+float2(0,1)),rand2(a+1),b.x),b.y);}
inline float noi3(float3 p){
    float3 a=floor(p),b=fract(p);b=b*b*(3-2*b);
    float3 x=float3(1,0,0),y=x.zxy,z=x.yzx;
    return mix(mix(mix(hash3(a),hash3(a+x),b.x),mix(hash3(a+y),hash3(a+x+y),b.x),b.y),
               mix(mix(hash3(a+z),hash3(a+x+z),b.x),mix(hash3(a+y+z),hash3(a+x+y+z),b.x),b.y),b.z);
}
inline float cloudNoise(float2 p){
    float s=0,w=.5;float2x2 m=float2x2(float2(1.72,1.14),float2(-1.14,1.72));
    for(int i=0;i<6;i++){s+=w*noi(p);p=m*p+17.73;w*=.51;}return s;
}
inline float2 rotate2(float2 p,float a){float2 q=float2(cos(a),sin(a));return q*p.x+float2(-q.y,q.x)*p.y;}
inline float lum(float3 c){return dot(c,float3(.2126,.7152,.0722));}
inline float3 rayDir(float2 tex,constant View &u){
    float2 q=tex*float2(2,-2)-float2(1,-1)-u.jitter.xy;
    return u.dir.xyz+u.up.w*(q.x*u.right.w*u.right.xyz+q.y*u.up.xyz);
}
inline float2 uvAt(float3 p,constant View &u){
    float4 a=u.proj*float4(p,1);return a.xy/a.w*float2(.5,-.5)+.5;
}
struct MainOut{
    float4 sc [[position]];
    float3 pos,norm,local;
    float4 attr;
    float4 pigment [[flat]];
    float4 finish [[flat]];
    float4 custom [[flat]];
};
struct CastOut {float4 coord [[position]]; float limit [[clip_distance]] [1];};
vertex CastOut castShadow(device const Vertex *v [[buffer(0)]],device const Obj *o [[buffer(1)]],constant View &u [[buffer(2)]],constant uint &index [[buffer(3)]],uint id [[vertex_id]],uint i [[instance_id]]) {
    float4 p=o[i].frame*float4(v[id].p,1);
    CastOut r;r.coord=u.sunMatrix[index]*p;
    r.limit[0]=o[i].finish.w==0?1.f:(p.x-u.cinema.z)*o[i].finish.w;
    return r;
}
vertex MainOut geom(device const Vertex *v [[buffer(0)]],device const Obj *o [[buffer(1)]],constant View &u [[buffer(2)]],uint id [[vertex_id]],uint i [[instance_id]]){
    MainOut r; Vertex a=v[id]; Obj ob=o[i];
    M m=ob.frame;float3 a0=m[0].xyz,a1=m[1].xyz,a2=m[2].xyz;
    float3 nc=cross(a0,a1);
    r.norm=normalize((cross(a1,a2)*a.n.x+cross(a2,a0)*a.n.y+nc*a.n.z)*(dot(nc,a2)<0?-1.f:1.f));
    r.local=a.p;r.attr=a.attr;r.pigment=ob.pigment;r.finish=ob.finish;r.custom=ob.custom;
    float4 world=m*float4(a.p,1);r.pos=world.xyz;r.sc=u.proj*world;return r;
}
struct MaterialOut{
   half4 albedo [[color(0)]];
   half4 normal [[color(1)]];
   half4 data [[color(2)]];
};
inline float fiber(float2 p,texture2d<float> grain,float k=1){
    return grain.sample(repeatNoise,p*(k/512)).x-.5;
}
inline float weave(float2 p,float t){return (.5+.5*cos(p.x*t*TAU)*cos(p.y*t*TAU));}
constant sampler gateSampler(filter::linear,mip_filter::linear,address::clamp_to_edge,max_anisotropy(4));
inline float rdRect(float2 q,float2 h,float corner){
    float2 a=abs(q)-h+corner;
    return min(max(a.x,a.y),0.f)+length(max(a,0.f))-corner;
}
inline float3 silverPrint(float3 p){
    float3 y=pow(max(0.f,p),2.19f)*.992f;
    float3 a=2.51-2.43*y,b=.03-.59*y;
    return .5f*(sqrt(b*b+.56f*a*y)-b)/a;
}
fragment MaterialOut paint(MainOut in [[stage_in]],constant View &u [[buffer(0)]],texture2d<float> grain [[texture(0)]],texture2d_array<float> stock [[texture(1)]],texture2d_array<float> plates [[texture(2)]],texture2d_array<float> positive [[texture(3)]]){
    float3 b=in.pigment.xyz,n=normalize(in.norm),o=in.local,p=in.pos;
    float2 tex=in.attr.xy;float3 dir=normalize(u.eye.xyz-p);
    int id=int(in.pigment.w+.1);
    if(u.ripples.w>1.5 && (id==River||p.y<.0001))discard_fragment();
    if(in.finish.w*(p.x-u.cinema.z)<0)discard_fragment();
    float rough=in.finish.x,metal=in.finish.y,emit=in.finish.z,ao=in.attr.z,extra=0;
    float4 aux=in.custom;
    float tim=u.eye.w;
    if(dot(n,dir)<0 && id!=Fur)n=-n;
    if(id==Celluloid){
        if(u.theater.w>0&&length(p.xy-float2(0,1.372))>u.theater.w)discard_fragment();
        float2 uv=tex;
        if(aux.w>2){
            float x=.12f+6.f*(aux.w>3?uv.x:1.f-uv.x);
            float y=(uv.y-.5f)*3.375;
            float d=length(float2(x-.796,(fract(y/.552f)-.5f)*.552f));
            if(abs(y)<1.55&&d<.091)discard_fragment();
            aux.w=fract(aux.w);
        }
        float corner=rdRect(uv-.5,float2(.5),.013*(1-u.emulsion.x));
        if(corner>0)discard_fragment();
        float frameID=aux.x<-.5?in.attr.w:aux.x;
        float2 gateShake=float2(sin(223*tim),sin(177*tim))*.00321*u.filmGate.x;
        uv+=gateShake;
        float3 ink;
        if(frameID>399.5)ink=positive.sample(gateSampler,uv,uint(clamp(frameID-400+.1f,0.f,347.f))).rgb;
        else if(frameID>299.5)ink=plates.sample(gateSampler,uv,uint(clamp(frameID-300+.1f,0.f,11.f))).rgb;
        else ink=stock.sample(gateSampler,uv,uint(clamp(frameID+.1f,0.f,299.f))).rgb;
        if(u.cinema.x>0&&frameID>307.5&&frameID<308.5){
            ink=mix(ink,plates.sample(gateSampler,uv,9).rgb,u.cinema.x);
        }
        float y=lum(ink);
        float3 paper=pow(max(0.f,float3(y)),.92f)*float3(1.101,.963,.812);
        float gray=sat(aux.z);
        ink=mix(ink,paper,gray)*b;
        float slow=(.53+.47*sin(37*tim))*aux.w;
        float wear=.8*noi(uv*float2(901.7,2.67)+frameID)+.2*noi(uv*173.1+frameID);
        float dash=ramp(.87,.943,wear);
        ink+=aux.w*(.148*dash+.015*grain.sample(repeatNoise,uv*float2(7.44,4.197)).x);
        float tick=floor(tim*23);
        float freckles=rand2(float2(tick,frameID));
        float slide=aux.w*ramp(.0007,.00009,abs(uv.x-freckles));
        ink+=.071*slide;
        float light=1-.12*slow*ramp(.12,.72,freckles);
        b=silverPrint(clamp(ink*light,0.f,1.f))*aux.y;
        if(u.emulsion.x>0)b=mix(b,select(ink/12.92f,pow(max(0.f,(ink+.055f)/1.055f),2.4f),ink>.04045f),u.emulsion.x);
        float lip=ramp(-.0029f,-.0001f,corner);
        b+=float3(1,.373,.113)*lip*.441*(1-u.emulsion.x);
        if(u.emulsion.z>0){
            float m=u.emulsion.w;
            float border=max(abs(uv.x-.5)*2,abs(uv.y-.5)*2);
            float frame=ramp(.901,.966,border);
            float gold=.782f+.575f*rand2(float2(frameID,14.88));
            float3 hue=mix(float3(1,.477,.15),float3(1,.766,.421),rand2(float2(frameID,27)));
            float3 warm=b*(1.066f+.041f*m);
            float3 print=mix(warm,lum(warm)*hue*1.22,.311*m)+hue*(.007+.081*m)*gold;
            print=mix(print,hue*(.648+.913*m)*gold,frame*.664);
            b=mix(b,print,u.emulsion.z);
        }
        if(u.theater.w>0&&u.cinema.z>0&&(p.y>u.cinema.z||p.y<u.cinema.w)){
            b=float3(.00003,.00001,.0001);
            id=VelvetBlack;emit=1;
        }
        rough=.273;metal=.04;extra=gray;
    }else if(id==Sprocket){
        if(abs(aux.w)>.5){
            float x=6.24f*(aux.w>0?tex.x:1.f-tex.x);
            float y=(tex.y-.5f)*5.4;
            float d=length(float2(x-.796,(fract(y/.552f)-.5f)*.552f));
            if(abs(y)<1.55&&d<.097)discard_fragment();
        }
        float x=tex.x*aux.x;
        float y=abs(tex.y-.5);
        float2 q=float2(fract(x)-.5,(y-.408)*6.07);
        float d=rdRect(q,float2(.273,.231),.046);
        if(d<0)discard_fragment();
        float dist=min(abs(y-.478f),abs(y-.344f));
        float trim=ramp(.005,.001,dist)+.49*ramp(.006,.001,abs(y-.489f));
        float infoLine=ramp(.0041,.001,abs(y-.32f))*step(.54,rand2(float2(floor(x*14.167),34.06)));
        float track=ramp(.004,.002,abs(y-.332))*sat(.41f+sin(x*23.3)*cos(x*33.2));
        float modulated=.5+.5*sin(tim*2+x*.12);
        float foil=trim+.51*infoLine+track+.813*ramp(.032,.001,d);
        float fine=grain.sample(repeatNoise,tex*float2(4.71,1.04)).x;
        b*=.76+.35*fine;
        b=mix(b,float3(1,.573,.112),sat(foil));
        emit+=aux.y*(.53+.41*modulated)*foil;
        if(aux.z>.5){b=float3(.003,.0016,.001);emit*=.027;}
    }else if(id==Votive){
        float d=length(tex),a=atan2(tex.x,tex.y);
        float j=grain.sample(repeatNoise,tex*3.551).b-.5;
        float3 sun=mix(float3(1,.113,.0041),float3(1,.556,.137),ramp(.98,-.54,tex.y));
        float light=1.132+.571*(1-d)+.47*gauss((d-.976)*9.41);
        float bend=cos(4*a+.71)*.013+sin(36*a)*.00111;
        float silk=ramp(.0031,.0001,abs(fract((d+bend)*8.)-.229));
        float spoke=ramp(.4,.971,d)*(.5+.5*sin(151*a+2*d));
        sun+=float3(.031,.116,.034)*(silk*.337+spoke*.617);
        for(int i=0;i<4;i++){
            float q=float(i);
            float edge=-.23-.127*q+.159*sin(tex.x*3.3+q*2.41);
            edge+=.117*noi(float2(31*tex.x,.61*q))+.036*noi(float2(93*tex.x,-q));
            sun=mix(sun,float3(.853-.13*q,.242-.051*q,.023),ramp(.009,-.007,tex.y-edge)*.327);
            sun+=float3(.149,.23,.114)*gauss((tex.y-edge)*326.);
        }
        b=sun*(.929+j*.084);
        emit=light;
        id=Fire;
    }else if(id==Raindrop){
        float3 jewel=normalize(o);
        float z=sat(jewel.z);
        float2 off=float2(.071*jewel.x,-.081*jewel.y)/(.1683-.058*z)*float2(1.84174,3.2742);
        float2 lens=.5+off;
        float2 pad=abs(lens-.5);
        float interior=ramp(.04,.674,z);
        float portrait=ramp(.18,.671,z);
        float w=u.emulsion.y;
        float3 plate=plates.sample(gateSampler,clamp(lens,.00001f,.99999f),10).rgb;
        float3 panorama=plates.sample(gateSampler,.5f+off/3.8f,11).rgb;
        plate=mix(plate,panorama,ramp(.416,.492,max(pad.x,pad.y)));
        float3 ink=silverPrint(plate);
        float3 clear=mix(float3(.008,.016,.056),float3(.201,.491,.738),.5-.5*jewel.y);
        clear*=.493+.537*abs(jewel.x)+1.81*pow(max(0.f,-jewel.y),4.f);
        clear+=float3(.469,.667,1.3)*ramp(.59,.14,z);
        clear+=float3(1.942,1.421,.837)*gauss((jewel.y+.73)*11.41)*ramp(.83,.11,abs(jewel.x));
        b=mix(clear,ink,mix(1.f,interior*portrait*.954f,w));
        b=mix(b,clear,aux.x);
        float cap=gauss(length((jewel.xy-float2(-.33,.61))*float2(8,13)));
        float second=gauss(length((jewel.xy-float2(-.539,.44))*float2(19,24)));
        float stripe=gauss((jewel.x-.656+.117*jewel.y)*34)*gauss((jewel.y-.201)*3.1);
        b+=w*(5.217*cap+2.692*second+1.813*stripe)*float3(1.2,1.29,1.14);
        b=mix(b,select(plate/12.92f,pow(max(0.f,(plate+.055f)/1.055f),2.4f),plate>.04045f),u.emulsion.x);
        rough=.092;metal=.17;
    }else if(id==DustGold){
        // Constellation lacquer. Surface flecks thin out as the real points lift away.
        float life=u.filmGate.y;
        float speck=rand2(floor(tex*float2(168.9f,193.7f)));
        if(life<.999&&speck>life)discard_fragment();
        float edge=1.f-abs(dot(n,dir));
        float l=.49f+.49f*dot(n,u.light.xyz);
        float streak=gauss((l-.847f)*8.f);
        float gild=pow(sat(edge),2.67f);
        float3 flame=float3(1.51,.624,.087);
        float3 ink=float3(.013,.031,.084)*(.582f+.72f*l);
        if(aux.x<.5f){
            b=ink+flame*(.021f+.112*l*l+.053f*streak+gild*.86f);
            b+=float3(.079,.096,.217)*gauss((l-.377f)*7.291f);
            b+=flame*.114f*ramp(.75,.98,speck);
        }else if(aux.x<1.5f){
            b=flame*(.21f+.72f*l*l+1.17f*streak+.27f*speck)+gild*flame*1.16f;
        }else if(aux.x<2.5f){
            float v=cos(tex.x*132.f+tim*4.6);
            b=b*(.481f+.66f*l+.13f*v)+gild*float3(1.37,.091,.011);
        }else if(aux.x<3.5f)b=float3(.009,.004,.021)+flame*gild*.071f;
        else if(aux.x<4.5f)b=float3(2.61,1.49,.36)*(.819f+.421*l);
        else b=b*(.33f+.226f*l)+flame*(.316f*streak+.788f*gild);
        b*=.347f+.653f*life;
        rough=.49f;
    }else if(id==Scarlet){
        float twist=aux.x+TAU*tex.x;
        float weave=.5+.5*sin(twist*3+tex.y*132.4);
        float fiber=.5+.5*cos(twist*23+tex.y*864);
        b*=.59+.373*weave+.251*fiber;
        b+=float3(.43,.061,.016)*pow(weave,6.f);
        n=normalize(n+float3(.031*sin(twist*19),.016*cos(twist*19+tex.y*73),.042*sin(twist*7)));
        rough=.392f;
    }else if(id==Spool){
        float r=length(o.xy), ang=atan2(o.y,o.x);
        float f=fract(atan2(o.x,o.y)/TAU+1.);
        float edge=ramp(.48f,.831f,r);
        float2 st=float2(.17*r+cos(ang*16)*.024+r,ang);
        float detail=.41f+.16f*sin(ang*96+cos(r*97)*1.5)+.33f*sin(ang*52-r*77)*sin(ang*52+r*77);
        float scratch=grain.sample(repeatNoise,o.xy*1.39).x;
        b*=.664+.338*scratch+.811*detail*edge;
        float grad=ramp(.431,.8,r);
        float portion=ramp(.026f,.001f,f-aux.x);
        b=mix(b,b*float3(2.701,2.022,1.3),edge*portion);
        float track=abs(r-.722f);
        b+=float3(.5,.12,.037)*(.014*.41*ramp(.044,.02,track));
        emit+=aux.y*grad*portion;
        n=normalize(n+float3(.058*detail*o.xy,.001)*edge);
    }else if(id==Wool || id==Velvet || id==Fur){
        float3 h=o*(aux.x>0?aux.x:1);
        float2 co=float2(h.x+.79*h.z,h.y+.42*h.z);
        float3 gr=grain.sample(repeatNoise,co*.49).xyz-.5;
        float a=noi3(h*15);
        b*=.95+.107*a+gr.z*.22;
        n=normalize(n+gr*(id==Velvet?.09:.23));
        if(id==Fur)b*=in.attr.w;
        if(id==Velvet&&aux.y>0){
            float2 pn=float2(abs(o.x),o.y);
            float blush=exp(-dot((pn-float2(.66,-.24))/float2(.25,.156),(pn-float2(.66,-.24))/float2(.25,.156)))*ramp(.14,.36,o.z);
            b=mix(b,float3(1,.241,.158),blush*.69);
            b*=1-.15*ramp(.25,.69,o.y);
        }
    }else if(id==Ore || id==Enameled){
        float2 co=tex*float2(1.5,.93)+.02*o.xy;
        float3 gr=grain.sample(repeatNoise,co).xyz-.5;
        float effect=noi3(o*32);
        b*=.957+.095*effect+.08*gr.x;
        n=normalize(n+gr*.031);
        rough=clamp(rough+.04*gr.x+.042*(effect-.5),.075,.92);
        if(id==Enameled){
            float h=abs(sin(tex.y*PI*aux.x));
            b=mix(b,float3(.09,.015,.012),.48*ramp(.21,.015,h));
        }
    }else if(id==Iris){
        float2 q=o.xy;
        float r=length(q),a=atan2(q.y,q.x);
        float3 k=float3(.018,.005,.009);
        float l=ramp(.49,.62,r)*ramp(.99,.78,r);
        float striation=.63+.37*noi(float2(a*38,r*3));
        b=mix(k,b*(.68-.51*q.y)*striation,l);
        b+=float3(.19,.08,.021)*l*gauss((r-.72)*15)*ramp(.0,-.6,q.y);
        b=mix(b,float3(.007,.002,.007),ramp(.59,.42,r));
        emit=.14;rough=.16;
    }else if(id==Snow){
        float2 co=p.xz+float2(.53,.34)*p.y;
        float3 info=grain.sample(repeatNoise,co*1.1).xyz-.5;
        float w=noi3(p*2.8);
        b*=.953+.09*w+info.x*.09;
        n=normalize(n+info*.095);
        extra=ramp(.433,.50,info.z)*gauss((info.y-.02)*17);
    }else if(id==Silk || id==Vermilion){
        float2 co=tex*(aux.x>0?aux.xy:float2(1,.66));
        float3 info=grain.sample(repeatNoise,co*1.2).xyz-.5;
        float kn=weave(co,182.);
        b*=.945+kn*.102+info.b*.12;
        n=normalize(n+.062*info);
        if(aux.z==3){extra=2;emit=1.26;}
        if(aux.z==2){
            float2 t=tex*float2(27,18);
            t.x+=floor(t.y)*.5;
            float2 q=fract(t)-.5;
            float s=length(q)+.054*cos(5*atan2(q.y,q.x)+1.73);
            float rose=ramp(.024,.003,abs(s-.239))+ramp(.104,.067,length(q));
            float scallop=ramp(.027,.006,abs(s-.317));
            b*=.72+.093*rose+.061*scallop+.087*noi3(o*8.2);
            emit=1.028+.243*noi3(o*8.424)+.171*rose;
            extra=1;
        }
        if(aux.z==1){
            float2 z=tex;float edgeS=min(z.x,1-z.x);
            float border=max(ramp(.024,.012,abs(edgeS-.072)),ramp(.015,.005,abs(edgeS-.116)));
            float2 pt=float2(z.y*10,z.x*1.9);float2 fl=fract(pt+.5)-.5;float ang=atan2(fl.y,fl.x);
            float plum=length(fl)-(.23+.054*cos(ang*5));
            float gild=max(border,ramp(.03,.009,abs(plum))*ramp(.12,.23,edgeS)*.65);
            b=mix(b,float3(1,.59,.112),gild);metal+=.39*gild;emit+=.09*gild;
        }
    }else if(id==Cedar){
        float2 co=tex*float2(43,5);
        float k=noi(co+3*noi(co*.36));b*=.81+.32*k+fiber(co,grain,17)*.11;
    }else if(id==Paper || id==Ink || id==Blossom){
        float2 co=tex*float2(.83,1.45)+o.xy*.27;
        float3 g=grain.sample(repeatNoise,co).xyz-.5;
        b*=.92+.15*noi3(o*8)+g.x*.197;
        n=normalize(n+.086*g);
        if(id==Blossom){
            float petal=tex.y,x=o.x;
            float vein=.5+.5*sin(84*x/(.72+petal)+7*noi(o.xy*5.3));
            float edgePetal=ramp(.61,.996,petal+abs(x)*.21);
            b*=mix(float3(.28,.054,.086),float3(1.06,1.31,1.17),ramp(.0,.84,petal))*(.938+vein*.096);
            b+=float3(.207,.092,.064)*edgePetal;
            b*=1-.21*ramp(.28,.56,abs(x));
        }
        if(id==Paper&&aux.z==3){
            float height=tex.y;
            float rib=abs(sin(tex.x*PI*8));
            float closeRib=exp(-rib*rib*365);
            float fold=.5+.5*cos(tex.x*PI*82+noi3(o*23.)*.42);
            float above=ramp(.021,.63,height);
            float halo=exp(-sq(height*3.11-.436));
            b=mix(b,float3(1,.435,.054),halo*.871);
            b*=.966+.041*fold+.102*g.r;
            b*=1.-.39*closeRib;
            emit*=.486+.576*(1-above)+.826*halo+.21*sin(PI*height);
            float stitch=ramp(.006,.001,abs(height-.051))+ramp(.009,.001,abs(height-.854));
            b=mix(b,float3(.933,.312,.02),stitch*.81);
            float2 plum=float2((fract(16*tex.x)-.5)*1.57,(height-.133)*9.6);
            float edge=length(plum)*(.91-.271*cos(5*atan2(plum.y,plum.x)+1.48));
            float band=ramp(.294,.251,edge)-ramp(.204,.166,edge)+ramp(.079,.046,edge);
            float eave=height-.8+.019*cos(tex.x*TAU*24);
            float trim=ramp(.007,.002,abs(eave))+ramp(.011,.007,abs(eave-.024));
            trim+=ramp(.006,.002,abs(height-.214))+ramp(.004,.001,abs(height-.227));
            trim+=ramp(.005,.001,abs(height-.067));
            b=mix(b,float3(.549,.024,.011),sat(trim+band)*.854*ramp(.013,.11,tex.y+.07));
            b*=.964+.071*noi3(o*91.);
            n=normalize(n+g*.13);
        }
        if(id==Paper&&aux.z==2){
            float w=sin(TAU*tex.x*aux.x);float line=ramp(.74,1.,w);
            b*=1-.26*line;emit*=.62+.9*sin(tex.y*PI)*(.92-line*.21);
        }
    }else if(id==ScaleFish){
        float y=tex.y;
        float stripe=abs(cos(TAU*tex.x));
        float2 pat=float2(16*y,24*tex.x);
        float angle=TAU*tex.x;
        float3 m=float3(y*6,cos(angle)*1.26,sin(angle)*1.71);
        float ph=aux.w;
        float dap=noi3(m+ph)+.27*noi3(m*2.61+ph)+.16*noi3(m*7+ph);
        float2 tile=float2(y*23.,tex.x*37);
        tile.y+=.5*floor(tile.x);
        float2 local=fract(tile);
        float sc=local.x-.72*sqrt(max(.0,1-sq(local.y*2-1)));
        float outline=abs(fract(sc+.5)-.5);
        float scaleMask=ramp(.19,.26,y)*ramp(.99,.86,y);
        float filament=ramp(.087,.018,outline)*scaleMask;
        float gold=ramp(.70,.59,dap);
        float even=ramp(.58,.87,dap);
        float spot=1-ramp(.008,.074,abs(dap-.661));
        float base=ramp(.47,.63,dap+.18*ramp(.42,1,cos(angle))-.33*ramp(.1,.78,-cos(angle)));
        base*=ramp(.002,.047,y);
        base=max(base,ramp(.33,.00,y)*ramp(.41,.84,cos(angle)));
        float3 pearl=mix(float3(1,.744,.48),float3(.66,.941,1),aux.y);
        float3 dye=mix(b*.62,b*1.34,even);
        b=mix(pearl,dye,base);
        b*=1-.21*(1-local.x)*scaleMask;
        b=mix(b,float3(1,.559,.109),.87*filament+.31*(1-filament)*spot);
        float mtl=filament*.53+.17*spot;
        metal+=mtl;
        rough-=mtl*.21;
        emit+=filament*.26+.19*base+.011;
        n=normalize(n+float3(.06*(local.x-.5),.043*(local.y-.5),cos(angle)*.021)*scaleMask);
    }else if(id==Fin){
        float x=tex.x,y=tex.y;
        float tube=abs(fract(x*aux.x+.5)-.5);
        float vein=ramp(.092,.009,tube);
        float m=ramp(.88,1,y);
        float border=max(m,ramp(.037,.003,min(x,1-x)));
        b=mix(b*(.63+.37*sq(cos(x*aux.x*PI))),float3(1,.638,.192),vein*.56);
        b=mix(b,float3(1,.881,.49),border);
        metal+=.22*border;emit+=border*.71+.14*vein;
    }else if(id==Mountain){
        float h=noi3(p*.41);
        float r=cloudNoise(p.xy*float2(1.2,.12)+p.z*.28);
        float c=ramp(aux.x-.18,aux.x+.18,n.y+(h-.5)*.47+p.y*.011);
        b*=.69+.27*h+.35*r;
        if(aux.x>0)b=mix(b,float3(.72,.806,.93)*(.79+.24*r),c);
    }else if(id==Cloud){
        b*=.96+.095*noi3(p*1.5);
    }else if(id==Roof || id==Road){
        float2 z=tex*max(aux.xy,float2(1));float2 g=fract(z);
        float w=1;
        if(id==Roof)w=.87+.13*cos(TAU*g.x);
        else {g.x=fract(g.x+.5*fmod(floor(z.y),2.f));w*=.88+.15*rand2(floor(z));}
        float seam=min(min(g.x,1-g.x),min(g.y,1-g.y)*2);
        b*=w*(.62+.38*ramp(0,.042,seam))*(.95+.11*noi3(p*5));
        n=normalize(n+float3(.07*sin(TAU*g.x),0,.05*sin(TAU*g.y)));
    }
    if(abs(in.finish.w)>.5){
        float contact=gauss((p.x-u.cinema.z)*12.77f);
        b+=contact*float3(1,.432,.088);
        emit+=2.71*contact;
    }
    MaterialOut r;r.albedo=half4(half3(b*max(.02f,ao)),half(id));r.normal=half4(half3(n),half(rough));r.data=half4(half(metal),half(emit),half(extra),half(in.attr.w));return r;
}

float stars(float2 p,float t,float density){
    float2 a=floor(p),fr=fract(p)-.5;
    float3 h=rand3(a);
    float2 off=fr-(h.xy-.5)*.74;
    float sz=.007+.044*pow(h.x,6.f);
    float rr=dot(off,off);
    float l=exp(-rr/(sz*sz))+.077*exp(-rr/(sz*sz*14));
    l*=ramp(1-density,1-density*.87,h.z)*(.31+.69*sq(sin(4*h.x+t*(.34+h.y))));
    return l;
}
float3 skyColor(float3 d,constant View &u){
    float t=u.eye.w;
    float h=d.y+u.weather.w;
    float3 s=mix(u.envBase.rgb,u.envMid.rgb,ramp(-.12,.29,h));
    s=mix(s,u.envTop.rgb,ramp(.085,.75,h));
    float3 sd=u.sun.xyz;float a=length(d-sd)/max(.001f,u.sun.w);
    float2 co=d.xy+float2(d.z*.38,d.z*.29);
    if(u.weather.x>0){
        float3 dp=d/(.78+.22*abs(d.y));
        float2 k=float2(dp.x+dp.z*.36,dp.y+.14*dp.z);
        float width=abs(k.y-k.x*.38-.4+.15*sin(4*k.x));
        float f=cloudNoise(k*6+.2*cloudNoise(k*16)+t*.0008);
        float b=gauss(width*5)*ramp(.31,.74,f);
        float nstars=stars(k*81,t,.12)+stars(k*27,t,.066)*2+stars(k*199,t,.22)*b*.53;
        float3 galaxy=mix(float3(.013,.033,.07),float3(.147,.067,.14),f)+.025f;
        s+=u.weather.x*(b*galaxy+nstars*mix(float3(.93,1.13,1.6),float3(1.5,1.12,.77),f))*ramp(-.061,.22,h);
    }
    if(u.sun.w>0){
        float3 glow=u.moon.xyz*(.069*exp(-a*.88)+.028*exp(-a*.66)+.115*gauss((a-1)*4));
        s+=glow;
        float m=ramp(1.006,.998,a);
        if(a<1.1){
            float2 moonAt=(d-sd).xy/u.sun.w;
            float n=cloudNoise(moonAt*2.7+3);
            s=mix(s,u.moon.xyz*(.71+.26*n+.18*a+.16*moonAt.y),m);
        }
    }
    if(u.weather.y>.001){
        float2 uv=float2(d.x+d.z*.41,(h+d.z*.04)*3.61)*3;
        float w=cloudNoise(uv+float2(t*.019,0)+.44*cloudNoise(uv*.85));
        float e=ramp(.49,.72,w)*u.weather.y*ramp(-.19,.05,h)*ramp(.74,.24,h);
        float3 f=mix(u.haze.rgb,u.envBase.rgb,ramp(.57,.80,w))*(.68+.5*ramp(.31,.71,w));
        s=mix(s,f+u.moon.rgb*.24*gauss(a*.73),e);
    }
    if(u.weather.z>.001){
        float ease0=pow(sat(1-abs(d.y-.372)*1.26),1.1f);
        float x=atan2(d.x,d.z);
        float3 light=0;
        for(int j=0;j<3;j++){
            float a=x+u.eye.w*.041+j*3.94;
            float v=.34+.12*j+.14*sin(a*3+.46*sin(a*4.+t*.14))+.037*sin(a*8);
            float diff=h-v;
            float rib=noi(float2(68.*cos(a)+j*46,68.*sin(a)+t*.26))*.46+noi(float2(21.*cos(a),21.*sin(a)+t*.075))*.61;
            float power=exp(-abs(diff)*8.2)*ramp(-.027,.003,diff)*(.25+.75*rib)+exp(-sq(diff*7))*.13;
            light+=power*mix(float3(.024,.386,.307),float3(.189,.047,.51),ramp(.0,.26,diff));
        }
        s+=light*(u.weather.z*ease0);
    }
    return s;
}


inline float pcf(depth2d<float> sm,float3 p,float rad,float2 vx){
    float2 offsets=vx*rad;
    float k=0;
    for(int j=0;j<12;j++){
        float r=sqrt((float(j)+.5f)/12);
        k+=sm.sample_compare(depthCmp,p.xy+offsets*r,p.z);
        offsets=float2(-.7373688*offsets.x-.6754903*offsets.y,.6754903*offsets.x-.7373688*offsets.y);
    }return k*(1.f/12.f);
}
inline float3 shadowUv(float3 pt,float3 n,float k,int index,constant View &u){
    float size=index?u.shadow.y:u.shadow.x;
    float4 loc=u.sunMatrix[index]*float4(pt+n*size*u.shadow.z*k,1);
    return loc.xyz*float3(.5,-.5,1)+float3(.5,.5,-.18*u.shadow.z*.93);
}
inline float softShadow(float3 p,float3 n,float nl,constant View &u,depth2d<float> s0,depth2d<float>s1,float2 rotate){
    float k=(1.03+1.84*(1-nl));
    float3 q0=shadowUv(p,n,k,0,u),q1=shadowUv(p,n,k,1,u);
    float x=max(abs(q0.x-.5),abs(q0.y-.5)),y=max(abs(q1.x-.5),abs(q1.y-.5));
    float a=ramp(.496,.409,x)*ramp(.5,.422,abs(q0.z-.5));
    float b=ramp(.496,.425,y)*ramp(.5,.424,abs(q1.z-.5));
    float s=1,t=1;
    if(a>.001)s=pcf(s0,q0,u.shadow.z*3.3,rotate);
    if(b>.001&&a<.999)t=mix(1.f,pcf(s1,q1,u.shadow.z*2.25,rotate),b);
    return mix(t,s,a);
}
inline float ambientOcc(float2 uv,float3 n,float z,float3 dir,depth2d<float> d,constant View &u,float2 a) {
    float r=min(.52f,z*.162f);float occ=0;
    float2 slide=a*float2(.5/u.right.w,.5)*(r/(z*u.up.w));
    for(int j=0;j<20;j++){
        float k=(float(j)+.62f)/20.f;
        float2 to=uv+slide*(k*k*.74+.007);
        float rd=d.sample(sampler(coord::normalized,filter::nearest,address::clamp_to_edge),to);
        float zz=u.dir.w/max(rd,1e-7f);
        float3 delta=rayDir(to,u)*zz-dir*z;
        float ds=dot(delta,delta);
        float cosN=dot(delta,n)*rsqrt(ds+1e-8);
        occ+=max(0.f,cosN-.08f)*sat(1-ds/(r*r))*ramp(.00002,.00017,ds/(r*r));
        float2 circ=slide*float2(u.right.w,1);
        slide=float2(-.7373688*circ.x-.6754903*circ.y,.6754903*circ.x-.7373688*circ.y)/float2(u.right.w,1);
    }
    return pow(sat(1-occ*.094),1.22f);
}
inline float3 specular(float3 n,float3 v,float3 l,float3 f0,float rough){
    float3 h=normalize(v+l);
    float ndh=sat(dot(n,h)),ldh=sat(dot(l,h)),nv=sat(dot(n,v)),nl=sat(dot(n,l));
    float a2=max(.0006f,sq(sq(rough)));
    float D=a2/max(.000001f,PI*sq(ndh*ndh*(a2-1)+1));
    float G=.5f/max(.01f,nl*sqrt(nv*nv*(1-a2)+a2)+nv*sqrt(nl*nl*(1-a2)+a2));
    float3 F0=f0+(1-f0)*pow(1-ldh,5.f);
    return min(F0*D*G*nl,float3(15));
}
inline float3 studioReflection(float3 r,float rough,constant View &u){
    float a=r.y,k=rough*rough;
    float x=dot(r,u.right.xyz),z=dot(r,u.dir.xyz);
    float3 h=mix(u.bounce.xyz*.52,u.sky.xyz*1.24,ramp(-.01-k,.27+k,a));
    float3 skystrip=float3(1.55,1.24,.96)*gauss((a-.28)/(.19+k));
    h+=skystrip;
    h+=float3(.47,.23,.13)*gauss((a+.54)/(.14+k));
    h+=float3(2.1,2,.98)*gauss((x+.63)/(.08+k))*gauss((a-.18)/.72);
    h+=float3(2.3,1.48,.67)*gauss((x-.86)/(.056+k))*gauss(a/.71);
    h+=float3(1.1,1.36,1.44)*gauss((z+.64)/(.083+k))*ramp(.25,.42,a);
    return h*(u.more.y>0?u.more.y:1.f);
}
inline float3 fogging(float3 rgb,float3 p,float3 d,float z,constant View &u){
    float m=u.mist.x,h=.56*p.y+.44*u.eye.y;
    float fog=u.haze.w*z*exp(-max(-1.2f,(h-m)*u.mist.y));
    float3 fogC=u.haze.xyz+u.moon.xyz*(.022*pow(sat(dot(d,u.sun.xyz)),17.f));
    if(u.mist.z>0){
        float loc=exp(-sq((p.y-m)*u.mist.z));
        fog+=u.mist.w*loc*ramp(1,13,z);
    }
    return mix(rgb,fogC,1-exp(-fog));
}
kernel void lighting(
    texture2d<half,access::read> al [[texture(0)]],texture2d<half,access::read> nn [[texture(1)]],texture2d<half,access::read> pr [[texture(2)]],
    depth2d<float> depth [[texture(3)]],depth2d<float> nearSun [[texture(4)]], depth2d<float> farSun [[texture(5)]],
    texture2d<half,access::write> out [[texture(6)]],constant View &u [[buffer(0)]],uint2 g [[thread_position_in_grid]]){
    float2 uv=(float2(g)+.5)*u.screen.zw;float3 dir=rayDir(uv,u),d=normalize(dir);float raw=depth.read(g);
    if(raw<=0){
        float3 sky=skyColor(d,u);
        if(u.theater.x>0){
            float2 p=float2(atan2(d.x,-d.z),d.y);
            float light=sat(dot(d,normalize(float3(.47,.446,-.733))));
            float a=cloudNoise(1.31*p+float2(.006*u.eye.w,.0));
            float fog=cloudNoise(float2(3.1,5.1)*p+.61*a+19);
            float3 voidLight=mix(float3(.00081,.00141,.0049),float3(.024,.093,.136),ramp(.137,.762,a)*(.33+.66*fog));
            voidLight*=.443+.966*gauss(d.y*1.19-.18);
            voidLight+=float3(1,.337,.146)*(.271*pow(light,23.f)+.324*pow(light,96.f))*(.231+.716*fog);
            sky=mix(sky,voidLight,u.theater.x);
            if(u.theater.y>0)sky=mix(sky,sky*float3(.327,.262,.328)+float3(.00097,.0011,.003),u.theater.y);
            if(u.theater.z>0)sky=mix(sky,sky*.271+float3(.0051,.0026,.0033),u.theater.z);
        }
        out.write(half4(half3(sky),1),g);return;
    }
    float z=u.dir.w/raw;
    float3 p=u.eye.xyz+dir*z;
    float4 a=float4(al.read(g)),k=float4(nn.read(g)),w=float4(pr.read(g));
    int id=int(a.w+.12);
    float3 b=a.xyz,n=normalize(k.xyz),v=-d;
    float rough=k.w,metal=w.x,em=w.y;
    float spin=TAU*rand2(float2(g)+u.jitter.xy*4000);
    float2 rot=float2(cos(spin),sin(spin));
    float3 key=u.light.xyz,rim=u.rimDir.xyz;
    float nl=dot(n,key),nv=sat(dot(n,v)),grazing=1-nv;
    float occ=ambientOcc(uv,n,z,dir,depth,u,rot);
    float sh=softShadow(p,n,sat(nl),u,nearSun,farSun,rot);
    for(int h=0;h<int(u.lens.w);h++){
        float4 sphere=u.volumes[h];float3 delta=sphere.xyz-p;
        float inv=rsqrt(dot(delta,delta)+.0001);
        float cosH=dot(n,delta)*inv;
        float factor=sat(sq(inv*sphere.w));
        occ*=1-(.81*factor*sat(cosH+.2*factor));
    }
    occ=clamp(occ,.08f,1.f);
    float soft=(id==Wool||id==Fur||id==Velvet||id==Snow||id==Cloud)?1:0;
    float fluff=(id==Wool||id==Fur||id==Velvet)?1:0;
    float wrap=.16+.20*soft;
    if(id==Blossom||id==Paper)wrap=.42;
    if(id==Cloud)wrap=.61;
    float3 f0=mix(float3(.038-.018*soft),b,metal);
    float crossLight=sat((nl+wrap)/(1+wrap));
    float3 hemi=mix(u.bounce.xyz,u.sky.xyz,.5+.5*n.y);
    float3 indirect=hemi*occ;
    float3 direct=crossLight*u.key.xyz*mix(sh,sqrt(sh),.18);
    float3 gl=specular(n,v,key,f0,rough)*u.key.xyz*sh;
    float rn=dot(n,rim),fac=pow(grazing,2.6f);
    float3 rimLight=u.rim.rgb*(sat(.32+.68*rn)*fac*(.47+.76*fluff)+.13*sat(rn));
    direct+=rimLight*mix(.25f,1.f,occ);
    gl+=specular(n,v,rim,f0,rough)*u.rim.xyz*occ*.69;
    float3 fleece=fluff*(.23*fac*hemi+u.rim.rgb*fac*sat(rn*.6+.4)*.25)*occ;
    if(id==Silk)fleece+=.24*fac*occ*(u.sky.xyz+direct);
    for(int j=0;j<int(u.jitter.w);j++){
        Lamp l=u.lamps[j];
        float3 dis=l.where.xyz-p;
        float L2=dot(dis,dis),r2=sq(l.where.w);
        if(L2<r2){
            float3 lvec=dis*rsqrt(L2+.000001f);
            float atten=sq(sat(1-L2/r2))/(1+L2/max(.00001f,l.power.w));
            float3 col=l.power.xyz*(atten*(.44+.56*occ));
            direct+=col*sat((dot(n,lvec)+wrap)/(1+wrap));
            gl+=specular(n,v,lvec,f0,max(rough,.26f))*col;
            fleece+=fluff*.28*col*fac;
        }
    }
    float3 reflected=reflect(d,n),reflectance=studioReflection(reflected,rough,u);
    float3 fresnel=f0+(1-f0)*pow(1-nv,5.f);
    gl+=reflectance*fresnel*occ*occ*(1-rough*.99);
    float3 c=b*(1-metal)*(indirect+direct*(.75+.25*occ))+gl+fleece+b*em;
    if(id==Celluloid)c=b*em*(.831+.169*occ)*(.747+.253*sh)+.071*gl+pow(grazing,4.f)*.129*reflectance;
    if(id==Celluloid&&u.emulsion.x>0)c=mix(c,b,u.emulsion.x);
    if(id==Raindrop){
        c=b+u.emulsion.y*(.329*gl+(.087+.38*pow(grazing,2.f))*reflectance);
    }
    if(id==VelvetBlack)c=b*em;
    if(id==DustGold)c=b;
    if(id==Velvet)c+=b*.029*(1-sh)*occ;
    if(id==Iris)c=b*(.76+direct*.59+indirect*.37)+gl*.54;
    if(id==Eyeshine)c=b*em;
    if(id==Snow)c+=w.z*(.45+4*sat(dot(key,n)))*u.key.xyz*sh*occ;
    if(id==Cloud)c+=pow(grazing,2.f)*u.sky.xyz*occ*.26;
    if(id==Ember)c=b*(em+.38*direct+.29*indirect)+gl*.18;
    if(id==Fire)c=b*em;
    if(id==Silk&&w.z>.99)c=b*(em+.124*direct+.12*indirect)+gl*.24;
    if(id==Silk&&w.z>1.9)c=b*(em+.41*abs(n.z));
    c=fogging(c,p,d,z,u);
    out.write(half4(half3(clamp(c,0.f,48.f)),1),g);
}


struct DustVary {
    float4 clip [[position]];float2 uv;float4 col [[flat]];float4 flavor [[flat]];
};
vertex DustVary fxvert(device const Flare *data [[buffer(0)]],constant View &u [[buffer(1)]],uint id [[vertex_id]],uint i [[instance_id]]){
    float2 q=float2((id&1)?1:-1,(id&2)?1:-1);
    DustVary out;Flare s=data[i];
    float3 pos=s.loc.xyz;
    float2 xy=rotate2(q*float2(1,s.info.y),s.info.z);
    if(dot(s.axis.xyz,s.axis.xyz)>0){
        float3 to=normalize(u.eye.xyz-pos);
        float3 off=normalize(cross(to,s.axis.xyz));
        pos+=q.y*s.axis.xyz+q.x*s.loc.w*off;
    }else pos+=s.loc.w*(u.right.xyz*xy.x+u.up.xyz*xy.y);
    out.clip=u.proj*float4(pos,1);
    out.uv=q;out.col=s.col;out.flavor=s.info;return out;
}
fragment half4 fxfrag(DustVary in [[stage_in]]){
    float d=dot(in.uv,in.uv),r=sqrt(d);
    float2 q=in.uv;
    float k=0,blend=0;
    int mode=int(in.flavor.x+.1);
    if(mode==0){k=exp(-d*8)+.19*exp(-d*4);}
    if(mode==1){k=ramp(1,.7,r)*(.86+.14*r);blend=.76;}
    if(mode==2){k=(exp(-r*4)-.018)*ramp(1,.7,r);}
    if(mode==3){k=exp(-9*q.x*q.x)*ramp(1,.45,abs(q.y));}
    if(mode==4){k=exp(-d*31)+exp(-d*5)*.1+.52*exp(-abs(q.x*q.y)*150)*ramp(1,.07,r);}
    if(mode==5){k=ramp(1,.96,r)*(.62+.3*ramp(.65,1,r));}
    if(mode==6){k=exp(-12*q.x*q.x);}
    if(mode==7){k=ramp(1,.72,r);blend=1;}
    if(mode==8){k=ramp(.06,.008,abs(r-.89));}
    if(mode==9){k=exp(-abs(q.y)*11)*ramp(1,.0,abs(q.x));}
    if(mode==10){
        float2 u=q*2.+float2(13.47*in.flavor.w,9.61*in.flavor.w);
        float wisps=noi(u*1.47+noi(u*4.1))*.62+.27*noi(u*6.8)+.11*noi(u*14.51);
        k=ramp(.25,.84,wisps)*ramp(1,.07,r)*.87;
        blend=.352;
    }
    float a=k*in.col.a;
    return half4(half3(in.col.rgb*a),half(sat(a*blend)));
}

kernel void defocus(texture2d<half> src [[texture(0)]],depth2d<float> depth [[texture(1)]],
     texture2d<half,access::write> dst [[texture(2)]],constant View &u [[buffer(0)]],uint2 ij [[thread_position_in_grid]]){
    float2 uv=(float2(ij)+.5)*u.screen.zw;
    float3 c=float3(src.read(ij).rgb);
    float coc=u.lens.y*u.screen.y;
    float z=depth.read(ij)*u.lens.x/u.dir.w;
    float radius=clamp((1-z)*coc,-u.screen.y*.052f,coc);
    float2 rnd=rand3(float2(ij)+u.jitter.yx*1e4).xy;
    float a=rnd.x*TAU;
    float2 axis=float2(cos(a),sin(a));
    float reach=abs(radius);
    if(coc>.025){
        for(uint j=0;j<6;j++){
            float2 q=uv+u.screen.zw*axis*coc*.59;
            float nz=depth.sample(edge,q)*u.lens.x/u.dir.w;
            reach=max(reach,clamp((nz-1)*coc*.67,0.f,coc*1.7f));
            axis=float2(.5*axis.x-.866*axis.y,.866*axis.x+.5*axis.y);
        }
    }
    if(reach<.67){dst.write(half4(half3(c),1),ij);return;}
    float3 sum=c;float weight=1;
    float3 front=0;float wf=0;
    const int count=32;
    for(int i=0;i<count;i++){
        float k=(float(i)+rnd.y)/count;
        float r=sqrt(k)*reach;
        float2 q=uv+axis*u.screen.zw*r;
        float nz=depth.sample(edge,q)*u.lens.x/u.dir.w;
        float rad=clamp(abs(1-nz)*coc,0.f,u.screen.y*.052f);
        float3 t=float3(src.sample(edge,q).rgb);
        float b=ramp(r-1.25,r+1.25,rad)*sat((nz-z)*5);
        float ca=max(rad,abs(radius)*ramp(1.1,1.3,z));
        float fac=ramp(r-1.05,r+1.05,min(abs(radius),ca));
        fac*=1-sat((nz-z)*3)*ramp(.8,1,z);
        sum+=t*fac;weight+=fac;
        front+=t*b;wf+=b;
        axis=float2(-.7373688*axis.x-.6754903*axis.y,.6754903*axis.x-.7373688*axis.y);
    }
    float3 rgb=mix(sum/weight,front/max(wf,.001f),sat(wf/count));
    dst.write(half4(half3(rgb),1),ij);
}
kernel void accumulate(texture2d<half,access::read> src [[texture(0)]],texture2d<float,access::read_write> out [[texture(1)]],constant float2 &k [[buffer(0)]],uint2 ij [[thread_position_in_grid]]){
    float4 a=float4(src.read(ij));float4 s=k.x==0?float4(0):out.read(ij);out.write(s+a*k.y,ij);
}
kernel void down(texture2d<float> a [[texture(0)]],texture2d<half,access::write> out [[texture(1)]],constant uint &layer [[buffer(0)]],uint2 ij [[thread_position_in_grid]]){
    float2 q=(float2(ij)+.5)/float2(out.get_width(),out.get_height());
    float2 d=1./float2(a.get_width(),a.get_height());
    float3 k=a.sample(edge,q).rgb*4;
    k+=a.sample(edge,q+d).rgb+a.sample(edge,q-d).rgb+a.sample(edge,q+d*float2(-1,1)).rgb+a.sample(edge,q+d*float2(1,-1)).rgb;
    k*=.125;
    if(layer==0){float x=max(k.x,max(k.y,k.z));k*=.081+.919*ramp(.18,1.32,x);}
    out.write(half4(half3(k),1),ij);
}
kernel void up(texture2d<half> a [[texture(0)]],texture2d<half> b [[texture(1)]],texture2d<half,access::write> out [[texture(2)]],uint2 ij [[thread_position_in_grid]]){
    float2 uv=(float2(ij)+.5)/float2(out.get_width(),out.get_height());
    float2 d=.84/float2(b.get_width(),b.get_height());
    float3 k=0;
    for(int i=-1;i<2;i++)for(int j=-1;j<2;j++)k+=float3(b.sample(edge,uv+float2(i,j)*d).xyz)*(float((2-abs(i))*(2-abs(j)))/16);
    out.write(half4(mix(a.read(ij).rgb,half3(k),.78h),1),ij);
}
inline float3 tone(float3 x){
    x=max(x,float3(0));
    return saturate((x*(2.51*x+.03))/(x*(2.43*x+.59)+.14));
}
inline float3 filmic(float3 x) {
    float l=lum(x);
    x=mix(x,float3(l),.07*ramp(.3,3.,l));
    float3 k=tone(x);
    float3 color=saturate(x*(tone(float3(l)).x/max(.0001,l)));
    return mix(k,color,.27);
}
inline float3 srgb(float3 c){return select(c*12.92,1.055*pow(max(c,0.f),float3(.416667))-.055,c>.0031308);}
kernel void finish(texture2d<float> a [[texture(0)]],texture2d<half> halo [[texture(1)]],texture2d<half,access::write> dest [[texture(2)]],constant View &u [[buffer(0)]],uint2 ij [[thread_position_in_grid]]){
    float2 uv=(float2(ij)+.5)*u.screen.zw;
    float2 c=uv-.5;
    float3 col=a.read(ij).rgb;
    float3 bloom=float3(halo.sample(edge,uv).rgb);
    col+=bloom*u.glow.x*float3(1.08,1.,.97);
    float vig=1-u.glow.y*dot(c,c)*.72;
    col*=max(.15f,vig)*u.grade.xyz*u.grade.w;
    col=mix(filmic(col),col,u.emulsion.x);
    float Y=lum(col);col=mix(float3(Y),col,u.mood.y);
    if(u.cinema.y>0){
        float k=ramp(.514f,.144f,uv.x)*u.cinema.y;
        col=mix(col,float3(.0031,.008,.035)+col*.026f,k);
    }
    col=srgb(saturate(col));
    float grain=rand2(float2(ij)+fract(u.eye.w*.37)*574.3)+rand2(float2(ij)*1.22)-1;
    col+=u.glow.z*grain*(.42+.55*sat(Y*8));
    col=mix(col,float3(u.mood.z),u.mood.w);
    dest.write(half4(half3(saturate(col)),1),ij);
}
kernel void yuv10(texture2d<half,access::read> a [[texture(0)]],device ushort* out [[buffer(0)]],uint2 ij [[thread_position_in_grid]]){
    uint width=a.get_width(),height=a.get_height();
    uint n=width*height;
    float2 acc=0;
    for(uint y=0;y<2;y++)for(uint x=0;x<2;x++){
        uint2 g=2*ij+uint2(x,y);float3 c=float3(a.read(g).rgb);
        float Y=lum(c);
        acc+=float2((c.b-Y)/1.8556,(c.r-Y)/1.5748);
        out[g.y*width+g.x]=ushort(round(64+876*Y));
    }
    uint j=ij.y*(width/2)+ij.x;
    out[n+j]=ushort(round(512+224*acc.x));
    out[n+n/4+j]=ushort(round(512+224*acc.y));
}
kernel void photo(texture2d<half,access::read> a [[texture(0)]],device uchar4* out [[buffer(0)]],uint2 g [[thread_position_in_grid]]){
    out[g.y*a.get_width()+g.x]=uchar4(round(float4(a.read(g))*255));
}


struct ScriptData {float4 box;float4 tint;float4 effect;float4 orientation;};
struct ScriptPoint {float4 clip [[position]];float2 uv;};
vertex ScriptPoint letterVtx(constant ScriptData &s [[buffer(0)]],uint id [[vertex_id]]){
    float2 q=float2((id&1)?1:-1,(id&2)?1:-1);
    float2 xy=rotate2(s.box.zw*q,s.orientation.x);
    xy=xy*float2(s.orientation.y,1)+s.box.xy;
    ScriptPoint out;out.clip=float4(xy*float2(2,-2)-float2(1,-1),0,1);out.uv=.5*q+.5;return out;
}
fragment half4 letterInk(ScriptPoint i [[stage_in]],constant ScriptData &s [[buffer(0)]],texture2d<float> ink [[texture(0)]]){
    float2 q=i.uv;float4 effect=s.effect;
    float2 duv=float2(1./ink.get_width(),1./ink.get_height());
    float mask=ink.sample(edge,q).x,a=mask;
    float2 tx=q*float2(ink.get_width(),ink.get_height());
    float speckle=.62*noi(tx*.29)+.38*rand2(floor(tx));
    float drift=noi(tx*.017)+.4*noi(tx*.065);
    float shine=.5+.5*cos(q.x*11+q.y*3+drift*.67-effect.z*1.46);
    int style=int(effect.x+.1);
    float3 inkColor=float3(1,.896,.651);
    if(style==0){
        float h=ramp(.0,.55,(1-q.y)*.76+.34*shine+.44*(drift-.8));
        inkColor=mix(float3(.88,.449,.083),float3(1,.944,.721),h);
        inkColor+=float3(.22,.26,.21)*pow(shine,17.f)*(.79+.21*speckle)+.16*(speckle-.5);
        float b=ink.sample(edge,q-float2(.45,1.8)*duv).x;
        float f=ink.sample(edge,q+float2(.45,1.8)*duv).x;
        inkColor+=(f-b)*.23;
        float shadow=ink.sample(edge,q-float2(.45,4.5)*duv).x;
        a=max(mask,.62*shadow);inkColor=mix(float3(.35,.065,.027),inkColor,mask);
    } else if(style==2){
        float2 bounds=abs(q-.5);
        float offset=max(bounds.x,bounds.y);
        float limits=.492+(drift-.65)*.016;
        float k=ramp(limits,limits-.009,offset);
        float edgeLine=ramp(.009,.002,abs(offset-limits*.88));
        inkColor=mix(float3(.82,.057,.035)+.12*speckle,float3(1,.925,.706),max(mask,edgeLine)*(.75+.25*speckle));
        a=k*ramp(.034,.21,speckle);
    } else if(style==3){
        inkColor=float3(.99,.964,.886);
    } else if(style==4){
        inkColor=float3(.48,.03,.021);
    }
    float threshold=effect.y*1.38-.19;
    float op=ramp(-.098,.051,threshold-q.x+.121*(drift-.71)+.071*(.5-q.y));
    if(effect.y>=.999)op=1;
    a*=s.tint.a*op;
    return half4(half3(saturate(inkColor*s.tint.rgb)*a),half(a));
}


// Low-discrepancy stratified integration through a continuous, advected 3D density field.
constant sampler skySample(coord::normalized,filter::linear,address::repeat);
inline float density(texture3d<float> field,float3 p,float t){
    float3 k=p*float3(.74,1.15,.74);
    k.x+=t;
    float s=field.sample(skySample,k*(.66/128.f)).x;
    s+=.5*field.sample(skySample,(k*1.37+float3(23.61,t*.46,0))/128).x;
    s+=.25*field.sample(skySample,(k*2.77+float3(16.711,3,t*.55))/128).x;
    s+=.138*field.sample(skySample,(k*5.41+float3(3.16,t*.5,7))/128).x;
    s+=.064*field.sample(skySample,(k*11.35+float3(14.9,1.4,t))/128).x;
    return sat((1.74*(s-.896)-p.y)*1.49)*ramp(-1.54,-1,p.y);
}
kernel void skyMist(texture3d<float> field [[texture(0)]],texture2d<half,access::write> volume [[texture(1)]],texture2d<float,access::write> distanceT [[texture(2)]],constant View &u [[buffer(0)]],uint2 ij [[thread_position_in_grid]]){
    float2 uv=(float2(ij)+.5)/float2(volume.get_width(),volume.get_height());
    float3 ray=rayDir(uv,u);float len=length(ray);float3 d=ray/len;
    float h=u.world.y;
    float3 o=(u.eye.xyz-float3(0,u.world.x,0))/h;
    float nearT=(-1.51-o.y)/d.y,farT=(1.73-o.y)/d.y;
    float a=max(0.f,min(nearT,farT)),b=min(42.f,max(nearT,farT));
    if(a>b||a>42){volume.write(half4(0),ij);distanceT.write(float4(1e4f),ij);return;}
    float3 sun=normalize(u.sun.xyz+float3(0,.61,0));
    float time=u.eye.w*u.world.w;
    float jitter=rand2(float2(ij)+u.jitter.xy*5e3);
    float stepSize=clamp((b-a)/56,.018f,.44f);
    float i=a+stepSize*jitter;
    float3 sum=0;
    float alpha=0;
    float depth=0.f;
    float3 dark=u.meadow.xyz;
    float3 light=u.control.xyz;
    for(int j=0;j<76 && i<=b && alpha<.998;j++){
        float3 q=o+d*i;
        float rho=density(field,q,time);
        if(rho>.001){
            float f=density(field,q+sun*.27,time);
            float g=density(field,q+sun*.72,time);
            float edge=sat(.55+(rho-f)*1.34-g*.41);
            float vs=sat(.64+.43*q.y);
            float3 lit=mix(dark,light,sat(.076+edge*vs*.83-rho*.183));
            float glint=pow(sat(dot(d,sun)),4.f);
            lit+=u.moon.xyz*(.105f*glint+.032f)*edge*edge*(1-.58*rho);
            lit=mix(lit,u.haze.xyz,1-exp(-i*.036));
            float op=(1-exp(-rho*stepSize*5.7))*(1-alpha);
            depth+=op*i;
            sum+=lit*op;alpha+=op;
        }
        i+=stepSize*(.942+.016*i);
    }
    float fade=ramp(38,20,a)*u.world.z;
    volume.write(half4(half3(sum*fade),half(alpha*fade)),ij);
    distanceT.write(float4(depth/max(.0001f,alpha)*h/len),ij);
}
kernel void drift(texture2d<half> cloud [[texture(0)]],texture2d<float> dist [[texture(1)]],depth2d<float> depth [[texture(2)]],texture2d<half,access::read_write> image [[texture(3)]],constant View &u [[buffer(0)]],uint2 g [[thread_position_in_grid]]){
    float2 uv=(float2(g)+.5)*u.screen.zw;
    float z=u.dir.w/max(depth.read(g),1e-7f);
    float4 layer=float4(cloud.sample(edge,uv));
    float t=dist.sample(edge,uv).x;
    float passT=ramp(-u.world.y*.16,u.world.y*.77,z-t);
    float3 col=float3(image.read(g).xyz);
    image.write(half4(half3(col*(1-passT*layer.a)+layer.rgb*passT),1),g);
}


// Planar reflection from a second physical camera, perturbed in world space
// by short capillary waves and circular disturbances from falling petals.
kernel void canal(texture2d<half,access::read> al [[texture(0)]],depth2d<float> depth [[texture(1)]],
     texture2d<half> reflection [[texture(2)]],texture2d<half,access::read_write> image [[texture(3)]],
     constant View &u [[buffer(0)]],uint2 g [[thread_position_in_grid]]){
    if(depth.read(g)<=0||int(al.read(g).w+.1)!=River)return;
    float z=u.dir.w/depth.read(g);
    float2 uv=(float2(g)+.5)*u.screen.zw;
    float3 dir=rayDir(uv,u),d=normalize(dir),world=u.eye.xyz+dir*z;
    float t=u.eye.w;
    float2 p=world.xz;
    float2 q=p*float2(1.68,4.12);
    float dx=noi(q+float2(t*.45,t))+.48*noi(q*2.15-float2(t*.61,t*1.2));
    float dy=noi(q*1.64+float2(t,-t*.6))+.48*noi(q*3.91-t*.81);
    float rip=.39*sin(world.x*2+world.z*11.+t*2+dx*4)+.24*sin(world.z*21+t*2.8+dy*7)+.13*cos(world.x*6+world.z*53-t*5+dx*7);
    float2 slope=float2(.61*(dx-.74),rip*.74+.9*(dy-.74));
    float wave=0;
    for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
        float2 cell=floor(p/3.2)+float2(i,j);float2 off=rand3(cell).xy;
        float2 delta=p-(cell+off)*3.2;
        float age=fract(t*.351+rand2(cell+3.17));
        float r=length(delta)-age*1.48;
        float w=sin(r*72)*gauss(r*9)*ramp(1,.19,age);
        wave+=w;
        slope+=delta/max(.031,length(delta))*w*.31;
    }
    float rr=length(p-u.ripples.xy)-u.ripples.z;
    if(u.ripples.z>0){float ring=gauss(rr*1.642)*sin(rr*14+t*3.1);wave+=ring*3.14;slope.y+=ring*.96;}
    float fac=clamp(13.f/(z+4),.33f,1.76f)*(.53*u.up.w+.33)/max(.092,u.up.w);
    float2 warp=slope*float2(.009,.021)*fac;
    float2 sampleUV=uv+warp;
    float3 c=0;
    for(int k=-3;k<=3;k++){
        float2 j=float2(k*.00054,k*.000131*abs(rip));
        c+=float3(reflection.sample(edge,sampleUV+j).rgb)*(4-abs(k))*(1.f/16);
    }
    float3 n=normalize(float3(slope.x*.249,1,slope.y*.223));
    float fres=sat(1-dot(n,-d));
    float3 jade=mix(float3(.004,.024,.046),u.haze.xyz*.79,sat(z*.018));
    float sh=.58+.42*pow(fres,3.f);
    float3 rgb=c*float3(.73,.863,.913)*sh+jade*(.69+.38*dx);
    float3 v=reflect(d,n);
    float a=sat(dot(u.sun.xyz,v));
    rgb+=u.moon.xyz*pow(a,337.f)*.61;
    rgb+=pow(sat(dot(v,u.light.xyz)),390.f)*u.key.xyz*.89;
    rgb+=float3(.039,.067,.086)*sq(sat(wave));
    if(u.ripples.z>0)rgb+=gauss(rr*8)*float3(1.97,.86,.11);
    image.write(half4(half3(rgb),1),g);
}

