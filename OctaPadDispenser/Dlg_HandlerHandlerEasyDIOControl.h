#pragma once

#include "DefGraphic.h"
#include "Control_ETC/3DBtnEnh/BtnEnh.h"
#include "afxwin.h"

#define UPDATE_TIMER			100
#define MAX_FAS_IO_NO			24
#define MAX_MODULE_IO_NO		32
#define MAX_IO_NO				56

#define MAX_MODULE_IO_NO		56
#define MAX_IO_NO				56

// CDlg_HandlerHandlerEasyDIOControl 대화 상자입니다.

class CDlg_HandlerHandlerEasyDIOControl : public CDialog
{
	DECLARE_DYNAMIC(CDlg_HandlerHandlerEasyDIOControl)

public:
	CDlg_HandlerHandlerEasyDIOControl(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_HandlerHandlerEasyDIOControl();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENU_HANDLER_HANDLER_EASY_DIO_CONTROL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	CBtnEnh m_LedSigInput[MAX_IO_NO];
	CBtnEnh m_LedSigOutput[MAX_IO_NO];

	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedBtnOutput();
	afx_msg void OnBnClickedBtnOutput156();
//	afx_msg void OnBnClickedBtnOutput149();
private:
	CButton IDC_BNT_OUTPUT1_49;
};
