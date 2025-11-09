
#pragma once
#include <cstdint>
enum class VadEvent { None, Start, Stop };
class VadEndpoint {
public:
    bool Init(uint32_t sr, int mode, int minActiveMs, int maxPauseMs);
    VadEvent Feed(const int16_t* frame, size_t n);
private:
    float thresh=0.015f; uint32_t sr=16000; int minActive=300,maxPause=600,activeMs=0,pauseMs=0; bool talking=false;
};
