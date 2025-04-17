// Dlg_HandlerHandlerSPDSetting.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_HandlerHandlerSPDSetting.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "Dlg_HandlerHandlerSPDSettingParameter.h"

#include "Dlg_TenKey.h"
#include "Dlg_MessageBox_Normal.h"
#include "Dlg_MessageBox_Alarm.h"
#include "Dlg_Password.h"

#define TIMER_DISPLAY_STATUS	100
#define TIMER_WORK_STATUS		101
// CDlg_HandlerHandlerSPDSetting 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_HandlerHandlerSPDSetting, CDialog)

CDlg_HandlerHandlerSPDSetting::CDlg_HandlerHandlerSPDSetting(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_HandlerHandlerSPDSetting::IDD, pParent)
{
	Dlg_MessageBox = NULL;
}

CDlg_HandlerHandlerSPDSetting::~CDlg_HandlerHandlerSPDSetting()
{
}

void CDlg_HandlerHandlerSPDSetting::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ELBL_PROGRESS_LOADING_STATUS,  m_ctrlProgressWorking);
}


BEGIN_MESSAGE_MAP(CDlg_HandlerHandlerSPDSetting, CDialog)
	ON_WM_TIMER()

END_MESSAGE_MAP()


BEGIN_EVENTSINK_MAP(CDlg_HandlerHandlerSPDSetting, CDialog)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_HEAD_PAGE_BEFORE, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedChangePage, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_HEAD_PAGE_AFTER, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedChangePage, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_SPD_PARAMSETTING, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedParamSetting, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_PUMP_READY_MOVE, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_PUMP_ASSEMBLE_MOVE, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_GATE_OPEN_MOVE, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_GATE_CLOSE_MOVE, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedMove, VTS_NONE)

// 	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_PUMP_READY_SAVE, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedSave, VTS_NONE)
// 	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_PUMP_ASSEMBLE_SAVE, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedSave, VTS_NONE)
// 	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_GATE_OPEN_SAVE, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedSave, VTS_NONE)
// 	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_GATE_CLOSE_SAVE, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedSave, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_JOG_P_AXIS_DOWN, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedJogMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_JOG_P_AXIS_UP, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedJogMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_JOG_G_AXIS_CCW, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedJogMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_JOG_G_AXIS_CW, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedJogMove, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_ELBL_JOG_P_AXIS_HOME, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedHome, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_ELBL_JOG_G_AXIS_HOME, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedHome, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_ELBL_JOG_P_AXIS_ALARM, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedAlarm, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_ELBL_JOG_G_AXIS_ALARM, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedAlarm, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_P_AXIS_SERVO_ON, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedServoOn, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_G_AXIS_SERVO_ON, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedServoOn, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_PISTON_CYL_UP, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedCYLControl, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_PISTON_CYL_DOWN, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedCYLControl, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_ELBL_P_AXIS_SELECT_DIST, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedSelectDist, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_ELBL_G_AXIS_SELECT_DIST, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedSelectDist, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_PUMP_ASSEMBLE_JOINT, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedPumpAssemble, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_PUMP_ASSEMBLE_DISJOINT, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedPumpAssemble, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSetting, IDC_EBTN_WORK_STATUS_STOP, DISPID_CLICK, CDlg_HandlerHandlerSPDSetting::EBtnClickedWorkStatusStop, VTS_NONE)

END_EVENTSINK_MAP()

