#ifdef CHUNLING_HEADPHONES
#include "blocking.hpp"
#endif
#include "lastfoley.hpp"
#ifdef CHUNLING_HEADPHONES
#include "echoes.hpp"
#endif
using namespace orchestra;
int main(int argc,char**argv){
#ifdef CHUNLING_HEADPHONES
    if(!headstage::load("build/blocking.bin"))return 3;
#endif
    if(argc<2){
        std::cerr<<"usage: rewind output.wav [start] [end] [gain] [mix|music|sound|demo]\n";
        return 2;
    }
    float t0=argc>2?atof(argv[2]):0;
    float t1=argc>3?atof(argv[3]):300;
    float gain=argc>4?atof(argv[4]):2.04;
    string mode=argc>5?argv[5]:"mix";
    if(t0<0||t1>300||t1<=t0||gain<=0||(mode!="mix"&&mode!="music"&&mode!="sound"&&mode!="demo"))return 2;
    bool sample=mode=="demo",score=mode!="sound",soundtrack=mode!="music";
    double begin=std::max(0.,t0-7.5);
#ifdef CHUNLING_HEADPHONES
    if(t1>217.f&&t0<255.f)begin=0;
#endif
    Mix bus(begin,std::min(300.,t1+1.29));
    if(score){NegativeMusic m(bus);m.first();m.abyss();m.zoetrope();m.loop();m.crossing();m.drop();m.shuttle();m.memory();m.restart();m.wishes();}
#ifdef CHUNLING_HEADPHONES
    bus.head.enabled=true;
#endif
    if(soundtrack){Ear m(bus);m.first();m.booth();m.winter();m.cutting();m.fall();m.hooks();m.sheets();m.time();m.star();m.knots();}
#ifdef CHUNLING_HEADPHONES
    if(soundtrack)InTheAisle(bus).filigree();
    fprintf(stderr,"Spatial emitters in picture: %d\n",bus.head.objects);
#endif
    Room().render(bus);
    spliceTakes(bus,score,soundtrack);
#ifdef CHUNLING_HEADPHONES
    if(soundtrack)InTheAisle(bus).printed();
#endif
    for(int i=0;i<bus.number;i++){
        float t=(i+bus.first)*dt;
        float gate0=gate(3.938,4.162,5.335,5.481,t);
        float jam=std::max({gate(4.154,4.196,4.269,4.321,t),gate(4.47,4.517,4.568,4.619,t),gate(4.769,4.795,4.837,4.911,t)});
        float amt=1-gate0+gate0*jam*.742f;
        if(sample)amt*=ease(t1,t1-1.244f,t);
        bus.dry[i]=bus.dry[i]*amt;
    }
    master(bus,gain,.121f);
    file(argv[1],bus.dry,frames(t0)-bus.first,frames(t1)-frames(t0));
}

