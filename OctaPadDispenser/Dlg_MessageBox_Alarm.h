#pragma once

#include "Control_ETC/3DBtnEnh/BtnEnh.h"

// CDlg_MessageBox_Alarm 대화 상자입니다.

class CDlg_MessageBox_Alarm : public CDialog
{
	DECLARE_DYNAMIC(CDlg_MessageBox_Alarm)

public:
	CDlg_MessageBox_Alarm(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_MessageBox_Alarm();

	CBtnEnh m_ctrl_Msg;
	CBtnEnh m_ctrl_OK;
	CBtnEnh m_ctrl_Calcel;
	CBtnEnh m_ctrl_Reset;
	CBtnEnh m_ctrl_Close;

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_MESSAGE_BOX_ALARM };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	CString m_strMsg;
	BOOL m_bOK;
	BOOL m_bCancel;
	BOOL m_bReset;
	BOOL m_bClose;
	DWORD m_dwFlickerTime;	//LED Flicker 시간
	DWORD m_dwBuzzerTime;	//Buzzer 시간

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	BOOL Set_MB_Param(CString strMsg, BOOL bOK, BOOL bCancel, BOOL bReset, BOOL bClose, double dTime_Buzzer_sec, double dTime_Flicker_sec);


	BOOL m_bClicked_OK;		//창 종료 시, 작업자 선택정보 저장 및 전달
	BOOL m_bClicked_Cancel;	//창 종료 시, 작업자 선택정보 저장 및 전달

	BOOL m_bClicked_Reset;	//창 종료 시, 작업자 선택정보 저장 및 전달
	BOOL m_bClicked_Close;	//창 종료 시, 작업자 선택정보 저장 및 전달

	DWORD m_dwStartTime;
	DWORD m_dwResetTime;

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	DECLARE_EVENTSINK_MAP()
	void ClickEbtnMessageBoxOk();
	void ClickEbtnMessageBoxCancel();

	void ClickEbtnMessageBoxReset();
	void ClickEbtnMessageBoxClose();
};