BOOL CDlg_HandlerHandlerSPDSetting::PreTranslateMessage(MSG* pMsg)
{
	// Enter & ESC 키보드 입력 방지 (2015.11.26) - 김범수S
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)
		{
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CDlg_HandlerHandlerSPDSetting::OnInitDialog()
{
	CDialog::OnInitDialog();

	//상단 엑박 제거
	ModifyStyle(WS_SYSMENU, 0, 0);

	CRect rect, rectDisplay;
	if(Dlg_MessageBox == NULL)
	{
		Dlg_MessageBox = (CDlg_MessageBox_Normal *)new CDlg_MessageBox_Normal;
		Dlg_MessageBox->Create(IDD_MESSAGE_BOX_NORMAL, this);

		this->GetWindowRect(rect);
		Dlg_MessageBox->GetWindowRect(rectDisplay);
		Dlg_MessageBox->SetWindowPos(&wndTopMost, rect.left + rect.Width()/3,rect.top + rect.Height()/3, rectDisplay.Width(), rectDisplay.Height(), SWP_NOSIZE);
		Dlg_MessageBox->ShowWindow(SW_HIDE);
		Dlg_MessageBox->m_bUseModaless=TRUE;
	}

	m_strWorkStatus = _T("Work Status ...");

	m_nPageNo = 0;
	m_nSPDStep = 0;
	m_bWorkStart = FALSE;
	m_bWorkStop = FALSE;
	m_bWorkEnd = FALSE;

	m_nProgressVal = 0;
	m_ctrlProgressWorking.SetProgressBarMax(100);
	m_ctrlProgressWorking.SetProgressBarMin(0);
	m_ctrlProgressWorking.SetProgressBarValue(m_nProgressVal);


	SetTimer(TIMER_DISPLAY_STATUS, 100, NULL);
	SetTimer(TIMER_WORK_STATUS, 200, NULL);

	UpdateDisplayTitle(m_nPageNo);

	return TRUE;
}

BOOL CDlg_HandlerHandlerSPDSetting::DestroyWindow()
{
 	KillTimer(TIMER_DISPLAY_STATUS);
	KillTimer(TIMER_WORK_STATUS);
	m_nPageNo = 0;

	if(Dlg_MessageBox != NULL)		{	Dlg_MessageBox->DestroyWindow();		Sleep(10);	delete Dlg_MessageBox;		Dlg_MessageBox = NULL;	}

	return CDialog::DestroyWindow();
}


void CDlg_HandlerHandlerSPDSetting::OnTimer(UINT_PTR nIDEvent)
{
	CString strTemp = _T("");
	long lPAxis[4] = {SPD_AXIS_P1, SPD_AXIS_P2, SPD_AXIS_P3, SPD_AXIS_P4};
	long lGAxis[4] = {SPD_AXIS_G1, SPD_AXIS_G2, SPD_AXIS_G3, SPD_AXIS_G4};
	int iHeadNo = m_nPageNo;

	BOOL*	bError		= new BOOL;
	BOOL*	bHomeEnd	= new BOOL;
	int*	iLimit		= new int;
	*bError		= FALSE;
	*bHomeEnd	= FALSE;
	*iLimit		= 0;

	switch (nIDEvent)
	{
	case TIMER_DISPLAY_STATUS:
		{
			double dPos = 0.0;

			//P-Axis
			g_pDeviceFAS_PR->GetActualPos(lPAxis[iHeadNo], &dPos);

			strTemp.Format(_T("%.1f"), dPos);
			((CBtnEnh *)GetDlgItem(IDC_ELBL_P_AXIS_ACT_POS))->SetWindowText(strTemp);

			//-----------------------------------------------------------------------------------------------
			//Position 위치 Check
			if(	fabs(dPos - g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dSuctionPosition) > 50)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_SUCTION_POS_CHECK))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_SUCTION_POS_CHECK))->SetBackColor(LIGHTGRAY);	}
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_SUCTION_POS_CHECK))->GetBackColor() != LIGHTGREEN)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_SUCTION_POS_CHECK))->SetBackColor(LIGHTGREEN);	}
			}

			if(	fabs(dPos - g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dAssemblePosition) > 50)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_ASSEMBLE_POS_CHECK))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_ASSEMBLE_POS_CHECK))->SetBackColor(LIGHTGRAY);	}
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_ASSEMBLE_POS_CHECK))->GetBackColor() != LIGHTGREEN)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_ASSEMBLE_POS_CHECK))->SetBackColor(LIGHTGREEN);	}
			}
			//-----------------------------------------------------------------------------------------------

			g_pDeviceFAS_PR->GetAxisState(lPAxis[iHeadNo], bError, bHomeEnd, iLimit);

			if(*iLimit == LIMIT_P || *iLimit == LIMIT_ALL)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_P_LIMIT))->GetBackColor() != FIREBRICK)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_P_LIMIT))->SetBackColor(FIREBRICK);	}				
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_P_LIMIT))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_P_LIMIT))->SetBackColor(LIGHTGRAY);	}
			}	

			if(*iLimit == LIMIT_N || *iLimit == LIMIT_ALL)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_N_LIMIT))->GetBackColor() != FIREBRICK)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_N_LIMIT))->SetBackColor(FIREBRICK);	}				
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_N_LIMIT))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_N_LIMIT))->SetBackColor(LIGHTGRAY);	}	
			}

			if(*bHomeEnd == TRUE)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_HOME))->GetBackColor() != FORESTGREEN)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_HOME))->SetBackColor(FORESTGREEN);	}
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_HOME))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_HOME))->SetBackColor(LIGHTGRAY);	}
			}

			if(*bError == TRUE)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_ALARM))->GetBackColor() != FIREBRICK)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_ALARM))->SetBackColor(FIREBRICK);	}
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_ALARM))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_P_AXIS_ALARM))->SetBackColor(LIGHTGRAY);	}
			}

			if(g_pDeviceFAS_PR->GetServoEnable(lPAxis[iHeadNo]) == TRUE)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_EBTN_P_AXIS_SERVO_ON))->GetValue() != TRUE)
				{	((CBtnEnh *)GetDlgItem(IDC_EBTN_P_AXIS_SERVO_ON))->SetValue(TRUE);		}
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_EBTN_P_AXIS_SERVO_ON))->GetValue() == TRUE)
				{	((CBtnEnh *)GetDlgItem(IDC_EBTN_P_AXIS_SERVO_ON))->SetValue(FALSE);		}
			}

			//G-Axis
			g_pDeviceFAS_PR->GetCommandPos(lGAxis[iHeadNo], &dPos);

			strTemp.Format(_T("%.1f"), dPos);
			((CBtnEnh *)GetDlgItem(IDC_ELBL_G_AXIS_ACT_POS))->SetWindowText(strTemp);

			g_pDeviceFAS_PR->GetAxisState(lGAxis[iHeadNo], bError, bHomeEnd, iLimit);

			if(*bHomeEnd == TRUE)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_G_AXIS_HOME))->GetBackColor() != FORESTGREEN)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_G_AXIS_HOME))->SetBackColor(FORESTGREEN);	}
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_G_AXIS_HOME))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_G_AXIS_HOME))->SetBackColor(LIGHTGRAY);	}
			}

			if(*bError == TRUE)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_G_AXIS_ALARM))->GetBackColor() != FIREBRICK)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_G_AXIS_ALARM))->SetBackColor(FIREBRICK);	}
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_G_AXIS_ALARM))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_JOG_G_AXIS_ALARM))->SetBackColor(LIGHTGRAY);	}
			}

			if(g_pDeviceFAS_PR->GetServoEnable(lGAxis[iHeadNo]) == TRUE)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_EBTN_G_AXIS_SERVO_ON))->GetValue() != TRUE)
				{	((CBtnEnh *)GetDlgItem(IDC_EBTN_G_AXIS_SERVO_ON))->SetValue(TRUE);		}
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_EBTN_G_AXIS_SERVO_ON))->GetValue() == TRUE)
				{	((CBtnEnh *)GetDlgItem(IDC_EBTN_G_AXIS_SERVO_ON))->SetValue(FALSE);		}
			}

			//Piston CYL
			if(g_pDevice_Part->Check_SPD_Piston_CYL_Pos(iHeadNo, CYL_UP_POS, FALSE) == TRUE)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_CYL_UP_POS_CHECK))->GetBackColor() != LIGHTGREEN)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_CYL_UP_POS_CHECK))->SetBackColor(LIGHTGREEN);	}
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_CYL_UP_POS_CHECK))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_CYL_UP_POS_CHECK))->SetBackColor(LIGHTGRAY);	}
			}

			if(g_pDevice_Part->Check_SPD_Piston_CYL_Pos(iHeadNo, CYL_DOWN_POS, FALSE) == TRUE)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_CYL_DOWN_POS_CHECK))->GetBackColor() != LIGHTGREEN)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_CYL_DOWN_POS_CHECK))->SetBackColor(LIGHTGREEN);	}
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_CYL_DOWN_POS_CHECK))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_CYL_DOWN_POS_CHECK))->SetBackColor(LIGHTGRAY);	}
			}

			// Gate Position Sensor
			if(g_pDevice_Part->Check_SPD_G_Position(iHeadNo, G_OPEN_POS, FALSE) == TRUE)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_GATE_OPEN_POS_CHECK))->GetBackColor() != LIGHTGREEN)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_GATE_OPEN_POS_CHECK))->SetBackColor(LIGHTGREEN);	}
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_GATE_OPEN_POS_CHECK))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_GATE_OPEN_POS_CHECK))->SetBackColor(LIGHTGRAY);	}
			}

			if(g_pDevice_Part->Check_SPD_G_Position(iHeadNo, G_CLOSE_POS, FALSE) == TRUE)
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_GATE_CLOSE_POS_CHECK))->GetBackColor() != LIGHTGREEN)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_GATE_CLOSE_POS_CHECK))->SetBackColor(LIGHTGREEN);	}
			}
			else
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_GATE_CLOSE_POS_CHECK))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_GATE_CLOSE_POS_CHECK))->SetBackColor(LIGHTGRAY);	}
			}

			//////////////////////////////////////////////////////////////////////////
			BOOL bOn = FALSE;			BOOL bLEDMode = FALSE;

			bOn = g_pDeviceFAS_PR->Dio_InBitRead( IN_SPD_P1_ASSEMBLE_CHECK + (iHeadNo * 9));
			bLEDMode = (((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_DETECT_CHECK))->GetBackColor() == LIGHTGRAY) ? TRUE : FALSE;

