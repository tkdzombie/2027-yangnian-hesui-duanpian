#pragma once
#include "second.hpp"
inline float directExposure(float center,float seconds){
    constexpr float cuts[]={3.3333333f,20.6f,23.4166667f,24.9666667f,27.0666667f,30.183333f,33.4666667f,35.5f,38.7f,40.333333f,48,52.6f,55.5f,60,65,70,76,80,83.5166667f,93,95.45f,99,103,110,116.5f,122.5f,132,138.7f,143.5f,148.5f,151.4f,160,168,174,179.66667f,182.36667f,184.53333f,186.8f,190.266667f,191.93333f,194.85f,197.13333f,200.23333f,209.65f,211.58333f,213.45f,218,243,249.5f,252,257.67f,262.47f,265.68f,268.32f,274.61f,280,283.5333f,284.9333f,286.93333f,291.4416f};
    for(float cut:cuts)seconds=std::min(seconds,1.926f*fabsf(cut-center));
    return seconds;
}
inline void direct(Scene&s,float t){
    s.t=t;
    if(t<3.333333f)splice::countIn(s);
    else if(t<20.6){splice::jailbreak(s);splice::echo(s,t);}
    else if(t<35.5)splice::accident(s);
    else if(t<48)splice::reverse(s);
    else if(t<80)snowloop::memory(s,t);
    else if(t<99)snowloop::loop(s);
    else if(t<103){s.t=88+(t-99)*1.125f;story(s);}
    else if(t<110){s.t=t-10.5f;story(s);}
    else if(t<116.5f){s.t=t-5.5f;story(s);}
    else if(t<122.5f){s.t=111+(t-116.5f)*1.519f;story(s);}
    else if(t<138.7f)shears::crossing(s);
    else if(t>=firstLeaf&&t<160.f)pullback(s);
    else if(t<174)story(s);
    else if(t<184.53333f)splice::pearl(s);
    else if(t<218)splice::repair(s);
    else if(t<243)cameraObscura::gallery(s);
    else if(t<249.5f)splice::onTheHour(s);
    else if(t<252)splice::wake(s);
    else if(t<280)gala(s,true);
    else if(t<291.4416f)homecoming(s,true);
    else if(t<300)greetings(s,false,true);
    else story(s);
}

