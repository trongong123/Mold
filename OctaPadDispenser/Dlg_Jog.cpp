// Dlg_Jog.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_Jog.h"
#include "Dlg_TenKey.h"

#define TIMER_MOTOR_POS_EASY		200

// Dlg_Jog 대화 상자입니다.

IMPLEMENT_DYNAMIC(Dlg_Jog, CDialog)


Dlg_Jog::Dlg_Jog(CWnd* pParent /*=NULL*/)
	: CDialog(Dlg_Jog::IDD, pParent)
{
	m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
}

Dlg_Jog::~Dlg_Jog()
{
}

void Dlg_Jog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EBTN_H_HANDLER_EASY_Z_UP, m_ctrlBtnZUp[0]);
	DDX_Control(pDX, IDC_EBTN_H_HANDLER_EASY_Z_UP2, m_ctrlBtnZUp[1]);
	DDX_Control(pDX, IDC_EBTN_H_HANDLER_EASY_Z_UP3, m_ctrlBtnZUp[2]);
	DDX_Control(pDX, IDC_EBTN_H_HANDLER_EASY_Z_UP4, m_ctrlBtnZUp[3]);

	DDX_Control(pDX, IDC_EBTN_H_HANDLER_EASY_Z_DOWN, m_ctrlBtnZDown[0]);
	DDX_Control(pDX, IDC_EBTN_H_HANDLER_EASY_Z_DOWN2, m_ctrlBtnZDown[1]);
	DDX_Control(pDX, IDC_EBTN_H_HANDLER_EASY_Z_DOWN3, m_ctrlBtnZDown[2]);
	DDX_Control(pDX, IDC_EBTN_H_HANDLER_EASY_Z_DOWN4, m_ctrlBtnZDown[3]);

	DDX_Control(pDX, IDC_ELBL_JOG_EASY_XY_SPEED, m_ctrlElblXYSpeed);
	DDX_Control(pDX, IDC_ELBL_JOG_EASY_Z_SPEED, m_ctrlElblZSpeed[0]);
	DDX_Control(pDX, IDC_ELBL_JOG_EASY_Z_SPEED2, m_ctrlElblZSpeed[1]);
	DDX_Control(pDX, IDC_ELBL_JOG_EASY_Z_SPEED3, m_ctrlElblZSpeed[2]);
	DDX_Control(pDX, IDC_ELBL_JOG_EASY_Z_SPEED4, m_ctrlElblZSpeed[3]);


	DDX_Control(pDX, IDC_CMB_H_HANDLER_EASY_XY_SPEED, m_ctrlCmbXYSpeed);
	DDX_Control(pDX, IDC_CMB_H_HANDLER_EASY_Z_SPEED, m_ctrlCmbZSpeed);
	DDX_Control(pDX, IDC_CMB_H_HANDLER_EASY_Z_SPEED2, m_ctrlCmbZSpeed2);
	DDX_Control(pDX, IDC_CMB_H_HANDLER_EASY_Z_SPEED3, m_ctrlCmbZSpeed3);
	DDX_Control(pDX, IDC_CMB_H_HANDLER_EASY_Z_SPEED4, m_ctrlCmbZSpeed4);

	DDX_Control(pDX, IDC_EDT_EASY_CMD_POS_X, m_ctrlEdtEasyCmdPosX);
	DDX_Control(pDX, IDC_EDT_EASY_CMD_POS_Y, m_ctrlEdtEasyCmdPosY);
	DDX_Control(pDX, IDC_EDT_EASY_CMD_POS_Z, m_ctrlEdtEasyCmdPosZ);
	DDX_Control(pDX, IDC_EDT_EASY_CMD_POS_Z2, m_ctrlEdtEasyCmdPosZ2);
	DDX_Control(pDX, IDC_EDT_EASY_CMD_POS_Z3, m_ctrlEdtEasyCmdPosZ3);
	DDX_Control(pDX, IDC_EDT_EASY_CMD_POS_Z4, m_ctrlEdtEasyCmdPosZ4);

	DDX_Control(pDX, IDC_ELBL_EASY_DISP_X_P_LIMIT, m_ctrlELblEasyDispXPLimit);
	DDX_Control(pDX, IDC_ELBL_EASY_DISP_X_N_LIMIT, m_ctrlELblEasyDispXNLimit);
	DDX_Control(pDX, IDC_ELBL_EASY_DISP_Y_P_LIMIT, m_ctrlELblEasyDispYPLimit);
	DDX_Control(pDX, IDC_ELBL_EASY_DISP_Y_N_LIMIT, m_ctrlELblEasyDispYNLimit);
	DDX_Control(pDX, IDC_ELBL_EASY_DISP_Z_N_LIMIT, m_ctrlELblEasyDispZNLimit);
	DDX_Control(pDX, IDC_ELBL_EASY_DISP_Z_P_LIMIT, m_ctrlELblEasyDispZPLimit);
	DDX_Control(pDX, IDC_ELBL_EASY_DISP_Z_N_LIMIT2, m_ctrlELblEasyDispZNLimit2);
	DDX_Control(pDX, IDC_ELBL_EASY_DISP_Z_P_LIMIT2, m_ctrlELblEasyDispZPLimit2);
	DDX_Control(pDX, IDC_ELBL_EASY_DISP_Z_N_LIMIT3, m_ctrlELblEasyDispZNLimit3);
	DDX_Control(pDX, IDC_ELBL_EASY_DISP_Z_P_LIMIT3, m_ctrlELblEasyDispZPLimit3);
	DDX_Control(pDX, IDC_ELBL_EASY_DISP_Z_N_LIMIT4, m_ctrlELblEasyDispZNLimit4);
	DDX_Control(pDX, IDC_ELBL_EASY_DISP_Z_P_LIMIT4, m_ctrlELblEasyDispZPLimit4);
}


BEGIN_MESSAGE_MAP(Dlg_Jog, CDialog)
	ON_WM_TIMER()
