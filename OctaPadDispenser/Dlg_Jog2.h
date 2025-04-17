#pragma once

#include "Control_ETC/3DBtnEnh/BtnEnh.h"

#define TIMER_MOTOR_SENSOR		201
#define TIMER_BTN_CONTROL_RUN	202


// CDlg_Jog2 대화 상자입니다.

class CDlg_Jog2 : public CDialog
{
	DECLARE_DYNAMIC(CDlg_Jog2)

public:
	CDlg_Jog2(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_Jog2();
	virtual BOOL DestroyWindow();

	double m_dVel;	
	double m_acc;
	double m_dec;


// 대화 상자 데이터입니다.
	enum { IDD = IDD_JOG2 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	DECLARE_EVENTSINK_MAP()
	void ClickEbtnJogSpeed();
	void ButtonActivation(BOOL bActvation);

	void UpdateSelectedLevel();

	void Timer_Motor_Sensor_Display();

	int m_iSpeedLevel;
	CBtnEnh m_ctrlSpeedLevel[6];

	CBtnEnh m_ctrlDirectBtn[13];

	CBtnEnh m_ctrlELblEasyDispXPLimit;
	CBtnEnh m_ctrlELblEasyDispXNLimit;
	CBtnEnh m_ctrlELblEasyDispYPLimit;
	CBtnEnh m_ctrlELblEasyDispYNLimit;
	CBtnEnh m_ctrlELblEasyDispZPLimit;
	CBtnEnh m_ctrlELblEasyDispZNLimit;
	CBtnEnh m_ctrlELblEasyDispZPLimit2;
	CBtnEnh m_ctrlELblEasyDispZNLimit2;
	CBtnEnh m_ctrlELblEasyDispZPLimit3;
	CBtnEnh m_ctrlELblEasyDispZNLimit3;
	CBtnEnh m_ctrlELblEasyDispZPLimit4;
	CBtnEnh m_ctrlELblEasyDispZNLimit4;

	virtual BOOL OnInitDialog();

	void MouseDownBtnJogXLeft(short Button, short Shift, long x, long y);
	void MouseDownBtnJogXRight(short Button, short Shift, long x, long y);
	void MouseUpBtnJogX(short Button, short Shift, long x, long y);
	void MouseDownBtnJogYRear(short Button, short Shift, long x, long y);
	void MouseDownBtnJogYFront(short Button, short Shift, long x, long y);
	void MouseUpBtnJogY(short Button, short Shift, long x, long y);
	void MouseDownBtnJogZUp1(short Button, short Shift, long x, long y);
	void MouseDownBtnJogZDown1(short Button, short Shift, long x, long y);
	void MouseUpBtnJogZ1(short Button, short Shift, long x, long y);
	void MouseDownBtnJogZUp2(short Button, short Shift, long x, long y);
	void MouseDownBtnJogZDown2(short Button, short Shift, long x, long y);
	void MouseUpBtnJogZ2(short Button, short Shift, long x, long y);
	void MouseDownBtnJogZUp3(short Button, short Shift, long x, long y);
	void MouseDownBtnJogZDown3(short Button, short Shift, long x, long y);
	void MouseUpBtnJogZ3(short Button, short Shift, long x, long y);
	void MouseDownBtnJogZUp4(short Button, short Shift, long x, long y);
	void MouseDownBtnJogZDown4(short Button, short Shift, long x, long y);
	void MouseUpBtnJogZ4(short Button, short Shift, long x, long y);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	void ClickEbtnJogStop();
};