// 			if( bOn != bLEDMode ) 
// 			{
				if(bOn == TRUE)
				{
					if(((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_DETECT_CHECK))->GetBackColor() != LIGHTGREEN)
					{	 
						((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_DETECT_CHECK))->SetBackColor(LIGHTGREEN);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_DETECT_CHECK))->SetCaption(_T("IN"));
					}

					//감지 상태로 Joint/Disjoint Active 변경
					((CBtnEnh *)GetDlgItem(IDC_EBTN_PUMP_ASSEMBLE_JOINT))->EnableWindow(FALSE);
					((CBtnEnh *)GetDlgItem(IDC_EBTN_PUMP_ASSEMBLE_DISJOINT))->EnableWindow(TRUE);
				}
				else
				{
					if(((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_DETECT_CHECK))->GetBackColor() != LIGHTGRAY)
					{	 
						((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_DETECT_CHECK))->SetBackColor(LIGHTGRAY);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_PUMP_DETECT_CHECK))->SetCaption(_T("Empty"));
					}

					//감지 상태로 Joint/Disjoint Active 변경
					((CBtnEnh *)GetDlgItem(IDC_EBTN_PUMP_ASSEMBLE_JOINT))->EnableWindow(TRUE);
					((CBtnEnh *)GetDlgItem(IDC_EBTN_PUMP_ASSEMBLE_DISJOINT))->EnableWindow(FALSE);
				}
// 			}
		}
		break;
	case TIMER_WORK_STATUS:
		{
			DisplayWorkStatus();
		}
		break;
	default:
		break;
	}


	CDialog::OnTimer(nIDEvent);
}

void CDlg_HandlerHandlerSPDSetting::UpdateDisplayTitle( int iHeadNo )
{
	CString strTemp = _T("");

	strTemp.Format(_T("[ HEAD_%d ]"), iHeadNo+1);
	((CBtnEnh *)GetDlgItem(IDC_EBLB_HEAD_TITLE))->SetWindowText(strTemp);

	strTemp.Format(_T("H%d"), iHeadNo+1);
	((CBtnEnh *)GetDlgItem(IDC_EBLB_SPD_HEAD_NAME))->SetWindowText(strTemp);
}

