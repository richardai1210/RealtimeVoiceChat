
#include "Pipeline.h"
#include <math.h>

bool Pipeline::Init(const CString&, OnUiText onText, OnVu onVu){
    ui=onText; vu=onVu;
    if(!cap.Init(inSr, -1)) return false;
    if(!out.Init(outSr, -1)) return false;
    vad.Init(inSr, 2, 300, 600);
    llm.Configure("http://127.0.0.1:8080/v1", "llama-3.1-8b-instruct");
    tts.Init();
    stt.Init([this](const std::wstring& text){
        if(ui) ui(L"STT", CString(text.c_str()));
        EnqueueText(CString(text.c_str()));
    });
    return true;
}

void Pipeline::Start(){ run=true; tWorker=std::thread(&Pipeline::Worker,this); cap.Start([this](const int16_t* d, size_t n){ OnMicFrame(d,n); }); stt.Start(); }
void Pipeline::Stop(){ run=false; cap.Stop(); out.Stop(); stt.Stop(); cv.notify_all(); if(tWorker.joinable()) tWorker.join(); }
void Pipeline::EnqueueText(const CString& text){ std::unique_lock lk(mtx); qText.push(std::wstring(text)); lk.unlock(); cv.notify_one(); }

void Pipeline::OnMicFrame(const int16_t* data, size_t n){
    double s=0; for(size_t i=0;i<n;i++){ double v=data[i]/32768.0; s+=v*v; } float rms=(float)sqrt(s/(double)n);
    if(vu) vu(rms);
    auto ev = vad.Feed(data, n);
    if(ev==VadEvent::Start){ seg.clear(); }
    seg.insert(seg.end(), data, data+n);
    if(ev==VadEvent::Stop && !seg.empty()){
        double secs = (double)seg.size() / (double)inSr;
        CString msg; msg.Format(L"[%.2fs segment ready]", secs);
        if(ui) ui(L"VAD", msg);
        seg.clear();
    }
}

void Pipeline::Worker(){
    while(run){
        std::unique_lock lk(mtx); cv.wait(lk, [&]{ return !run || !qText.empty(); });
        if(!run) break;
        auto text = qText.front(); qText.pop(); lk.unlock();
        std::string reply = llm.Chat(std::string(text.begin(), text.end()));
        if(ui) ui(L"Assistant", CString(std::wstring(reply.begin(), reply.end()).c_str()));
        tts.Speak(std::wstring(reply.begin(), reply.end()));
    }
}
