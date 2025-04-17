#pragma once

#include "DefGraphic.h"
#include "Control_ETC/3DBtnEnh/BtnEnh.h"
#include "afxwin.h"

#define UPDATE_TIMER_2			100
#define MAX_MODULE_IO_NO		32
#define MAX_INPUT_NO			32
#define MAX_OUTPUT_NO			32

// CDlg_HandlerDIOControl 대화 상자입니다.

class CDlg_HandlerDIOControl : public CDialog
{
	DECLARE_DYNAMIC(CDlg_HandlerDIOControl)

public:
	CDlg_HandlerDIOControl(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_HandlerDIOControl();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_IO_CONTROL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
//	afx_msg void OnBnClickedOk();
	CBtnEnh m_LedInput[MAX_INPUT_NO];
	CBtnEnh m_LedOutput[MAX_OUTPUT_NO];
	afx_msg void OnBnClickedBttnOut();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	DECLARE_EVENTSINK_MAP()
	void ClickEbtnHandlerIoControlClose();
	virtual BOOL DestroyWindow();
};