void CDlg_HandlerHandlerSPDSetting::SPDSequeance_PumpAssemble(int iHeadNo, BOOL bAssembleEnable)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	CString strLog = _T("");
	BOOL bAlarm = FALSE;

	CTime StartTime, CurrentTime, SensingTime;

	if(bAssembleEnable == TRUE)
	{
		//장착 시퀀스
		while(m_bWorkStart)
		{
			//4. Pump Check 하면서 Wait.. => 구 PGM 은 Check 500회 이상 될떄까지 Check 함 Delay 필요해서 저런듯

			//5. Piston 을 FALSE FALSE 로 하고 다시 Pump Check 

			//6. Piston IUp Move  => 다시 Pump Check => Up Sensor Check

			//7. //Aging Pisiton// Gate 10회 INC 움직임 2000.0*D_PULSE/60

			//8. //Gate Open Move// => Open 상태 Check => Piston Up 상태 Check

			//9. Pump Motor 기준 위치 이동... P축 Ready 위치 => 위치 오차 확인

			//10. Pump Align... //Aging Pisiton// Gate 10회 INC 움직임 2000.0*D_PULSE/60 (36도 씩 10회 돌려서 360 도 돌리는듯)

			//11. Gate Open 상태 체크

			//12. //Pump 장착 완료 후 Gate Motor의 Pulse를 '0'로 한다.//joint 2step에서의 360도 회전에 의한 pulse 수 쌓이는 것 방지//

			//13. 완료

			switch(m_nSPDStep)
			{
			case 0:
				{
					m_nProgressVal = 0;
					m_strWorkStatus.Format(_T("Head[%d] SPD Pump Assemble Start!"), iHeadNo+1);

					//Pump Unit Detect Check
					if(g_pDevice_Part->Check_SPD_PumpDetect(iHeadNo) == TRUE)
					{
						//Alarm
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Pump Detect"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

// 					if(g_pDevice_Part->Check_SPD_Piston_CYL_Pos(iHeadNo, CYL_DOWN_POS, FALSE) != TRUE)
// 					{
// 						//Alarm
// 						m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Piston CYL Down"), iHeadNo+1);
// 						m_bWorkEnd = FALSE;
// 						m_nSPDStep = 99;
// 						break;
// 					}

					if(g_bflagProcessOrgSPD[iHeadNo][0] != TRUE)
					{
						//Alarm
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] P-Axis Origin Check"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					if(g_bflagProcessOrgSPD[iHeadNo][1] != TRUE)
					{
						//Alarm
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] G-Axis Origin Check"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					m_nSPDStep++;
				}
				break;
			case 1:
				{
					//2. Gate Home Flag False 면 Home 수행
// 					BOOL bPosCheck = TRUE;
// 					long lGAxisNo[4] = {SPD_AXIS_G1, SPD_AXIS_G2, SPD_AXIS_G3, SPD_AXIS_G4};
// 					
// 					if(g_bflagProcessOrgSPD[iHeadNo][1] != TRUE)					
// 					{
// 						BOOL*	bError		= new BOOL;
// 						BOOL*	bHomeEnd	= new BOOL;
// 						int*	iLimit		= new int;
// 						*bError		= FALSE;
// 						*bHomeEnd	= FALSE;
// 						*iLimit		= 0;
// 
// 						g_pDeviceFAS_PR->Motion_Home_Start(lGAxisNo[iHeadNo]);
// 						Sleep(100);
// 
// 						CTime StartTime = CTime::GetCurrentTime();
// 
// 						while(TRUE)
// 						{
// 							g_pDeviceFAS_PR->GetAxisState(lGAxisNo[iHeadNo], bError, bHomeEnd, iLimit);
// 
// 							if(*bError == TRUE)
// 							{
// 								g_pDeviceFAS_PR->MoveStop(lGAxisNo[iHeadNo]);
// 								break;
// 							}
// 
// 							if(*bHomeEnd == TRUE)
// 							{		break;		}
// 
// 							CTime CurrentTime = CTime::GetCurrentTime();
// 
// 							if(CurrentTime - StartTime > 30)
// 							{
// 								*bError = TRUE;
// 								break;
// 							}
// 						}
// 
// 						if(*bError == TRUE)
// 						{
// 							//Alarm
// 							strLog.Format(_T("Head[%d] SPD Gate Home Error"), iHeadNo+1);
// 							m_bWorkEnd = FALSE;
// 							m_nSPDStep = 99;
// 							break;
// 						}
// 
// 						//Home 완료
// 						g_pDeviceFAS_PR->ServoClearPosition(lGAxisNo[iHeadNo]);
// 						g_bflagProcessOrgSPD[iHeadNo][1] = TRUE;					
// 
// 					}

					//Gate Close Check
					if(g_pDevice_Part->Check_SPD_G_Position(iHeadNo, G_CLOSE_POS, FALSE) != TRUE)
					{
						//Gate 위치 이동
						if(g_pDevice_Part->Move_SPD_G_GatePos(iHeadNo, G_CLOSE_POS, TRUE) != TRUE)
						{
							//Alarm
							m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Gate Close Check"), iHeadNo+1);
							m_bWorkEnd = TRUE;
							m_nSPDStep = 99;
							break;
						}

						Sleep(400);
					}

					m_nProgressVal = 10;

					m_nSPDStep++;
				}
				break;
			case 2:					
				{
					m_nProgressVal = 20;
					m_strWorkStatus.Format(_T("Head[%d] SPD Pump Assemble Position Move Start!"), iHeadNo+1);

					//Assemble 위치 이동
					if(g_pDevice_Part->Move_SPD_P_AssemblePos(iHeadNo, TRUE) != TRUE)
					{
						//Alarm
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Pump Assemble Position Move"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					Sleep(100);

					//Piston Down
					m_strWorkStatus.Format(_T("Head[%d] SPD Pump Piston Down Start!"), iHeadNo+1);
					
					g_pDevice_Part->SPD_Piston_CYL_Move(iHeadNo, CYL_DOWN_POS, TRUE);
					Sleep(100);

					//3. MSG "장착 센서 동작중..., Pump를 장착하세요"
					m_strWorkStatus.Format(_T("Please Pump Assemble Joint !!!"));

					Dlg_MessageBox->Set_MB_Param(_T("Pump를 장착하세요.."), FALSE, TRUE, 0.0, 0.0);
					Dlg_MessageBox->ShowWindow(SW_SHOW);

					//센서 인식 Time Check
					StartTime = CTime::GetCurrentTime();
					SensingTime = CTime::GetCurrentTime();

					m_nSPDStep++;
				}
				break;
			case 3:
				{
					CurrentTime = CTime::GetCurrentTime();

					//TimeOut 설정
					if(CurrentTime - StartTime > 60)
					{
						Dlg_MessageBox->ShowWindow(SW_HIDE);

						m_strWorkStatus.Format(_T("[ERROR] SPD Pump Detect TimeOut 60sec"));
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					//////////////////////////////////////////////////////////////////////////
					//Cancel Signal 추가
					if(Dlg_MessageBox->m_bClicked_Cancel == TRUE)
					{
						Dlg_MessageBox->m_bClicked_Cancel = FALSE;
						Dlg_MessageBox->ShowWindow(SW_HIDE);

						m_strWorkStatus.Format(_T("User Cancel Clicked!!"));
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}
					//////////////////////////////////////////////////////////////////////////
					if(g_pDevice_Part->Check_SPD_PumpDetect(iHeadNo) != TRUE)
					{
						//센싱 타임 갱신
						SensingTime = CTime::GetCurrentTime();
						break;						
					}
					else
					{
						//Sensing TIme Check
						if(CurrentTime - SensingTime < 3)
						{		break;		}
					}

					Dlg_MessageBox->ShowWindow(SW_HIDE);

					m_nProgressVal = 30;
					m_strWorkStatus.Format(_T("Head[%d] SPD Pump Detect OK"), iHeadNo+1);
					

					m_nSPDStep++;
				}
				break;
			case 4:
				{
					m_strWorkStatus.Format(_T("Head[%d] Piston CYL Up Start..."), iHeadNo+1);

					//실린더 UP
					if(g_pDevice_Part->SPD_Piston_CYL_Move(iHeadNo, CYL_UP_POS, TRUE) != TRUE)
					{
						//Alarm
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Piston Up Check"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					//다시 펌프 체크
					if(g_pDevice_Part->Check_SPD_PumpDetect(iHeadNo) != TRUE)
					{
						//Alarm
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Pump Detect"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					m_nProgressVal = 40;
					m_nSPDStep++;
				}
				break;
			case 5:
				{
					for(int iCnt = 0; iCnt < 6; iCnt++)
					{
						//현재 위치 확인 
						if(g_pDevice_Part->Check_SPD_G_Position(iHeadNo, G_CLOSE_POS, TRUE) == TRUE)
						{
							m_strWorkStatus.Format(_T("Head[%d] Gate Moving Start...[Open]"), iHeadNo+1);

							//Gate Open 위치 변경
							if(g_pDevice_Part->Move_SPD_G_GatePos(iHeadNo, G_OPEN_POS, TRUE) != TRUE)
							{
								//Alarm
								m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Gate Open Check"), iHeadNo+1);
								m_bWorkEnd = TRUE;
								m_nSPDStep = 99;
								break;
							}

							m_nProgressVal += 5;
						}
						else if(g_pDevice_Part->Check_SPD_G_Position(iHeadNo, G_OPEN_POS, TRUE) == TRUE)
						{
							m_strWorkStatus.Format(_T("Head[%d] Gate Moving Start...[Close]"), iHeadNo+1);

							//Gate Cloase 위치 변경
							if(g_pDevice_Part->Move_SPD_G_GatePos(iHeadNo, G_CLOSE_POS, TRUE) != TRUE)
							{
								//Alarm
								m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Gate Close Check"), iHeadNo+1);
								m_bWorkEnd = TRUE;
								m_nSPDStep = 99;
								break;
							}

							m_nProgressVal += 5;
						}
						else
						{
							//둘다 감지가 안되면 Fail

							//Alarm
							m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Gate Sensor All Check"), iHeadNo+1);
							m_bWorkEnd = TRUE;
							m_nSPDStep = 99;
							break;
						}
					}

					m_nSPDStep++;
				}
				break;
			case 6:
				{
					m_nProgressVal = 80;
					m_strWorkStatus.Format(_T("Head[%d] Suction Position Moving Start..."), iHeadNo+1);

					if(g_pDevice_Part->Move_SPD_G_GatePos(iHeadNo, G_CLOSE_POS, TRUE) != TRUE)
					{
						//Alarm
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Gate Close Check"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}
					
					//Suction 위치 이동
					if(g_pDevice_Part->Move_SPD_P_ReadyPos(iHeadNo, TRUE) != TRUE)
					{
						//Alarm
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Suction Position Check"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					m_nProgressVal = 90;

					m_nSPDStep++;
				}
				break;
			case 7:
				{
					m_nProgressVal = 100;
					m_strWorkStatus.Format(_T("Head[%d] SPD Pump Joint Success"), iHeadNo+1);

					m_nSPDStep = 100;
				}
				break;
			case 99:
				{
					Dlg_MessageBox->ShowWindow(SW_HIDE);

					//ERROR
					m_bWorkStart = FALSE;
					m_bWorkEnd = TRUE;
					m_nSPDStep = 0;
				}
				break;
			case 100:
				{
					//END
					m_bWorkStart = FALSE;
					m_bWorkEnd = TRUE;
					m_nSPDStep = 0;
				}
				break;
			default:
				break;
			}

			pFrame->XSleep(20);
		}
	}
	else
	{
		CString strErrMsg = _T("");
		//해체 시퀀스
		while(m_bWorkStart)
		{
			switch(m_nSPDStep)
			{
			case 0:
				{
					m_nProgressVal = 0;

					if(g_bflagProcessOrgSPD[iHeadNo][0] != TRUE)
					{
						//Alarm
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] P-Axis Origin Check"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					if(g_bflagProcessOrgSPD[iHeadNo][1] != TRUE)
					{
						//Alarm
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] G-Axis Origin Check"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					//Piston Up Check
					if(g_pDevice_Part->Check_SPD_Piston_CYL_Pos(iHeadNo, CYL_UP_POS, FALSE) != TRUE)
					{
						//Alarm
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Piston Up Check"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					//Pump Unit Detect Check
					if(g_pDevice_Part->Check_SPD_PumpDetect(iHeadNo) != TRUE)
					{
						//Alarm
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Pump Empty"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					double dPos = 0.0;
					g_pDeviceFAS_PR->GetActualPos(SPD_AXIS_P1 + iHeadNo, &dPos);

					//Dispensing 위치가 아니면 -> Purge 먼저 하도록 메세지 띄우고 종료
					if(		(g_pDevice_Part->Check_SPD_G_Position(iHeadNo, G_OPEN_POS, FALSE) != TRUE)
						||	(fabs(dPos - g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dDropBasePosition) > 50) )
					{
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] Dispensing Position Check"), iHeadNo+1);

						m_nSPDStep = 1;

// 						CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
// 						Dlg_MessageBox_Normal.Set_MB_Param(_T("Dispensing Position Check Error"), TRUE, FALSE, 0.0, 0.0);
// 						m_bWorkEnd = TRUE;
// 						m_nSPDStep = 99;
						break;
					}

					m_nProgressVal = 10;

					m_nSPDStep = 2;
				}
				break;
			case 1:
				{
					//Purge 자동 진행
					m_strWorkStatus.Format(_T("Head[%d] SPD Purge Sequeance Start..."), iHeadNo+1);

					if(!g_pDevice_Part->Head_Z_Move_Up_Pos(0, TRUE))
					{
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] Z Up Position Check"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					if(!g_pDevice_Part->Head_XY_Move_Epoxy_Purge_Pos(0, TRUE))
					{
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] XY Purge Position Check"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					if(!g_pDevice_Part->Head_Z_Move_Epoxy_Purge_Pos(0, TRUE))
					{
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] Z Down Position Check"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					Sleep(50);

					BOOL bEnable[4] = {FALSE, FALSE, FALSE, FALSE};

					for(int i = 0; i < NOZZLE_MAX; i++)
					{
						bEnable[i] = g_prcMain.m_bUseHeadSelect[i];

						if(iHeadNo == i)
						{		g_prcMain.m_bUseHeadSelect[i] = TRUE;		}
						else
						{		g_prcMain.m_bUseHeadSelect[i] = FALSE;		}
					}

					//Dispensing Start
					g_pDevice_Part->Dispensing_Start_SPD(TRUE, TRUE, FALSE);

					//다시 원복
					for(int i = 0; i < NOZZLE_MAX; i++)
					{
						g_prcMain.m_bUseHeadSelect[i] = bEnable[i];
					}

					Sleep(100);

					if(!g_pDevice_Part->Head_Z_Move_Up_Pos(0, TRUE))
					{
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] Z Up Position Check"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}
					
					m_nSPDStep = 0;
				}
				break;
			case 2:
				{
					m_strWorkStatus.Format(_T("Head[%d] SPD Gate Close Move Start..."), iHeadNo+1);

					//Gate Close Check
					if(g_pDevice_Part->Check_SPD_G_Position(iHeadNo, G_CLOSE_POS, FALSE) != TRUE)
					{
						//Gate 위치 이동
						if(g_pDevice_Part->Move_SPD_G_GatePos(iHeadNo, G_CLOSE_POS, TRUE) != TRUE)
						{
							//Alarm
							m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Gate Close Check"), iHeadNo+1);
							m_bWorkEnd = TRUE;
							m_nSPDStep = 99;
							break;
						}
						m_nProgressVal = 40;

						Sleep(400);
					}

					m_nSPDStep++;
				}
				break;
			case 3:
				{
					m_nProgressVal = 60;
					m_strWorkStatus.Format(_T("Head[%d] SPD Pump Assemble Position Move Start!"), iHeadNo+1);

					//Assemble 위치 이동
					if(g_pDevice_Part->Move_SPD_P_AssemblePos(iHeadNo, TRUE) != TRUE)
					{
						//Alarm
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] SPD Pump Assemble Position Move"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					m_nProgressVal = 70;
					Sleep(100);

					//Piston Down
					m_strWorkStatus.Format(_T("Head[%d] SPD Pump Piston Down Start!"), iHeadNo+1);

					g_pDevice_Part->SPD_Piston_CYL_Move(iHeadNo, CYL_DOWN_POS, TRUE);

					m_nProgressVal = 80;
					Sleep(100);

					m_strWorkStatus.Format(_T("Head[%d] Z Ready Position Move Start!"), iHeadNo+1);

					if(!g_pDevice_Part->Head_Z_Move_Up_Pos(0, TRUE))
					{
						m_strWorkStatus.Format(_T("[ERROR] Head[%d] Z Up Position Check"), iHeadNo+1);
						m_bWorkEnd = TRUE;
						m_nSPDStep = 99;
						break;
					}

					m_nProgressVal = 90;
					Sleep(100);

					

					m_nSPDStep++;
				}
				break;
			case 4:
				{
					m_nProgressVal = 100;
					//3. MSG "장착 센서 동작중..., Pump를 장착하세요"
					m_strWorkStatus.Format(_T("Pump Assemble Disjoint Success !!"));

					CDlg_MessageBox_Normal Dlg_Msg;
					Dlg_Msg.Set_MB_Param(_T("Pump 해체 완료"), TRUE, FALSE, 0.0, 0.0);
					Dlg_Msg.DoModal();

					m_nSPDStep = 100;
				}
				break;
			case 99:
				{
					//ERROR
					m_bWorkStart = FALSE;
					m_bWorkEnd = TRUE;
					m_nSPDStep = 0;
				}
				break;
			case 100:
				{
					//END
					m_bWorkStart = FALSE;
					m_bWorkEnd = TRUE;
					m_nSPDStep = 0;
				}
				break;
			default:
				break;
			}

			pFrame->XSleep(20);
		}
	}

	if(bAlarm == TRUE)
	{
		//Alarm Message

	}

	if(m_bWorkStop == TRUE)
	{
		m_bWorkStop = FALSE;
		//Log
		strLog.Format(_T("SPD Sequence User STOP"));
	}

}

void CDlg_HandlerHandlerSPDSetting::SPDSequeance_DummyDrop( int iHeadNo )
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	m_nSPDStep = 0;

	while(!m_bWorkStop)
	{
		switch(m_nSPDStep)
		{
		case 0:
			{

			}
			break;
		default:
			break;
		}

		pFrame->XSleep(20);
	}

	if(m_bWorkStop == TRUE)
	{
		m_bWorkStop = FALSE;
		//Log

	}
}

void CDlg_HandlerHandlerSPDSetting::SPDSequeance_BubbleRemoval( int iHeadNo )
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	m_nSPDStep = 0;

	while(!m_bWorkStop)
	{
		switch(m_nSPDStep)
		{
		case 0:
			{

			}
			break;
		default:
			break;
		}

		pFrame->XSleep(20);
	}

	if(m_bWorkStop == TRUE)
	{
		m_bWorkStop = FALSE;
		//Log

	}
}

void CDlg_HandlerHandlerSPDSetting::EBtnClickedChangePage()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_HEAD_PAGE_BEFORE:
		{
			if(m_nPageNo == 0)
			{
				AfxMessageBox(_T("First Input Page"));
				return;
			}

			m_nPageNo--;
		}
		break;
	case IDC_EBTN_HEAD_PAGE_AFTER:
		{
			if(m_nPageNo == 3)
			{
				AfxMessageBox(_T("Last Input Page"));
				return;
			}

			m_nPageNo++;
		}
		break;
	default:
		break;
	}

	UpdateDisplayTitle(m_nPageNo);
}

void CDlg_HandlerHandlerSPDSetting::EBtnClickedParamSetting()
{
	CDlg_Password Password;
	Password.DoModal();

	if(Password.m_bPasswordOkFlag == FALSE)
	{
		CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
		Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Alarm.DoModal();
		return;
	}

	CDlg_HandlerHandlerSPDSettingParameter Dlg_HandlerHandlerSPDSettingParameter;
	Dlg_HandlerHandlerSPDSettingParameter.m_iHeadNo = m_nPageNo;
	Dlg_HandlerHandlerSPDSettingParameter.DoModal();

}

void CDlg_HandlerHandlerSPDSetting::EBtnClickedMove()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
	CString strTemp = _T("");
	switch(nIDEvent)
	{
	case IDC_EBTN_PUMP_READY_MOVE:
		{
			strTemp.Format(_T("Do you want to Move Ready Position?"));			
			if(AfxMessageBox(strTemp, MB_OKCANCEL|MB_ICONQUESTION) != IDOK)
			{
				return;
			}

			g_pDevice_Part->Move_SPD_P_ReadyPos(m_nPageNo, FALSE);
		}
		break;
	case IDC_EBTN_PUMP_ASSEMBLE_MOVE:
		{
			strTemp.Format(_T("Do you want to Move Assemble Position?"));
			if(AfxMessageBox(strTemp, MB_OKCANCEL|MB_ICONQUESTION) != IDOK)
			{
				return;
			}

			g_pDevice_Part->Move_SPD_P_AssemblePos(m_nPageNo, FALSE);
		}
		break;
	case IDC_EBTN_GATE_OPEN_MOVE:
		{
			strTemp.Format(_T("Do you want to Move Gate Open Position?"));
			if(AfxMessageBox(strTemp, MB_OKCANCEL|MB_ICONQUESTION) != IDOK)
			{
				return;
			}

			g_pDevice_Part->Move_SPD_G_GatePos(m_nPageNo, G_OPEN_POS, FALSE);
		}
		break;
	case IDC_EBTN_GATE_CLOSE_MOVE:
		{
			strTemp.Format(_T("Do you want to Move Gate Close Position?"));
			if(AfxMessageBox(strTemp, MB_OKCANCEL|MB_ICONQUESTION) != IDOK)
			{
				return;
			}

			g_pDevice_Part->Move_SPD_G_GatePos(m_nPageNo, G_CLOSE_POS, FALSE);
		}
		break;
	default:
		break;
	}

}

// void CDlg_HandlerHandlerSPDSetting::EBtnClickedSave()
// {
// 	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
// 	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
// 
// 	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
// 	CString strTemp = _T("");
// 
// 	switch(nIDEvent)
// 	{
// 	case IDC_EBTN_PUMP_READY_SAVE:
// 		{
// 			strTemp.Format(_T("Do you want to Save Pump Ready Position?"));
// 			if(AfxMessageBox(strTemp, MB_OKCANCEL|MB_ICONQUESTION) != IDOK)
// 			{
// 				return;
// 			}
// 
// 			long lAxis[4] = {SPD_AXIS_P1, SPD_AXIS_P2, SPD_AXIS_P3, SPD_AXIS_P4};
// 			double dPos = 0.0;
// 			g_pDeviceFAS_PR->GetActualPos(lAxis[m_nPageNo], &dPos);
// 
// 			pDoc->m_TesterRecipe.SPD_Parameter[m_nPageNo].SPD_P_Teach.dReadyPosition = dPos;
// 		}
// 		break;
// 	case IDC_EBTN_PUMP_ASSEMBLE_SAVE:
// 		{
// 			strTemp.Format(_T("Do you want to Save Pump Assemble Position?"));
// 			if(AfxMessageBox(strTemp, MB_OKCANCEL|MB_ICONQUESTION) != IDOK)
// 			{
// 				return;
// 			}
// 
// 			long lAxis[4] = {SPD_AXIS_P1, SPD_AXIS_P2, SPD_AXIS_P3, SPD_AXIS_P4};
// 			double dPos = 0.0;
// 			g_pDeviceFAS_PR->GetActualPos(lAxis[m_nPageNo], &dPos);
// 
// 			pDoc->m_TesterRecipe.SPD_Parameter[m_nPageNo].SPD_P_Teach.dAssemblePosition = dPos;
// 		}
// 		break;
// 	case IDC_EBTN_GATE_OPEN_SAVE:
// 		{
// 			strTemp.Format(_T("Do you want to Save Gate Open Position?"));
// 			if(AfxMessageBox(strTemp, MB_OKCANCEL|MB_ICONQUESTION) != IDOK)
// 			{
// 				return;
// 			}
// 
// 			long lAxis[4] = {SPD_AXIS_G1, SPD_AXIS_G2, SPD_AXIS_G3, SPD_AXIS_G4};
// 			double dPos = 0.0;
// 			g_pDeviceFAS_PR->GetCommandPos(lAxis[m_nPageNo], &dPos);
// 
// 			pDoc->m_TesterRecipe.SPD_Parameter[m_nPageNo].SPD_G_Teach.dOpenPosition = dPos;
// 		}
// 		break;
// 	case IDC_EBTN_GATE_CLOSE_SAVE:
// 		{
// 			strTemp.Format(_T("Do you want to Save Gate Close Position?"));
// 			if(AfxMessageBox(strTemp, MB_OKCANCEL|MB_ICONQUESTION) != IDOK)
// 			{
// 				return;
// 			}
// 
// 			long lAxis[4] = {SPD_AXIS_G1, SPD_AXIS_G2, SPD_AXIS_G3, SPD_AXIS_G4};
// 			double dPos = 0.0;
// 			g_pDeviceFAS_PR->GetCommandPos(lAxis[m_nPageNo], &dPos);
// 
// 			pDoc->m_TesterRecipe.SPD_Parameter[m_nPageNo].SPD_G_Teach.dClosePosition = dPos;
// 		}
// 		break;
// 	default:
// 		break;
// 	}
// 
// 	if(!pDoc->SaveRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_SPD_FILE))
// 	{
// 		AfxMessageBox(_T("Recipe SPD Save Error"));
// 		return;
// 	}
// }

void CDlg_HandlerHandlerSPDSetting::EBtnClickedJogMove()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
	CString strTemp = _T("");

	switch(nIDEvent)
	{
	case IDC_EBTN_JOG_P_AXIS_DOWN:
		{
			((CBtnEnh*)GetDlgItem(IDC_ELBL_P_AXIS_SELECT_DIST))->GetWindowText(strTemp);
			double dPos = atof(strTemp);

			g_pDevice_Part->Move_SPD_P_IncMove(m_nPageNo, dPos);
		}
		break;
	case IDC_EBTN_JOG_P_AXIS_UP:
		{
			((CBtnEnh*)GetDlgItem(IDC_ELBL_P_AXIS_SELECT_DIST))->GetWindowText(strTemp);
			double dPos = atof(strTemp);

			g_pDevice_Part->Move_SPD_P_IncMove(m_nPageNo, -dPos);
		}
		break;
	case IDC_EBTN_JOG_G_AXIS_CCW:
		{
			((CBtnEnh*)GetDlgItem(IDC_ELBL_G_AXIS_SELECT_DIST))->GetWindowText(strTemp);
			double dPos = atof(strTemp);

			g_pDevice_Part->Move_SPD_G_IncMove(m_nPageNo, -dPos);
		}
		break;
	case IDC_EBTN_JOG_G_AXIS_CW:
		{
			((CBtnEnh*)GetDlgItem(IDC_ELBL_G_AXIS_SELECT_DIST))->GetWindowText(strTemp);
			double dPos = atof(strTemp);

			g_pDevice_Part->Move_SPD_G_IncMove(m_nPageNo, dPos);
		}
		break;
	default:
		break;
	}
}

void CDlg_HandlerHandlerSPDSetting::EBtnClickedServoOn()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_P_AXIS_SERVO_ON:
		{
			long lAxis[4] = {SPD_AXIS_P1, SPD_AXIS_P2, SPD_AXIS_P3, SPD_AXIS_P4};
			if(g_pDeviceFAS_PR->GetServoEnable(lAxis[m_nPageNo]) == TRUE)
			{
				g_pDeviceFAS_PR->ServoEnable(lAxis[m_nPageNo], FALSE);
			}
			else
			{	
				g_pDeviceFAS_PR->ServoEnable(lAxis[m_nPageNo], TRUE);
			}	
		}
		break;
	case IDC_EBTN_G_AXIS_SERVO_ON:
		{
			long lAxis[4] = {SPD_AXIS_G1, SPD_AXIS_G2, SPD_AXIS_G3, SPD_AXIS_G4};
			if(g_pDeviceFAS_PR->GetServoEnable(lAxis[m_nPageNo]) == TRUE)
			{
				g_pDeviceFAS_PR->ServoEnable(lAxis[m_nPageNo], FALSE);
			}
			else
			{	
				g_pDeviceFAS_PR->ServoEnable(lAxis[m_nPageNo], TRUE);
			}	
		}
		break;
	default:
		break;
	}
}

