
#include "pch.h"
#include "MainDlg.h"
#include "resource.h"

BEGIN_MESSAGE_MAP(CMainDlg, CDialogEx)
    ON_BN_CLICKED(IDC_SEND, &CMainDlg::OnBnClickedSend)
    ON_WM_DESTROY()
END_MESSAGE_MAP()

BOOL CMainDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    m_chat.SubclassDlgItem(IDC_CHATBOX, this);
    m_input.SubclassDlgItem(IDC_INPUT, this);
    m_send.SubclassDlgItem(IDC_SEND, this);
    m_vu.SubclassDlgItem(IDC_VUMETER, this);

    auto onText = [this](const CString& who, const CString& text){ CString* s = new CString(who + L": " + text); PostMessageW(WM_APP+1,0,(LPARAM)s); };
    auto onVu   = [this](float v){ LPARAM lp; memcpy(&lp,&v,sizeof(float)); PostMessageW(WM_APP+2,0,lp); };

    if(!m_pipeline.Init(L"", onText, onVu)){ AppendChat(L"System", L"Init failed."); }
    else { m_pipeline.Start(); AppendChat(L"System", L"Ready. Speak into the mic..."); }
    return TRUE;
}

void CMainDlg::OnDestroy(){ m_pipeline.Stop(); CDialogEx::OnDestroy(); }
void CMainDlg::AppendChat(const CString& who, const CString& text){ m_chat.SetSel(-1,-1); CString line=who+L": "+text+L"\r\n"; m_chat.ReplaceSel(line); }
void CMainDlg::UpdateVu(float v){ CString s; s.Format(L"VU: %0.2f", v); m_vu.SetWindowTextW(s); }
void CMainDlg::OnBnClickedSend(){ CString t; m_input.GetWindowTextW(t); if(!t.IsEmpty()){ m_pipeline.EnqueueText(t); AppendChat(L"User", t); m_input.SetWindowTextW(L""); } }
BOOL CMainDlg::PreTranslateMessage(MSG* pMsg){
    if(pMsg->message==WM_APP+1){ CString* str=(CString*)pMsg->lParam; AppendChat(L"", *str); delete str; return TRUE; }
    if(pMsg->message==WM_APP+2){ float v; memcpy(&v,&pMsg->lParam,sizeof(float)); UpdateVu(v); return TRUE; }
    return CDialogEx::PreTranslateMessage(pMsg);
}