// 	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_Y_REAR, &Dlg_Jog::OnBnClickedBtnHHandlerEasyXyRear)
// 	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_Y_FRONT, &Dlg_Jog::OnBnClickedBtnHHandlerEasyXyFront)
// 	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_X_LEFT, &Dlg_Jog::OnBnClickedBtnHHandlerEasyXLeft)
// 	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_X_RIGHT, &Dlg_Jog::OnBnClickedBtnHHandlerEasyXRight)
// 	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_Z_UP, &Dlg_Jog::OnBnClickedBtnHHandlerEasyZUp)
// 	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_Z_DOWN, &Dlg_Jog::OnBnClickedBtnHHandlerEasyZDown)

	ON_BN_CLICKED(IDC_JOG_STOP, &Dlg_Jog::OnBnClickedJogStop)

// 	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_Z_DOWN2, &Dlg_Jog::OnBnClickedBtnHHandlerEasyZDown2)
// 	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_Z_UP2, &Dlg_Jog::OnBnClickedBtnHHandlerEasyZUp2)
// 	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_Z_DOWN3, &Dlg_Jog::OnBnClickedBtnHHandlerEasyZDown3)
// 	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_Z_UP3, &Dlg_Jog::OnBnClickedBtnHHandlerEasyZUp3)
// 	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_Z_DOWN4, &Dlg_Jog::OnBnClickedBtnHHandlerEasyZDown4)
// 	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_Z_UP4, &Dlg_Jog::OnBnClickedBtnHHandlerEasyZUp4)
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(Dlg_Jog, CDialog)
	ON_EVENT(Dlg_Jog, IDC_EBTN_JOG_SELECT_RELATIVE, DISPID_CLICK, Dlg_Jog::ClickedEbtnJogModeSelect, VTS_NONE)
	ON_EVENT(Dlg_Jog, IDC_EBTN_JOG_SELECT_JOG, DISPID_CLICK, Dlg_Jog::ClickedEbtnJogModeSelect, VTS_NONE)

	ON_EVENT(Dlg_Jog, IDC_ELBL_JOG_EASY_XY_SPEED, DISPID_CLICK, Dlg_Jog::ClickedElblJogDist, VTS_NONE)
	ON_EVENT(Dlg_Jog, IDC_ELBL_JOG_EASY_Z_SPEED, DISPID_CLICK, Dlg_Jog::ClickedElblJogDist, VTS_NONE)
	ON_EVENT(Dlg_Jog, IDC_ELBL_JOG_EASY_Z_SPEED2, DISPID_CLICK, Dlg_Jog::ClickedElblJogDist, VTS_NONE)
	ON_EVENT(Dlg_Jog, IDC_ELBL_JOG_EASY_Z_SPEED3, DISPID_CLICK, Dlg_Jog::ClickedElblJogDist, VTS_NONE)
	ON_EVENT(Dlg_Jog, IDC_ELBL_JOG_EASY_Z_SPEED4, DISPID_CLICK, Dlg_Jog::ClickedElblJogDist, VTS_NONE)
	

 	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Y_REAR, DISPID_MOUSEDOWN, Dlg_Jog::MouseDownBtnJog, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Y_FRONT, DISPID_MOUSEDOWN, Dlg_Jog::MouseDownBtnJog, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_X_RIGHT, DISPID_MOUSEDOWN, Dlg_Jog::MouseDownBtnJog, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_X_LEFT, DISPID_MOUSEDOWN, Dlg_Jog::MouseDownBtnJog, VTS_I2 VTS_I2 VTS_I4 VTS_I4)

	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_UP, DISPID_MOUSEDOWN, Dlg_Jog::MouseDownBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_UP2, DISPID_MOUSEDOWN, Dlg_Jog::MouseDownBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_UP3, DISPID_MOUSEDOWN, Dlg_Jog::MouseDownBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_UP4, DISPID_MOUSEDOWN, Dlg_Jog::MouseDownBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_DOWN, DISPID_MOUSEDOWN, Dlg_Jog::MouseDownBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_DOWN2, DISPID_MOUSEDOWN, Dlg_Jog::MouseDownBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_DOWN3, DISPID_MOUSEDOWN, Dlg_Jog::MouseDownBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_DOWN4, DISPID_MOUSEDOWN, Dlg_Jog::MouseDownBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)


 	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Y_REAR, DISPID_MOUSEUP, Dlg_Jog::MouseUpBtnJog, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Y_FRONT, DISPID_MOUSEUP, Dlg_Jog::MouseUpBtnJog, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_X_RIGHT, DISPID_MOUSEUP, Dlg_Jog::MouseUpBtnJog, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_X_LEFT, DISPID_MOUSEUP, Dlg_Jog::MouseUpBtnJog, VTS_I2 VTS_I2 VTS_I4 VTS_I4)

	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_UP, DISPID_MOUSEUP, Dlg_Jog::MouseUpBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_UP2, DISPID_MOUSEUP, Dlg_Jog::MouseUpBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_UP3, DISPID_MOUSEUP, Dlg_Jog::MouseUpBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_UP4, DISPID_MOUSEUP, Dlg_Jog::MouseUpBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_DOWN, DISPID_MOUSEUP, Dlg_Jog::MouseUpBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_DOWN2, DISPID_MOUSEUP, Dlg_Jog::MouseUpBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_DOWN3, DISPID_MOUSEUP, Dlg_Jog::MouseUpBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(Dlg_Jog, IDC_EBTN_H_HANDLER_EASY_Z_DOWN4, DISPID_MOUSEUP, Dlg_Jog::MouseUpBtJogZ, VTS_I2 VTS_I2 VTS_I4 VTS_I4)

END_EVENTSINK_MAP()

BOOL Dlg_Jog::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN)
		{
			pMsg->wParam = NULL;
		}
		else if(pMsg->wParam == VK_ESCAPE)
		{
			pMsg->wParam = NULL;
		}
	}

	//////////////////////////////////////////////////////////////////////////
	//Mouse Event
// 	CRect rect;
// 	if(pMsg->message == WM_LBUTTONDOWN)
// 	{
// 		CButton *pButton = (CButton *)GetDlgItem(IDC_BTN_H_HANDLER_EASY_Y_REAR);
// 		pButton->GetWindowRect(rect);
// 		if(rect.PtInRect(pMsg->pt))
// 		{
// 			AfxMessageBox(_T("^^-"));
// 		}
// 	}
// 
// 	if(pMsg->message == WM_LBUTTONUP)
// 	{
// 		CButton *pButton = (CButton *)GetDlgItem(IDC_BTN_H_HANDLER_EASY_Y_REAR);
// 		pButton->GetWindowRect(rect);
// 		if(rect.PtInRect(pMsg->pt))
// 		{
// 			AfxMessageBox(_T("^^-"));
// 		}
// 	}


	return CDialog::PreTranslateMessage(pMsg);
}

