
#pragma once
#include <windows.h>
#include <mmsystem.h>
#include <vector>

class AudioOutput {
public:
    bool Init(uint32_t sr, int deviceId);
    void Start();
    void Stop();
    void Queue(const int16_t* data, size_t n);
private:
    static void CALLBACK WaveCb(HWAVEOUT, UINT, DWORD_PTR, DWORD_PTR, DWORD_PTR);
    void OnDone(WAVEHDR*);
    WAVEFORMATEX m_fmt{}; HWAVEOUT m_hwo{}; std::vector<WAVEHDR*> m_pool;
};
