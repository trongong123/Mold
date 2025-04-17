// Dlg_Jog2.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_Jog2.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"


// CDlg_Jog2 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_Jog2, CDialog)

CDlg_Jog2::CDlg_Jog2(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_Jog2::IDD, pParent)
{
	m_iSpeedLevel = 2;
}

CDlg_Jog2::~CDlg_Jog2()
{
}

void CDlg_Jog2::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EBTN_JOG_SPEED_1, m_ctrlSpeedLevel[0]);
	DDX_Control(pDX, IDC_EBTN_JOG_SPEED_2, m_ctrlSpeedLevel[1]);
	DDX_Control(pDX, IDC_EBTN_JOG_SPEED_3, m_ctrlSpeedLevel[2]);
	DDX_Control(pDX, IDC_EBTN_JOG_SPEED_4, m_ctrlSpeedLevel[3]);
	DDX_Control(pDX, IDC_EBTN_JOG_SPEED_5, m_ctrlSpeedLevel[4]);
	DDX_Control(pDX, IDC_EBTN_JOG_SPEED_6, m_ctrlSpeedLevel[5]);

	DDX_Control(pDX, IDC_BTN_JOG_X_LEFT,	m_ctrlDirectBtn[0]);
	DDX_Control(pDX, IDC_BTN_JOG_X_RiGHT,	m_ctrlDirectBtn[1]);
	DDX_Control(pDX, IDC_BTN_JOG_Y_FRONT,	m_ctrlDirectBtn[2]);
	DDX_Control(pDX, IDC_BTN_JOG_Y_REAR,	m_ctrlDirectBtn[3]);
	DDX_Control(pDX, IDC_BTN_JOG_Z_DOWN1,	m_ctrlDirectBtn[4]);
	DDX_Control(pDX, IDC_BTN_JOG_Z_UP1,		m_ctrlDirectBtn[5]);
	DDX_Control(pDX, IDC_BTN_JOG_Z_DOWN2,	m_ctrlDirectBtn[6]);
	DDX_Control(pDX, IDC_BTN_JOG_Z_UP2,		m_ctrlDirectBtn[7]);
	DDX_Control(pDX, IDC_BTN_JOG_Z_DOWN3,	m_ctrlDirectBtn[8]);
	DDX_Control(pDX, IDC_BTN_JOG_Z_UP3,		m_ctrlDirectBtn[9]);
	DDX_Control(pDX, IDC_BTN_JOG_Z_DOWN4,	m_ctrlDirectBtn[10]);
	DDX_Control(pDX, IDC_BTN_JOG_Z_UP4,		m_ctrlDirectBtn[11]);
	DDX_Control(pDX, IDC_EBTN_JOG_STOP,		m_ctrlDirectBtn[12]);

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


