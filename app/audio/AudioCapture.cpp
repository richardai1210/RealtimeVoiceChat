
#include "AudioCapture.h"
#pragma comment(lib, "winmm.lib")
bool AudioCapture::Init(uint32_t sr, int){
    m_fmt.wFormatTag = WAVE_FORMAT_PCM; m_fmt.nChannels=1; m_fmt.nSamplesPerSec=sr; m_fmt.wBitsPerSample=16;
    m_fmt.nBlockAlign=(m_fmt.nChannels*m_fmt.wBitsPerSample)/8; m_fmt.nAvgBytesPerSec=m_fmt.nBlockAlign*m_fmt.nSamplesPerSec;
    if(waveInOpen(&m_hwi, WAVE_MAPPER, &m_fmt, (DWORD_PTR)&WaveInCb, (DWORD_PTR)this, CALLBACK_FUNCTION)!=MMSYSERR_NOERROR) return false;
    const size_t frame=sr/50; const int BUFS=16; m_buffers.resize(BUFS, std::vector<int16_t>(frame)); m_hdrs.resize(BUFS);
    for(int i=0;i<BUFS;i++){ auto& h=m_hdrs[i]; ZeroMemory(&h,sizeof(h)); h.lpData=(LPSTR)m_buffers[i].data(); h.dwBufferLength=(DWORD)(m_buffers[i].size()*sizeof(int16_t)); waveInPrepareHeader(m_hwi,&h,sizeof(h)); waveInAddBuffer(m_hwi,&h,sizeof(h)); }
    return true;
}
void AudioCapture::Start(std::function<void(const int16_t*, size_t)> cb){ m_cb=cb; waveInStart(m_hwi); }
void AudioCapture::Stop(){ if(!m_hwi) return; waveInReset(m_hwi); for(auto& h:m_hdrs) waveInUnprepareHeader(m_hwi,&h,sizeof(h)); waveInClose(m_hwi); m_hwi=nullptr; }
void CALLBACK AudioCapture::WaveInCb(HWAVEIN, UINT msg, DWORD_PTR inst, DWORD_PTR p1, DWORD_PTR){ if(msg==WIM_DATA){ ((AudioCapture*)inst)->OnBufferDone((WAVEHDR*)p1); } }
void AudioCapture::OnBufferDone(WAVEHDR* hdr){ if(m_cb) m_cb((int16_t*)hdr->lpData, hdr->dwBufferLength/sizeof(int16_t)); waveInAddBuffer(m_hwi, hdr, sizeof(*hdr)); }
