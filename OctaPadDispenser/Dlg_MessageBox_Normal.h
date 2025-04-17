#pragma once

#include "Control_ETC/3DBtnEnh/BtnEnh.h"

// CDlg_MessageBox_Normal 대화 상자입니다.

class CDlg_MessageBox_Normal : public CDialog
{
	DECLARE_DYNAMIC(CDlg_MessageBox_Normal)

public:
	CDlg_MessageBox_Normal(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_MessageBox_Normal();

	CBtnEnh m_ctrl_Msg;
	CBtnEnh m_ctrl_OK;
	CBtnEnh m_ctrl_Calcel;

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_MESSAGE_BOX_NORMAL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.


	CString m_strMsg;
	BOOL m_bShow_OK;
	BOOL m_bShow_Cancel;

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

	BOOL Set_MB_Param(CString strMsg, BOOL bShow_OK, BOOL bShow_Cancel, double dTime_Buzzer_sec, double dTime_Flicker_sec);

	BOOL m_bClicked_OK;		//창 종료 시, 작업자 선택정보 저장 및 전달
	BOOL m_bClicked_Cancel;	//창 종료 시, 작업자 선택정보 저장 및 전달
	DWORD m_dwStartTime;
	DWORD m_dwResetTime;

	BOOL m_bUseModaless;

	virtual BOOL PreTranslateMessage(MSG* pMsg);

	DECLARE_EVENTSINK_MAP()
	void ClickEbtnMessageBoxOk();
	void ClickEbtnMessageBoxCancel();
};