BEGIN_MESSAGE_MAP(CDlg_Jog2, CDialog)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CDlg_Jog2 메시지 처리기입니다.
BEGIN_EVENTSINK_MAP(CDlg_Jog2, CDialog)
	ON_EVENT(CDlg_Jog2, IDC_EBTN_JOG_SPEED_1, DISPID_CLICK, CDlg_Jog2::ClickEbtnJogSpeed, VTS_NONE)
	ON_EVENT(CDlg_Jog2, IDC_EBTN_JOG_SPEED_2, DISPID_CLICK, CDlg_Jog2::ClickEbtnJogSpeed, VTS_NONE)
	ON_EVENT(CDlg_Jog2, IDC_EBTN_JOG_SPEED_3, DISPID_CLICK, CDlg_Jog2::ClickEbtnJogSpeed, VTS_NONE)
	ON_EVENT(CDlg_Jog2, IDC_EBTN_JOG_SPEED_4, DISPID_CLICK, CDlg_Jog2::ClickEbtnJogSpeed, VTS_NONE)
	ON_EVENT(CDlg_Jog2, IDC_EBTN_JOG_SPEED_5, DISPID_CLICK, CDlg_Jog2::ClickEbtnJogSpeed, VTS_NONE)
	ON_EVENT(CDlg_Jog2, IDC_EBTN_JOG_SPEED_6, DISPID_CLICK, CDlg_Jog2::ClickEbtnJogSpeed, VTS_NONE)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_X_LEFT, DISPID_MOUSEDOWN, CDlg_Jog2::MouseDownBtnJogXLeft, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_X_LEFT, DISPID_MOUSEUP, CDlg_Jog2::MouseUpBtnJogX, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_X_RiGHT, DISPID_MOUSEDOWN, CDlg_Jog2::MouseDownBtnJogXRight, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_X_RiGHT, DISPID_MOUSEUP, CDlg_Jog2::MouseUpBtnJogX, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Y_REAR, DISPID_MOUSEDOWN, CDlg_Jog2::MouseDownBtnJogYRear, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Y_REAR, DISPID_MOUSEUP, CDlg_Jog2::MouseUpBtnJogY, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Y_FRONT, DISPID_MOUSEDOWN, CDlg_Jog2::MouseDownBtnJogYFront, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Y_FRONT, DISPID_MOUSEUP, CDlg_Jog2::MouseUpBtnJogY, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_UP1, DISPID_MOUSEDOWN, CDlg_Jog2::MouseDownBtnJogZUp1, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_UP1, DISPID_MOUSEUP, CDlg_Jog2::MouseUpBtnJogZ1, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_DOWN1, DISPID_MOUSEDOWN, CDlg_Jog2::MouseDownBtnJogZDown1, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_DOWN1, DISPID_MOUSEUP, CDlg_Jog2::MouseUpBtnJogZ1, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_UP2, DISPID_MOUSEDOWN, CDlg_Jog2::MouseDownBtnJogZUp2, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_UP2, DISPID_MOUSEUP, CDlg_Jog2::MouseUpBtnJogZ2, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_DOWN2, DISPID_MOUSEDOWN, CDlg_Jog2::MouseDownBtnJogZDown2, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_DOWN2, DISPID_MOUSEUP, CDlg_Jog2::MouseUpBtnJogZ2, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_UP3, DISPID_MOUSEDOWN, CDlg_Jog2::MouseDownBtnJogZUp3, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_UP3, DISPID_MOUSEUP, CDlg_Jog2::MouseUpBtnJogZ3, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_DOWN3, DISPID_MOUSEDOWN, CDlg_Jog2::MouseDownBtnJogZDown3, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_DOWN3, DISPID_MOUSEUP, CDlg_Jog2::MouseUpBtnJogZ3, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_UP4, DISPID_MOUSEDOWN, CDlg_Jog2::MouseDownBtnJogZUp4, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_UP4, DISPID_MOUSEUP, CDlg_Jog2::MouseUpBtnJogZ4, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_DOWN4, DISPID_MOUSEDOWN, CDlg_Jog2::MouseDownBtnJogZDown4, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_BTN_JOG_Z_DOWN4, DISPID_MOUSEUP, CDlg_Jog2::MouseUpBtnJogZ4, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CDlg_Jog2, IDC_EBTN_JOG_STOP, DISPID_CLICK, CDlg_Jog2::ClickEbtnJogStop, VTS_NONE)
END_EVENTSINK_MAP()


BOOL CDlg_Jog2::OnInitDialog()
{
	CDialog::OnInitDialog();

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_EBTN_JOG_SPEED_1:
		m_iSpeedLevel = 0;
		break;
	case IDC_EBTN_JOG_SPEED_2:
		m_iSpeedLevel = 1;
		break;
	case IDC_EBTN_JOG_SPEED_3:
		m_iSpeedLevel = 2;
		break;
	case IDC_EBTN_JOG_SPEED_4:
		m_iSpeedLevel = 3;
		break;
	case IDC_EBTN_JOG_SPEED_5:
		m_iSpeedLevel = 4;
		break;
	case IDC_EBTN_JOG_SPEED_6:
		m_iSpeedLevel = 5;
		break;
	default:
		m_iSpeedLevel = 2;
		break;
	}

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	//COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

	CString str = _T("");

	for(int i=0; i<6; i++)
	{
		str.Format("%.2f", pDoc->m_TesterTeach.System_Setting.dJogSpeedLvl[i]);
		m_ctrlSpeedLevel[i].SetCaption(str);
	}

	UpdateSelectedLevel();

	SetTimer(TIMER_MOTOR_SENSOR, 1000, NULL);
	SetTimer(TIMER_BTN_CONTROL_RUN, 500, NULL);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_Jog2::DestroyWindow()
{
	KillTimer(TIMER_MOTOR_SENSOR);
	KillTimer(TIMER_BTN_CONTROL_RUN);

	return CDialog::DestroyWindow();
}

