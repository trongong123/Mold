#ifndef __DLG_JOG_H__
#define	__DLG_JOG_H__

#pragma once

#include "Control_ETC/3DBtnEnh/BtnEnh.h"

#include "resource.h"	// IDDJOG 에러 발생으로 추가...

// Dlg_Jog 대화 상자입니다.

class Dlg_Jog : public CDialog
{
	DECLARE_DYNAMIC(Dlg_Jog)

public:
	Dlg_Jog(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~Dlg_Jog();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_JOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	DECLARE_EVENTSINK_MAP()

public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

	void Timer_Motor_Pos_Display();
	void UpdateUseHead_EnableJOG();
	void UpdateJogModeDisplay();

	void ClickedEbtnJogModeSelect();

	void ClickedElblJogDist();

	void MouseDownBtnJog(short Button, short Shift, long x, long y);
	void MouseUpBtnJog(short Button, short Shift, long x, long y);
	
	void MouseDownBtJogZ(short Button, short Shift, long x, long y);
	void MouseUpBtJogZ(short Button, short Shift, long x, long y);


	int	m_iHeadNo;		// 현재 설정 중인 Head 번호

	int m_nJogModeSelectNo;

// 	CButton	m_ctrlBtnZUp;
// 	CButton	m_ctrlBtnZDown;	
// 	CButton	m_ctrlBtnZUp2;
// 	CButton	m_ctrlBtnZDown2;	
// 	CButton	m_ctrlBtnZUp3;
// 	CButton	m_ctrlBtnZDown3;	
// 	CButton	m_ctrlBtnZUp4;
// 	CButton	m_ctrlBtnZDown4;

	CBtnEnh	m_ctrlBtnZUp[4];
	CBtnEnh	m_ctrlBtnZDown[4];

	CBtnEnh m_ctrlElblXYSpeed;
	CBtnEnh m_ctrlElblZSpeed[4];

	CComboBox m_ctrlCmbXYSpeed;
	CComboBox m_ctrlCmbZSpeed;
	CComboBox m_ctrlCmbZSpeed2;
	CComboBox m_ctrlCmbZSpeed3;
	CComboBox m_ctrlCmbZSpeed4;

	CEdit m_ctrlEdtEasyCmdPosX;
	CEdit m_ctrlEdtEasyCmdPosY;
	CEdit m_ctrlEdtEasyCmdPosZ;
	CEdit m_ctrlEdtEasyCmdPosZ2;
	CEdit m_ctrlEdtEasyCmdPosZ3;
	CEdit m_ctrlEdtEasyCmdPosZ4;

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


	afx_msg void OnTimer(UINT_PTR nIDEvent);

	afx_msg void OnBnClickedBtnHHandlerEasyXyRear();
	afx_msg void OnBnClickedBtnHHandlerEasyXyFront();
	afx_msg void OnBnClickedBtnHHandlerEasyXLeft();
	afx_msg void OnBnClickedBtnHHandlerEasyXRight();
	afx_msg void OnBnClickedBtnHHandlerEasyZUp();
	afx_msg void OnBnClickedBtnHHandlerEasyZDown();
	//afx_msg void OnBnClickedHome();
	afx_msg void OnBnClickedJogStop();

	

	afx_msg void OnBnClickedBtnHHandlerEasySDown();
	afx_msg void OnBnClickedBtnHHandlerEasySUp();
	//afx_msg void OnBnClicked65535();
	afx_msg void OnBnClickedBtnHHandlerEasyZDown2();
	afx_msg void OnBnClickedBtnHHandlerEasyZUp2();
	afx_msg void OnBnClickedBtnHHandlerEasyZDown3();
	afx_msg void OnBnClickedBtnHHandlerEasyZUp3();
	afx_msg void OnBnClickedBtnHHandlerEasyZDown4();
	afx_msg void OnBnClickedBtnHHandlerEasyZUp4();
};



#endif