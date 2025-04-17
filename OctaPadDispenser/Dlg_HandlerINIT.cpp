// Dlg_HandlerINIT.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_HandlerINIT.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "DefGlobal.h"

#include "Dlg_MessageBox_Normal.h"
#include "Dlg_MessageBox_Alarm.h"

// CDlg_HandlerINIT 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_HandlerINIT, CDialog)

CDlg_HandlerINIT::CDlg_HandlerINIT(CWnd* pParent /*=NULL*/)
: CDialog(CDlg_HandlerINIT::IDD, pParent)
{

}

CDlg_HandlerINIT::~CDlg_HandlerINIT()
{
}

void CDlg_HandlerINIT::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_X,  m_ctrlElbl_Axis[0]);
	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_Y,  m_ctrlElbl_Axis[1]);
	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_Z1, m_ctrlElbl_Axis[2]);
	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_Z2, m_ctrlElbl_Axis[3]);
	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_Z3, m_ctrlElbl_Axis[4]);
	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_Z4, m_ctrlElbl_Axis[5]);

	DDX_Control(pDX, IDC_EBTN_HEAD_X_SERVO_ON,  m_ctrlElbl_ServoOn[0]);
	DDX_Control(pDX, IDC_EBTN_JIG_Y_SERVO_ON,   m_ctrlElbl_ServoOn[1]);
	DDX_Control(pDX, IDC_EBTN_HEAD_Z1_SERVO_ON, m_ctrlElbl_ServoOn[2]);
	DDX_Control(pDX, IDC_EBTN_HEAD_Z2_SERVO_ON, m_ctrlElbl_ServoOn[3]);
	DDX_Control(pDX, IDC_EBTN_HEAD_Z3_SERVO_ON, m_ctrlElbl_ServoOn[4]);
	DDX_Control(pDX, IDC_EBTN_HEAD_Z4_SERVO_ON, m_ctrlElbl_ServoOn[5]);

	DDX_Control(pDX, IDC_ELBL_HEAD_X_HOME,   m_ctrlElbl_HomeStatus[0]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Y_HOME,   m_ctrlElbl_HomeStatus[1]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z1_HOME,  m_ctrlElbl_HomeStatus[2]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z2_HOME,  m_ctrlElbl_HomeStatus[3]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z3_HOME,  m_ctrlElbl_HomeStatus[4]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z4_HOME,  m_ctrlElbl_HomeStatus[5]);

	DDX_Control(pDX, IDC_ELBL_HEAD_X_ALARM,   m_ctrlElbl_Alarm[0]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Y_ALARM,   m_ctrlElbl_Alarm[1]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z1_ALARM,  m_ctrlElbl_Alarm[2]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z2_ALARM,  m_ctrlElbl_Alarm[3]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z3_ALARM,  m_ctrlElbl_Alarm[4]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z4_ALARM,  m_ctrlElbl_Alarm[5]);

	DDX_Control(pDX, IDC_ELBL_HEAD_X_P_LIMIT,   m_ctrlElbl_PLimit[0]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Y_P_LIMIT,   m_ctrlElbl_PLimit[1]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z1_P_LIMIT,  m_ctrlElbl_PLimit[2]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z2_P_LIMIT,  m_ctrlElbl_PLimit[3]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z3_P_LIMIT,  m_ctrlElbl_PLimit[4]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z4_P_LIMIT,  m_ctrlElbl_PLimit[5]);

	DDX_Control(pDX, IDC_ELBL_HEAD_X_N_LIMIT,   m_ctrlElbl_NLimit[0]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Y_N_LIMIT,   m_ctrlElbl_NLimit[1]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z1_N_LIMIT,  m_ctrlElbl_NLimit[2]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z2_N_LIMIT,  m_ctrlElbl_NLimit[3]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z3_N_LIMIT,  m_ctrlElbl_NLimit[4]);
	DDX_Control(pDX, IDC_ELBL_HEAD_Z4_N_LIMIT,  m_ctrlElbl_NLimit[5]);

	DDX_Control(pDX, IDC_ELBL_PROGRESS_HOME_STATUS,  m_ProgressHoming);
	DDX_Control(pDX, IDC_HOME_STATUS_DISPLAY,  m_ctrlElblHomeStatusDisplay);

	DDX_Control(pDX, IDC_ELBL_PROGRESS_HOME_STATUS2,  m_ProgressHoming2);
	DDX_Control(pDX, IDC_HOME_STATUS_DISPLAY2,		m_ctrlElblHomeStatusDisplay2);

	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_SPD_P1,   m_ctrlElbl_SPDAxis[0][0]);
	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_SPD_P2,   m_ctrlElbl_SPDAxis[0][1]);
	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_SPD_P3,  m_ctrlElbl_SPDAxis[0][2]);
	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_SPD_P4,  m_ctrlElbl_SPDAxis[0][3]);

	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_SPD_G1,   m_ctrlElbl_SPDAxis[1][0]);
	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_SPD_G2,   m_ctrlElbl_SPDAxis[1][1]);
	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_SPD_G3,  m_ctrlElbl_SPDAxis[1][2]);
	DDX_Control(pDX, IDC_EBTN_INIT_AXiS_SPD_G4,  m_ctrlElbl_SPDAxis[1][3]);
}