BOOL CDlg_Jog2::PreTranslateMessage(MSG* pMsg)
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

	return CDialog::PreTranslateMessage(pMsg);
}

void CDlg_Jog2::OnTimer(UINT_PTR nIDEvent)
{
	switch(nIDEvent) 
	{	
	case TIMER_MOTOR_SENSOR:
		{
			Timer_Motor_Sensor_Display();
		}			
		break;
	case TIMER_BTN_CONTROL_RUN:
		{
			//button control
			if(g_prcMain.m_bEQ_Running == FALSE)
			{
				ButtonActivation(TRUE);
			}
			else
			{
				ButtonActivation(FALSE);
			}
		}			
		break;

	default:

		break;
	}

	CDialog::OnTimer(nIDEvent);
}

void CDlg_Jog2::ButtonActivation(BOOL bActvation)
{
	for(int i=0; i<13; i++)
	{
		if(m_ctrlDirectBtn[i].GetEnabled() != bActvation)
			m_ctrlDirectBtn[i].SetEnabled(bActvation);
	}
}

void CDlg_Jog2::Timer_Motor_Sensor_Display()
{
	//  X Limit Display
	if(g_pDevice_Motion->CheckLimitSensor(axisX[0], ERR_P_LIMIT) == ERR_P_LIMIT)
		m_ctrlELblEasyDispXPLimit.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispXPLimit.SetBackColor(WHITEGRAY);

	if(g_pDevice_Motion->CheckLimitSensor(axisX[0], ERR_N_LIMIT) == ERR_N_LIMIT)
		m_ctrlELblEasyDispXNLimit.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispXNLimit.SetBackColor(WHITEGRAY);

	//  Y Limit Display
	if(g_pDevice_Motion->CheckLimitSensor(axisY[0], ERR_P_LIMIT) == ERR_P_LIMIT)
		m_ctrlELblEasyDispYPLimit.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispYPLimit.SetBackColor(WHITEGRAY);

	if(g_pDevice_Motion->CheckLimitSensor(axisY[0], ERR_N_LIMIT) == ERR_N_LIMIT)
		m_ctrlELblEasyDispYNLimit.SetBackColor(MIDRED);
	else
		m_ctrlELblEasyDispYNLimit.SetBackColor(WHITEGRAY);

	//  Z Limit Display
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

void CDlg_Jog2::ClickEbtnJogSpeed()
{
	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_EBTN_JOG_SPEED_1:
		m_iSpeedLevel = 0;
		break;
	case IDC_EBTN_JOG_SPEED_2:
		m_iSpeedLevel = 1;
		break;
	case IDC_EBTN_JOG_SPEED_3:
		m_iSpeedLevel = 2;
		break;
	case IDC_EBTN_JOG_SPEED_4:
		m_iSpeedLevel = 3;
		break;
	case IDC_EBTN_JOG_SPEED_5:
		m_iSpeedLevel = 4;
		break;
	case IDC_EBTN_JOG_SPEED_6:
		m_iSpeedLevel = 5;
		break;
	default:
		m_iSpeedLevel = 2;
		break;
	}

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	//COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

	m_dVel = pDoc->m_TesterTeach.System_Setting.dJogSpeedLvl[m_iSpeedLevel];

	UpdateSelectedLevel();
}

void CDlg_Jog2::UpdateSelectedLevel()
{
	for(int i=0; i<6; i++)
	{
		if(i == m_iSpeedLevel)
		{
			m_ctrlSpeedLevel[i].SetBackColor(CORNFLOWERBLUE);
			m_ctrlSpeedLevel[i].SetForeColor(BLACK);
		}
		else
		{
			m_ctrlSpeedLevel[i].SetBackColor(WHITE);
			m_ctrlSpeedLevel[i].SetForeColor(DARKGRAY);
		}
	}
	return;
}

