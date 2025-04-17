// Dlg_MessageBox_Alarm.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_MessageBox_Alarm.h"

//#include "MainFrm.h"
//#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#define TIMER_LED_FLICKER_RESET			20
#define TIMER_MB_ALARM_BUZZER_OFF		21
#define TIMER_CHECK_SW_RESET			22


// CDlg_MessageBox_Alarm 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_MessageBox_Alarm, CDialog)

CDlg_MessageBox_Alarm::CDlg_MessageBox_Alarm(CWnd* pParent /*=NULL*/)
: CDialog(CDlg_MessageBox_Alarm::IDD, pParent)
{

}

CDlg_MessageBox_Alarm::~CDlg_MessageBox_Alarm()
{
}

void CDlg_MessageBox_Alarm::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EBTN_MESSAGE_BOX_MSG,		m_ctrl_Msg);
	DDX_Control(pDX, IDC_EBTN_MESSAGE_BOX_OK,		m_ctrl_OK);
	DDX_Control(pDX, IDC_EBTN_MESSAGE_BOX_CANCEL,	m_ctrl_Calcel);
	DDX_Control(pDX, IDC_EBTN_MESSAGE_BOX_RESET,	m_ctrl_Reset);
	DDX_Control(pDX, IDC_EBTN_MESSAGE_BOX_CLOSE,	m_ctrl_Close);
}


BEGIN_MESSAGE_MAP(CDlg_MessageBox_Alarm, CDialog)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CDlg_MessageBox_Alarm 메시지 처리기입니다.

BOOL CDlg_MessageBox_Alarm::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rectClient;


	((COctaPadDispenserView*)g_ptrView)->GetWindowRect(&rectClient);
	SetWindowPos(NULL, rectClient.left+200, rectClient.top+150, 0, 0, SWP_NOSIZE);

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Alarm dlg Popup for User"));

	m_ctrl_Msg.SetCaption(m_strMsg); //(LPCTSTR)

	m_bClicked_OK = FALSE;		//창 종료 시, 작업자 선택정보 저장 및 전달
	m_bClicked_Cancel = FALSE;	//창 종료 시, 작업자 선택정보 저장 및 전달

	m_bClicked_Reset = FALSE;	//창 종료 시, 작업자 선택정보 저장 및 전달
	m_bClicked_Close = FALSE;	//창 종료 시, 작업자 선택정보 저장 및 전달

	//MJJANG // 초기화 이전에 Setting 함수에서 정의됨.
	// 	m_dwStartTime = 0;
	// 	m_bOK = FALSE;
	// 	m_bSave = FALSE;
	// 	m_bCancel = FALSE;
	// 	m_bClose = TRUE;
	// 	m_dwFlickerTime = 0;

	if(m_bOK == FALSE)
	{	m_ctrl_OK.ShowWindow(FALSE);	}
	if(m_bCancel == FALSE)
	{	m_ctrl_Calcel.ShowWindow(FALSE);	}

	if(m_bReset == FALSE)
	{	m_ctrl_Reset.ShowWindow(FALSE);	}
	if(m_bClose == FALSE)
	{	m_ctrl_Close.ShowWindow(FALSE);	}

	m_dwStartTime = GetTickCount();
	m_dwResetTime = GetTickCount();

	if(m_dwBuzzerTime > 0)
	{	
		g_pDevice_Dio->Dio_OutBitWrite( OUT_BUZZER_1, TRUE);
		SetTimer(TIMER_MB_ALARM_BUZZER_OFF, 110, NULL);
	}
	if(m_dwFlickerTime > 0)
	{	
		g_pDevice_Dio->Dio_OutBitWrite( OUT_SW_RESET, TRUE);
		SetTimer(TIMER_LED_FLICKER_RESET, 100, NULL);
	}
	SetTimer(TIMER_CHECK_SW_RESET, 110, NULL);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_MessageBox_Alarm::DestroyWindow()
{
	KillTimer(TIMER_MB_ALARM_BUZZER_OFF);
	KillTimer(TIMER_LED_FLICKER_RESET);
	KillTimer(TIMER_CHECK_SW_RESET);

	g_pDevice_Dio->Dio_OutBitWrite( OUT_BUZZER_1, FALSE);
	g_pDevice_Dio->Dio_OutBitWrite( OUT_SW_RESET, FALSE);

	return CDialog::DestroyWindow();
}