void CDlg_HandlerHandlerSPDSetting::EBtnClickedHome()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_ELBL_JOG_P_AXIS_HOME:
		{
			long lAxis[4] = {SPD_AXIS_P1, SPD_AXIS_P2, SPD_AXIS_P3, SPD_AXIS_P4};
			g_pDeviceFAS_PR->Motion_Home_Start(lAxis[m_nPageNo]);
		}
		break;
	case IDC_ELBL_JOG_G_AXIS_HOME:
		{
			long lAxis[4] = {SPD_AXIS_G1, SPD_AXIS_G2, SPD_AXIS_G3, SPD_AXIS_G4};
			g_pDeviceFAS_PR->Motion_Home_Start(lAxis[m_nPageNo]);
		}
		break;
	default:
		break;
	}
}

void CDlg_HandlerHandlerSPDSetting::EBtnClickedAlarm()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_ELBL_JOG_P_AXIS_ALARM:
		{
			long lAxis[4] = {SPD_AXIS_P1, SPD_AXIS_P2, SPD_AXIS_P3, SPD_AXIS_P4};
			g_pDeviceFAS_PR->ServoAlarmReset(lAxis[m_nPageNo]);
		}
		break;
	case IDC_ELBL_JOG_G_AXIS_ALARM:
		{
			long lAxis[4] = {SPD_AXIS_G1, SPD_AXIS_G2, SPD_AXIS_G3, SPD_AXIS_G4};
			g_pDeviceFAS_PR->ServoAlarmReset(lAxis[m_nPageNo]);
		}
		break;
	default:
		break;
	}
}

