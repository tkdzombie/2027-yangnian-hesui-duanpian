#pragma once
// Included inside orchestra, after the oscillator and stereo primitives.
// The headphone take bypasses the stereo pan law for individual effects.
// No prerecorded impulse responses are used.
namespace headstage {
enum Role {Point,Wind,Pass,Moth,Hoof,Voice,Leaf,Drop,Stream,Motor,Wheel,Bell,Loose,
           Spark,Pyrotechnic,Shuttle,Photo,Roll,Footlights,Clock,Hooves};
inline std::vector<blocking::Pose> seats;
inline bool load(const char* path){
    FILE*f=fopen(path,"rb");if(!f){perror(path);return false;}
    seats.resize(blocking::total);
    size_t n=fread(seats.data(),sizeof(blocking::Pose),blocking::total,f);
    int last=getc(f);fclose(f);return n==blocking::total&&last==EOF;
}
struct Tag {
    Role role=Point;
    int id=-1;
};
struct Assign {
    Tag& dest;Tag old;
    Assign(Tag&r,Role name,int actor=-1):dest(r),old(r){r={name,actor};}
    ~Assign(){dest=old;}
};
inline float clockTime(float t,bool source){
    if(!source)return t;
    // Map the earlier performances in spliceTakes to time in the final cut.
    if(t<28.88f)return t+29.4f;
    if(t<46.31f)return t+26.f;
    if(t<78.91f)return t+22.f;
    if(t<102.86f)return t+10.5f;
    if(t<126.f)return t+5.5f;
    return t;
}
inline blocking::Direction position(float t,int id){
    if(id<0||id>=blocking::tracks)return {};
    float fi=std::clamp(t*blocking::fps-.5f,0.f,blocking::total-1.0001f);
    int i=std::min(int(fi),blocking::total-2);
    float k=fi-i;
    const auto &a=seats[i].sound[id],&b=seats[i+1].sound[id];
    if(a.level==0||b.level==0||a.z*b.z<0)return k<.5f?a:b;
    return {blend(a.x,b.x,k),blend(a.y,b.y,k),blend(a.z,b.z,k),
            blend(a.width,b.width,k),blend(a.level,b.level,k)};
}
// Coordinates are angular in the listener's frame. We expand the field of
// view as the character reaches the footlights, and close it at the restart.
struct Bearing {float az,el,volume,near,send;};
struct Placement {
    Role role;
    int marker;
    float start,duration;
    float offset,noise;
    bool shutter=false;
    Placement(Tag tag,float time,float length,bool prior,float pan):
        role(tag.role),marker(tag.id),start(clockTime(time,prior)),duration(std::max(.001f,length)),
        offset(pan),noise(0){
        Dice dice(frames(time)*3u+17*tag.role+43*tag.id);
        noise=dice.sym();
        if(role==Moth)marker=0;
        if(role==Voice||role==Bell){
            marker=1;
            if((start>249&&start<252)||(start>=265&&start<268)||start>284){
                marker=pan<-.26f?2:pan>.26f?3:1;
            }
        }
        if(role==Hoof){
            int actor=0;
            if(start>267.11&&start<272.77){role=Hooves;marker=16;}
            else{
                if((start>249&&start<252)||(start>=265&&start<268)||start>284){
                    actor=pan<-.3f?1:pan>.3f?2:0;
                }
                marker=4+actor*4+(pan>0?1:0)+(dice()>.5f?2:0);
            }
        }
        if(role==Drop&&start>174&&start<181.7f)marker=17;
        if(role==Loose&&start>184.17f&&start<209.819f)marker=0;
        if(role==Loose&&start>=285&&start<286.69)marker=pan<0?2:3;
        if(role==Pyrotechnic)marker=31+tag.id;
        if(role==Shuttle)marker=0;
        if(role==Photo)marker=19+(tag.id+12)%12;
        if(role==Clock)marker=18;
        if(role==Roll)marker=1;
        if(role==Spark&&start>266.98f&&start<272.8f)marker=16;
        if(role==Spark&&((start>=31&&start<90)||(start>181&&start<217.7)||(start>=279.7)))marker=0;
        if((role==Wheel||role==Point)&&start>=191.827f&&start<209.75f){role=Shuttle;marker=0;}
        if(role==Pass&&start>=190.88f&&start<209.f)marker=0;
        if(role==Pass&&start>=266.6f&&start<=272.82f)marker=16;
        if(role==Wheel&&start>218.2f&&start<236.7f){
            shutter=start<223.184f||(start>225&&start<229.417f)||(start>231.61&&start<236.34f);
            if(shutter){role=Photo;marker=19+(frames(time)/5)%12;}
        }
    }
    Bearing at(float age,float pan)const{
        float u=sat(age/duration),t=start+age;
        pan=std::clamp(pan,-1.f,1.f);
        float az=asinf(.96f*pan),el=0;
        float level=1.009f,near=.28f,send=1;
        const float sweep=gate(.0,.327,.69,1,u);
        if(role==Wind||role==Stream){
            float side=pan<0?-1:1;
            az=side*(1.713f+.32f*sine(.086f*t+noise)+.159f*noise);
            el=role==Wind?.26f+.24f*sine(.123f*t):-.37f;
            level=1.09f;near=.31f;send=1.03f;
        }
        if(role==Motor){
            float side=pan<0?-1:1;
            // The cam is free of the black border at 13.8s. The projector
            // which was in front of the audience is then behind one shoulder.
            float rear=gate(11.83f,14.32f,42.916f,47.522f,t)+gate(239.981f,242.54f,246.079f,249.577f,t);
            az=side*blend(.392f+fabsf(pan),2.219f+.161f*noise,rear);
            el=.09f+.183f*rear;near=.29f;level=1.19f;send=.81f;
        }
        if(role==Pass){
            az=1.69f*pan+.13f*noise;
            near=.17f+.791f*sweep;
            level=1.237f;
            el=.36f*sine(.53f*u)+noise*.21f;
            send=.7f;
            if(start>217.7&&start<241.3){
                az=std::copysign(1.f,noise)*(.197f+2.857f*u);
                if(start<235.f)az=2.217f*pan;
                el=.177f+.251f*sine(.686f*u+noise);level=1.274f;
            }
        }
        if(role==Wheel||role==Leaf){
            az=1.781f*pan;el=noise*.174f-.064f;
            near=.61;level=1.097;send=.818;
        }
        if(role==Loose){
            az=pan*1.53f;near=.71f;el=-.13f;level=1.39f;send=.794f;
            if(start>284.99f&&start<286.82f)az*=1-.76f*ease(0,.97f,u);
        }
        if(role==Shuttle){az=pan*1.672f;level=1.176f;near=.78f;send=.75f;}
        if(role==Moth){az=pan*1.66f;level=1.97f;near=.846f;send=.679f;}
        if(role==Bell){near=.49f;level=1.108f;}
        if(role==Voice){near=.79f;level=1.278f;send=.721f;}
        if(role==Hoof){near=.576f;level=1.117f;el=-.486f;send=.918f;}
        if(role==Drop){az=1.347f*pan;near=.643f;el=-.341f;level=1.211f;}
        if(role==Hooves){el=.459f;level=1.138f;az=1.431f*pan;}
        if(role==Spark){az=pan*1.828f;el=.39f+.284f*noise;near=.473f;level=1.124f;}
        if(role==Photo){
            near=.73f;level=1.41f;send=.807f;
            el=noise*.762f;
            az=1.696f*pan+.23f*noise;
        }
        if(role==Pyrotechnic){
            float radius=duration<.111f?1.f:0.f;
            az=pan*(1.347f+radius*.92f);
            el=.48f+noise*(.12f+.48f*radius);near=.164f+.348f*radius;
            level=1.146f+radius*.111f;
        }
        if(marker>=0){
            float time=t;
            if(role==Pyrotechnic)time=std::min(start+.11f,displayTime()+.11f);
            if(role==Bell||role==Spark||role==Hoof)time=start+std::min(age,.078f);
            auto d=position(time,marker);
            if(d.level>.0001f){
                float z=std::max(.12f,fabsf(d.z));
                float sign=d.z>=0?1:-1;
                float x=d.x/z, y=d.y/z;
                float angle=atan2f(1.913f*x,sign),alt=atan2f(1.13f*y,sqrtf(1.f+sq(1.713f*x)));
                float pull=.842f*ease(.0f,.091f,d.level);
                if(role==Shuttle||role==Pass||role==Loose){
                    if(marker==0)angle=atan2f(3.711f*x,sign);
                    pull=role==Shuttle?.964f:role==Loose?.713f:.524f;
                }
                if(role==Moth){
                    pull=.961f;
                    angle=atan2f(2.296f*x,sign);
                    level*=.846f+.393f*ease(.016f,.168f,d.width);
                }
                if(role==Pyrotechnic){
                    float sub=duration<.111f;
                    angle+=sub*(.83f*pan+noise*.324f);
                    alt+=.33f+.13f*sub*noise;
                    pull=sub?.561f:.731f;
                    if(d.z<0)pull=.31f;
                }
                if(role==Hoof||role==Hooves)pull=.593f;
                if(role==Spark)pull=.322f;
                if(role==Photo){pull=.766f;angle=atan2f(3.85f*x,sign);alt=atan2f(2.139f*y,1.f);}
                if(role==Loose&&marker>0)pull*=1-ease(.13f,.93f,u);
                az=blend(az,angle,pull);
                el=blend(el,alt,pull);
                near=blend(near,ease(.024f,.213f,d.width),.317f);
                level*=1-.093f*ease(.66f,3.31f,fabsf(y));
            }
        }
        if(role==Roll){
            az=blend(az,2.68f*sin(2.f*pi*u),.84f);
            el=.746f*cosf(2.f*pi*u);
            near=.852f;level=1.14f;
        }
        // The room narrows into the single tear over the last real frame.
        float pearl=gate(173.97f,176.027f,179.977f,181.614f,t);
        az*=1-.75f*pearl;
        send*=1-.65f*pearl;
        return {az,std::clamp(el,-1.117f,1.117f),level,near,send};
    }
    float displayTime()const{
        int i=marker-31;
        if(i<0||i>=int(std::size(displays)))return start;
        return displays[i].t;
    }
};

// A small analytic head and two synthetic outer ears. Delays are
// fractional samples. Smooth in parameter space (rather than cross-fading
// two hard pans) so fast turns do not switch filter memories.
struct History {
    float signal[128]={};
    unsigned p=0;
    void step(float v){p=(p+1)&127;signal[p]=v;}
    float sample(float d)const{
        int n=int(d);
        float x=d-n;
        unsigned k=p-n;
        float a=signal[(k+1)&127],b=signal[k&127],c=signal[(k-1)&127],e=signal[(k-2)&127];
        // Four-point Lagrange interpolation.
        return b+x*((c-b)+(x-1)*(.5f*(a+c)-b+(x+1)*(e-a+3*(b-c))*(1.f/6)));
    }
};
struct EarPath {
    float delay=2,shadow=1,ear=.71,near=0,notch=4.1,shoulder=25,reflect=.09;
    float low=0,treble=0,body=0;
    float output(const History&h,const EarPath&to){
        constexpr float a=1.f/245.f;
        delay+=(to.delay-delay)*a;shadow+=(to.shadow-shadow)*a;
        ear+=(to.ear-ear)*a;near+=(to.near-near)*a;
        notch+=(to.notch-notch)*a;shoulder+=(to.shoulder-shoulder)*a;
        reflect+=(to.reflect-reflect)*a;
        float raw=h.sample(delay);
        // Bass rounds the head. At short wavelengths the far ear is in shade.
        low+=.13734f*(raw-low);
        float band=low+shadow*(raw-low);
        float mirror=h.sample(delay+notch);
        treble+=.319f*(mirror-treble);
        float pinna=(mirror-treble)*(.163f+.066f*near)*shadow;
        float scatter=h.sample(delay+shoulder);
        body+=.316f*(scatter-body);
        return ear*(band+pinna+reflect*body);
    }
    static EarPath path(float side,float dtHead,float el,float rear,float near,float level,float bias){
        float opposite=std::max(0.f,-side);
        float ipsi=std::max(side,0.f);
        float mask=1.f-.863f*powf(opposite,.771f);
        float bassGain=.7071068f*sqrtf(1.f+(.49f+.231f*near)*side);
        float opening=std::clamp(.5f+.48f*el+.038f*side,.02f,.99f);
        EarPath a;
        a.near=near;
        a.delay=2.5f+(side>=0.f?0.f:dtHead)+bias;
        a.shadow=(mask+.11f*ipsi)*(1-.334f*rear);
        a.ear=bassGain*level*(.973f+.061f*near);
        a.notch=4.51f-2.395f*opening+1.673f*rear+.496f*opposite;
        a.shoulder=21.f+9.6f*el-6.4f*side+rear*3.137f;
        a.reflect=.103f+.068f*rear-.038f*ipsi;
        return a;
    }
};
struct Transfer {
    EarPath l,r;
    Stereo send;
    float early;
    void set(Bearing a,float depth){
        const float x=std::clamp(sinf(a.az)*cosf(a.el),-.99999f,.99999f);
        const float rear=std::max(0.f,-cosf(a.az));
        const float lat=fabsf(x);
        const float msHead=.0875f*(asinf(lat)+lat)/343.4f;
        float shift=rate*msHead;
        float drift=14.f*(1-a.near);
        l=EarPath::path(-x,shift,a.el,rear,a.near,a.volume,drift);
        r=EarPath::path( x,shift,a.el,rear,a.near,a.volume,drift);
        send=place(x*.679f,depth*a.send*.911f);
        early=depth*(.171f-.076f*a.near)*a.send;
    }
};
struct Head {
    bool enabled=false,prior=false;
    int objects=0;
    Tag tag;
    template<bool moving,class G>
    void mix(vector<Stereo>&dry,vector<Stereo>&wet,int first,int start,int stop,
             int number,double t,float length,float level,float depth,float pan,G produce){
        if(stop<=0)return;
        objects++;
        Placement source(tag,t,length,prior,pan);
        Transfer target;
        EarPath left,right;
        History air;
        float previous=pan;
        Stereo send;
        float bounce=0,wall=0;
        // Low early reflections from floor and two wings of the auditorium.
        Dice geometry(255339+frames(t));
        int ltime=331+int(geometry()*177),rtime=519+int(geometry()*201);
        for(int j=0;j<stop+128;j++){
            float v=0;
            if(j<stop){
                if constexpr(moving){
                    // Moving emitters supply an equal-power pair. Unpack it
                    // before either ear has been delayed.
                    auto input=produce(j,j*dt);
                    float l=sq(input.l),r=sq(input.r),sum=l+r;
                    if(sum>1.e-15f){
                        v=copysignf(sqrtf(sum),input.l+input.r);
                        previous=(r-l)/sum;
                    }
                }else v=produce(j,j*dt);
            }
            if(j%96==0){
                target.set(source.at(j*dt,previous),depth);
                if(j==0){
                    left=target.l;right=target.r;
                    send=target.send;bounce=target.early;
                }
            }
            const float gain=level*v;
            air.step(gain);
            Stereo out={left.output(air,target.l),right.output(air,target.r)};
            send+=(target.send-send)*.004f;
            bounce+=.004f*(target.early-bounce);
            wall+=.24f*(gain-wall);
            int q=start+j;
            if(q<0)continue;
            if(q>=number)break;
            dry[q]+=out;
            wet[q]+=send*gain;
            if(q+ltime+15<number){
                dry[q+ltime].l+=wall*bounce;
                dry[q+ltime+15].r+=wall*(.64f*bounce);
            }
            if(q+rtime+17<number){
                dry[q+rtime].r+=wall*(bounce*.922f);
                dry[q+rtime+17].l+=wall*(.55f*bounce);
            }
        }
    }
};
}
#define CL_EMITTER(NAME) headstage::Assign objectScope(mix.head.tag,headstage::NAME)
#define CL_INDEXED(NAME,ID) headstage::Assign objectScope(mix.head.tag,headstage::NAME,ID)