BEGIN_MESSAGE_MAP(CDlg_HandlerINIT, CDialog)
	ON_WM_TIMER()
	ON_MESSAGE(WM_USER_MESSAGE1, &CDlg_HandlerINIT::UpdateHomeProcess)
END_MESSAGE_MAP()


// CDlg_HandlerINIT 메시지 처리기입니다.
BEGIN_EVENTSINK_MAP(CDlg_HandlerINIT, CDialog)
	ON_EVENT(CDlg_HandlerINIT, IDC_EBTN_HANDLER_INIT_CLOSE, DISPID_CLICK, CDlg_HandlerINIT::ClickEbtnHandlerInitClose, VTS_NONE)
	ON_EVENT(CDlg_HandlerINIT, IDC_EBTN_HANDLER_INIT_ALL_SELECT, DISPID_CLICK, CDlg_HandlerINIT::ClickEbtnHandlerInitAllSelect, VTS_NONE)
	ON_EVENT(CDlg_HandlerINIT, IDC_EBTN_HANDLER_INIT_ALL_CANCEL, DISPID_CLICK, CDlg_HandlerINIT::ClickEbtnHandlerInitAllCancel, VTS_NONE)
	ON_EVENT(CDlg_HandlerINIT, IDC_EBTN_HANDLER_INIT_START, DISPID_CLICK, CDlg_HandlerINIT::ClickEbtnHandlerInitStart, VTS_NONE)

	ON_EVENT(CDlg_HandlerINIT, IDC_EBTN_INIT_AXiS_X,  DISPID_CLICK, CDlg_HandlerINIT::ClickEbtnHandlerInitAxis, VTS_NONE)
	ON_EVENT(CDlg_HandlerINIT, IDC_EBTN_INIT_AXiS_Y,  DISPID_CLICK, CDlg_HandlerINIT::ClickEbtnHandlerInitAxis, VTS_NONE)
	ON_EVENT(CDlg_HandlerINIT, IDC_EBTN_INIT_AXiS_Z1, DISPID_CLICK, CDlg_HandlerINIT::ClickEbtnHandlerInitAxis, VTS_NONE)
	ON_EVENT(CDlg_HandlerINIT, IDC_EBTN_INIT_AXiS_Z2, DISPID_CLICK, CDlg_HandlerINIT::ClickEbtnHandlerInitAxis, VTS_NONE)
	ON_EVENT(CDlg_HandlerINIT, IDC_EBTN_INIT_AXiS_Z3, DISPID_CLICK, CDlg_HandlerINIT::ClickEbtnHandlerInitAxis, VTS_NONE)
	ON_EVENT(CDlg_HandlerINIT, IDC_EBTN_INIT_AXiS_Z4, DISPID_CLICK, CDlg_HandlerINIT::ClickEbtnHandlerInitAxis, VTS_NONE)

	ON_EVENT(CDlg_HandlerINIT, IDC_EBTN_HANDLER_INIT_ALARM_RESET, DISPID_CLICK, CDlg_HandlerINIT::ClickEbtnHandlerInitAlarmReset, VTS_NONE)
	ON_EVENT(CDlg_HandlerINIT, IDC_EBTN_HANDLER_INIT_SERVO_ON, DISPID_CLICK, CDlg_HandlerINIT::ClickEbtnHandlerInitServoOn, VTS_NONE)
	ON_EVENT(CDlg_HandlerINIT, IDC_EBTN_HANDLER_INIT_SERVO_OFF, DISPID_CLICK, CDlg_HandlerINIT::ClickEbtnHandlerInitServoOff, VTS_NONE)
