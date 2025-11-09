
#pragma once
#include <windows.h>
#include <mmsystem.h>
#include <vector>
#include <functional>

class AudioCapture {
public:
    bool Init(uint32_t sampleRate, int deviceId);
    void Start(std::function<void(const int16_t*, size_t)> cb);
    void Stop();
private:
    static void CALLBACK WaveInCb(HWAVEIN hwi, UINT uMsg, DWORD_PTR dwInstance, DWORD_PTR dwParam1, DWORD_PTR dwParam2);
    void OnBufferDone(WAVEHDR* hdr);
    HWAVEIN m_hwi{}; WAVEFORMATEX m_fmt{};
    std::vector<std::vector<int16_t>> m_buffers; std::vector<WAVEHDR> m_hdrs;
    std::function<void(const int16_t*, size_t)> m_cb;
};
