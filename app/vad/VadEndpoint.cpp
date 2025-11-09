
#include "VadEndpoint.h"
#include <math.h>
bool VadEndpoint::Init(uint32_t _sr, int mode, int minA, int maxP){ sr=_sr; minActive=minA; maxPause=maxP; thresh=0.010f+0.007f*mode; return true; }
VadEvent VadEndpoint::Feed(const int16_t* frame, size_t n){
    double s=0; for(size_t i=0;i<n;i++){ double v=frame[i]/32768.0; s+=v*v; } double rms = sqrt(s/(double)n);
    bool voice = rms>thresh;
    if(voice){ activeMs+=20; pauseMs=0; if(!talking && activeMs>=minActive){ talking=true; return VadEvent::Start; } }
    else     { pauseMs+=20; if(talking && pauseMs>=maxPause){ talking=false; activeMs=0; pauseMs=0; return VadEvent::Stop; } }
    return VadEvent::None;
}
