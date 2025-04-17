#pragma once

#include "Control_ETC/3DBtnEnh/BtnEnh.h"

#define TIMER_DISPLAY_AXIS_STATUS	10
#define TIMER_LED_FLICKER_RESET		11
#define TIMER_PROCESS_INIT_STATUS	12

// 1: +PLIM // 2: +NLIM  // 3: +- All LIM
// #define LIMIT_NO		0
// #define LIMIT_P			1
// #define LIMIT_N			2
// #define LIMIT_ALL		3


// CDlg_HandlerINIT 대화 상자입니다.

class CDlg_HandlerINIT : public CDialog
{
	DECLARE_DYNAMIC(CDlg_HandlerINIT)

public:
	CDlg_HandlerINIT(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_HandlerINIT();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_MOTOR_INITIAL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	DECLARE_EVENTSINK_MAP()
	//	void ClickEbtnInitClose();
	void ClickEbtnHandlerInitClose();
	void ClickEbtnHandlerInitAllSelect();
	void ClickEbtnHandlerInitAllCancel();
	void ClickEbtnHandlerInitStart();
	void ClickEbtnHandlerInitAxis();
	virtual BOOL DestroyWindow();

public:
	int m_nSPDHomeStatus[2][NOZZLE_MAX];
	int m_nProcessValue;
	int m_nProcessValue_SPD;
	CBtnEnh m_ProgressHoming;
	CBtnEnh m_ProgressHoming2;
	CBtnEnh m_ctrlElblHomeStatusDisplay;
	CBtnEnh m_ctrlElblHomeStatusDisplay2;

	CBtnEnh m_ctrlElbl_Axis[6];
	CBtnEnh m_ctrlElbl_ServoOn[6];
	CBtnEnh m_ctrlElbl_Alarm[6];
	CBtnEnh m_ctrlElbl_HomeStatus[6];
	CBtnEnh m_ctrlElbl_PLimit[6];
	CBtnEnh m_ctrlElbl_NLimit[6];
	BOOL	m_bMotorSelected[6];

	CBtnEnh m_ctrlElbl_SPDAxis[2][4];

	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	void ClickEbtnHandlerInitAlarmReset();
	void ClickEbtnHandlerInitServoOn();
	void ClickEbtnHandlerInitServoOff();

	void MoveDippingPos();

	DWORD m_dwStartTime;

	afx_msg LRESULT UpdateHomeProcess(WPARAM wParam, LPARAM lParam);
	void Display_Progress(CString strText, int nValue);
	void Display_Progress2(CString strText, int nValue);
};
