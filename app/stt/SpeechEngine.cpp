
#include "SpeechEngine.h"
#include <atlbase.h>
bool SpeechEngine::Init(std::function<void(const std::wstring&)> onText){
    cb = onText;
    if (FAILED(CoCreateInstance(CLSID_SpInprocRecognizer, NULL, CLSCTX_ALL, IID_ISpRecognizer, (void**)&m_recog))) return false;
    if (FAILED(m_recog->CreateRecoContext(&m_ctx))) return false;
    if (FAILED(m_ctx->CreateGrammar(1, &m_gram))) return false;
    if (FAILED(m_gram->LoadDictation(NULL, SPLO_DYNAMIC))) return false;
    if (FAILED(m_gram->SetDictationState(SPRS_ACTIVE))) return false;
    m_event = m_ctx->GetNotifyEventHandle();
    m_ctx->SetNotifyWin32Event();
    const ULONGLONG interest = SPFEI(SPEI_RECOGNITION) | SPFEI(SPEI_FALSE_RECOGNITION);
    m_ctx->SetInterest(interest, interest);
    return true;
}
void SpeechEngine::Start(){ run=true; t=std::thread(&SpeechEngine::Loop,this); }
void SpeechEngine::Stop(){ run=false; if(t.joinable()) t.join(); if(m_gram) m_gram->SetDictationState(SPRS_INACTIVE); }
void SpeechEngine::Loop(){
    while(run){
        DWORD dw = WaitForSingleObject(m_event, 100);
        if(dw!=WAIT_OBJECT_0) continue;
        CSpEvent ev;
        while(ev.GetFrom(m_ctx)==S_OK){
            if(ev.eEventId == SPEI_RECOGNITION && ev.RecoResult()){
                CComBSTR bstr; ev.RecoResult()->GetText(SP_GETWHOLEPHRASE, SP_GETWHOLEPHRASE, FALSE, &bstr, NULL);
                if(cb) cb(std::wstring(bstr));
            }
        }
    }
}