END_EVENTSINK_MAP()


void CDlg_HandlerINIT::ClickEbtnHandlerInitClose()
{
	g_prcMain.m_bAutoDlg = TRUE;

	OnOK();
}

void CDlg_HandlerINIT::ClickEbtnHandlerInitAllSelect()
{
	for(int iAxisNo = 0; iAxisNo < 6; iAxisNo++)
	{
		m_bMotorSelected[iAxisNo] = TRUE;
	}
}

void CDlg_HandlerINIT::ClickEbtnHandlerInitAllCancel()
{
	for(int iAxisNo = 0; iAxisNo < 6; iAxisNo++)
	{
		m_bMotorSelected[iAxisNo] = FALSE;
	}
}

void CDlg_HandlerINIT::ClickEbtnHandlerInitStart()
{
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Start home motion by User"));

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to Start Home Motion ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	// 보드 연결상태 확인
	if(g_pDevice_Motion->m_bBDInitStatus != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Motion Board Fail ! Check EzManager RTOS !"), FALSE, FALSE, FALSE, TRUE, 1.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}
	/*long lAxisCnt = g_pDevice_Motion->m_pDevice_Motion_AJIN->Motion_Info_Get_Axis_Count();
	if(lAxisCnt != AXIS_CNT_ALL)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("[MOTION] The Axis No.is different."));

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Motion Board Fail ! Check EzManager RTOS !"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}*/
	
	//BOOL bRet = FALSE;
	/*bRet = g_pDevice_Motion->m_pDevice_Motion_AJIN->Motion_Module_Check_Exist();
	if(bRet == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, "[MOTION] Module Check Error.");

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Module Check Error ! Check EzManager RTOS !"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}*/

    // 해당 축이 제어가 가능한 상태인지 반환한다.
    //DWORD    __stdcall AxmInfoGetAxisStatus(long lAxisNo);
	if(g_pDevice_Motion->m_pDevice_Motion_AJIN->Motion_Check_Axis_Status() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, "[MOTION] Axis status check Error !");

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Axis status check Error ! Check EzManager RTOS !"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}
	//////////////////////////////////////////////////////////////////////////////////////////////

	for(int iAxisNo = 0; iAxisNo < 6; iAxisNo++)
	{
		g_bHomeEnableAxisList[iAxisNo] = m_bMotorSelected[iAxisNo];
	}

	GetDlgItem(IDC_EBTN_HANDLER_INIT_ALL_SELECT)->EnableWindow(FALSE);
	GetDlgItem(IDC_EBTN_HANDLER_INIT_ALL_CANCEL)->EnableWindow(FALSE);
	GetDlgItem(IDC_EBTN_HANDLER_INIT_ALARM_RESET)->EnableWindow(FALSE);
	GetDlgItem(IDC_EBTN_HANDLER_INIT_SERVO_ON)->EnableWindow(FALSE);
	GetDlgItem(IDC_EBTN_HANDLER_INIT_SERVO_OFF)->EnableWindow(FALSE);
	GetDlgItem(IDC_EBTN_HANDLER_INIT_START)->EnableWindow(FALSE);

	//MJJANG // 원점검색 하는 동안 Reset 버튼 LED 점멸
	m_dwStartTime = GetTickCount();
	SetTimer(TIMER_LED_FLICKER_RESET, 200, NULL);

	if(g_prcMain.Func_MC_HomeBtnClicked() == TRUE)
	{
		// 모든축 원점일 경우만 Dipping 위치 이동
		for(int iAxisNo = 0; iAxisNo < 6; iAxisNo++)
		{
			if(g_bHomeEnableAxisList[iAxisNo] != TRUE)
			{
				break;
			}
			if(iAxisNo == 5)
			{
				MoveDippingPos();
			}
		}
	}

	GetDlgItem(IDC_EBTN_HANDLER_INIT_ALL_SELECT)->EnableWindow(TRUE);
	GetDlgItem(IDC_EBTN_HANDLER_INIT_ALL_CANCEL)->EnableWindow(TRUE);
	GetDlgItem(IDC_EBTN_HANDLER_INIT_ALARM_RESET)->EnableWindow(TRUE);
	GetDlgItem(IDC_EBTN_HANDLER_INIT_SERVO_ON)->EnableWindow(TRUE);
	GetDlgItem(IDC_EBTN_HANDLER_INIT_SERVO_OFF)->EnableWindow(TRUE);
	GetDlgItem(IDC_EBTN_HANDLER_INIT_START)->EnableWindow(TRUE);

	GetDlgItem(IDC_EBTN_INIT_AXiS_X)->EnableWindow(TRUE);
	GetDlgItem(IDC_EBTN_INIT_AXiS_Y)->EnableWindow(TRUE);
	GetDlgItem(IDC_EBTN_INIT_AXiS_Z1)->EnableWindow(TRUE);
	GetDlgItem(IDC_EBTN_INIT_AXiS_Z2)->EnableWindow(TRUE);
	GetDlgItem(IDC_EBTN_INIT_AXiS_Z3)->EnableWindow(TRUE);
	GetDlgItem(IDC_EBTN_INIT_AXiS_Z4)->EnableWindow(TRUE);

	//MJJANG // 원점검색 하는 동안 Reset 버튼 LED 점멸
	KillTimer(TIMER_LED_FLICKER_RESET);
	g_pDevice_Dio->Dio_OutBitWrite( OUT_SW_RESET, FALSE);

	//CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
//	Dlg_MessageBox_Normal.Set_MB_Param(_T("Home Searching is Done"), FALSE, TRUE, 0.0, 0.0);
//	Dlg_MessageBox_Normal.DoModal();
}

void CDlg_HandlerINIT::ClickEbtnHandlerInitAxis()
{
	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_EBTN_INIT_AXiS_X:	
		{	
			if(m_bMotorSelected[0] == TRUE)
			{
				m_bMotorSelected[0] = FALSE;
			}
			else
			{
				m_bMotorSelected[0] = TRUE;
			}
		}	
		break;
	case IDC_EBTN_INIT_AXiS_Y:	
		{	
			if(m_bMotorSelected[1] == TRUE)
			{
				m_bMotorSelected[1] = FALSE;
			}
			else
			{
				m_bMotorSelected[1] = TRUE;
			}
		}	
		break;
	case IDC_EBTN_INIT_AXiS_Z1:	
		{	
			if(m_bMotorSelected[2] == TRUE)
			{
				m_bMotorSelected[2] = FALSE;
			}
			else
			{
				m_bMotorSelected[2] = TRUE;
			}
		}	
		break;
	case IDC_EBTN_INIT_AXiS_Z2:	
		{	
			if(m_bMotorSelected[3] == TRUE)
			{
				m_bMotorSelected[3] = FALSE;
			}
			else
			{
				m_bMotorSelected[3] = TRUE;
			}
		}	
		break;
	case IDC_EBTN_INIT_AXiS_Z3:	
		{	
			if(m_bMotorSelected[4] == TRUE)
			{
				m_bMotorSelected[4] = FALSE;
			}
			else
			{
				m_bMotorSelected[4] = TRUE;
			}
		}	
		break;
	case IDC_EBTN_INIT_AXiS_Z4:	
		{	
			if(m_bMotorSelected[5] == TRUE)
			{
				m_bMotorSelected[5] = FALSE;
			}
			else
			{
				m_bMotorSelected[5] = TRUE;
			}
		}	
		break;
	}
}