BOOL Dlg_Jog::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_OPEN,STEP_TEMP,_T("IDD_TEACH_EASY_SETTING"),_T("Easy Setting"));

	Timer_Motor_Pos_Display();
	SetTimer(TIMER_MOTOR_POS_EASY, 500, NULL);

	CString strTemp = _T("0.000");
	m_ctrlElblXYSpeed.SetWindowText(strTemp);
	m_ctrlElblZSpeed[0].SetWindowText(strTemp);
	m_ctrlElblZSpeed[1].SetWindowText(strTemp);
	m_ctrlElblZSpeed[2].SetWindowText(strTemp);
	m_ctrlElblZSpeed[3].SetWindowText(strTemp);

// 	m_ctrlCmbXYSpeed.AddString(_T("0.001"));
// 	m_ctrlCmbXYSpeed.AddString(_T("0.01"));
// 	m_ctrlCmbXYSpeed.AddString(_T("0.05"));
// 	m_ctrlCmbXYSpeed.AddString(_T("0.10"));
// 	m_ctrlCmbXYSpeed.AddString(_T("0.50"));
// 	m_ctrlCmbXYSpeed.AddString(_T("1.00"));
// 	m_ctrlCmbXYSpeed.AddString(_T("2.00"));
// 	m_ctrlCmbXYSpeed.AddString(_T("2.5"));
// 	m_ctrlCmbXYSpeed.AddString(_T("5.00"));
// 	m_ctrlCmbXYSpeed.AddString(_T("10.00"));
// 	m_ctrlCmbXYSpeed.AddString(_T("25.00"));
// 	//m_ctrlCmbXYSpeed.AddString(_T("50.00"));
// 	//m_ctrlCmbXYSpeed.AddString(_T("100.00"));
// 	m_ctrlCmbXYSpeed.SetCurSel(5);
// 
// 	m_ctrlCmbZSpeed.AddString(_T("0.001"));
// 	m_ctrlCmbZSpeed.AddString(_T("0.01"));
// 	m_ctrlCmbZSpeed.AddString(_T("0.05"));
// 	m_ctrlCmbZSpeed.AddString(_T("0.10"));
// 	m_ctrlCmbZSpeed.AddString(_T("0.50"));
// 	m_ctrlCmbZSpeed.AddString(_T("1.00"));
// 	m_ctrlCmbZSpeed.AddString(_T("2.00"));
// 	m_ctrlCmbZSpeed.AddString(_T("5.00"));
// 	m_ctrlCmbZSpeed.AddString(_T("10.00"));
// 	m_ctrlCmbZSpeed.SetCurSel(5);
// 
// 	m_ctrlCmbZSpeed2.AddString(_T("0.001"));
// 	m_ctrlCmbZSpeed2.AddString(_T("0.01"));
// 	m_ctrlCmbZSpeed2.AddString(_T("0.05"));
// 	m_ctrlCmbZSpeed2.AddString(_T("0.10"));
// 	m_ctrlCmbZSpeed2.AddString(_T("0.50"));
// 	m_ctrlCmbZSpeed2.AddString(_T("1.00"));
// 	m_ctrlCmbZSpeed2.AddString(_T("2.00"));
// 	m_ctrlCmbZSpeed2.AddString(_T("5.00"));
// 	m_ctrlCmbZSpeed2.AddString(_T("10.00"));
// 	m_ctrlCmbZSpeed2.SetCurSel(5);
// 
// 	m_ctrlCmbZSpeed3.AddString(_T("0.001"));
// 	m_ctrlCmbZSpeed3.AddString(_T("0.01"));
// 	m_ctrlCmbZSpeed3.AddString(_T("0.05"));
// 	m_ctrlCmbZSpeed3.AddString(_T("0.10"));
// 	m_ctrlCmbZSpeed3.AddString(_T("0.50"));
// 	m_ctrlCmbZSpeed3.AddString(_T("1.00"));
// 	m_ctrlCmbZSpeed3.AddString(_T("2.00"));
// 	m_ctrlCmbZSpeed3.AddString(_T("5.00"));
// 	m_ctrlCmbZSpeed3.AddString(_T("10.00"));
// 	m_ctrlCmbZSpeed3.SetCurSel(5);
// 
// 	m_ctrlCmbZSpeed4.AddString(_T("0.001"));
// 	m_ctrlCmbZSpeed4.AddString(_T("0.01"));
// 	m_ctrlCmbZSpeed4.AddString(_T("0.05"));
// 	m_ctrlCmbZSpeed4.AddString(_T("0.10"));
// 	m_ctrlCmbZSpeed4.AddString(_T("0.50"));
// 	m_ctrlCmbZSpeed4.AddString(_T("1.00"));
// 	m_ctrlCmbZSpeed4.AddString(_T("2.00"));
// 	m_ctrlCmbZSpeed4.AddString(_T("5.00"));
// 	m_ctrlCmbZSpeed4.AddString(_T("10.00"));
// 	m_ctrlCmbZSpeed4.SetCurSel(5);

	m_nJogModeSelectNo = 0;
	UpdateJogModeDisplay();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL Dlg_Jog::DestroyWindow()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_CLOSE,STEP_TEMP,_T("IDD_TEACH_EASY_SETTING"),_T("Easy Setting"));

	KillTimer(TIMER_MOTOR_POS_EASY);

	return CDialog::DestroyWindow();
}

void Dlg_Jog::OnTimer(UINT_PTR nIDEvent)
{
	switch(nIDEvent) 
	{	
	case TIMER_MOTOR_POS_EASY:
		{
			Timer_Motor_Pos_Display();
			UpdateUseHead_EnableJOG();
		}			
		break;

	default:

		break;
	}

	CDialog::OnTimer(nIDEvent);
}