void CDlg_MessageBox_Alarm::OnTimer(UINT_PTR nIDEvent)
{
	switch(nIDEvent)
	{
	case TIMER_MB_ALARM_BUZZER_OFF:
		{
			// 			for(int iAxisNo = 0; iAxisNo < 6; iAxisNo++)
			// 			{
			// 				;
			// 			}
			DWORD dwCurTime = GetTickCount();

			if (dwCurTime - m_dwStartTime > m_dwBuzzerTime)
			{	
				KillTimer(TIMER_MB_ALARM_BUZZER_OFF);
				g_pDevice_Dio->Dio_OutBitWrite( OUT_BUZZER_1, FALSE);
				break;
			}
		}
		break;

	case TIMER_LED_FLICKER_RESET:
		{
			DWORD dwCurTime = GetTickCount();
			DWORD dwTempTime = 0;

			if (dwCurTime >= m_dwStartTime)
			{
				dwTempTime = (dwCurTime - m_dwResetTime);
				if(dwTempTime > 500)
				{
					m_dwResetTime = GetTickCount();
					if(g_pDevice_Dio->Dio_OutBitRead(OUT_SW_RESET) == TRUE)
					{	g_pDevice_Dio->Dio_OutBitWrite( OUT_SW_RESET, FALSE);	}
					else
					{	g_pDevice_Dio->Dio_OutBitWrite( OUT_SW_RESET, TRUE);	}
				}
			}   

			if (dwCurTime - m_dwStartTime > m_dwFlickerTime)
			{	
				KillTimer(TIMER_LED_FLICKER_RESET);
				g_pDevice_Dio->Dio_OutBitWrite( OUT_SW_RESET, FALSE);
				break;
			}
		}
		break;

	case TIMER_CHECK_SW_RESET:
		{
			// 대다수 알람의 경우 Reset 버튼으로 제거함.
			if(g_pDevice_Dio->Dio_InBitRead(IN_RESET_SW) == TRUE)
			{	
				KillTimer(TIMER_CHECK_SW_RESET);
				if(m_bReset == TRUE)
				{
					ClickEbtnMessageBoxReset();
					break;
				}
				else
				{
					ClickEbtnMessageBoxOk();
					break;
				}
			}

			// Area Sensor 감지의 경우, 감지가 해제되면 자동 종료 
			if(m_strMsg.Find(_T("Area Sensor Check Error!")) > -1)
			{
				if(g_pDevice_Part->Check_AreaSensorOn() == FALSE)
				{
					KillTimer(TIMER_CHECK_SW_RESET);
					OnOK();
					break;
				}
			}
		}
		break;

	default:
		break;
	}

	CDialog::OnTimer(nIDEvent);
}

BOOL CDlg_MessageBox_Alarm::Set_MB_Param(CString strMsg, BOOL bOK, BOOL bCancel, BOOL bReset, BOOL bClose, double dTime_Buzzer_sec, double dTime_Flicker_sec)
{
	m_strMsg = strMsg;
	m_bOK = bOK;
	m_bCancel = bCancel;
	m_bReset = bReset;
	m_bClose = bClose;
	m_dwBuzzerTime = DWORD(dTime_Buzzer_sec * 1000);
	m_dwFlickerTime = DWORD(dTime_Flicker_sec * 1000);

	return TRUE;
}

BOOL CDlg_MessageBox_Alarm::PreTranslateMessage(MSG* pMsg)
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
BEGIN_EVENTSINK_MAP(CDlg_MessageBox_Alarm, CDialog)
	ON_EVENT(CDlg_MessageBox_Alarm, IDC_EBTN_MESSAGE_BOX_OK, DISPID_CLICK, CDlg_MessageBox_Alarm::ClickEbtnMessageBoxOk, VTS_NONE)
	ON_EVENT(CDlg_MessageBox_Alarm, IDC_EBTN_MESSAGE_BOX_CANCEL, DISPID_CLICK, CDlg_MessageBox_Alarm::ClickEbtnMessageBoxCancel, VTS_NONE)
	ON_EVENT(CDlg_MessageBox_Alarm, IDC_EBTN_MESSAGE_BOX_RESET, DISPID_CLICK, CDlg_MessageBox_Alarm::ClickEbtnMessageBoxReset, VTS_NONE)
	ON_EVENT(CDlg_MessageBox_Alarm, IDC_EBTN_MESSAGE_BOX_CLOSE, DISPID_CLICK, CDlg_MessageBox_Alarm::ClickEbtnMessageBoxClose, VTS_NONE)
END_EVENTSINK_MAP()

void CDlg_MessageBox_Alarm::ClickEbtnMessageBoxOk()
{
	g_pDevice_Part->TowerLampControl(LAMP_STOP,HEAD_A);
	m_bClicked_OK = TRUE;		//창 종료 시, 작업자 선택정보 저장 및 전달
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("User clicked OK"));
	OnOK();
}

void CDlg_MessageBox_Alarm::ClickEbtnMessageBoxCancel()
{
	g_pDevice_Part->TowerLampControl(LAMP_STOP,HEAD_A);
	m_bClicked_Cancel = TRUE;	//창 종료 시, 작업자 선택정보 저장 및 전달
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("User clicked Cancel"));
	OnCancel();
}

void CDlg_MessageBox_Alarm::ClickEbtnMessageBoxReset()
{
	g_pDevice_Part->TowerLampControl(LAMP_STOP,HEAD_A);
	m_bClicked_Reset = TRUE;		//창 종료 시, 작업자 선택정보 저장 및 전달
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("User clicked Reset"));

	KillTimer(TIMER_MB_ALARM_BUZZER_OFF);
	g_pDevice_Dio->Dio_OutBitWrite( OUT_BUZZER_1, FALSE);

	OnOK();
}
void CDlg_MessageBox_Alarm::ClickEbtnMessageBoxClose()
{
	g_pDevice_Part->TowerLampControl(LAMP_STOP,HEAD_A);
	m_bClicked_Close = TRUE;	//창 종료 시, 작업자 선택정보 저장 및 전달
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("User clicked Close"));
	OnCancel();
}


