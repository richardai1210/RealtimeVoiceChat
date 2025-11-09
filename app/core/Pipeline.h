
#pragma once
#include <thread>
#include <atomic>
#include <condition_variable>
#include "../audio/AudioCapture.h"
#include "../audio/AudioOutput.h"
#include "../vad/VadEndpoint.h"
#include "../stt/SpeechEngine.h"
#include "../llm/LlamaClient.h"
#include "../tts/TtsEngine.h"

class Pipeline {
public:
    using OnUiText = std::function<void(const CString&, const CString&)>;
    using OnVu = std::function<void(float)>;
    bool Init(const CString& cfgPath, OnUiText onText, OnVu onVu);
    void Start();
    void Stop();
    void EnqueueText(const CString& text);

private:
    void OnMicFrame(const int16_t* data, size_t n);
    void Worker();

    std::atomic<bool> run{false};
    std::thread tWorker; std::mutex mtx; std::condition_variable cv; std::queue<std::wstring> qText;
    AudioCapture cap; AudioOutput out; VadEndpoint vad; SpeechEngine stt; LlamaClient llm; TtsEngine tts;
    std::vector<int16_t> seg; uint32_t inSr=16000, outSr=48000;
    OnUiText ui; OnVu vu;
};