void Dlg_Jog::Timer_Motor_Pos_Display()
{
	CString strTemp = _T("");

	double dTemp_X_Min = 0.0f;
	double dTemp_X_Max = 0.0f;
	double dTemp_Y_Min = 0.0f;
	double dTemp_Y_Max = 0.0f;

	double dTemp_X_Posi = 0.0f;
	double dTemp_Y_Posi = 0.0f;
	double dTemp_Z1_Posi = 0.0f;
	double dTemp_Z2_Posi = 0.0f;
	double dTemp_Z3_Posi = 0.0f;
	double dTemp_Z4_Posi = 0.0f;

	dTemp_X_Posi = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
	dTemp_Y_Posi = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);
	dTemp_Z1_Posi = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_1]);
	dTemp_Z2_Posi = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_2]);
	dTemp_Z3_Posi = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_3]);
	dTemp_Z4_Posi = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_4]);

	strTemp.Format("%.3f", dTemp_X_Posi);
	m_ctrlEdtEasyCmdPosX.SetWindowText(strTemp);
	strTemp.Format("%.3f", dTemp_Y_Posi);
	m_ctrlEdtEasyCmdPosY.SetWindowText(strTemp);
	strTemp.Format("%.3f", dTemp_Z1_Posi);
	m_ctrlEdtEasyCmdPosZ.SetWindowText(strTemp);
	strTemp.Format("%.3f", dTemp_Z2_Posi);
	m_ctrlEdtEasyCmdPosZ2.SetWindowText(strTemp);
	strTemp.Format("%.3f", dTemp_Z3_Posi);
	m_ctrlEdtEasyCmdPosZ3.SetWindowText(strTemp);
	strTemp.Format("%.3f", dTemp_Z4_Posi);
	m_ctrlEdtEasyCmdPosZ4.SetWindowText(strTemp);

	int ret = 0;

	// Focus X Limit Display
	if(g_pDevice_Motion->CheckLimitSensor(axisX[m_iHeadNo], ERR_P_LIMIT) == ERR_P_LIMIT)
		m_ctrlELblEasyDispXPLimit.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispXPLimit.SetBackColor(WHITEGRAY);

	if(g_pDevice_Motion->CheckLimitSensor(axisX[m_iHeadNo], ERR_N_LIMIT) == ERR_N_LIMIT)
		m_ctrlELblEasyDispXNLimit.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispXNLimit.SetBackColor(WHITEGRAY);

	// Focus Y Limit Display
	if(g_pDevice_Motion->CheckLimitSensor(axisY[m_iHeadNo], ERR_P_LIMIT) == ERR_P_LIMIT)
		m_ctrlELblEasyDispYPLimit.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispYPLimit.SetBackColor(WHITEGRAY);

	if(g_pDevice_Motion->CheckLimitSensor(axisY[m_iHeadNo], ERR_N_LIMIT) == ERR_N_LIMIT)
		m_ctrlELblEasyDispYNLimit.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispYNLimit.SetBackColor(WHITEGRAY);

	// Focus Z Limit Display
	if(g_pDevice_Motion->CheckLimitSensor(axisZ[m_iHeadNo], ERR_P_LIMIT) == ERR_P_LIMIT)
		m_ctrlELblEasyDispZPLimit.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispZPLimit.SetBackColor(WHITEGRAY);

	if(g_pDevice_Motion->CheckLimitSensor(axisZ[NOZZLE_1], ERR_N_LIMIT) == ERR_N_LIMIT)
		m_ctrlELblEasyDispZNLimit.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispZNLimit.SetBackColor(WHITEGRAY);

	if(g_pDevice_Motion->CheckLimitSensor(axisZ[NOZZLE_1], ERR_P_LIMIT) == ERR_P_LIMIT)
		m_ctrlELblEasyDispZPLimit.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispZPLimit.SetBackColor(WHITEGRAY);

	if(g_pDevice_Motion->CheckLimitSensor(axisZ[NOZZLE_2], ERR_N_LIMIT) == ERR_N_LIMIT)
		m_ctrlELblEasyDispZNLimit2.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispZNLimit2.SetBackColor(WHITEGRAY);

	if(g_pDevice_Motion->CheckLimitSensor(axisZ[NOZZLE_2], ERR_P_LIMIT) == ERR_P_LIMIT)
		m_ctrlELblEasyDispZPLimit2.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispZPLimit2.SetBackColor(WHITEGRAY);

	if(g_pDevice_Motion->CheckLimitSensor(axisZ[NOZZLE_3], ERR_N_LIMIT) == ERR_N_LIMIT)
		m_ctrlELblEasyDispZNLimit3.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispZNLimit3.SetBackColor(WHITEGRAY);

	if(g_pDevice_Motion->CheckLimitSensor(axisZ[NOZZLE_3], ERR_P_LIMIT) == ERR_P_LIMIT)
		m_ctrlELblEasyDispZPLimit3.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispZPLimit3.SetBackColor(WHITEGRAY);

	if(g_pDevice_Motion->CheckLimitSensor(axisZ[NOZZLE_4], ERR_N_LIMIT) == ERR_N_LIMIT)
		m_ctrlELblEasyDispZNLimit4.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispZNLimit4.SetBackColor(WHITEGRAY);

	if(g_pDevice_Motion->CheckLimitSensor(axisZ[NOZZLE_4], ERR_P_LIMIT) == ERR_P_LIMIT)
		m_ctrlELblEasyDispZPLimit4.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispZPLimit4.SetBackColor(WHITEGRAY);
}



void Dlg_Jog::UpdateUseHead_EnableJOG()
{
	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[iHeadNo] == TRUE)
		{
			m_ctrlBtnZDown[iHeadNo].EnableWindow(TRUE);
			m_ctrlBtnZUp[iHeadNo].EnableWindow(TRUE);
		}
		else
		{
			m_ctrlBtnZDown[iHeadNo].EnableWindow(FALSE);
			m_ctrlBtnZUp[iHeadNo].EnableWindow(FALSE);
		}
	}
}

