#pragma once
#include "keyart.hpp"
// Close the virtual shutter at an edit, so a sample never mixes two shots.
inline float exposureAt(float center,float seconds){
    constexpr float edits[]={6.5f,14,18.5f,23.2f,29.5f,34,39,44,48,54,58,64.5f,69.5f,72.5f,77,80.5f,82.5f,
        88,92.5f,99.5f,104.5f,111,121,126.5f,132,138.7f,143.5f,148.5f,151.4f,160,168,174,178.4f,181.23f,182.6f,
        187.987f,192.21f,195.16f,200.4f,204.677f,208.56f,210.736f,212.99f,215.02f,218.23f,
        222.75f,227.42f,233.61f,239.77f,244.72f,252,257.67f,262.47f,266.47f,270.31f,280,285.07f,291.4416f,300};
    for(float edit:edits)seconds=std::min(seconds,1.953f*fabsf(edit-center));
    return seconds;
}
void story(Scene &s){
    if(s.t>=300.5f)keyart(s,s.t>301.5f);
    else if(s.t<14)skyStart(s);
    else if(s.t<48)discovery(s);
    else if(s.t<88)chase(s);
    else if(s.t<132)celestial(s);
    else if(s.t<138.7f)calendar(s);
    else if(s.t<151.4f)paperLandscape(s);
    else if(s.t<160)paperGather(s);
    else if(s.t<168)pullback(s);
    else if(s.t<174)moonTouch(s);
    else if(s.t<182.6)riverReturn(s);
    else if(s.t<218.23)reunion(s);
    else if(s.t<252)lanternFestival(s);
    else if(s.t<280)gala(s);
    else if(s.t<291.4416f)homecoming(s);
    else greetings(s);
}
