
#include "AudioOutput.h"
#include <algorithm>
#pragma comment(lib, "winmm.lib")
bool AudioOutput::Init(uint32_t sr, int){
    m_fmt.wFormatTag=WAVE_FORMAT_PCM; m_fmt.nChannels=1; m_fmt.nSamplesPerSec=sr; m_fmt.wBitsPerSample=16;
    m_fmt.nBlockAlign=(m_fmt.nChannels*m_fmt.wBitsPerSample)/8; m_fmt.nAvgBytesPerSec=m_fmt.nBlockAlign*m_fmt.nSamplesPerSec;
    return waveOutOpen(&m_hwo, WAVE_MAPPER, &m_fmt, (DWORD_PTR)&WaveCb, (DWORD_PTR)this, CALLBACK_FUNCTION) == MMSYSERR_NOERROR;
}
void AudioOutput::Start(){}
void AudioOutput::Stop(){ if(!m_hwo) return; waveOutReset(m_hwo); for(auto* h: m_pool){ waveOutUnprepareHeader(m_hwo,h,sizeof(WAVEHDR)); delete [] (int16_t*)h->lpData; delete h; } m_pool.clear(); waveOutClose(m_hwo); m_hwo=nullptr; }
void AudioOutput::Queue(const int16_t* data, size_t n){ auto* buf=new int16_t[n]; memcpy(buf,data,n*sizeof(int16_t)); auto* hdr=new WAVEHDR{}; hdr->lpData=(LPSTR)buf; hdr->dwBufferLength=(DWORD)(n*sizeof(int16_t)); waveOutPrepareHeader(m_hwo,hdr,sizeof(WAVEHDR)); waveOutWrite(m_hwo,hdr,sizeof(WAVEHDR)); m_pool.push_back(hdr); }
void CALLBACK AudioOutput::WaveCb(HWAVEOUT, UINT msg, DWORD_PTR inst, DWORD_PTR p1, DWORD_PTR){ if(msg==WOM_DONE) ((AudioOutput*)inst)->OnDone((WAVEHDR*)p1); }
void AudioOutput::OnDone(WAVEHDR* hdr){ waveOutUnprepareHeader(m_hwo,hdr,sizeof(WAVEHDR)); auto it=std::find(m_pool.begin(),m_pool.end(),hdr); if(it!=m_pool.end()) m_pool.erase(it); delete [] (int16_t*)hdr->lpData; delete hdr; }