BOOL CDlg_HandlerINIT::DestroyWindow()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_CLOSE,STEP_TEMP,_T("IDD_MENU_HANDLER_INITIAL"),_T("Handler Init"));


	KillTimer(TIMER_DISPLAY_AXIS_STATUS);
 	KillTimer(TIMER_PROCESS_INIT_STATUS);
	
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());
	if (pView != NULL)
	{	
		if(pView->hwnd_Init != NULL)
		{
			pView->hwnd_Init = NULL;
		}
	}


	return CDialog::DestroyWindow();
}

BOOL CDlg_HandlerINIT::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rectClient;
	m_dwStartTime = 0;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());
	if (pView != NULL)
	{	
		((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);
		SetWindowPos(NULL, rectClient.left+100, rectClient.top+20, 0, 0, SWP_NOSIZE);

		if(pView->hwnd_Init == NULL)
		{
			pView->hwnd_Init = this->GetSafeHwnd();
		}
	}

	for(int iAxisNo = 0; iAxisNo < 6; iAxisNo++)
	{
		m_bMotorSelected[iAxisNo] = TRUE;
	}

	if(g_bHomeFirstStartMode == TRUE)	//MJJANG // 초기 원점창에서 모든축을 원점 잡을때 True. // 개별축일 경우 False.
	{
		GetDlgItem(IDC_EBTN_INIT_AXiS_X)->EnableWindow(FALSE);
		GetDlgItem(IDC_EBTN_INIT_AXiS_Y)->EnableWindow(FALSE);
		GetDlgItem(IDC_EBTN_INIT_AXiS_Z1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EBTN_INIT_AXiS_Z2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EBTN_INIT_AXiS_Z3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EBTN_INIT_AXiS_Z4)->EnableWindow(FALSE);

		GetDlgItem(IDC_EBTN_HANDLER_INIT_ALL_CANCEL)->EnableWindow(FALSE);
		GetDlgItem(IDC_EBTN_HANDLER_INIT_ALL_SELECT)->EnableWindow(FALSE);
	}
	else
	{
		GetDlgItem(IDC_EBTN_INIT_AXiS_X)->EnableWindow(TRUE);
		GetDlgItem(IDC_EBTN_INIT_AXiS_Y)->EnableWindow(TRUE);
		GetDlgItem(IDC_EBTN_INIT_AXiS_Z1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EBTN_INIT_AXiS_Z2)->EnableWindow(TRUE);
		GetDlgItem(IDC_EBTN_INIT_AXiS_Z3)->EnableWindow(TRUE);
		GetDlgItem(IDC_EBTN_INIT_AXiS_Z4)->EnableWindow(TRUE);

		GetDlgItem(IDC_EBTN_HANDLER_INIT_ALL_CANCEL)->EnableWindow(TRUE);
		GetDlgItem(IDC_EBTN_HANDLER_INIT_ALL_SELECT)->EnableWindow(TRUE);
	}

	// BD Init 상태 체크
	if(g_pDevice_Motion->m_bBDInitStatus != TRUE)
	{
		m_ctrlElblHomeStatusDisplay.SetWindowText(_T("Motion Board Fail ! Check EzManager RTOS !"));
		m_ctrlElblHomeStatusDisplay2.SetWindowText(_T("Motion Board Fail ! Check EzManager RTOS !"));

		GetDlgItem(IDC_EBTN_HANDLER_INIT_ALL_SELECT)->EnableWindow(FALSE);
		GetDlgItem(IDC_EBTN_HANDLER_INIT_ALL_CANCEL)->EnableWindow(FALSE);
		GetDlgItem(IDC_EBTN_HANDLER_INIT_ALARM_RESET)->EnableWindow(FALSE);
		GetDlgItem(IDC_EBTN_HANDLER_INIT_SERVO_ON)->EnableWindow(FALSE);
		GetDlgItem(IDC_EBTN_HANDLER_INIT_SERVO_OFF)->EnableWindow(FALSE);
		GetDlgItem(IDC_EBTN_HANDLER_INIT_START)->EnableWindow(FALSE);
	}
	else
	{
		m_ctrlElblHomeStatusDisplay.SetWindowText(_T("Please Initialize..."));
		m_ctrlElblHomeStatusDisplay2.SetWindowText(_T("Please Initialize..."));

		GetDlgItem(IDC_EBTN_HANDLER_INIT_ALL_SELECT)->EnableWindow(TRUE);
		GetDlgItem(IDC_EBTN_HANDLER_INIT_ALL_CANCEL)->EnableWindow(TRUE);
		GetDlgItem(IDC_EBTN_HANDLER_INIT_ALARM_RESET)->EnableWindow(TRUE);
		GetDlgItem(IDC_EBTN_HANDLER_INIT_SERVO_ON)->EnableWindow(TRUE);
		GetDlgItem(IDC_EBTN_HANDLER_INIT_SERVO_OFF)->EnableWindow(TRUE);
		GetDlgItem(IDC_EBTN_HANDLER_INIT_START)->EnableWindow(TRUE);
	}
	

	m_nProcessValue = 0;	m_nProcessValue_SPD = 0;

	m_ProgressHoming.SetProgressBarMax(100);
	m_ProgressHoming.SetProgressBarMin(0);
	m_ProgressHoming.SetProgressBarValue(m_nProcessValue);

	m_ProgressHoming2.SetProgressBarMax(100);
	m_ProgressHoming2.SetProgressBarMin(0);
	m_ProgressHoming2.SetProgressBarValue(m_nProcessValue_SPD);

	for(int iSPDNo = 0; iSPDNo < 2; iSPDNo++)
	{
		for(int iNozzleNo = 0; iNozzleNo < NOZZLE_MAX; iNozzleNo++)
		{
			m_nSPDHomeStatus[iSPDNo][iNozzleNo] = 0;	//Ready
			m_nSPDHomeStatus[iSPDNo][iNozzleNo] = 0;	//Ready
		}
	}
	

	SetTimer(TIMER_DISPLAY_AXIS_STATUS, 800, NULL);
 	SetTimer(TIMER_PROCESS_INIT_STATUS, 1000, NULL);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CDlg_HandlerINIT::OnTimer(UINT_PTR nIDEvent)
{
	switch(nIDEvent)
	{
	case TIMER_DISPLAY_AXIS_STATUS:
		{
			int iHomeStatus = 0;	// 개별축 home 동작 진행 상황

			for(int iAxisNo = 0; iAxisNo < 6; iAxisNo++)
			{
				// Motor Servo On Check
				if(g_pDevice_Motion->CheckServoEnable(iAxisNo) == TRUE)
				{
					if(m_ctrlElbl_ServoOn[iAxisNo].GetValue() != TRUE)
					{	
						m_ctrlElbl_ServoOn[iAxisNo].SetValue(TRUE);		
						m_ctrlElbl_ServoOn[iAxisNo].EnableWindow(TRUE);		
					}
				}
				else
				{
					if(m_ctrlElbl_ServoOn[iAxisNo].GetValue() == TRUE)
					{	
						m_ctrlElbl_ServoOn[iAxisNo].SetValue(FALSE);	
						m_ctrlElbl_ServoOn[iAxisNo].EnableWindow(FALSE);	
					}
				}
				//////////////////////////////////////////////////////////////////////////
				// Motor Servo Alarm Check
				if(g_pDevice_Motion->CheckServoAlarm(iAxisNo) == TRUE)
				{
					if(m_ctrlElbl_Alarm[iAxisNo].GetBackColor() != FIREBRICK)
					{	m_ctrlElbl_Alarm[iAxisNo].SetBackColor(FIREBRICK);		}
				}
				else
				{
					if(m_ctrlElbl_Alarm[iAxisNo].GetBackColor() != LIGHTGRAY)
					{	m_ctrlElbl_Alarm[iAxisNo].SetBackColor(LIGHTGRAY);	}
				}
				//////////////////////////////////////////////////////////////////////////
				//P-Limit Check
				if(g_pDevice_Motion->CheckLimitSensor(iAxisNo, ERR_P_LIMIT) == ERR_P_LIMIT)
				{
					if(m_ctrlElbl_PLimit[iAxisNo].GetBackColor() != FIREBRICK)
					{	m_ctrlElbl_PLimit[iAxisNo].SetBackColor(FIREBRICK);	}
				}
				else
				{
					if(m_ctrlElbl_PLimit[iAxisNo].GetBackColor() != LIGHTGRAY)
					{	m_ctrlElbl_PLimit[iAxisNo].SetBackColor(LIGHTGRAY);	}
				}

				// N_Limit
				if(g_pDevice_Motion->CheckLimitSensor(iAxisNo, ERR_N_LIMIT) == ERR_N_LIMIT)
				{
					if(m_ctrlElbl_NLimit[iAxisNo].GetBackColor() != FIREBRICK)
					{	m_ctrlElbl_NLimit[iAxisNo].SetBackColor(FIREBRICK);	}
				}
				else
				{
					if(m_ctrlElbl_NLimit[iAxisNo].GetBackColor() != LIGHTGRAY)
					{	m_ctrlElbl_NLimit[iAxisNo].SetBackColor(LIGHTGRAY);	}
				}
				//////////////////////////////////////////////////////////////////////////
				// Motor Home State Check
				iHomeStatus = g_pDevice_Motion->GetHomeState(iAxisNo);
				// uHomeResult 설정
				// HOME_SUCCESS          = 0x01    // 홈 완료
				// HOME_SEARCHING        = 0x02    // 홈검색중
				// HOME_ERR_GNT_RANGE    = 0x10    // 홈 검색 범위를 벗어났을경우
				// HOME_ERR_USER_BREAK   = 0x11    // 속도 유저가 임의로 정지명령을 내렸을경우
				// HOME_ERR_VELOCITY     = 0x12    // 속도 설정 잘못했을경우
				// HOME_ERR_AMP_FAULT    = 0x13    // 서보팩 알람 발생 에러
				// HOME_ERR_NEG_LIMIT    = 0x14    // (-)방향 구동중 (+)리미트 센서 감지 에러    
				// HOME_ERR_POS_LIMIT    = 0x15    // (+)방향 구동중 (-)리미트 센서 감지 에러
				// HOME_ERR_NOT_DETECT   = 0x16    // 지정한 신호 검출하지 못 할 경우 에러
				// HOME_ERR_UNKNOWN      = 0xFF

				if(    (g_bflagProcessOrg[iAxisNo] == TRUE) )
					//&& (iHomeStatus == HOME_SUCCESS) )
				{
					if(m_ctrlElbl_HomeStatus[iAxisNo].GetBackColor() != FORESTGREEN)
					{	m_ctrlElbl_HomeStatus[iAxisNo].SetBackColor(FORESTGREEN);		}
				}
				else if(iHomeStatus == HOME_SEARCHING)
				{
					if(m_ctrlElbl_HomeStatus[iAxisNo].GetBackColor() != YELLOW)
					{	m_ctrlElbl_HomeStatus[iAxisNo].SetBackColor(YELLOW);	}
				}
				else
				{
					if(m_ctrlElbl_HomeStatus[iAxisNo].GetBackColor() != LIGHTRED)
					{	m_ctrlElbl_HomeStatus[iAxisNo].SetBackColor(LIGHTRED);	}
				}
				//////////////////////////////////////////////////////////////////////////
				// Axis Select Check
				if(m_bMotorSelected[iAxisNo] == TRUE)
				{
					if(m_ctrlElbl_Axis[iAxisNo].GetBackColor() != YELLOW)// DARKORANGE) //GREENYELLOW)
					{	m_ctrlElbl_Axis[iAxisNo].SetBackColor(YELLOW);		}
				}
				else
				{
					if(m_ctrlElbl_Axis[iAxisNo].GetBackColor() != LIGHTGRAY)
					{	m_ctrlElbl_Axis[iAxisNo].SetBackColor(LIGHTGRAY);	}
				}

				//////////////////////////////////////////////////////////////////////////
				
			}
		}
		break;

	case TIMER_LED_FLICKER_RESET:
		{
			DWORD dwCurTime = GetTickCount();
			DWORD dwTempTime = 0;

			if (dwCurTime >= m_dwStartTime)
			{
				dwTempTime = (dwCurTime - m_dwStartTime);
				if(dwTempTime > 500)
				{
					m_dwStartTime = GetTickCount();
					if(g_pDevice_Dio->Dio_OutBitRead(OUT_SW_RESET) == TRUE)
					{	g_pDevice_Dio->Dio_OutBitWrite( OUT_SW_RESET, FALSE);	}
					else
					{	g_pDevice_Dio->Dio_OutBitWrite( OUT_SW_RESET, TRUE);	}
				}
			} 
		}
		break;
	case TIMER_PROCESS_INIT_STATUS:
		{
			//SPD Label 추가
			for(int iSPDNo = 0; iSPDNo < 2; iSPDNo++)
			{
				for(int i = 0; i < NOZZLE_MAX; i++)
				{
					switch(m_nSPDHomeStatus[iSPDNo][i])
					{
					case -1:	//Error
						{
							if(m_ctrlElbl_SPDAxis[iSPDNo][i].GetBackColor() != LIGHTRED)
							{	m_ctrlElbl_SPDAxis[iSPDNo][i].SetBackColor(LIGHTRED);	}
						}
						break;
					case 0:		//Ready
						{
							if(m_ctrlElbl_SPDAxis[iSPDNo][i].GetBackColor() != WHITE)
							{	m_ctrlElbl_SPDAxis[iSPDNo][i].SetBackColor(WHITE);	}
						}
						break;
					case 1:		//Homing
						{
							if(m_ctrlElbl_SPDAxis[iSPDNo][i].GetBackColor() != YELLOW)
							{	m_ctrlElbl_SPDAxis[iSPDNo][i].SetBackColor(YELLOW);	}
							else
							{	m_ctrlElbl_SPDAxis[iSPDNo][i].SetBackColor(WHITE);	}
						}
						break;
					case 2:		//HomeOK
						{
							if(m_ctrlElbl_SPDAxis[iSPDNo][i].GetBackColor() != FORESTGREEN)
							{	m_ctrlElbl_SPDAxis[iSPDNo][i].SetBackColor(FORESTGREEN);	}
						}
						break;
					default:
						break;
					}
				}
			}
		}
		break;

	default:
		break;
	}

	CDialog::OnTimer(nIDEvent);
}

BOOL CDlg_HandlerINIT::PreTranslateMessage(MSG* pMsg)
{
	// It protects to finish program when ESC, ENTER Key is pressed.
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)
		{
			pMsg->wParam = NULL;
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CDlg_HandlerINIT::ClickEbtnHandlerInitAlarmReset()
{
	for(int iAxisNo = 0; iAxisNo < 6; iAxisNo++)
	{
		if(m_bMotorSelected[iAxisNo] == TRUE)
		{
			g_pDevice_Motion->ServoAlarmReset(iAxisNo);
		}
	}
}

void CDlg_HandlerINIT::ClickEbtnHandlerInitServoOn()
{
	for(int iAxisNo = 0; iAxisNo < 6; iAxisNo++)
	{
		if(m_bMotorSelected[iAxisNo] == TRUE)
		{
			g_pDevice_Motion->ServoEnable(iAxisNo, TRUE);
		}
	}
}

void CDlg_HandlerINIT::ClickEbtnHandlerInitServoOff()
{
	for(int iAxisNo = 0; iAxisNo < 6; iAxisNo++)
	{
		if(m_bMotorSelected[iAxisNo] == TRUE)
		{
			g_pDevice_Motion->ServoEnable(iAxisNo, FALSE);
		}
	}
}

void CDlg_HandlerINIT::MoveDippingPos()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Moving to Dipping position is started by User"));

	// 	if(AfxMessageBox(_T("Do you want to start tray changing motion ?"), MB_OKCANCEL) == IDCANCEL)
	// 	{
	// 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
	// 		return;
	// 	}

// 	CString strTemp = _T("");
// 
// 	strTemp.Format("Do you want to start Moving to Dipping position ?");
// 
// 	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
// 	Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, TRUE, 0.0, 0.0);
// 	Dlg_MessageBox_Normal.DoModal();
// 
// 	if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
// 	{	
// 		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Moving to Dipping position is Canceled by User"));
// 		return;	
// 	}

	// Error 상태 체크
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Step is Error"));
		return;
	}

	g_prcMain.m_bStopBtnClicked = TRUE;
	g_prcMain.m_bDualStartBtnClicked = FALSE;

	ThreadData[Thread_DISP].nJobStep = STEP_IDLE;

	Sleep(300);

	if(g_prcMain.Func_MC_TrayChangeBtnClicked() == TRUE)
	{
		;
	}

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Moving to Dipping position is Done"));
}