void Dlg_Jog::UpdateJogModeDisplay()
{
	if(m_nJogModeSelectNo == 0)
	{
		//RelativeMode
		((CBtnEnh *)GetDlgItem(IDC_EBTN_JOG_SELECT_RELATIVE))->SetOffice2003ColorNorth(CORNFLOWERBLUE);
		((CBtnEnh *)GetDlgItem(IDC_EBTN_JOG_SELECT_RELATIVE))->SetOffice2003ColorSouth(CORNFLOWERBLUE);
		((CBtnEnh *)GetDlgItem(IDC_EBTN_JOG_SELECT_JOG))->SetOffice2003ColorNorth(LIGHTBLUE);
		((CBtnEnh *)GetDlgItem(IDC_EBTN_JOG_SELECT_JOG))->SetOffice2003ColorSouth(LIGHTBLUE);

		//Distance Enable
		m_ctrlElblXYSpeed.EnableWindow(TRUE);
		m_ctrlElblZSpeed[0].EnableWindow(TRUE);
		m_ctrlElblZSpeed[1].EnableWindow(TRUE);
		m_ctrlElblZSpeed[2].EnableWindow(TRUE);
		m_ctrlElblZSpeed[3].EnableWindow(TRUE);

		//m_ctrlCmbXYSpeed.EnableWindow(TRUE);
// 		m_ctrlCmbZSpeed.EnableWindow(TRUE);
// 		m_ctrlCmbZSpeed2.EnableWindow(TRUE);
// 		m_ctrlCmbZSpeed3.EnableWindow(TRUE);
// 		m_ctrlCmbZSpeed4.EnableWindow(TRUE);
		
	}
	else
	{
		//Jog Mode
		((CBtnEnh *)GetDlgItem(IDC_EBTN_JOG_SELECT_RELATIVE))->SetOffice2003ColorNorth(LIGHTBLUE);
		((CBtnEnh *)GetDlgItem(IDC_EBTN_JOG_SELECT_RELATIVE))->SetOffice2003ColorSouth(LIGHTBLUE);
		((CBtnEnh *)GetDlgItem(IDC_EBTN_JOG_SELECT_JOG))->SetOffice2003ColorNorth(CORNFLOWERBLUE);
		((CBtnEnh *)GetDlgItem(IDC_EBTN_JOG_SELECT_JOG))->SetOffice2003ColorSouth(CORNFLOWERBLUE);

		//Distance Disable
		m_ctrlElblXYSpeed.EnableWindow(FALSE);
		m_ctrlElblZSpeed[0].EnableWindow(FALSE);
		m_ctrlElblZSpeed[1].EnableWindow(FALSE);
		m_ctrlElblZSpeed[2].EnableWindow(FALSE);
		m_ctrlElblZSpeed[3].EnableWindow(FALSE);


		//m_ctrlCmbXYSpeed.EnableWindow(FALSE);
// 		m_ctrlCmbZSpeed.EnableWindow(FALSE);
// 		m_ctrlCmbZSpeed2.EnableWindow(FALSE);
// 		m_ctrlCmbZSpeed3.EnableWindow(FALSE);
// 		m_ctrlCmbZSpeed4.EnableWindow(FALSE);
	}
}

void Dlg_Jog::ClickedEbtnJogModeSelect()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_JOG_SELECT_RELATIVE:		{		m_nJogModeSelectNo = 0;		}		break;
	case IDC_EBTN_JOG_SELECT_JOG:			{		m_nJogModeSelectNo = 1;		}		break;
	default:
		break;
	}

	UpdateJogModeDisplay();
}

void Dlg_Jog::ClickedElblJogDist()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	CDlg_TenKey Dlg_TenKey;
	((CBtnEnh*)GetDlgItem(nIDEvent))->GetWindowText(Dlg_TenKey.m_strOldData);

	if(Dlg_TenKey.DoModal() != IDOK) 
	{	return;		}

	if(Dlg_TenKey.m_strNewData == "")
	{	return;		}

	((CBtnEnh*)GetDlgItem(nIDEvent))->SetWindowText(Dlg_TenKey.m_strNewData);
}

void Dlg_Jog::MouseDownBtnJog(short Button, short Shift, long x, long y)
{
	if(m_nJogModeSelectNo == 0)
	{		return;		}

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_H_HANDLER_EASY_Y_REAR:
		{
			double Vel = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].SPEED_JOG_START;
			double acc  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].SPEED_JOG_ACCEL;
			double dec  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].SPEED_JOG_DECEL;

			g_pDevice_Motion->MoveJog(HEAD_Y_A, Vel, acc, dec, 1);
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Y_FRONT:
		{
			double Vel = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].SPEED_JOG_START;
			double acc  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].SPEED_JOG_ACCEL;
			double dec  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].SPEED_JOG_DECEL;

			g_pDevice_Motion->MoveJog(HEAD_Y_A, Vel, acc, dec, -1);
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_X_RIGHT:
		{
			double Vel = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].SPEED_JOG_START;
			double acc  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].SPEED_JOG_ACCEL;
			double dec  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].SPEED_JOG_DECEL;

			g_pDevice_Motion->MoveJog(HEAD_X_A, Vel, acc, dec, 1);
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_X_LEFT:
		{
			double Vel = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].SPEED_JOG_START;
			double acc  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].SPEED_JOG_ACCEL;
			double dec  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].SPEED_JOG_DECEL;

			g_pDevice_Motion->MoveJog(HEAD_X_A, Vel, acc, dec, -1);
		}
		break;
	default:
		break;
	}
}