void CDlg_HandlerHandlerSPDSetting::EBtnClickedCYLControl()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_PISTON_CYL_UP:
		{
			g_pDevice_Part->SPD_Piston_CYL_Move(m_nPageNo, CYL_UP_POS, FALSE);
		}
		break;
	case IDC_EBTN_PISTON_CYL_DOWN:
		{
			g_pDevice_Part->SPD_Piston_CYL_Move(m_nPageNo, CYL_DOWN_POS, FALSE);
		}
		break;
	default:
		break;
	}
}

void CDlg_HandlerHandlerSPDSetting::EBtnClickedSelectDist()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
	CDlg_TenKey Dlg_TenKey;
	((CBtnEnh *)GetDlgItem(nIDEvent))->GetWindowText(Dlg_TenKey.m_strOldData);

	if(Dlg_TenKey.DoModal() != IDOK) 
	{	return;		}

	if(Dlg_TenKey.m_strNewData == "")
	{	return;		}

	//////////////////////////////////////////////////////////////////////////
	((CBtnEnh *)GetDlgItem(nIDEvent))->SetWindowText(Dlg_TenKey.m_strNewData);

}

void CDlg_HandlerHandlerSPDSetting::EBtnClickedPumpAssemble()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
	CString strTemp = _T("");

	if(m_bWorkStart == TRUE)
	{
		AfxMessageBox(_T("Work Starting...."));
		return;
	}

	switch(nIDEvent)
	{
	case IDC_EBTN_PUMP_ASSEMBLE_JOINT:
		{
			strTemp.Format(_T("Do you want to Process Assemble ?"));
			if(AfxMessageBox(strTemp, MB_OKCANCEL|MB_ICONQUESTION) != IDOK)
			{
				return;
			}

			m_strWorkStatus = _T("User Start Pump Assemble Joint..");
			m_nSPDStep = 0;
			m_bWorkStart = TRUE;
			m_bWorkStop = FALSE;
			m_bWorkEnd = FALSE;

			SPDSequeance_PumpAssemble(m_nPageNo, TRUE);			
		}
		break;
	case IDC_EBTN_PUMP_ASSEMBLE_DISJOINT:
		{
			//1. Gate Open Check => 만약 Home Flag False 이면 Home 잡고 Open Check 수행

			//2. //Gate Close Move 이동

			//3. Gate Close Check

			//4. P축 Moving 전 현재 위치를 확인하여 alarm 발생. (Act - Command) > 15 pulse => Alarm

			//5. P축 ActPos < dAssemblePosition Up상태 Check => Up상태가 아니면 Alarm

			//6. P축//Assemble Position Move// => Assemble 위치 편차 확인 15pulse => Alarm

			//7. Piston CYL Down & Down Sensor Check => Down 이 안되면 Alarm

			//8. 해체 완료.

			m_strWorkStatus = _T("User Start Pump Assemble DisJoint..");

			m_nSPDStep = 0;
			m_bWorkStart = TRUE;
			m_bWorkStop = FALSE;
			m_bWorkEnd = FALSE;

			SPDSequeance_PumpAssemble(m_nPageNo, FALSE);
		}
		break;
	default:
		break;
	}

	m_bWorkStart = FALSE;
	m_bWorkStop = FALSE;
	m_bWorkEnd = TRUE;
}