void CDlg_Jog2::MouseDownBtnJogXLeft(short Button, short Shift, long x, long y)
{
	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double acc  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveJog(HEAD_X_A, m_dVel, acc, dec, -1);
}

void CDlg_Jog2::MouseDownBtnJogXRight(short Button, short Shift, long x, long y)
{
	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double acc  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveJog(HEAD_X_A, m_dVel, acc, dec, 1);
}

void CDlg_Jog2::MouseUpBtnJogX(short Button, short Shift, long x, long y)
{
	g_pDevice_Motion->MoveStop(HEAD_X_A);
}



void CDlg_Jog2::MouseDownBtnJogYRear(short Button, short Shift, long x, long y)
{
	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveJog(HEAD_Y_A, m_dVel, acc, dec, 1);
}

void CDlg_Jog2::MouseDownBtnJogYFront(short Button, short Shift, long x, long y)
{
	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveJog(HEAD_Y_A, m_dVel, acc, dec, -1);
}

void CDlg_Jog2::MouseUpBtnJogY(short Button, short Shift, long x, long y)
{
	g_pDevice_Motion->MoveStop(HEAD_Y_A);
}

void CDlg_Jog2::MouseDownBtnJogZUp1(short Button, short Shift, long x, long y)
{
	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveJog(HEAD_Z1_A, m_dVel, acc, dec, -1);
}

void CDlg_Jog2::MouseDownBtnJogZDown1(short Button, short Shift, long x, long y)
{
	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveJog(HEAD_Z1_A, m_dVel, acc, dec, 1);
}

void CDlg_Jog2::MouseUpBtnJogZ1(short Button, short Shift, long x, long y)
{
	g_pDevice_Motion->MoveStop(HEAD_Z1_A);
}

void CDlg_Jog2::MouseDownBtnJogZUp2(short Button, short Shift, long x, long y)
{
	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveJog(HEAD_Z2_A, m_dVel, acc, dec, -1);
}

void CDlg_Jog2::MouseDownBtnJogZDown2(short Button, short Shift, long x, long y)
{
	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveJog(HEAD_Z2_A, m_dVel, acc, dec, 1);
}

void CDlg_Jog2::MouseUpBtnJogZ2(short Button, short Shift, long x, long y)
{
	g_pDevice_Motion->MoveStop(HEAD_Z2_A);
}

void CDlg_Jog2::MouseDownBtnJogZUp3(short Button, short Shift, long x, long y)
{
	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveJog(HEAD_Z3_A, m_dVel, acc, dec, -1);
}

void CDlg_Jog2::MouseDownBtnJogZDown3(short Button, short Shift, long x, long y)
{
	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveJog(HEAD_Z3_A, m_dVel, acc, dec, 1);
}

void CDlg_Jog2::MouseUpBtnJogZ3(short Button, short Shift, long x, long y)
{
	g_pDevice_Motion->MoveStop(HEAD_Z3_A);
}

void CDlg_Jog2::MouseDownBtnJogZUp4(short Button, short Shift, long x, long y)
{
	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveJog(HEAD_Z4_A, m_dVel, acc, dec, -1);
}

void CDlg_Jog2::MouseDownBtnJogZDown4(short Button, short Shift, long x, long y)
{
	if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

	double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_ACCEL;
	double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_DECEL;

	g_pDevice_Motion->MoveJog(HEAD_Z4_A, m_dVel, acc, dec, 1);
}

void CDlg_Jog2::MouseUpBtnJogZ4(short Button, short Shift, long x, long y)
{
	g_pDevice_Motion->MoveStop(HEAD_Z4_A);
}


void CDlg_Jog2::ClickEbtnJogStop()
{
	g_pDevice_Motion->MoveStop(HEAD_X_A);
	g_pDevice_Motion->MoveStop(HEAD_Y_A);

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		g_pDevice_Motion->MoveStop(axisZ[i]);
	}

	g_pDevice_Motion->MoveStop_All();
}