void Dlg_Jog::MouseUpBtnJog(short Button, short Shift, long x, long y)
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	CString strTemp = _T("");
	double dTemp = 0.0;

	switch(nIDEvent)
	{
	case IDC_EBTN_H_HANDLER_EASY_Y_REAR:
		{
			if(m_nJogModeSelectNo != 0)
			{
				//Jog Stop
				g_pDevice_Motion->MoveStop(HEAD_Y_A);
			}
			else
			{
				//Relative
				((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_EASY_XY_SPEED))->GetWindowText(strTemp);
				dTemp = atof(strTemp);

// 				double dTemp = 0.0;
// 				int nCurSel = m_ctrlCmbXYSpeed.GetCurSel();
// 
// 				CString strTemp;
// 				m_ctrlCmbXYSpeed.GetLBText(nCurSel, strTemp);
// 
// 				dTemp = atof(strTemp);

				if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
				if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

				double dVel = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_JOG_START;	
				double acc  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_JOG_ACCEL;
				double dec  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_JOG_DECEL;

				g_pDevice_Motion->MoveInc(axisY[m_iHeadNo], dTemp, dVel, acc, dec, 100, FALSE);
			}
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Y_FRONT:
		{
			if(m_nJogModeSelectNo != 0)
			{
				//Jog Stop
				g_pDevice_Motion->MoveStop(HEAD_Y_A);
			}
			else
			{
				//Relative
				((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_EASY_XY_SPEED))->GetWindowText(strTemp);
				dTemp = atof(strTemp);

// 				double dTemp = 0.0;
// 				int nCurSel = m_ctrlCmbXYSpeed.GetCurSel();
// 
// 				CString strTemp;
// 				m_ctrlCmbXYSpeed.GetLBText(nCurSel, strTemp);
// 
// 				dTemp = atof(strTemp);

				if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
				if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

				double dVel = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_JOG_START;	
				double acc  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_JOG_ACCEL;
				double dec  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_JOG_DECEL;

				g_pDevice_Motion->MoveInc(axisY[m_iHeadNo], -dTemp, dVel, acc, dec, 100, FALSE);
			}
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_X_RIGHT:
		{
			if(m_nJogModeSelectNo != 0)
			{
				//Jog Stop
				g_pDevice_Motion->MoveStop(HEAD_X_A);
			}
			else
			{
				//Relative
				((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_EASY_XY_SPEED))->GetWindowText(strTemp);
				dTemp = atof(strTemp);

// 				double dTemp = 0.0;
// 				int nCurSel = m_ctrlCmbXYSpeed.GetCurSel();
// 
// 				CString strTemp;
// 				m_ctrlCmbXYSpeed.GetLBText(nCurSel, strTemp);
// 
// 				dTemp = atof(strTemp);

				if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
				if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

				double dVel = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_JOG_START;	
				double acc  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_JOG_ACCEL;
				double dec  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_JOG_DECEL;

				g_pDevice_Motion->MoveInc(axisX[m_iHeadNo], dTemp, dVel, acc, dec, 100, FALSE);
			}
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_X_LEFT:
		{
			if(m_nJogModeSelectNo != 0)
			{
				//Jog Stop
				g_pDevice_Motion->MoveStop(HEAD_X_A);
			}
			else
			{
				//Relative				
				((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_EASY_XY_SPEED))->GetWindowText(strTemp);
				dTemp = atof(strTemp);
// 				int nCurSel = m_ctrlCmbXYSpeed.GetCurSel();
// 				m_ctrlCmbXYSpeed.GetLBText(nCurSel, strTemp);
// 				dTemp = atof(strTemp);

				if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
				if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

				double dVel = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_JOG_START;	
				double acc  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_JOG_ACCEL;
				double dec  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_JOG_DECEL;

				g_pDevice_Motion->MoveInc(axisX[m_iHeadNo], -dTemp, dVel, acc, dec, 100, FALSE);
			}
		}
		break;
	default:
		break;
	}
}

void Dlg_Jog::MouseDownBtJogZ(short Button, short Shift, long x, long y)
{
	if(m_nJogModeSelectNo == 0)
	{		return;		}

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_H_HANDLER_EASY_Z_UP:
		{
			double Vel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_START;
			double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_ACCEL;
			double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_DECEL;

			g_pDevice_Motion->MoveJog(axisZ[NOZZLE_1], Vel, acc, dec, 1);
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_DOWN:
		{
			double Vel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_START;
			double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_ACCEL;
			double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_DECEL;

			g_pDevice_Motion->MoveJog(axisZ[NOZZLE_1], Vel, acc, dec, -1);
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_UP2:
		{
			double Vel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_START;
			double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_ACCEL;
			double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_DECEL;

			g_pDevice_Motion->MoveJog(axisZ[NOZZLE_2], Vel, acc, dec, 1);
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_DOWN2:
		{
			double Vel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_START;
			double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_ACCEL;
			double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_DECEL;

			g_pDevice_Motion->MoveJog(axisZ[NOZZLE_2], Vel, acc, dec, -1);
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_UP3:
		{
			double Vel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_START;
			double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_ACCEL;
			double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_DECEL;

			g_pDevice_Motion->MoveJog(axisZ[NOZZLE_3], Vel, acc, dec, 1);
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_DOWN3:
		{
			double Vel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_START;
			double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_ACCEL;
			double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_DECEL;

			g_pDevice_Motion->MoveJog(axisZ[NOZZLE_3], Vel, acc, dec, -1);
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_UP4:
		{
			double Vel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_START;
			double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_ACCEL;
			double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_DECEL;

			g_pDevice_Motion->MoveJog(axisZ[NOZZLE_4], Vel, acc, dec, 1);
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_DOWN4:
		{
			double Vel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_START;
			double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_ACCEL;
			double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_DECEL;

			g_pDevice_Motion->MoveJog(axisZ[NOZZLE_4], Vel, acc, dec, -1);
		}
		break;
	default:
		break;
	}
}

void Dlg_Jog::MouseUpBtJogZ( short Button, short Shift, long x, long y )
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	CString strTemp = _T("");
	double dTemp = 0.0;

	switch(nIDEvent)
	{
	case IDC_EBTN_H_HANDLER_EASY_Z_UP:
		{
			if(m_nJogModeSelectNo != 0)
			{
				//Jog Stop
				g_pDevice_Motion->MoveStop(axisZ[NOZZLE_1]);
			}
			else
			{
				//Relative
				((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_EASY_Z_SPEED))->GetWindowText(strTemp);
				dTemp = atof(strTemp);

				if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
				if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

				double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_START;	
				double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_ACCEL;
				double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_DECEL;

				g_pDevice_Motion->MoveInc(axisZ[NOZZLE_1], dTemp, dVel, acc, dec, 100, FALSE);
			}
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_DOWN:
		{
			if(m_nJogModeSelectNo != 0)
			{
				//Jog Stop
				g_pDevice_Motion->MoveStop(axisZ[NOZZLE_1]);
			}
			else
			{
				//Relative
				((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_EASY_Z_SPEED))->GetWindowText(strTemp);
				dTemp = atof(strTemp);

				if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
				if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

				double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_START;	
				double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_ACCEL;
				double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_DECEL;

				g_pDevice_Motion->MoveInc(axisZ[NOZZLE_1], -dTemp, dVel, acc, dec, 100, FALSE);
			}
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_UP2:
		{
			if(m_nJogModeSelectNo != 0)
			{
				//Jog Stop
				g_pDevice_Motion->MoveStop(axisZ[NOZZLE_2]);
			}
			else
			{
				//Relative
				((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_EASY_Z_SPEED2))->GetWindowText(strTemp);
				dTemp = atof(strTemp);

				if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
				if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

				double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_START;	
				double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_ACCEL;
				double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_DECEL;

				g_pDevice_Motion->MoveInc(axisZ[NOZZLE_2], dTemp, dVel, acc, dec, 100, FALSE);
			}
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_DOWN2:
		{
			if(m_nJogModeSelectNo != 0)
			{
				//Jog Stop
				g_pDevice_Motion->MoveStop(axisZ[NOZZLE_2]);
			}
			else
			{
				//Relative
				((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_EASY_Z_SPEED2))->GetWindowText(strTemp);
				dTemp = atof(strTemp);

				if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
				if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

				double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_START;	
				double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_ACCEL;
				double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_DECEL;

				g_pDevice_Motion->MoveInc(axisZ[NOZZLE_2], -dTemp, dVel, acc, dec, 100, FALSE);
			}
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_UP3:
		{
			if(m_nJogModeSelectNo != 0)
			{
				//Jog Stop
				g_pDevice_Motion->MoveStop(axisZ[NOZZLE_3]);
			}
			else
			{
				//Relative
				((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_EASY_Z_SPEED3))->GetWindowText(strTemp);
				dTemp = atof(strTemp);

				if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
				if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

				double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_START;	
				double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_ACCEL;
				double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_DECEL;

				g_pDevice_Motion->MoveInc(axisZ[NOZZLE_3], dTemp, dVel, acc, dec, 100, FALSE);
			}
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_DOWN3:
		{
			if(m_nJogModeSelectNo != 0)
			{
				//Jog Stop
				g_pDevice_Motion->MoveStop(axisZ[NOZZLE_3]);
			}
			else
			{
				//Relative
				((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_EASY_Z_SPEED3))->GetWindowText(strTemp);
				dTemp = atof(strTemp);

				if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
				if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

				double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_START;	
				double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_ACCEL;
				double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_DECEL;

				g_pDevice_Motion->MoveInc(axisZ[NOZZLE_3], -dTemp, dVel, acc, dec, 100, FALSE);
			}
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_UP4:
		{
			if(m_nJogModeSelectNo != 0)
			{
				//Jog Stop
				g_pDevice_Motion->MoveStop(axisZ[NOZZLE_4]);
			}
			else
			{
				//Relative
				((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_EASY_Z_SPEED4))->GetWindowText(strTemp);
				dTemp = atof(strTemp);

				if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
				if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

				double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_START;	
				double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_ACCEL;
				double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_DECEL;

				g_pDevice_Motion->MoveInc(axisZ[NOZZLE_4], dTemp, dVel, acc, dec, 100, FALSE);
			}
		}
		break;
	case IDC_EBTN_H_HANDLER_EASY_Z_DOWN4:
		{
			if(m_nJogModeSelectNo != 0)
			{
				//Jog Stop
				g_pDevice_Motion->MoveStop(axisZ[NOZZLE_4]);
			}
			else
			{
				//Relative
				((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_EASY_Z_SPEED4))->GetWindowText(strTemp);
				dTemp = atof(strTemp);

				if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
				if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

				double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_START;	
				double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_ACCEL;
				double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_DECEL;

				g_pDevice_Motion->MoveInc(axisZ[NOZZLE_4], -dTemp, dVel, acc, dec, 100, FALSE);
			}
		}
		break;
	default:
		break;
	}
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
//// 7. Motor Move
//
void Dlg_Jog::OnBnClickedBtnHHandlerEasyXLeft()
{
	//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : X Left Started by User"));

	double dTemp = 0.0;
	int nCurSel = m_ctrlCmbXYSpeed.GetCurSel();

	CString strTemp;
	m_ctrlCmbXYSpeed.GetLBText(nCurSel, strTemp);

	dTemp = atof(strTemp);

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double dVel = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_JOG_START;	
	double acc  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_JOG_DECEL;
	
	g_pDevice_Motion->MoveInc(axisX[m_iHeadNo], -dTemp, dVel, acc, dec, 100, FALSE);
}

void Dlg_Jog::OnBnClickedBtnHHandlerEasyXRight()
{
	//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : X Right Started by User"));

	double dTemp = 0.0;
	int nCurSel = m_ctrlCmbXYSpeed.GetCurSel();

	CString strTemp;
	m_ctrlCmbXYSpeed.GetLBText(nCurSel, strTemp);

	dTemp = atof(strTemp);

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double dVel = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_JOG_START;	
	double acc  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveInc(axisX[m_iHeadNo], dTemp, dVel, acc, dec, 100, FALSE);
}

void Dlg_Jog::OnBnClickedBtnHHandlerEasyXyFront()
{
	//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Xy Front Started by User"));

	double dTemp = 0.0;
	int nCurSel = m_ctrlCmbXYSpeed.GetCurSel();

	CString strTemp;
	m_ctrlCmbXYSpeed.GetLBText(nCurSel, strTemp);

	dTemp = atof(strTemp);

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double dVel = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_JOG_START;	
	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveInc(axisY[m_iHeadNo], -dTemp, dVel, acc, dec, 100, FALSE);
}

void Dlg_Jog::OnBnClickedBtnHHandlerEasyXyRear()
{
	//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Xy Rear Started by User"));

	double dTemp = 0.0;
	int nCurSel = m_ctrlCmbXYSpeed.GetCurSel();

	CString strTemp;
	m_ctrlCmbXYSpeed.GetLBText(nCurSel, strTemp);

	dTemp = atof(strTemp);

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double dVel = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_JOG_START;	
	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveInc(axisY[m_iHeadNo], dTemp, dVel, acc, dec, 100, FALSE);

	UpdateData(TRUE);
}

void Dlg_Jog::OnBnClickedBtnHHandlerEasyZUp()
{
	//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Z Up Started by User"));

	double dTemp = 0.0;
	int nCurSel = m_ctrlCmbZSpeed.GetCurSel();

	CString strTemp;
	m_ctrlCmbZSpeed.GetLBText(nCurSel, strTemp);

	dTemp = atof(strTemp);

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_START;	
	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveInc(axisZ[NOZZLE_1], dTemp, dVel, acc, dec, 100, FALSE);

	UpdateData(TRUE);
} 

void Dlg_Jog::OnBnClickedBtnHHandlerEasyZDown()
{
	//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Z Down Started by User"));

	double dTemp = 0.0;
	int nCurSel = m_ctrlCmbZSpeed.GetCurSel();

	CString strTemp;
	m_ctrlCmbZSpeed.GetLBText(nCurSel, strTemp);

	dTemp = atof(strTemp);

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_START;	
	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveInc(axisZ[NOZZLE_1], -dTemp, dVel, acc, dec, 100, FALSE);

	UpdateData(TRUE);
}

//void Dlg_Jog::OnBnClickedHome()
//{
//	switch(GetFocus()->GetDlgCtrlID())
//	{
//	case IDC_HOME_X:	
//		{	
//			if(AfxMessageBox(_T("Do you want to start Home motion ?"), MB_YESNO) == IDNO)
//			{	return;	}
//
//			if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;
//
//			g_pDevice_Motion->ServoEnable(axisX[m_iHeadNo], TRUE);
//			Sleep(100);
//			g_pDevice_Motion->HomeStart(axisX[m_iHeadNo]);
//		}	
//		break;
//	case IDC_HOME_Y:	
//		{	
//			if(AfxMessageBox(_T("Do you want to start Home motion ?"), MB_YESNO) == IDNO)
//			{	return;	}
//			if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;
//
//			g_pDevice_Motion->ServoEnable(axisY[m_iHeadNo], TRUE);
//			Sleep(100);
//			g_pDevice_Motion->HomeStart(axisY[m_iHeadNo]);
//		}	
//		break;
//	case IDC_HOME_Z:	
//		{	
//			if(AfxMessageBox(_T("Do you want to start Home motion ?"), MB_YESNO) == IDNO)
//			{	return;	}
//			if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;
//
//			//일단 모든 head 원점//
//			for(int i = 0; i < NOZZLE_MAX; i++)
//			{
//				g_pDevice_Motion->ServoEnable(axisZ[i], TRUE);
//				Sleep(100);
//			}
//			for(int i = 0; i < NOZZLE_MAX; i++)
//			{
//				g_pDevice_Motion->HomeStart(axisZ[i]);
//			}
//		}	
//		break;
//
//	default:
//		break;
//	}
//	
//}

void Dlg_Jog::OnBnClickedJogStop()
{
	g_pDevice_Motion->MoveStop(axisX[m_iHeadNo]);
	g_pDevice_Motion->MoveStop(axisY[m_iHeadNo]);

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		g_pDevice_Motion->MoveStop(axisZ[i]);
	}

	g_pDevice_Motion->MoveStop_All();
}

//void Dlg_Jog::OnBnClicked65535()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//}

void Dlg_Jog::OnBnClickedBtnHHandlerEasyZDown2()
{
	//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Z Down Started by User"));

	double dTemp = 0.0;
	int nCurSel = m_ctrlCmbZSpeed2.GetCurSel();

	CString strTemp;
	m_ctrlCmbZSpeed2.GetLBText(nCurSel, strTemp);

	dTemp = atof(strTemp);

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_START;	
	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveInc(axisZ[NOZZLE_2], -dTemp, dVel, acc, dec, 100, FALSE);

	UpdateData(TRUE);
}

void Dlg_Jog::OnBnClickedBtnHHandlerEasyZUp2()
{
	//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Z Up Started by User"));

	double dTemp = 0.0;
	int nCurSel = m_ctrlCmbZSpeed2.GetCurSel();

	CString strTemp;
	m_ctrlCmbZSpeed2.GetLBText(nCurSel, strTemp);

	dTemp = atof(strTemp);

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_START;	
	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveInc(axisZ[NOZZLE_2], dTemp, dVel, acc, dec, 100, FALSE);

	UpdateData(TRUE);
}

void Dlg_Jog::OnBnClickedBtnHHandlerEasyZDown3()
{
	//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Z Down Started by User"));

	double dTemp = 0.0;
	int nCurSel = m_ctrlCmbZSpeed3.GetCurSel();

	CString strTemp;
	m_ctrlCmbZSpeed3.GetLBText(nCurSel, strTemp);

	dTemp = atof(strTemp);

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_START;	
	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveInc(axisZ[NOZZLE_3], -dTemp, dVel, acc, dec, 100, FALSE);

	UpdateData(TRUE);
}

void Dlg_Jog::OnBnClickedBtnHHandlerEasyZUp3()
{
	//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Z Up Started by User"));

	double dTemp = 0.0;
	int nCurSel = m_ctrlCmbZSpeed3.GetCurSel();

	CString strTemp;
	m_ctrlCmbZSpeed3.GetLBText(nCurSel, strTemp);

	dTemp = atof(strTemp);

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_START;	
	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveInc(axisZ[NOZZLE_3], dTemp, dVel, acc, dec, 100, FALSE);

	UpdateData(TRUE);
}

void Dlg_Jog::OnBnClickedBtnHHandlerEasyZDown4()
{
	//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Z Down Started by User"));

	double dTemp = 0.0;
	int nCurSel = m_ctrlCmbZSpeed4.GetCurSel();

	CString strTemp;
	m_ctrlCmbZSpeed4.GetLBText(nCurSel, strTemp);

	dTemp = atof(strTemp);

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_START;	
	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveInc(axisZ[NOZZLE_4], -dTemp, dVel, acc, dec, 100, FALSE);

	UpdateData(TRUE);
}

void Dlg_Jog::OnBnClickedBtnHHandlerEasyZUp4()
{
	//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Z Up Started by User"));

	double dTemp = 0.0;
	int nCurSel = m_ctrlCmbZSpeed4.GetCurSel();

	CString strTemp;
	m_ctrlCmbZSpeed4.GetLBText(nCurSel, strTemp);

	dTemp = atof(strTemp);

	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_START;	
	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveInc(axisZ[NOZZLE_4], dTemp, dVel, acc, dec, 100, FALSE);

	UpdateData(TRUE);
}