// void CDlg_HandlerHandlerSPDSetting::EBtnClickedDummyDrop()
// {
// 	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
// 
// 	switch(nIDEvent)
// 	{
// 	case IDC_EBTN_DUMMY_DROP_START:
// 		{
// 			//FAS_SetLocalPara(1, AXIS_P, 4, pDoc->m_structDropCondition.dStartSpeed); //P축 Start Speed
// 			//FAS_SetLocalPara(1, AXIS_P, 5, pDoc->m_structDropCondition.dAccTime); //P축 Acc Time
// 			//FAS_SetLocalPara(1, AXIS_P, 6, pDoc->m_structDropCondition.dDecTime); //P축 Dec Time
// 
// 			//1. Piston Up 상태 체크
// 
// 			//2. dSuctionWeight = (double)(pDoc->m_structDropCondition.dTargetWeight * pDoc->m_structDropCondition.nDropCount);
// 			//suction량이 초과 시 Alarm발생//
// 
// 			//3. Pump Type 에 따라 dSuctionWeight 무게 Max Limit Check 
// 
// 			//4. Gate Open Check
// 
// 			//5. Suction Offset Move dSuctionOffsetSpd = 20.0;	FAS_MoveSingleAxisIncPos(1, AXIS_P, -pDoc->m_structInitCondition.nSuctionOffSet, dSuctionOffsetSpd*1000, TRUE);
// 
// 			//6. //Gate Close Move// => Gate Close Check
// 
// 			//7.
// 			/*
// 			if(pDoc->m_structInitCondition.m_nBaseType == 0) //Low Base
// 			{
// 			// Suction
// 			//					FAS_SetLocalPara(1, AXIS_P, 3, pDoc->m_structInitCondition.nDegasSuctionSpeed);
// 			FAS_MoveSingleAxisAbsPos(1, AXIS_P, pDoc->m_structInitCondition.dBasePosition-(m_dDistPerDropDummy*pDoc->m_structInitCondition.nDummyCount), pDoc->m_structInitCondition.nSuctionSpeed, TRUE);
// 			Sleep(100);
// 
// 			//Suction Position Compare//
// 			FAS_GetActualPos(1, AXIS_P, &dPos);
// 			FAS_GetCommandPos(1, AXIS_P, &dPos1);
// 			if(fabs((pDoc->m_structInitCondition.dBasePosition - (m_dDistPerDropDummy*pDoc->m_structInitCondition.nDummyCount))-dPos)>ERR_PULSE)
// 			{
// 			pView->PostMessage(WM_ERROR,0,20);
// 			job_step_num = 200;
// 			}							
// 			}
// 			else
// 			{
// 			//Full Base Position Move//
// 			//					FAS_SetLocalPara(1, AXIS_P, 3, pDoc->m_structInitCondition.nDegasSuctionSpeed);
// 			FAS_MoveSingleAxisAbsPos(1, AXIS_P, pDoc->m_structInitCondition.dFullBasePos , pDoc->m_structInitCondition.nDegasSuctionSpeed, TRUE);
// 			Sleep(100);
// 
// 			//Full Base Position Compare//
// 			FAS_GetActualPos(1, AXIS_P, &dPos);
// 			FAS_GetCommandPos(1, AXIS_P, &dPos1);
// 			if(fabs(pDoc->m_structInitCondition.dFullBasePos-dPos)>ERR_PULSE)
// 			{
// 			pView->PostMessage(WM_ERROR,0,20);
// 			job_step_num = 200;
// 			}
// 			}
// 			*/
// 
// 			//8. //Gate Open// => Open Check
// 
// 			//9. 
// 			/*
// 			str.Format("Dummy Loop Count : %d",m_nLoopCount+1);
// 			m_ctrlDummyDrop.SetCaption(str);
// 
// 			//Suction 
// 			//				FAS_SetLocalPara(1, AXIS_P, 3, pDoc->m_structInitCondition.nSuctionSpeed);
// 
// 			m_dDistPerDropDummy = pDoc->m_structInitCondition.dAdjustPosition/pDoc->m_structInitCondition.nDummyCount;
// 			m_dDistPerDropDummy = (double)pView->SubRoundAdjust(m_dDistPerDropDummy);
// 
// 			if(pDoc->m_structInitCondition.m_nBaseType == 0) //Low Base
// 			{
// 			if(((pDoc->m_structInitCondition.dBasePosition - (pDoc->m_structInitCondition.nDummyCount * m_dDistPerDropDummy)) < pDoc->m_structInitCondition.dFullBasePos) ||
// 			((pDoc->m_structInitCondition.dBasePosition - (pDoc->m_structInitCondition.nDummyCount * m_dDistPerDropDummy)) >= pDoc->m_structInitCondition.dBasePosition))
// 			{
// 			job_step_num = 200;
// 			pView->SendMessage(WM_ERROR,0,28);								
// 			}
// 			}
// 			else
// 			{
// 			//adjust distance error
// 			if(((pDoc->m_structInitCondition.dFullBasePos + (pDoc->m_structInitCondition.nDummyCount * m_dDistPerDropDummy)) <= pDoc->m_structInitCondition.dFullBasePos) ||
// 			((pDoc->m_structInitCondition.dFullBasePos + (pDoc->m_structInitCondition.nDummyCount * m_dDistPerDropDummy)) > pDoc->m_structInitCondition.dBasePosition))
// 			{
// 			job_step_num = 200;
// 			pView->SendMessage(WM_ERROR,0,28);								
// 			}
// 			}
// 			*/
// 
// 			//10.
// 			/*
// 			for(j=0; j< pDoc->m_structInitCondition.nDummyCount; j++)
// 			{
// 			//Discharge//
// 			FAS_MoveSingleAxisIncPos(1, AXIS_P, m_dDistPerDropDummy, pDoc->m_structInitCondition.nDischargeSpeed, TRUE);
// 			Sleep(pDoc->m_structDropCondition.nDelay);
// 			}
// 			m_nLoopCount++;	
// 			*/
// 
// 			//11. Loop Check => if(m_nLoopCount != pDoc->m_structInitCondition.nDummyLoop) => 처음부터
// 
// 			//12. 종료
// 		}
// 		break;	
// 	default:
// 		break;
// 	}
// }

void CDlg_HandlerHandlerSPDSetting::EBtnClickedWorkStatusStop()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_WORK_STATUS_STOP:
		{

		}
		break;	
	default:
		break;
	}
}

void CDlg_HandlerHandlerSPDSetting::DisplayWorkStatus()
{
	((CBtnEnh *)GetDlgItem(IDC_SPD_WORK_STATUS_DISPLAY))->SetWindowText(m_strWorkStatus);

	if(m_nProgressVal >= 100)
	{	m_nProgressVal = 100;	}

	if(m_ctrlProgressWorking.GetProgressBarValue() != m_nProgressVal)
	{	m_ctrlProgressWorking.SetProgressBarValue(m_nProgressVal);	}

	
}