LRESULT CDlg_HandlerINIT::UpdateHomeProcess(WPARAM wParam, LPARAM lParam)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());

	Display_Progress(pView->m_strHomeStatus, pView->m_nHomeProgressValue);
	Display_Progress2(pView->m_strHomeStatus_SPD, pView->m_nHomeProgressValue_SPD);
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		m_nSPDHomeStatus[0][i] = pView->m_nSPDHomeStatus_P[i];
		m_nSPDHomeStatus[1][i] = pView->m_nSPDHomeStatus_G[i];
	}

	return 0;
}

void CDlg_HandlerINIT::Display_Progress(CString strText, int nValue)
{
	m_ctrlElblHomeStatusDisplay.SetWindowText(strText);
	m_nProcessValue = nValue;

	if(m_nProcessValue >= 100)
	{	m_nProcessValue = 100;	}

	if(m_ProgressHoming.GetProgressBarValue() != m_nProcessValue)
	{	m_ProgressHoming.SetProgressBarValue(m_nProcessValue);	}
}

void CDlg_HandlerINIT::Display_Progress2( CString strText, int nValue )
{
	m_ctrlElblHomeStatusDisplay2.SetWindowText(strText);
	m_nProcessValue_SPD = nValue;

	if(m_nProcessValue_SPD >= 100)
	{	m_nProcessValue_SPD = 100;	}

	if(m_ProgressHoming2.GetProgressBarValue() != m_nProcessValue_SPD)
	{	m_ProgressHoming2.SetProgressBarValue(m_nProcessValue_SPD);	}
}
