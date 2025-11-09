
#pragma once
#include <sapi.h>
#include <sphelper.h>
#include <string>
#include <functional>
class SpeechEngine {
public:
    bool Init(std::function<void(const std::wstring&)> onText);
    void Start();
    void Stop();
private:
    CComPtr<ISpRecognizer> m_recog; CComPtr<ISpRecoContext> m_ctx; CComPtr<ISpRecoGrammar> m_gram;
    HANDLE m_event = NULL; std::function<void(const std::wstring&)> cb; std::atomic<bool> run{false}; std::thread t;
    void Loop();
};
