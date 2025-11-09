
#pragma once
#include "pch.h"
#include "core/Pipeline.h"

class CMainDlg : public CDialogEx
{
public:
    CMainDlg() : CDialogEx(IDD_MAINDLG) {}
protected:
    virtual BOOL OnInitDialog();
    afx_msg void OnBnClickedSend();
    afx_msg void OnDestroy();
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    DECLARE_MESSAGE_MAP()
    void AppendChat(const CString& who, const CString& text);
    void UpdateVu(float v);
private:
    CRichEditCtrl m_chat; CEdit m_input; CButton m_send; CStatic m_vu; Pipeline m_pipeline;
};
