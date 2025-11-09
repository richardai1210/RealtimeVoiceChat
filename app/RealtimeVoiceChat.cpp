
#include "pch.h"
#include "framework.h"
#include "resource.h"
#include "Theme.h"
#include "MainDlg.h"

class CRealtimeVoiceChatApp : public CWinApp
{
public:
    virtual BOOL InitInstance();
    virtual int ExitInstance();
};

CRealtimeVoiceChatApp theApp;

BOOL CRealtimeVoiceChatApp::InitInstance()
{
    INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_WIN95_CLASSES|ICC_BAR_CLASSES};
    InitCommonControlsEx(&icc);
    CWinApp::InitInstance();
    Theme::EnableDark();
    AfxInitRichEdit5();
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    CMainDlg dlg;
    m_pMainWnd = &dlg;
    dlg.DoModal();
    return FALSE;
}

int CRealtimeVoiceChatApp::ExitInstance()
{
    CoUninitialize();
    return CWinApp::ExitInstance();
}
