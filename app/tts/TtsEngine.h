
#pragma once
#include <sapi.h>
#include <string>
class TtsEngine {
public:
    bool Init(){ return true; }
    void Speak(const std::wstring& text){
        ISpVoice* pVoice = nullptr;
        if (SUCCEEDED(::CoCreateInstance(CLSID_SpVoice, NULL, CLSCTX_ALL, IID_ISpVoice, (void **)&pVoice))){
            pVoice->Speak(text.c_str(), SPF_IS_XML|SPF_ASYNC, NULL);
            pVoice->Release();
        }
    }
};
