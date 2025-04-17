// Dlg_HandlerManualMotion.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Dlg_HandlerManualMotion.h"

#include "Dlg_MessageBox_Alarm.h"
#include "Dlg_MessageBox_Normal.h"

#include "Dlg_TenKey.h"

//#define TIMER_AREA_SENSOR_MANUAL		501
#define TIMER_TIME_CHECK				600
#define TIMER_BTN_CONTROL_MANUAL		601

// CDlg_HandlerManualMotion 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_HandlerManualMotion, CDialog)

CDlg_HandlerManualMotion::CDlg_HandlerManualMotion(CWnd* pParent /*=NULL*/)
: CDialog(CDlg_HandlerManualMotion::IDD, pParent)
{
	m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호

	m_nLast_SeqNo = 0;
	m_bMonitorMoveLock = FALSE;

	m_nPoint_Last_SeqNo = 0;
	m_bDispPoint_MonitorMoveLock = FALSE;

	m_nStep_Last_SeqNo = 0;
	m_bDispStep_MonitorMoveLock = FALSE;
}

CDlg_HandlerManualMotion::~CDlg_HandlerManualMotion()
{
}

void CDlg_HandlerManualMotion::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EBTN_VIEW_MANUAL_READY, m_ctrlBTN_Manual_Ready);
	DDX_Control(pDX, IDC_EBTN_VIEW_MANUAL_NOZZLE_CHANGE, m_ctrlBTN_Manual_Change);
	DDX_Control(pDX, IDC_EBTN_VIEW_MANUAL_DIPPING, m_ctrlBTN_Manual_Dipping);
	DDX_Control(pDX, IDC_EBTN_VIEW_MANUAL_PURGE, m_ctrlBTN_Manual_Purge);

	DDX_Control(pDX, IDC_ELBL_HANDLER_MANUAL_HEAD_SELECT1, m_ctrlELblHeadSelect[NOZZLE_1]);
	DDX_Control(pDX, IDC_ELBL_HANDLER_MANUAL_HEAD_SELECT2, m_ctrlELblHeadSelect[NOZZLE_2]);
	DDX_Control(pDX, IDC_ELBL_HANDLER_MANUAL_HEAD_SELECT3, m_ctrlELblHeadSelect[NOZZLE_3]);
	DDX_Control(pDX, IDC_ELBL_HANDLER_MANUAL_HEAD_SELECT4, m_ctrlELblHeadSelect[NOZZLE_4]);

	DDX_Control(pDX, IDC_ELBL_VIEW_PURGE_TIME_SET, m_ctrlElblView_Purge_Time);


	////////////////////////////STEP////////////////////
	DDX_Control(pDX, IDC_ELBL_VIEW_LASER_MIN, m_ctrlElblView_SimLaserRangeMin);
	DDX_Control(pDX, IDC_ELBL_VIEW_LASER_MAX, m_ctrlElblView_SimLaserRangeMax);
	DDX_Control(pDX, IDC_ELBL_VIEW_SIM_LASER1, m_ctrlElblView_SimLaserResult[NOZZLE_1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_SIM_LASER2, m_ctrlElblView_SimLaserResult[NOZZLE_2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_SIM_LASER3, m_ctrlElblView_SimLaserResult[NOZZLE_3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_SIM_LASER4, m_ctrlElblView_SimLaserResult[NOZZLE_4]);
	DDX_Control(pDX, IDC_EBTN_VIEW_SIM_LASER_PREVIOUS, m_ctrlBTN_Sim_Laser_Prev);
	DDX_Control(pDX, IDC_EBTN_VIEW_SIM_LASER_NEXT, m_ctrlBTN_Sim_Laser_Next);
	DDX_Control(pDX, IDC_EBTN_VIEW_SIM_LASER_MEASUREMENT, m_ctrlBTN_Sim_Laser_Measure);
	DDX_Control(pDX, IDC_EBTN_VIEW_SIM_DISP_POINT_PREVIOUS, m_ctrlBTN_Sim_Disp_Point_Prev);
	DDX_Control(pDX, IDC_EBTN_VIEW_SIM_DISP_POINT_NEXT, m_ctrlBTN_Sim_Disp_Point_Next);
	DDX_Control(pDX, IDC_EBTN_VIEW_SIM_DISP_POINT_MOVE, m_ctrlBTN_Sim_Disp_Point_Move);
	DDX_Control(pDX, IDC_EBTN_VIEW_SIM_DISP_STEP_PREVIOUS, m_ctrlBTN_Sim_Disp_Step_Prev);
	DDX_Control(pDX, IDC_EBTN_VIEW_SIM_DISP_STEP_NEXT, m_ctrlBTN_Sim_Disp_Step_Next);
	DDX_Control(pDX, IDC_EBTN_VIEW_SIM_DISP_STEP_MOVE, m_ctrlBTN_Sim_Disp_Step_Move);

	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT1, m_ctrlElbl_DispDone[0]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT2, m_ctrlElbl_DispDone[1]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT3, m_ctrlElbl_DispDone[2]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT4, m_ctrlElbl_DispDone[3]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT5, m_ctrlElbl_DispDone[4]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT6, m_ctrlElbl_DispDone[5]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT7, m_ctrlElbl_DispDone[6]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT8, m_ctrlElbl_DispDone[7]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT9, m_ctrlElbl_DispDone[8]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT10, m_ctrlElbl_DispDone[9]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT11, m_ctrlElbl_DispDone[10]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT12, m_ctrlElbl_DispDone[11]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT13, m_ctrlElbl_DispDone[12]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT14, m_ctrlElbl_DispDone[13]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT15, m_ctrlElbl_DispDone[14]);
	DDX_Control(pDX, IDC_EBTN_DISP_DONE_POINT16, m_ctrlElbl_DispDone[15]);

}


BEGIN_MESSAGE_MAP(CDlg_HandlerManualMotion, CDialog)

ON_WM_TIMER()

END_MESSAGE_MAP()


// CDlg_HandlerManualMotion 메시지 처리기입니다.
BEGIN_EVENTSINK_MAP(CDlg_HandlerManualMotion, CDialog)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_HANDLER_MANUAL_CLOSE, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnHandlerManualClose, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_MANUAL_READY, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewManualMaint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_MANUAL_NOZZLE_CHANGE, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewManualNozzleChange, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_MANUAL_DIPPING, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewManualDipping, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_MANUAL_PURGE, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewManualPurge, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_MANUAL_PURGE_STOP, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewManualPurgeStop, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_SIM_LASER_MEASUREMENT, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewSimLaserMeasurement, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_SIM_LASER_PREVIOUS, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewSimLaserPrevious, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_SIM_LASER_NEXT, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewSimLaserNext, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_SIM_DISP_POINT_MOVE, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewSimDispPointMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_SIM_DISP_POINT_NEXT, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewSimDispPointNext, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_SIM_DISP_POINT_PREVIOUS, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewSimDispPointPrevious, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_SIM_DISP_STEP_NEXT, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewSimDispStepNext, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_SIM_DISP_STEP_PREVIOUS, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewSimDispStepPrevious, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_SIM_DISP_STEP_MOVE, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewSimDispStepMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_ELBL_SIM_LASER_CURRENT_POINT, DISPID_CLICK, CDlg_HandlerManualMotion::ClickElblSimLaserCurrentPoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_ELBL_VIEW_PURGE_TIME_SET, DISPID_CLICK, CDlg_HandlerManualMotion::ClickElblViewPurgeTimeSet, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_MANUAL_PURGE, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnManualPurge, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_MANUAL_LASER_ZERO, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnManualLaserZero, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_MANUAL_NOZZLE_TOUCH, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnManualNozzleTouch, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_MANUAL_JIG_Z_ALIGN, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnManualJigZAlign, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_MANUAL_NOZZLE_CENTER, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnManualNozzleCenter, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_MANUAL_BALANCE_H1H3, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnManualBalance_H1H3, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_MANUAL_BALANCE_H2H4, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnManualBalance_H2H4, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_ELBL_HANDLER_MANUAL_HEAD_SELECT1, DISPID_CLICK, CDlg_HandlerManualMotion::ClickElblManualHeadSelect, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_ELBL_HANDLER_MANUAL_HEAD_SELECT2, DISPID_CLICK, CDlg_HandlerManualMotion::ClickElblManualHeadSelect, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_ELBL_HANDLER_MANUAL_HEAD_SELECT3, DISPID_CLICK, CDlg_HandlerManualMotion::ClickElblManualHeadSelect, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_ELBL_HANDLER_MANUAL_HEAD_SELECT4, DISPID_CLICK, CDlg_HandlerManualMotion::ClickElblManualHeadSelect, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_HEAD_NUM_UP, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnHeadNumUp, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_HEAD_NUM_DOWN, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnHeadNumDown, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT1, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT2, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT3, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT4, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT5, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT6, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT7, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT8, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT9, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT10, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT11, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT12, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT13, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT14, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT15, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_DISP_DONE_POINT16, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnDispDonePoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_ELBL_SIM_DISP_CURRENT_POINT, DISPID_CLICK, CDlg_HandlerManualMotion::ClickElblSimDispCurrentPoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_ELBL_VIEW_DISPENSING_DONE_RESET, DISPID_CLICK, CDlg_HandlerManualMotion::ClickElblViewDispensingDoneReset, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_MANUAL_DISP_START, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewManualDispensingControl, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_MANUAL_SUCTION_START, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewManualDispensingControl, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_MANUAL_VAC_ON, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewManualDispensingControl, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_MANUAL_PURGE_ON, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewManualDispensingControl, VTS_NONE)

	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_MANUAL_DISP_JIG_CLAMP, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewManualJigClampControl, VTS_NONE)
	ON_EVENT(CDlg_HandlerManualMotion, IDC_EBTN_VIEW_MANUAL_DISP_JIG_UNCLAMP, DISPID_CLICK, CDlg_HandlerManualMotion::ClickEbtnViewManualJigClampControl, VTS_NONE)

	
END_EVENTSINK_MAP()

BOOL CDlg_HandlerManualMotion::OnInitDialog()
{
	CDialog::OnInitDialog();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_OPEN,STEP_TEMP,_T("IDD_MANUAL_MOTION"),_T("Manual Motion"));

	CRect rectClient;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());
	if (pView != NULL)
	{	
		((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);
		SetWindowPos(NULL, rectClient.left+3, rectClient.top+50, 1018, 718, NULL);
	}

	m_bTimeStart[0] = FALSE;
	m_bTimeStart[1] = FALSE;

	//HEAD Select 표시//
	{
		g_prcMain.m_bUseHeadSelect[NOZZLE_1] = FALSE;
		m_ctrlELblHeadSelect[NOZZLE_1].SetBackColor(DARKGRAY);
		m_ctrlELblHeadSelect[NOZZLE_1].SetForeColor(LIGHTGRAY);
	}
	{
		g_prcMain.m_bUseHeadSelect[NOZZLE_2] = FALSE;
		m_ctrlELblHeadSelect[NOZZLE_2].SetBackColor(DARKGRAY);
		m_ctrlELblHeadSelect[NOZZLE_2].SetForeColor(LIGHTGRAY);
	}
	{
		g_prcMain.m_bUseHeadSelect[NOZZLE_3] = FALSE;
		m_ctrlELblHeadSelect[NOZZLE_3].SetBackColor(DARKGRAY);
		m_ctrlELblHeadSelect[NOZZLE_3].SetForeColor(LIGHTGRAY);
	}
	{	
		g_prcMain.m_bUseHeadSelect[NOZZLE_4] = FALSE;
		m_ctrlELblHeadSelect[NOZZLE_4].SetBackColor(DARKGRAY);
		m_ctrlELblHeadSelect[NOZZLE_4].SetForeColor(LIGHTGRAY);
	}

	CString str = _T("");

	m_nLast_SeqNo = 0;
	m_bMonitorMoveLock = FALSE;

	m_nPoint_Last_SeqNo = 0;
	m_bDispPoint_MonitorMoveLock = FALSE;

	m_nStep_Last_SeqNo = 0;
	m_bDispStep_MonitorMoveLock = FALSE;

	//Purge Time Display//
	str.Format("%.1f", g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Dummy_Disp_Time);
	m_ctrlElblView_Purge_Time.SetWindowText(str);

	m_bPurgeStopBtnClicked = FALSE;


	// Disp Done 변수 관리 기능 초기화
	Display_DispDoneData(NOZZLE_1);


	//Safety Door 해제// 작업자가 Door를 열고 셋업해야 함..
	if(g_pDevice_UserData->m_TesterSystemOption.bSafetyBypassEnable == FALSE) 
	{
		g_pDevice_Dio->Dio_OutBitWrite(OUT_DOOR_BY_PASS, TRUE); //DOOR BY PASS
	}

	ResetDisplayData();

	SetTimer(TIMER_BTN_CONTROL_MANUAL, 500, NULL);
	SetTimer(TIMER_TIME_CHECK, 80, NULL);
	
	//if(g_pDevice_UserData->m_TesterSystemOption.bAreaIntelockEnable == TRUE)
	//{
	//	if(g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_Transfer_Mode == 0) //manual 투입 시에만 유효화, Auto Transfer 적용 시 area sensor 제거
	//	{
	//		SetTimer(TIMER_AREA_SENSOR_MANUAL, 200, NULL);
	//	}
	//}

	if(g_pDevice_Dio->Dio_OutBitRead(OUT_TOPCON_VAC_SOL))
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_MANUAL_VAC_ON))->SetWindowText(_T("VAC ON"));	}
	else
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_MANUAL_VAC_ON))->SetWindowText(_T("VAC OFF"));	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_HandlerManualMotion::PreTranslateMessage(MSG* pMsg)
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

void CDlg_HandlerManualMotion::ClickEbtnHandlerManualClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	g_prcMain.m_bAutoDlg = TRUE;

	OnOK();
}

void CDlg_HandlerManualMotion::ClickEbtnViewManualMaint()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Maint position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{	return;	}

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Moving to Maint position is started by User"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	//UpdateHeadSelectData();

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Maint Position Start"));
	BOOL ret = TRUE;


	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XYZ_Move_Ready_Pos(m_iHeadNo, TRUE, TRUE) == TRUE)
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Maint Position End"));	ret = FALSE;	
		}
		else
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XYZ Moving to Maint Position is Error"));	ret = FALSE;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving Up Error"));	ret = FALSE;	
	}

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerManualMotion::ClickEbtnViewManualNozzleChange()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Nozzle Change position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{	return;	}

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Change Move Started by User"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;
	
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Nozzle Change Position Start"));
	BOOL ret = TRUE;

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
// 		if (g_pDevice_Part->Head_XYZ_Move_Nozzle_Change_Pos(m_iHeadNo, TRUE, FALSE) == TRUE)
// 		{
// 			g_prcMain.m_bEQ_Running = FALSE;
// 
// 			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Nozzle Change Position End"));
// 		}
// 		else
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Moving to Nozzle Change Position is Error"));	ret = FALSE;	
		}
	}
	else
	{
		g_prcMain.m_bEQ_Running = FALSE;
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving Up Error"));	ret = FALSE;	
	}

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerManualMotion::ClickEbtnViewManualDipping()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Nozzle Clean position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{	return;	}

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Clean Move Started by User"));

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head X/Y/Z Move NZL Clean Position Start"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	//UpdateHeadSelectData();

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Nzl_Clean_Pos(m_iHeadNo, 0, TRUE) == TRUE)
		{
			if (! g_pDevice_Part->Head_Z_Move_Nzl_Clean_Pos(m_iHeadNo, TRUE))
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move NZL Clean Position Error"));	
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Moving to NZL Clean Position is Error"));	

				return;	
			}
		}
		else
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head X,Y Move NZL Clean position Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y Moving to NZL Clean position is Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		return;	
	}

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Clean Position End"));
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y,Z Moving to NZL Clean position is End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerManualMotion::ClickEbtnViewManualPurge()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Epoxy purge position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{	return;	}

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();


	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Moving to Epoxy purge point is Started by User"));

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Moving to Head X/Y/Z to Epoxy purge position is Started"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	//UpdateHeadSelectData();

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE) == TRUE)
		{
			if (! g_pDevice_Part->Head_Z_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE))
			{	
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving to Epoxy purge Position is Error"));	
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Moving to Epoxy purge Position is Error"));	
				return;	
			}
		}
		else
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head X,Y Moving to Epoxy purge position is Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y Moving to Epoxy purge position is Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head X,Y,Z Moving to Epoxy purge position is End"));
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y,Z Moving to Epoxy purge position is End"));

	CTime CurrentTime;
	CTime PurgeStartTime;

	PurgeStartTime = CTime::GetCurrentTime();

	//Purge Dispensing
	g_pDevice_Part->Dispensing_Start(m_iHeadNo, FALSE, g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Dummy_Disp_Time);

	while(1)
	{
		CurrentTime = CTime::GetCurrentTime();

		if((CurrentTime - PurgeStartTime) > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Dummy_Disp_Time) break;

		if(m_bPurgeStopBtnClicked == TRUE)
		{
			g_prcMain.m_bStopBtnClicked = FALSE;

			g_prcMain.m_bEQ_Running = FALSE;
			m_bPurgeStopBtnClicked = FALSE;

			break;
		}

		if( (g_prcMain.m_bStopBtnClicked == TRUE) || (g_pDevice_Dio->Dio_InBitRead(IN_SW_STOP) == TRUE) )
		{
			g_prcMain.m_bStopBtnClicked = FALSE;

			g_prcMain.m_bEQ_Running = FALSE;
			m_bPurgeStopBtnClicked = FALSE;

			break;
		}

		// if( Check_AreaSensorOn() == TRUE ) 
		// {
		// 	g_prcMain.m_bEQ_Running = FALSE;
		// 	break;
		// }

		pFrame->XSleep(50);
	}

	g_pDevice_Part->Dispensing_Stop(HEAD_A);


	Sleep(200); 

	g_prcMain.m_bEQ_Running = FALSE;


	//실린지 잔량 업데이트//
	CString strAmount = _T("0.0");
	double dAmount[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};
	double dAmountPercentage[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};
	double dUsedAmount = 0.0;

	//이미 g 단위임//
	dUsedAmount = (g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Dummy_Sealant_Amount) * (g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Dummy_Disp_Time);

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{	
			strAmount = pView->m_ctrlElblView_SealantAmount[i].GetCaption();
			dAmount[i] = atof(strAmount);

			dAmount[i] = dAmount[i] - dUsedAmount;

			strAmount.Format(_T("%.3f"), dAmount[i]);
			pView->m_ctrlElblView_SealantAmount[i].SetCaption(strAmount);

			//100g = 10을 기준으로 한다//
			//변경 : teaching에 설정된 실린지 입력량을 기준으로 현재량의 백분률 계산
			dAmountPercentage[i] = 100 * (dAmount[i] / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount); 

			pView->m_ctrlProgressSealantAmount2[i].SetProgressBarMax(100);
			pView->m_ctrlProgressSealantAmount2[i].SetProgressBarMin(0);
			pView->m_ctrlProgressSealantAmount2[i].SetProgressBarValue((int)(dAmountPercentage[i])); ///10));
		}
	}

	//실런트 경고량(%) Check
	double dAmount_Percentage[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{	
			dAmount_Percentage[i] = (dAmount[i] / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount) * 100.0;

			if(dAmount_Percentage[i] < g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Warning_Amount)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Sealant Warning Amount Error"));	
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Sealant Warning Amount Error"));	
			}
		}
	}
}

void CDlg_HandlerManualMotion::UpdateHeadSelectData()
{
// 	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
// 	COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();
// 
// 	//HEAD Select update//
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_1_ENABLE_MANUAL) )->GetCheck() == TRUE )
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_1] = TRUE;
// 	}
// 	else
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_1] = FALSE;
// 	}
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_2_ENABLE_MANUAL) )->GetCheck() == TRUE )
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_2] = TRUE;
// 	}
// 	else
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_2] = FALSE;
// 	}
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_3_ENABLE_MANUAL) )->GetCheck() == TRUE )
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_3] = TRUE;
// 	}
// 	else
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_3] = FALSE;
// 	}
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_4_ENABLE_MANUAL) )->GetCheck() == TRUE )
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_4] = TRUE;
// 	}
// 	else
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_4] = FALSE;
// 	}
}

BOOL CDlg_HandlerManualMotion::DestroyWindow()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_CLOSE,STEP_TEMP,_T("IDD_MANUAL_MOTION"),_T("Manual Motion"));


	if(g_pDevice_UserData->m_TesterSystemOption.bSafetyBypassEnable == FALSE) 
	{
		g_pDevice_Dio->Dio_OutBitWrite(OUT_DOOR_BY_PASS, FALSE); //DOOR BY PASS
	}

	//if(g_pDevice_UserData->m_TesterSystemOption.bAreaIntelockEnable == TRUE)
	//{
	//	if(g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_Transfer_Mode == 0) //manual 투입 시에만 유효화, Auto Transfer 적용 시 area sensor 제거
	//	{
	//		KillTimer(TIMER_AREA_SENSOR_MANUAL);
	//	}
	//}

	KillTimer(TIMER_BTN_CONTROL_MANUAL);
	KillTimer(TIMER_TIME_CHECK);


	return CDialog::DestroyWindow();
}

void CDlg_HandlerManualMotion::OnTimer(UINT_PTR nIDEvent)
{
	switch(nIDEvent) 
	{	
	//case TIMER_AREA_SENSOR_MANUAL:
	//	{
	//		if(Timer_Area_Check() == TRUE)
	//		{
	//			//Alarm 메시지 자동 Close
	//		}
	//	}			
	//	break;

	case TIMER_BTN_CONTROL_MANUAL:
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

			//////////////////////////////////////////////////////////////////////////
			//Suction & DISP SPD 위치 체크
			BOOL bSuctionPosCheck = TRUE, bDispPosCheck = TRUE;
			for(int i = 0; i < NOZZLE_MAX; i++)
			{
				//선택된 해드 하나라도 정위치에 없으면 FALSE
				if(g_prcMain.m_bUseHeadSelect[i] != TRUE)
				{		continue;		}

				//Suction 위치 체크
				double dPos = 0.0;
				g_pDeviceFAS_PR->GetActualPos(SPD_AXIS_P1 + i, &dPos);
				if(		(g_pDevice_Part->Check_SPD_G_Position(i, G_CLOSE_POS, FALSE) != TRUE)
					||	(fabs(dPos - g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[i].SPD_P_Teach.dSuctionPosition) > 50) )
				{
					bSuctionPosCheck = FALSE;
				}

				//위치 체크
				if(		(g_pDevice_Part->Check_SPD_G_Position(i, G_OPEN_POS, FALSE) != TRUE)
					||	(fabs(dPos - g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[i].SPD_P_Teach.dDropBasePosition) > 50) )
				{
					bDispPosCheck = FALSE;
				}
			}

			if(bSuctionPosCheck)
			{
				if(((CBtnEnh*)GetDlgItem(IDC_ELBL_MANUAL_PUMP_SUCTION_POS_CHECK))->GetBackColor() != LIGHTGREEN)
				{	((CBtnEnh*)GetDlgItem(IDC_ELBL_MANUAL_PUMP_SUCTION_POS_CHECK))->SetBackColor(LIGHTGREEN);		}
			}
			else
			{
				if(((CBtnEnh*)GetDlgItem(IDC_ELBL_MANUAL_PUMP_SUCTION_POS_CHECK))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh*)GetDlgItem(IDC_ELBL_MANUAL_PUMP_SUCTION_POS_CHECK))->SetBackColor(LIGHTGRAY);		}
			}

			if(bDispPosCheck)
			{
				if(((CBtnEnh*)GetDlgItem(IDC_ELBL_MANUAL_PUMP_DISPENSING_POS_CHECK))->GetBackColor() != LIGHTGREEN)
				{	((CBtnEnh*)GetDlgItem(IDC_ELBL_MANUAL_PUMP_DISPENSING_POS_CHECK))->SetBackColor(LIGHTGREEN);		}
			}
			else
			{
				if(((CBtnEnh*)GetDlgItem(IDC_ELBL_MANUAL_PUMP_DISPENSING_POS_CHECK))->GetBackColor() != LIGHTGRAY)
				{	((CBtnEnh*)GetDlgItem(IDC_ELBL_MANUAL_PUMP_DISPENSING_POS_CHECK))->SetBackColor(LIGHTGRAY);		}
			}

		}			
		break;
	case TIMER_TIME_CHECK:
		{
			CString strTemp = _T("");
			if(m_bTimeStart[0])
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_MANUAL_DISP_SUCTION_CUR_TIME))->GetBackColor() != YELLOW)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_MANUAL_DISP_SUCTION_CUR_TIME))->SetBackColor(YELLOW);	}
				else
				{
					m_dCurrentTime = ( 0.001 * (GetTickCount() - m_dwStartTime) );
					strTemp.Format(_T("%.2f"), m_dCurrentTime);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_MANUAL_DISP_SUCTION_CUR_TIME))->SetWindowText(strTemp);
				}			
			}

			if(m_bTimeStart[1])
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_MANUAL_DISPENSING_TIME))->GetBackColor() != YELLOW)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_MANUAL_DISPENSING_TIME))->SetBackColor(YELLOW);	}
				else
				{
					m_dCurrentTime = ( 0.001 * (GetTickCount() - m_dwStartTime) );
					strTemp.Format(_T("%.2f"), m_dCurrentTime);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_MANUAL_DISPENSING_TIME))->SetWindowText(strTemp);
				}
			}

		}
		break;

	default:

		break;
	}

	CDialog::OnTimer(nIDEvent);
}

BOOL CDlg_HandlerManualMotion::Timer_Area_Check()
{
	CString strLog = _T("");

	if(g_prcMain.m_bEQ_Running == TRUE) // && (ThreadData[Thread_DISP].nJobStep != STEP_IDLE))
	{
		if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR))
		{
			//Motion E-Stop or Stop
			g_pDevice_Motion->MoveStop_Emg(); //E-Stop -> Stop

			g_prcMain.m_bEQ_Running = FALSE;
			g_prcMain.m_bStopBtnClicked = TRUE;

			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Area Sensor have been detected. / All Axis Emergency Stop!!!"));


//			g_pDevice_Part->TowerLampControl(LAMP_EMERGENCY);		//알람 울리지 않고 Alarm Messag만 출력-고객사 요청

			return FALSE;
		}
		else
		{
			return TRUE;
		}
	}
	return TRUE;
}

void CDlg_HandlerManualMotion::ButtonActivation(BOOL bActvation)
{
	if(m_ctrlBTN_Manual_Ready.GetEnabled() != bActvation)
		m_ctrlBTN_Manual_Ready.SetEnabled(bActvation);
	if(m_ctrlBTN_Manual_Change.GetEnabled() != bActvation)
		m_ctrlBTN_Manual_Change.SetEnabled(bActvation);
	if(m_ctrlBTN_Manual_Dipping.GetEnabled() != bActvation)
		m_ctrlBTN_Manual_Dipping.SetEnabled(bActvation);
	if(m_ctrlBTN_Manual_Purge.GetEnabled() != bActvation)
		m_ctrlBTN_Manual_Purge.SetEnabled(bActvation);

	///////////////////////////////////////////////////

	if(m_ctrlBTN_Sim_Laser_Prev.GetEnabled() != bActvation)
		m_ctrlBTN_Sim_Laser_Prev.SetEnabled(bActvation);
	if(m_ctrlBTN_Sim_Laser_Next.GetEnabled() != bActvation)
		m_ctrlBTN_Sim_Laser_Next.SetEnabled(bActvation);
	//m_ctrlBTN_Sim_Disp_Point_Prev.SetEnabled(bActvation);
	//m_ctrlBTN_Sim_Disp_Point_Next.SetEnabled(bActvation);
	//m_ctrlBTN_Sim_Disp_Point_Move.SetEnabled(bActvation);
	//m_ctrlBTN_Sim_Disp_Step_Prev.SetEnabled(bActvation);
	//m_ctrlBTN_Sim_Disp_Step_Next.SetEnabled(bActvation);

	//GetDlgItem(IDC_ELBL_SIM_LASER_CURRENT_POINT)->EnableWindow(bActvation);
	//GetDlgItem(IDC_ELBL_SIM_DISP_CURRENT_POINT)->EnableWindow(bActvation);
	//GetDlgItem(IDC_EDIT_SIM_DISP_CURRENT_STEP)->EnableWindow(bActvation);

	BOOL bCaliCheck = FALSE;
	for(int nHeadNo = 0; nHeadNo < NOZZLE_MAX; nHeadNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nHeadNo] == TRUE)
		{
			if(g_prcMain.bCalibrationComplete[nHeadNo][0] == TRUE)
				bCaliCheck = TRUE;
			else
				bCaliCheck = FALSE;
		}
	}

	if(bCaliCheck)
	{
		GetDlgItem(IDC_ELBL_SIM_DISP_CURRENT_POINT)->EnableWindow(bActvation);
		GetDlgItem(IDC_EDIT_SIM_DISP_CURRENT_STEP)->EnableWindow(bActvation);

		m_ctrlBTN_Sim_Disp_Point_Prev.SetEnabled(bActvation);
		m_ctrlBTN_Sim_Disp_Point_Next.SetEnabled(bActvation);
		m_ctrlBTN_Sim_Disp_Point_Move.SetEnabled(bActvation);
		m_ctrlBTN_Sim_Disp_Step_Prev.SetEnabled(bActvation);
		m_ctrlBTN_Sim_Disp_Step_Next.SetEnabled(bActvation);
		m_ctrlBTN_Sim_Disp_Step_Move.SetEnabled(bActvation);
	}
	else
	{
		GetDlgItem(IDC_ELBL_SIM_DISP_CURRENT_POINT)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_SIM_DISP_CURRENT_STEP)->EnableWindow(FALSE);

		m_ctrlBTN_Sim_Disp_Point_Prev.SetEnabled(FALSE);
		m_ctrlBTN_Sim_Disp_Point_Next.SetEnabled(FALSE);
		m_ctrlBTN_Sim_Disp_Point_Move.SetEnabled(FALSE);
		m_ctrlBTN_Sim_Disp_Step_Prev.SetEnabled(FALSE);
		m_ctrlBTN_Sim_Disp_Step_Next.SetEnabled(FALSE);
		m_ctrlBTN_Sim_Disp_Step_Move.SetEnabled(FALSE);
	}

	//-------------------------------------------------------------------------------------------------------------
	//Dispensing 위치에 있을 때만 Dispensing 되도록 Interlock
	BOOL bUseDispShot = TRUE;
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			double dCurPosX = 0.0, dCurPosY = 0.0, dCurPosZ = 0.0;
			dCurPosX = g_pDevice_Motion->GetActualPos(HEAD_X_A);
			dCurPosY = g_pDevice_Motion->GetActualPos(HEAD_Y_A);
			dCurPosZ = g_pDevice_Motion->GetActualPos(HEAD_Z1_A+i);

			double dSettingPos[4] = {0.0, 0.0, 0.0, 0.0};

			//X축
			dSettingPos[0] = g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Disp_AbsPos_bySeq[0][HEAD_X] + (g_pDevice_UserData->m_TesterRecipe.Head_Information[0].Point_Data.dPos_X[0]);
			dSettingPos[1] = g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Disp_AbsPos_bySeq[0][HEAD_X] + (g_pDevice_UserData->m_TesterRecipe.Head_Information[1].Point_Data.dPos_X[0]);
			if(		(fabs(dCurPosX - dSettingPos[0]) > 0.1)
				&&	(fabs(dCurPosX - dSettingPos[1]) > 0.1))
			{
				bUseDispShot = FALSE;
			}

			//Y축
			dSettingPos[0] = g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Disp_AbsPos_bySeq[0][HEAD_Y] - (g_pDevice_UserData->m_TesterRecipe.Head_Information[0].Point_Data.dPos_Y[0]);
			dSettingPos[1] = g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Disp_AbsPos_bySeq[0][HEAD_Y] - (g_pDevice_UserData->m_TesterRecipe.Head_Information[2].Point_Data.dPos_Y[0]);
			if(		(fabs(dCurPosY - dSettingPos[0]) > 0.1)
				&&	(fabs(dCurPosY - dSettingPos[1]) > 0.1))
			{
				bUseDispShot = FALSE;
			}

			//Z축
			dSettingPos[0] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].NOZZLE_CENTER_FIRST_POS + g_pDevice_UserData->m_TesterRecipe.Head_Information[0].Point_Data.dPos_Z[0];
			dSettingPos[1] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].NOZZLE_CENTER_FIRST_POS + g_pDevice_UserData->m_TesterRecipe.Head_Information[1].Point_Data.dPos_Z[0];
			dSettingPos[2] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].NOZZLE_CENTER_FIRST_POS + g_pDevice_UserData->m_TesterRecipe.Head_Information[2].Point_Data.dPos_Z[0];
			dSettingPos[3] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].NOZZLE_CENTER_FIRST_POS + g_pDevice_UserData->m_TesterRecipe.Head_Information[3].Point_Data.dPos_Z[0];


			if(		(fabs(dCurPosZ - dSettingPos[0]) > 0.1 && fabs(dCurPosZ - dSettingPos[1]) > 0.1)
				&&	(fabs(dCurPosZ - dSettingPos[2]) > 0.1 && fabs(dCurPosZ - dSettingPos[3]) > 0.1)	)
			{
				bUseDispShot = FALSE;
			}
		}
	}

	if(		(g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE)
		&&	(g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)	)
	{
		((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_MANUAL_SUCTION_START))->SetEnabled(FALSE);
		((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_MANUAL_DISP_START))->SetEnabled(FALSE);
	}
	else
	{
		((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_MANUAL_SUCTION_START))->SetEnabled(TRUE);
		((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_MANUAL_DISP_START))->SetEnabled(bUseDispShot);
	}
	//-------------------------------------------------------------------------------------------------------------

}

void CDlg_HandlerManualMotion::ClickEbtnViewManualPurgeStop()
{
	g_pDevice_Part->Dispensing_Stop(HEAD_A);
	m_bPurgeStopBtnClicked = TRUE;
}

BOOL CDlg_HandlerManualMotion::ResetDisplayData()
{
	CString str = _T("");

	SetDlgItemText(IDC_ELBL_SIM_LASER_CURRENT_POINT, _T("1"));
	SetDlgItemText(IDC_ELBL_SIM_DISP_CURRENT_POINT, _T("1"));
	SetDlgItemText(IDC_EDIT_SIM_DISP_CURRENT_STEP, _T("1"));

	str.Format("%d", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nGapCountTotal);
	SetDlgItemText(IDC_EDIT_SIM_LASER_TOTAL_POINT, str);

	str.Format("%d", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo);
	SetDlgItemText(IDC_EDIT_SIM_DISP_TOTAL_POINT, str);

	str.Format("%d", g_pDevice_UserData->m_TesterRecipe.Head_Information[0].Point_Data.nDottingCount);
	SetDlgItemText(IDC_EDIT_SIM_DISP_TOTAL_STEP, str);

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		m_ctrlElblView_SimLaserResult[i].SetWindowText("-99.999");
		m_ctrlElblView_SimLaserResult[i].SetBackColor(WHITE);
	}

	//Laser Interlock Range Display//
	str.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin);
	m_ctrlElblView_SimLaserRangeMin.SetWindowText(str);

	str.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax);
	m_ctrlElblView_SimLaserRangeMax.SetWindowText(str);

	//Laser Value 초기화
	for(int i = 0; i < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nGapCountTotal; i++)
	{
		for(int nHeadNo = 0; nHeadNo < NOZZLE_MAX; nHeadNo++)
		{
			g_pDevice_UserData->m_LaserJudgementResult[nHeadNo].dGapResult[i] = -99.999;
		}
	}

	return TRUE;
}

void CDlg_HandlerManualMotion::SimGapPointMove(int nDirection)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Manual Laser Poinst Move is started by User"));

	// Error 상태 체크
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Step is Error"));
		pView->ShortMsgDisplay(_T("Step is Error"));
		return;
	}
	/*
	//선택된 Head update
	//UpdateHeadSelectData();

	if((g_prcMain.m_bUseHeadSelect[NOZZLE_1] == FALSE) && (g_prcMain.m_bUseHeadSelect[NOZZLE_2] == FALSE)
		&& (g_prcMain.m_bUseHeadSelect[NOZZLE_3] == FALSE) && (g_prcMain.m_bUseHeadSelect[NOZZLE_4] == FALSE))
	{
		CString strTemp = "";
		//선택된 Head가 없다.//
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("No head selected, Select HEAD on the screen."));
		strTemp.Format(_T("No head selected, Select HEAD on the screen."));
		pView->ShortMsgDisplay(strTemp);

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("No head selected, Select HEAD on the screen."), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				for(int j = 0; j < 3; j++)
				{
					if(g_prcMain.bCalibrationComplete[i][j] == FALSE)
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Calibration Error, Please Excute Calibration Job"));
						pView->ShortMsgDisplay(_T("Calibration Error, Please Excute Calibration Job"));

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Calibration Error, Please Excute Calibration Job"), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						return;
					}
				}
			}
		}
	}

	//g_prcMain.m_bEQ_Running = TRUE;


	if (m_bMonitorMoveLock == FALSE)
	{
		m_bMonitorMoveLock = TRUE;

		int nConfirm_Gap_Point = 0;
		nConfirm_Gap_Point = m_nLast_SeqNo;

		CString strTemp = _T("");

		switch (nDirection)
		{
		case LEFT:
			{
				if(nConfirm_Gap_Point > 0)
				{
					nConfirm_Gap_Point = nConfirm_Gap_Point - 1;
				}
				else
				{
					m_bMonitorMoveLock = FALSE;
					return;
				}
			}
			break;
		case RIGHT:
			{
				if(nConfirm_Gap_Point < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nGapCountTotal - 1)
				{
					nConfirm_Gap_Point = nConfirm_Gap_Point + 1;
				}
				else
				{
					m_bMonitorMoveLock = FALSE;
					return;
				}
			}
			break;
		}

		int i = 0;
		bool bGapDisableSkip = false;
		bool bError = false;

			//smkang 220718 GapDisalbe 일때 0으로 들어가도록 수정 
		if(g_pDevice_UserData->bGapDisable[nConfirm_Gap_Point] == TRUE)
		{
			for(int i = 0; i < NOZZLE_MAX; i++)
			{
				if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
				{

					g_pDevice_UserData->m_LaserJudgementResult[i].result = 0.0;
					g_pDevice_UserData->m_LaserJudgementResult[i].ResultCnt = 0; 

					g_pDevice_UserData->m_LaserJudgementResult[i].dGapResult[nConfirm_Gap_Point] = 0.0;

					bGapDisableSkip = true;
				}
			}
		
		}

		if(!bGapDisableSkip)
		{

			for(i = 0; i < NOZZLE_MAX; i++)
			{	
				m_ctrlElblView_SimLaserResult[i].SetWindowText("0.0");
				m_ctrlElblView_SimLaserResult[i].SetBackColor(WHITE);
			}

			g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Laser Position Start"));

			double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};

			for(i = 0; i < NOZZLE_MAX; i++)
			{
			  if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			  {
				 //각 Laser 측정 포인트 Z 반영
				 dGap_Offset[i] = g_pDevice_UserData->dGap_Pos_Z[nConfirm_Gap_Point];

				 dGap_Offset[i] += g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i];
			  }
			}

			if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
			{
				if (g_pDevice_Part->Head_XY_Move_Laser_Point_Auto(HEAD_A, 0, 0, nConfirm_Gap_Point, TRUE))
				{
					if (! g_pDevice_Part->Head_Z_Move_Auto_Laser_Zero_Pos(HEAD_A, TRUE, dGap_Offset, 0, nConfirm_Gap_Point))				
					{
						g_prcMain.m_bEQ_Running = FALSE;

						m_bMonitorMoveLock = FALSE;
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Laser Position Error"));	
						return;	
					}
				}
				else
				{	
					g_prcMain.m_bEQ_Running = FALSE;

					m_bMonitorMoveLock = FALSE;
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Laser Position Error"));	
					return;
				}
			}
			else
			{	
				g_prcMain.m_bEQ_Running = FALSE;

				m_bMonitorMoveLock = FALSE;
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
				return;	
			}

			//Laser 측정 Logic//
			pFrame->XSleep((int)(g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay*1000.0));					
			
			//CString strTemp = _T("");
			strTemp.Format("[Teach Param] Laser_Start_Delay %.3f sec 완료", 
				g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay);
				
			g_pDevice_LogCtrl->SaveLog(LOG_TEST, STEP_TEMP, strTemp);
			pView->ShortMsgDisplay(strTemp);

			int iHead = 0;
			for(iHead = 0; iHead < NOZZLE_MAX; iHead++)
			{
				g_pDevice_UserData->m_LaserJudgementResult[iHead].result = -999.999;
				g_pDevice_UserData->m_LaserJudgementResult[iHead].ResultCnt = 0; 
				g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;
			}

			double dValue = 0.0;
			BOOL bOn[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};

			iHead = 0;
			i = 0;

			for(i = 0; i < NOZZLE_MAX; i++)
			{
				if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
				{
					//GAP-GO Signal Check
					bOn[i] = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1 + i);	

					if(bOn[i] == FALSE) //GO Signal 범위 밖이면, 0.25mm 내리거나 올려보자...//TEST 후에...//
					{
						m_nLast_SeqNo = nConfirm_Gap_Point;

						CString strTmp = _T("");

						strTmp.Format(_T("%d"), m_nLast_SeqNo+1);
						SetDlgItemText(IDC_ELBL_SIM_LASER_CURRENT_POINT, strTmp);

						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
						g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;

						g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
						pView->ShortMsgDisplay(_T("Laser Data Error"));
						m_bMonitorMoveLock = FALSE;

						bError = true;

					}
				}
			}

			if(!bError)
			{
				double hlg1_data[NOZZLE_MAX];

				for(i = 0; i < NOZZLE_MAX; i++)
				{
					if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
					{
						if(g_pHLG1Comm->Read_MeasData(i+1,&hlg1_data[i]) == FALSE)
						{
							m_nLast_SeqNo = nConfirm_Gap_Point;

							CString strTmp = _T("");

							strTmp.Format(_T("%d"), m_nLast_SeqNo+1);
							SetDlgItemText(IDC_ELBL_SIM_LASER_CURRENT_POINT, strTmp);

							g_prcMain.m_bEQ_Running = FALSE;

							g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
							g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;

							g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
							pView->ShortMsgDisplay(_T("Laser Data Error"));
							m_bMonitorMoveLock = FALSE;

							bError = true;
						}

						g_pDevice_UserData->m_LaserJudgementResult[i].result = hlg1_data[i];

						g_pDevice_UserData->m_LaserJudgementResult[i].dGapResult[nConfirm_Gap_Point]
							= g_pDevice_UserData->m_LaserJudgementResult[i].result;

						strTemp.Format("Laser Result : %.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);
						pView->ShortMsgDisplay(strTemp);
						g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
					}
				}
			}
		}
		for(i = 0; i < NOZZLE_MAX; i++)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{	
				if ((g_pDevice_UserData->m_LaserJudgementResult[i].result > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax)
					|| (g_pDevice_UserData->m_LaserJudgementResult[i].result < g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin))
				{
					strTemp.Format("Laser Min/Max Over ( %.3f )", g_pDevice_UserData->m_LaserJudgementResult[i].result);
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);

					strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);

					m_ctrlElblView_SimLaserResult[i].SetWindowText(strTemp);
					m_ctrlElblView_SimLaserResult[i].SetBackColor(RED);
					g_prcMain.m_bEQ_Running = FALSE;
				}
				else
				{
					strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);

					m_ctrlElblView_SimLaserResult[i].SetWindowText(strTemp);
					m_ctrlElblView_SimLaserResult[i].SetBackColor(GREEN);
				}
			}
		}

		m_nLast_SeqNo = nConfirm_Gap_Point;

		CString strTmp = _T("");

		strTmp.Format(_T("%d"), m_nLast_SeqNo+1);
		SetDlgItemText(IDC_ELBL_SIM_LASER_CURRENT_POINT, strTmp);

		m_bMonitorMoveLock = FALSE;

		//g_prcMain.m_bEQ_Running = FALSE;
		if(!bError)
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser Measurement Complete."));
	}
	else
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser Point Next Step Moving."));
	}

	*/
}

void CDlg_HandlerManualMotion::ClickEbtnViewSimLaserMeasurement()
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Manual Laser Poinst Move is started by User"));

	// Error 상태 체크
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Step is Error"));
		pView->ShortMsgDisplay(_T("Step is Error"));
		return;
	}

	/*
	//선택된 Head update
	//UpdateHeadSelectData();

	if((g_prcMain.m_bUseHeadSelect[NOZZLE_1] == FALSE) && (g_prcMain.m_bUseHeadSelect[NOZZLE_2] == FALSE)
		&& (g_prcMain.m_bUseHeadSelect[NOZZLE_3] == FALSE) && (g_prcMain.m_bUseHeadSelect[NOZZLE_4] == FALSE))
	{
		CString strTemp = "";
		//선택된 Head가 없다.//
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("No head selected, Select HEAD on the screen."));
		strTemp.Format(_T("No head selected, Select HEAD on the screen."));
		pView->ShortMsgDisplay(strTemp);

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("No head selected, Select HEAD on the screen."), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				for(int j = 0; j < 3; j++)
				{
					if(g_prcMain.bCalibrationComplete[i][j] == FALSE)
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Calibration Error, Please Excute Calibration Job"));
						pView->ShortMsgDisplay(_T("Calibration Error, Please Excute Calibration Job"));
						
						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Calibration Error, Please Excute Calibration Job"), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						return;
					}
				}
			}
		}
	}

	CString str;
	int nConfirm_Gap_Point = 0;
	bool bGapDisableSkip = false;
	bool bError = false;

	GetDlgItemText(IDC_ELBL_SIM_LASER_CURRENT_POINT, str);
	nConfirm_Gap_Point = atoi(str);

	nConfirm_Gap_Point = nConfirm_Gap_Point - 1;

	if((nConfirm_Gap_Point < 0) || (nConfirm_Gap_Point >= g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nGapCountTotal))
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser Point Range Over."));	
		return;
	}

	CString strTemp = _T("");

	m_nStep_Last_SeqNo = 0;
	strTemp.Format(_T("%d"), m_nStep_Last_SeqNo+1);
	SetDlgItemText(IDC_EDIT_SIM_DISP_CURRENT_STEP, strTemp);

	//smkang 220718 GapDisalbe 일때 0으로 들어가도록 수정 
	if(g_pDevice_UserData->bGapDisable[nConfirm_Gap_Point] == TRUE)
	{
		for(int i = 0; i < NOZZLE_MAX; i++)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{

				g_pDevice_UserData->m_LaserJudgementResult[i].result = 0.0;
				g_pDevice_UserData->m_LaserJudgementResult[i].ResultCnt = 0; 

				g_pDevice_UserData->m_LaserJudgementResult[i].dGapResult[nConfirm_Gap_Point] = 0.0;

				bGapDisableSkip = true;
			}
		}
	
	}

	if(!bGapDisableSkip)
	{
		g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Laser Position Start"));

		g_prcMain.m_bEQ_Running = TRUE;

		double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};

		int i = 0;

		for(i = 0; i < NOZZLE_MAX; i++)
		{	
			m_ctrlElblView_SimLaserResult[i].SetWindowText("0.0");
			m_ctrlElblView_SimLaserResult[i].SetBackColor(WHITE);
		}

		for(i = 0; i < NOZZLE_MAX; i++)
		{
		  if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		  {
			 //각 Laser 측정 포인트 Z 반영
			 dGap_Offset[i] = g_pDevice_UserData->dGap_Pos_Z[nConfirm_Gap_Point];

			 dGap_Offset[i] += g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i];
		  }
		}

		if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
		{
			if (g_pDevice_Part->Head_XY_Move_Laser_Point_Auto(HEAD_A, 0, 0, nConfirm_Gap_Point, TRUE))
			{
				if (! g_pDevice_Part->Head_Z_Move_Auto_Laser_Zero_Pos(HEAD_A, TRUE, dGap_Offset, 0, nConfirm_Gap_Point))				
				{
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Laser Position Error"));	
					return;	
				}
			}
			else
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Laser Position Error"));	
				return;
			}
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
			return;	
		}

		//Laser 측정 Logic//
		pFrame->XSleep((int)(g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay*1000.0));					

		//CString strTemp = _T("");
		strTemp.Format("[Teach Param] Laser_Start_Delay %.3f sec 완료", 
			g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay);

		g_pDevice_LogCtrl->SaveLog(LOG_TEST, STEP_TEMP, strTemp);
		pView->ShortMsgDisplay(strTemp);
		
		int iHead = 0;
		for(iHead = 0; iHead < NOZZLE_MAX; iHead++)
		{
			g_pDevice_UserData->m_LaserJudgementResult[iHead].result = -999.999;
			g_pDevice_UserData->m_LaserJudgementResult[iHead].ResultCnt = 0; 
			g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;
		}

		double dValue = 0.0;
		BOOL bOn[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};

		
		iHead = 0;
		i = 0;

		for(i = 0; i < NOZZLE_MAX; i++)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				//GAP-GO Signal Check
				bOn[i] = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1 + i);	

				if(bOn[i] == FALSE) //GO Signal 범위 밖이면, 0.25mm 내리거나 올려보자...//TEST 후에...//
				{
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
					g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;

					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
					pView->ShortMsgDisplay(_T("Laser Data Error"));

					bError = true;
					
				}
			}
		}

		if(!bError)
		{
			double hlg1_data[NOZZLE_MAX];

			for(i = 0; i < NOZZLE_MAX; i++)
			{
				if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
				{
					if(g_pHLG1Comm->Read_MeasData(i+1,&hlg1_data[i]) == FALSE)
					{
						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
						g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;

						g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
						pView->ShortMsgDisplay(_T("Laser Data Error"));

						bError = true;
					}

					g_pDevice_UserData->m_LaserJudgementResult[i].result = hlg1_data[i];

					g_pDevice_UserData->m_LaserJudgementResult[i].dGapResult[nConfirm_Gap_Point]
						= g_pDevice_UserData->m_LaserJudgementResult[i].result;

					strTemp.Format("Laser Result : %.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);
					pView->ShortMsgDisplay(strTemp);
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
				}
			}
		}
	}

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{	
			if ((g_pDevice_UserData->m_LaserJudgementResult[i].result > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax)
				|| (g_pDevice_UserData->m_LaserJudgementResult[i].result < g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin))
			{
				strTemp.Format("Laser Min/Max Over ( %.3f )", g_pDevice_UserData->m_LaserJudgementResult[i].result);
				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);

				strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);

				m_ctrlElblView_SimLaserResult[i].SetWindowText(strTemp);
				m_ctrlElblView_SimLaserResult[i].SetBackColor(RED);

				g_prcMain.m_bEQ_Running = FALSE;
				
			}
			else
			{
				strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);

				m_ctrlElblView_SimLaserResult[i].SetWindowText(strTemp);
				m_ctrlElblView_SimLaserResult[i].SetBackColor(GREEN);
			}
		}
	}

	m_nLast_SeqNo = nConfirm_Gap_Point;

	g_prcMain.m_bEQ_Running = FALSE;
	if(!bError)
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser Measurement Complete."));
	*/
}	

void CDlg_HandlerManualMotion::ClickEbtnViewSimLaserPrevious()
{
	g_prcMain.m_bEQ_Running = TRUE;
	SimGapPointMove(LEFT);
	g_prcMain.m_bEQ_Running = FALSE;

	CString strTmp = "";

	m_nStep_Last_SeqNo = 0;
	strTmp.Format(_T("%d"), m_nStep_Last_SeqNo+1);
	SetDlgItemText(IDC_EDIT_SIM_DISP_CURRENT_STEP, strTmp);
}

void CDlg_HandlerManualMotion::ClickEbtnViewSimLaserNext()
{
	g_prcMain.m_bEQ_Running = TRUE;
	SimGapPointMove(RIGHT);
	g_prcMain.m_bEQ_Running = FALSE;

	CString strTmp = "";

	m_nStep_Last_SeqNo = 0;
	strTmp.Format(_T("%d"), m_nStep_Last_SeqNo+1);
	SetDlgItemText(IDC_EDIT_SIM_DISP_CURRENT_STEP, strTmp);
}

void CDlg_HandlerManualMotion::ClickEbtnViewSimDispPointMove()
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Manual Laser Poinst Move is started by User"));

	// Error 상태 체크
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Step is Error"));
		pView->ShortMsgDisplay(_T("Step is Error"));
		return;
	}


	//선택된 Head update
	//UpdateHeadSelectData();

	if((g_prcMain.m_bUseHeadSelect[NOZZLE_1] == FALSE) && (g_prcMain.m_bUseHeadSelect[NOZZLE_2] == FALSE)
		&& (g_prcMain.m_bUseHeadSelect[NOZZLE_3] == FALSE) && (g_prcMain.m_bUseHeadSelect[NOZZLE_4] == FALSE))
	{
		CString strTemp = "";
		//선택된 Head가 없다.//
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("No head selected, Select HEAD on the screen."));
		strTemp.Format(_T("No head selected, Select HEAD on the screen."));
		pView->ShortMsgDisplay(strTemp);

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("No head selected, Select HEAD on the screen."), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}


	//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
/*	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				for(int j = 0; j < 3; j++)
				{
					if(g_prcMain.bCalibrationComplete[i][j] == FALSE)
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Calibration Error, Please Excute Calibration Job"));
						pView->ShortMsgDisplay(_T("Calibration Error, Please Excute Calibration Job"));
						
						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Calibration Error, Please Excute Calibration Job"), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						return;
					}
				}
			}
		}
	}
*/
	//Laser 완료가 안되어 있으면 진행 하지 말자//
	g_prcMain.m_bEQ_Running = TRUE;


	CString str;
	int nConfirm_Disp_Point = 0;

	GetDlgItemText(IDC_ELBL_SIM_DISP_CURRENT_POINT, str);
	nConfirm_Disp_Point = atoi(str);

	nConfirm_Disp_Point = nConfirm_Disp_Point - 1;

	if((nConfirm_Disp_Point < 0) || (nConfirm_Disp_Point >= g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo))
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Dispensing Point Range Over."));	
		return;
	}

	CString strTemp = _T("");

	m_nStep_Last_SeqNo = 0;
	strTemp.Format(_T("%d"), m_nStep_Last_SeqNo+1);
	SetDlgItemText(IDC_EDIT_SIM_DISP_CURRENT_STEP, strTemp);

	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Dispensing 1st Position Start"));

	int i = 0;

	//Z축은 무조건 UP// 어떤 위치에서 시작할지 모르니.//
	if (g_pDevice_Part->Head_Z_Move_Up_Pos(HEAD_A, TRUE) != TRUE)
	{
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		return;	
	}

	if (g_pDevice_Part->Head_XY_Move_Disp_First_Pos(HEAD_A, nConfirm_Disp_Point, 0, 0, FALSE, TRUE) != TRUE) //1번 Pattern의 시작점으로 이동//	
	{
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Moving head XY to dispensing line start position is Error"));	
		return;	
	}


	m_nPoint_Last_SeqNo = nConfirm_Disp_Point;

	g_prcMain.m_bEQ_Running = FALSE;


	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Dispensing Point Move Complete."));
}

void CDlg_HandlerManualMotion::ClickEbtnViewSimDispPointNext()
{
	g_prcMain.m_bEQ_Running = TRUE;
	SimDispPointMove(RIGHT);
	g_prcMain.m_bEQ_Running = FALSE;

	CString strTmp = "";

	m_nStep_Last_SeqNo = 0;
	strTmp.Format(_T("%d"), m_nStep_Last_SeqNo+1);
	SetDlgItemText(IDC_EDIT_SIM_DISP_CURRENT_STEP, strTmp);
}

void CDlg_HandlerManualMotion::ClickEbtnViewSimDispPointPrevious()
{
	g_prcMain.m_bEQ_Running = TRUE;
	SimDispPointMove(LEFT);
	g_prcMain.m_bEQ_Running = FALSE;

	CString strTmp = "";

	m_nStep_Last_SeqNo = 0;
	strTmp.Format(_T("%d"), m_nStep_Last_SeqNo+1);
	SetDlgItemText(IDC_EDIT_SIM_DISP_CURRENT_STEP, strTmp);
}

void CDlg_HandlerManualMotion::SimDispPointMove(int nDirection)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Manual Laser Poinst Move is started by User"));

	// Error 상태 체크
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Step is Error"));
		pView->ShortMsgDisplay(_T("Step is Error"));
		return;
	}


	//선택된 Head update
	//UpdateHeadSelectData();

	if((g_prcMain.m_bUseHeadSelect[NOZZLE_1] == FALSE) && (g_prcMain.m_bUseHeadSelect[NOZZLE_2] == FALSE)
		&& (g_prcMain.m_bUseHeadSelect[NOZZLE_3] == FALSE) && (g_prcMain.m_bUseHeadSelect[NOZZLE_4] == FALSE))
	{
		CString strTemp = "";
		//선택된 Head가 없다.//
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("No head selected, Select HEAD on the screen."));
		strTemp.Format(_T("No head selected, Select HEAD on the screen."));
		pView->ShortMsgDisplay(strTemp);

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("No head selected, Select HEAD on the screen."), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}
/*
	//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				for(int j = 0; j < 3; j++)
				{
					if(g_prcMain.bCalibrationComplete[i][j] == FALSE)
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Calibration Error, Please Excute Calibration Job"));
						pView->ShortMsgDisplay(_T("Calibration Error, Please Excute Calibration Job"));

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Calibration Error, Please Excute Calibration Job"), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						return;
					}
				}
			}
		}
	}
*/
	//Laser 완료가 안되어 있으면 진행 하지 말자//
	//g_prcMain.m_bEQ_Running = TRUE;


	if (m_bDispPoint_MonitorMoveLock == FALSE)
	{
		m_bDispPoint_MonitorMoveLock = TRUE;

		int nConfirm_Disp_Point = 0;
		nConfirm_Disp_Point = m_nPoint_Last_SeqNo;

		CString strTemp = _T("");

		switch (nDirection)
		{
		case LEFT:
			{
				if(nConfirm_Disp_Point > 0)
				{
					nConfirm_Disp_Point = nConfirm_Disp_Point - 1;
				}
				else
				{
					m_bDispPoint_MonitorMoveLock = FALSE;
					return;
				}
			}
			break;
		case RIGHT:
			{
				if(nConfirm_Disp_Point < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo - 1)
				{
					nConfirm_Disp_Point = nConfirm_Disp_Point + 1;
				}
				else
				{
					m_bDispPoint_MonitorMoveLock = FALSE;
					return;
				}
			}
			break;
		}

		g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Dispensing 1st Position Start"));

		int i = 0;

		//Z축은 무조건 UP// 어떤 위치에서 시작할지 모르니.//
		if (g_pDevice_Part->Head_Z_Move_Up_Pos(HEAD_A, TRUE) != TRUE)
		{
			g_prcMain.m_bEQ_Running = FALSE;

			m_bDispPoint_MonitorMoveLock = FALSE;
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
			return;	
		}

		if (g_pDevice_Part->Head_XY_Move_Disp_First_Pos(HEAD_A, nConfirm_Disp_Point, 0, 0, FALSE, TRUE) != TRUE) //1번 Pattern의 시작점으로 이동//	
		{
			g_prcMain.m_bEQ_Running = FALSE;

			m_bDispPoint_MonitorMoveLock = FALSE;
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Moving head XY to dispensing line start position is Error"));	
			return;	
		}

		m_nPoint_Last_SeqNo = nConfirm_Disp_Point;

		CString strTmp = _T("");

		strTmp.Format(_T("%d"), m_nPoint_Last_SeqNo+1);
		SetDlgItemText(IDC_ELBL_SIM_DISP_CURRENT_POINT, strTmp);

		m_bDispPoint_MonitorMoveLock = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Moving head XY to dispensing line start position Move Complete."));
	}
	else
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Dispensing Point Next Step Moving."));
	}
	//g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerManualMotion::ClickEbtnViewSimDispStepNext()
{
	g_prcMain.m_bEQ_Running = TRUE;
	SimDispStepMove(RIGHT);
	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerManualMotion::ClickEbtnViewSimDispStepPrevious()
{
	g_prcMain.m_bEQ_Running = TRUE;
	SimDispStepMove(LEFT);
	g_prcMain.m_bEQ_Running = FALSE;

}

void CDlg_HandlerManualMotion::SimDispStepMove(int nDirection)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Manual Laser Poinst Move is started by User"));

	// Error 상태 체크
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Step is Error"));
		pView->ShortMsgDisplay(_T("Step is Error"));
		return;
	}


	//선택된 Head update
	//UpdateHeadSelectData();

	if((g_prcMain.m_bUseHeadSelect[NOZZLE_1] == FALSE) && (g_prcMain.m_bUseHeadSelect[NOZZLE_2] == FALSE)
		&& (g_prcMain.m_bUseHeadSelect[NOZZLE_3] == FALSE) && (g_prcMain.m_bUseHeadSelect[NOZZLE_4] == FALSE))
	{
		CString strTemp = "";
		//선택된 Head가 없다.//
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("No head selected, Select HEAD on the screen."));
		strTemp.Format(_T("No head selected, Select HEAD on the screen."));
		pView->ShortMsgDisplay(strTemp);

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("No head selected, Select HEAD on the screen."), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}
/*
	//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				for(int j = 0; j < 3; j++)
				{
					if(g_prcMain.bCalibrationComplete[i][j] == FALSE)
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Calibration Error, Please Excute Calibration Job"));
						pView->ShortMsgDisplay(_T("Calibration Error, Please Excute Calibration Job"));

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Calibration Error, Please Excute Calibration Job"), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						return;
					}
				}
			}
		}
	}
*/
	//Laser 완료가 안되어 있으면 진행 하지 말자//
	CString str;

	int nConfirm_Disp_Point = 0;

	GetDlgItemText(IDC_ELBL_SIM_DISP_CURRENT_POINT, str);
	nConfirm_Disp_Point = atoi(str);

	if((m_nPoint_Last_SeqNo + 1) != nConfirm_Disp_Point)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Dispensing Point Unmatching Error, Please Excute Dispensing Point job."));
		pView->ShortMsgDisplay(_T("Dispensing Point Unmatching Error, Please Excute Dispensing Point job."));
		return;
	}

	//g_prcMain.m_bEQ_Running = TRUE;


	//nConfirm_Disp_Point = nConfirm_Disp_Point - 1;

	if (m_bDispStep_MonitorMoveLock == FALSE)
	{
		m_bDispStep_MonitorMoveLock = TRUE;

		int nConfirm_Disp_Step = 0;
		nConfirm_Disp_Step = m_nStep_Last_SeqNo;

		CString strTemp = _T("");

		switch (nDirection)
		{
		case LEFT:
			{
				if(nConfirm_Disp_Step > 0)
				{
					nConfirm_Disp_Step = nConfirm_Disp_Step - 1;
				}
				else
				{
					m_bDispStep_MonitorMoveLock = FALSE;
					return;
				}
			}
			break;
		case RIGHT:
			{
				if(nConfirm_Disp_Step < g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPoint_Last_SeqNo].Point_Data.nDottingCount - 1)
				{
					nConfirm_Disp_Step = nConfirm_Disp_Step + 1;
				}
				else
				{
					m_bDispStep_MonitorMoveLock = FALSE;
					return;
				}
			}
			break;
		}

		g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Dispensing Step Position Start"));

		int i = 0;


		if (g_pDevice_Part->Head_XY_Move_Disp_Drop_Pos(HEAD_A, m_nPoint_Last_SeqNo, 0, 0, nConfirm_Disp_Step, FALSE, TRUE) == FALSE)
		{
			g_prcMain.m_bEQ_Running = FALSE;

			m_bDispStep_MonitorMoveLock = FALSE;
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Moving Dispensing Step Poistion is Error"));	
			return;	
		}

		g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dNiddleDepth_Z = 0.0;

		//CIPG BONDING (1) Z축 Start Point Move
		int ret = g_pDevice_Part->Head_Z_Move_Dispensing_Pos(HEAD_A, FALSE, TRUE, TRUE, FALSE, 0.0, FALSE, FALSE, FALSE, m_nPoint_Last_SeqNo, nConfirm_Disp_Step, FALSE);
// 		int ret = g_pDevice_Part->Head_Z_Move_Dispensing_Pos(HEAD_A, FALSE, TRUE
// 			, TRUE, TRUE
// 			, (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dNiddleDepth_Z 
// 			+  g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPoint_Last_SeqNo].Point_Data.dPos_Z[nConfirm_Disp_Step]), FALSE, FALSE, FALSE, m_nPoint_Last_SeqNo, nConfirm_Disp_Step);


		if(ret != TRUE)	
		{
			g_prcMain.m_bEQ_Running = FALSE;

			m_bDispStep_MonitorMoveLock = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Dispensing Position Error"));
			return ;
		}

		m_nStep_Last_SeqNo = nConfirm_Disp_Step;

		CString strTmp = _T("");

		strTmp.Format(_T("%d"), m_nStep_Last_SeqNo+1);
		SetDlgItemText(IDC_EDIT_SIM_DISP_CURRENT_STEP, strTmp);

		m_bDispStep_MonitorMoveLock = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Moving to dispensing Step position Complete."));
	}
	else
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Dispensing Next Step Moving."));
	}

	//g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerManualMotion::ClickEbtnViewSimDispStepMove()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Manual Laser Poinst Move is started by User"));

	// Error 상태 체크
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Step is Error"));
		pView->ShortMsgDisplay(_T("Step is Error"));
		return;
	}


	//선택된 Head update
	//UpdateHeadSelectData();
	if((g_prcMain.m_bUseHeadSelect[NOZZLE_1] == FALSE) && (g_prcMain.m_bUseHeadSelect[NOZZLE_2] == FALSE)
		&& (g_prcMain.m_bUseHeadSelect[NOZZLE_3] == FALSE) && (g_prcMain.m_bUseHeadSelect[NOZZLE_4] == FALSE))
	{
		CString strTemp = "";
		//선택된 Head가 없다.//
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("No head selected, Select HEAD on the screen."));
		strTemp.Format(_T("No head selected, Select HEAD on the screen."));
		pView->ShortMsgDisplay(strTemp);

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("No head selected, Select HEAD on the screen."), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}


/*
	//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				for(int j = 0; j < 3; j++)
				{
					if(g_prcMain.bCalibrationComplete[i][j] == FALSE)
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Calibration Error, Please Excute Calibration Job"));
						pView->ShortMsgDisplay(_T("Calibration Error, Please Excute Calibration Job"));

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Calibration Error, Please Excute Calibration Job"), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						return;
					}
				}
			}
		}
	}
*/
	//Laser 완료가 안되어 있으면 진행 하지 말자//

	CString strTemp = _T("");
	CString str;

	int nConfirm_Disp_Point = 0;

	GetDlgItemText(IDC_ELBL_SIM_DISP_CURRENT_POINT, str);
	nConfirm_Disp_Point = atoi(str);

	if((m_nPoint_Last_SeqNo + 1) != nConfirm_Disp_Point)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Dispensing Point Unmatching Error, Please Excute Dispensing Point job."));
		pView->ShortMsgDisplay(_T("Dispensing Point Unmatching Error, Please Excute Dispensing Point job."));
		return;
	}

	
	int nConfirm_Disp_Step = 0;

	GetDlgItemText(IDC_EDIT_SIM_DISP_CURRENT_STEP, str);
	nConfirm_Disp_Step = atoi(str);

	nConfirm_Disp_Step = nConfirm_Disp_Step - 1;

	if((nConfirm_Disp_Step < 0) || (nConfirm_Disp_Step >= g_pDevice_UserData->m_TesterRecipe.Head_Information[nConfirm_Disp_Point].Point_Data.nDottingCount))
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Dispensing Step Range Over."));	
		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Dispensing Step Position Start"));

	int i = 0;

	if (g_pDevice_Part->Head_XY_Move_Disp_Drop_Pos(HEAD_A, m_nPoint_Last_SeqNo, 0, 0, nConfirm_Disp_Step, FALSE, TRUE) == FALSE)
	{
		g_prcMain.m_bEQ_Running = FALSE;

		m_bDispStep_MonitorMoveLock = FALSE;
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Moving Dispensing Step Poistion is Error"));	
		return;	
	}

	g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dNiddleDepth_Z = 0.0;

	//CIPG BONDING (1) Z축 Start Point Move
	int ret = g_pDevice_Part->Head_Z_Move_Dispensing_Pos(HEAD_A, FALSE, TRUE
		, TRUE, TRUE
		, (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dNiddleDepth_Z 
		+  g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPoint_Last_SeqNo].Point_Data.dPos_Z[nConfirm_Disp_Step]), FALSE, FALSE, FALSE, m_nPoint_Last_SeqNo, nConfirm_Disp_Step
		, TRUE);	// 첫 포인트 Down 시 저속 Down


	if(ret != TRUE)	
	{
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Dispensing Position Error"));
		return ;
	}

	m_nStep_Last_SeqNo = nConfirm_Disp_Step;

	g_prcMain.m_bEQ_Running = FALSE;

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Dispensing Step Move Complete."));
}

void CDlg_HandlerManualMotion::ClickElblViewPurgeTimeSet()
{
// 	CDlg_TenKey m_Dlg_TenKey;
// 	GetDlgItemText(IDC_ELBL_VIEW_PURGE_TIME_SET, m_Dlg_TenKey.m_strOldData); // _T("");
// 	if(m_Dlg_TenKey.DoModal() == IDOK) 
// 	{
// 		SetDlgItemText(IDC_ELBL_VIEW_PURGE_TIME_SET, m_Dlg_TenKey.m_strNewData);
// 	}
}

void CDlg_HandlerManualMotion::ClickElblSimLaserCurrentPoint()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_SIM_LASER_CURRENT_POINT, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_SIM_LASER_CURRENT_POINT, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_HandlerManualMotion::ClickEbtnManualPurge()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Epoxy purge position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{	return;	}

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Moving to Epoxy purge point is Started by User"));

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Moving to Head X/Y/Z to Epoxy purge position is Started"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	//UpdateHeadSelectData();

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE) == TRUE)
		{
			if (! g_pDevice_Part->Head_Z_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE))
			{	
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving to Epoxy purge Position is Error"));	
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Moving to Epoxy purge Position is Error"));	
				return;	
			}
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head X,Y Moving to Epoxy purge position is Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y Moving to Epoxy purge position is Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head X,Y,Z Moving to Epoxy purge position is End"));
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y,Z Moving to Epoxy purge position is End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerManualMotion::ClickEbtnManualLaserZero()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Move Laser to touch sensor position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{	return;	}

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Moving to Nozzle Touch position was Started by User"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}	

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	//UpdateHeadSelectData();

	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser XYZ Move NZL Touch Check Position Start"));
	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Laser_Touch_Pos(m_iHeadNo, TRUE) == FALSE)
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser XY Move NZL Touch Position Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser XY Move NZL Touch Position Error"));	
			return;	
		}

		if (g_pDevice_Part->Head_Z_Move_Laser_Zero_Pos(m_iHeadNo, TRUE, dGap_Offset) == FALSE)
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser Z Move NZL Touch Position Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Z Move NZL Touch Position Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move Up Error"));	
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Touch Check Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerManualMotion::ClickEbtnManualNozzleTouch()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Nozzle Touch position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{	return;	}

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Touch Check Started by User"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	//UpdateHeadSelectData();

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Touch Check Position Start"));
	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Nzl_Touch_Pos(m_iHeadNo, TRUE))
		{

		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move NZL Touch Check Position Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head XY Move NZL Touch Check Position Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move Up Error"));	
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Touch Check Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerManualMotion::ClickEbtnManualJigZAlign()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to 'Laser Align' position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{	return;	}

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Align Move Started by User"));

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Laser Align Position Start"));

	/*
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	//UpdateHeadSelectData();

	int i = 0;

	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			dGap_Offset[i] = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i];
		}
	}

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Laser_Jig_Z_Zero_Pos(m_iHeadNo, TRUE))
		{
			if (! g_pDevice_Part->Head_Z_Move_Laser_Zero_Pos(m_iHeadNo, TRUE, dGap_Offset))
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Laser Z Zero Position of Jig Error"));	
				return;
			}
		}
		else
		{
			g_prcMain.m_bEQ_Running = FALSE;
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Laser Z Zero Position of Jig Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Laser Z Zero Position of Jig End"));

	g_pDevice_LogCtrl->SaveLog(LOG_TEST, STEP_TEMP, _T("----------------------------------------------------------"));

	pFrame->XSleep((int)(g_pDevice_UserData->m_TesterTeach.Process_Teach[m_iHeadNo].Laser_Start_Delay*1000.0));

	CString strTemp = _T("");
	strTemp.Format("[Teach Param] Laser_Start_Delay %.3f sec 완료", 
		g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay);
		
	g_pDevice_LogCtrl->SaveLog(LOG_TEST, STEP_TEMP, strTemp);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);

	g_prcMain.m_bEQ_Running = FALSE;
	*/
}

void CDlg_HandlerManualMotion::ClickEbtnManualNozzleCenter()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to 'Nozzle XY Align' position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{	return;	}

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Align Position Move Started by User"));

	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XY Move Align Position Start"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	//UpdateHeadSelectData();

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Niddle_Zero_Pos(m_iHeadNo, TRAY_INPUT_1, 0, TRUE, FALSE))
		{
			if (! g_pDevice_Part->Head_Z_Move_Align_XY_Pos(m_iHeadNo, TRUE, TRUE))
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Align Up position Error"));	
				return;	
			}
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Align Position Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
		return;
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY Move Align Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerManualMotion::ClickElblManualHeadSelect()
{
	int iNozzleNo = NOZZLE_1;

	switch (GetFocus()->GetDlgCtrlID())
	{
	case IDC_ELBL_HANDLER_MANUAL_HEAD_SELECT1:
		{
			iNozzleNo = NOZZLE_1;
		}
		break;
	case IDC_ELBL_HANDLER_MANUAL_HEAD_SELECT2:
		{
			iNozzleNo = NOZZLE_2;
		}
		break;
	case IDC_ELBL_HANDLER_MANUAL_HEAD_SELECT3:
		{
			iNozzleNo = NOZZLE_3;
		}
		break;
	case IDC_ELBL_HANDLER_MANUAL_HEAD_SELECT4:
		{
			iNozzleNo = NOZZLE_4;
		}
		break;
	default:
		break;
	}

	if(g_prcMain.m_bUseHeadSelect[iNozzleNo] == TRUE)
	{
		g_prcMain.m_bUseHeadSelect[iNozzleNo] = FALSE;
		m_ctrlELblHeadSelect[iNozzleNo].SetBackColor(DARKGRAY);
		m_ctrlELblHeadSelect[iNozzleNo].SetForeColor(LIGHTGRAY);
	}
	else
	{
		g_prcMain.m_bUseHeadSelect[iNozzleNo] = TRUE;
		m_ctrlELblHeadSelect[iNozzleNo].SetBackColor(LIGHTGREEN);
		m_ctrlELblHeadSelect[iNozzleNo].SetForeColor(BLACK);
	}
}

void CDlg_HandlerManualMotion::Display_DispDoneData(int iHeadNo)
{
	int i = 0;

	for(i=0; i<16; i++)	// 표시 객체 8개
	{
		if(		(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[iHeadNo] == TRUE)
			&&	(g_prcMain.m_bUse_or_Not[iHeadNo] == TRUE)
			&&	(i < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo)	)
		{
			//221011 smkang
			if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bPatternDisable[i] == FALSE)
			{
				// 도포 리페어를 위한, 도포 작업 완료 정보 저장 변수
				if(g_prcMain.bDispDone[iHeadNo][i] == TRUE)
				{
					if(m_ctrlElbl_DispDone[i].GetForeColor() != BLACK)
					{	m_ctrlElbl_DispDone[i].SetForeColor(BLACK);	}
					if(m_ctrlElbl_DispDone[i].GetBackColor() != GREEN)
					{	m_ctrlElbl_DispDone[i].SetBackColor(GREEN);	}
				}
				else
				{
					if(m_ctrlElbl_DispDone[i].GetForeColor() != GRAY)
					{	m_ctrlElbl_DispDone[i].SetForeColor(GRAY);	}
					if(m_ctrlElbl_DispDone[i].GetBackColor() != LIGHTGRAY)
					{	m_ctrlElbl_DispDone[i].SetBackColor(LIGHTGRAY);	}
				}
			}
			else
			{
				if(m_ctrlElbl_DispDone[i].GetForeColor() != WHITE)
				{	m_ctrlElbl_DispDone[i].SetForeColor(WHITE);	}
				if(m_ctrlElbl_DispDone[i].GetBackColor() != MIDBLUE)
				{	m_ctrlElbl_DispDone[i].SetBackColor(MIDBLUE);	}
			}

			m_ctrlElbl_DispDone[i].ShowWindow(SW_SHOW);
		}
		// 도표 갯수 초과 객체 숨김
		else
		{
			m_ctrlElbl_DispDone[i].ShowWindow(SW_HIDE);
		}
	}
}

void CDlg_HandlerManualMotion::ClickEbtnHeadNumUp()
{
	CString strTemp = _T("");

	GetDlgItemText(IDC_ELBL_DISP_DONE_HEAD_SELECT, strTemp);

	if(strTemp == _T("H1"))
	{
		SetDlgItemText(IDC_ELBL_DISP_DONE_HEAD_SELECT, _T("H2"));
		Display_DispDoneData(NOZZLE_2);
	}
	else if(strTemp == _T("H2"))
	{
		SetDlgItemText(IDC_ELBL_DISP_DONE_HEAD_SELECT, _T("H3"));
		Display_DispDoneData(NOZZLE_3);
	}
	else if(strTemp == _T("H3"))
	{
		SetDlgItemText(IDC_ELBL_DISP_DONE_HEAD_SELECT, _T("H4"));
		Display_DispDoneData(NOZZLE_4);
	}

	UpdateData(FALSE);
}

void CDlg_HandlerManualMotion::ClickEbtnHeadNumDown()
{
	CString strTemp = _T("");

	GetDlgItemText(IDC_ELBL_DISP_DONE_HEAD_SELECT, strTemp);

	if(strTemp == _T("H4"))
	{
		SetDlgItemText(IDC_ELBL_DISP_DONE_HEAD_SELECT, _T("H3"));
		Display_DispDoneData(NOZZLE_3);
	}
	else if(strTemp == _T("H3"))
	{
		SetDlgItemText(IDC_ELBL_DISP_DONE_HEAD_SELECT, _T("H2"));
		Display_DispDoneData(NOZZLE_2);
	}
	else if(strTemp == _T("H2"))
	{
		SetDlgItemText(IDC_ELBL_DISP_DONE_HEAD_SELECT, _T("H1"));
		Display_DispDoneData(NOZZLE_1);
	}

	UpdateData(FALSE);
}

void CDlg_HandlerManualMotion::ClickEbtnDispDonePoint()
{
	int iHeadNo = NOZZLE_1;

	CString strTemp = _T("");
	GetDlgItemText(IDC_ELBL_DISP_DONE_HEAD_SELECT, strTemp);

	if(strTemp == _T("H1"))
	{
		iHeadNo = NOZZLE_1;
	}
	else if(strTemp == _T("H2"))
	{
		iHeadNo = NOZZLE_2;
	}
	else if(strTemp == _T("H3"))
	{
		iHeadNo = NOZZLE_3;
	}
	else if(strTemp == _T("H4"))
	{
		iHeadNo = NOZZLE_4;
	}


	int i = 0;

	switch (GetFocus()->GetDlgCtrlID())
	{
	case IDC_EBTN_DISP_DONE_POINT1:
		{	i = 0;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT2:
		{	i = 1;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT3:
		{	i = 2;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT4:
		{	i = 3;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT5:
		{	i = 4;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT6:
		{	i = 5;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT7:
		{	i = 6;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT8:
		{	i = 7;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT9:
		{	i = 8;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT10:
		{	i = 9;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT11:
		{	i = 10;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT12:
		{	i = 11;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT13:
		{	i = 12;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT14:
		{	i = 13;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT15:
		{	i = 14;	}
		break;
	case IDC_EBTN_DISP_DONE_POINT16:
		{	i = 15;	}
		break;
	default:
		break;
	}

	//221011 smkang
	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bPatternDisable[i] == TRUE)
	{
		return;
	}
	
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Change Dispensing done bit ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		return;
	}

	if(g_prcMain.bDispDone[iHeadNo][i] != TRUE)
	{
		g_prcMain.bDispDone[iHeadNo][i] = TRUE;

		if(m_ctrlElbl_DispDone[i].GetForeColor() != BLACK)
		{	m_ctrlElbl_DispDone[i].SetForeColor(BLACK);	}
		if(m_ctrlElbl_DispDone[i].GetBackColor() != GREEN)
		{	m_ctrlElbl_DispDone[i].SetBackColor(GREEN);	}

		strTemp.Format("Head%d Point%d Dispensing Done Bit ON.", iHeadNo+1, i+1);
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strTemp);
	}
	else
	{
		g_prcMain.bDispDone[iHeadNo][i] = FALSE;

		if(m_ctrlElbl_DispDone[i].GetForeColor() != GRAY)
		{	m_ctrlElbl_DispDone[i].SetForeColor(GRAY);	}
		if(m_ctrlElbl_DispDone[i].GetBackColor() != LIGHTGRAY)
		{	m_ctrlElbl_DispDone[i].SetBackColor(LIGHTGRAY);	}

		strTemp.Format("Head%d Point%d Dispensing Done Bit Off.", iHeadNo+1, i+1);
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strTemp);
	}

}

void CDlg_HandlerManualMotion::ClickElblSimDispCurrentPoint()
{
	CDlg_TenKey m_Dlg_TenKey;

	CString strOld, strNew;
	int nPatternNum;

	GetDlgItemText(IDC_ELBL_SIM_DISP_CURRENT_POINT, m_Dlg_TenKey.m_strOldData); // _T("");
	strOld = m_Dlg_TenKey.m_strOldData;

	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		if(atoi(m_Dlg_TenKey.m_strNewData) > 4)
		{
			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("New Data Index Over Error"), TRUE, FALSE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			return;
		}

		SetDlgItemText(IDC_ELBL_SIM_DISP_CURRENT_POINT, m_Dlg_TenKey.m_strNewData);
		//220624 smkang Step 변경시 Dotting Count 읽어오도록 수정
		nPatternNum = atoi(m_Dlg_TenKey.m_strNewData);
		
		strNew.Format("%d", g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum-1].Point_Data.nDottingCount);
		SetDlgItemText(IDC_EDIT_SIM_DISP_TOTAL_STEP, strNew);
	}
}

void CDlg_HandlerManualMotion::ClickElblViewDispensingDoneReset()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Reset Dispensing done bit ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		return;
	}

	int iHeadNo = NOZZLE_1;

	CString strTemp = _T("");
	GetDlgItemText(IDC_ELBL_DISP_DONE_HEAD_SELECT, strTemp);

	if(strTemp == _T("H1"))
	{
		iHeadNo = NOZZLE_1;
	}
	else if(strTemp == _T("H2"))
	{
		iHeadNo = NOZZLE_2;
	}
	else if(strTemp == _T("H3"))
	{
		iHeadNo = NOZZLE_3;
	}
	else if(strTemp == _T("H4"))
	{
		iHeadNo = NOZZLE_4;
	}


	for(int i=0; i< 16; i++)
	{
		//221011 smkang
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bPatternDisable[i] == TRUE)
		{
//			g_prcMain.bDispDone[iHeadNo][i] = true;

			if(m_ctrlElbl_DispDone[i].GetForeColor() != WHITE)
			{	m_ctrlElbl_DispDone[i].SetForeColor(WHITE);	}
			if(m_ctrlElbl_DispDone[i].GetBackColor() != MIDBLUE)
			{	m_ctrlElbl_DispDone[i].SetBackColor(MIDBLUE);	}
		}
		else
		{

			g_prcMain.bDispDone[iHeadNo][i] = FALSE;

			if(m_ctrlElbl_DispDone[i].GetForeColor() != GRAY)
			{	m_ctrlElbl_DispDone[i].SetForeColor(GRAY);	}
			if(m_ctrlElbl_DispDone[i].GetBackColor() != LIGHTGRAY)
			{	m_ctrlElbl_DispDone[i].SetBackColor(LIGHTGRAY);	}

			strTemp.Format("Head%d ALL Point Dispensing Done Bit Off.", iHeadNo+1);
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strTemp);
		}
	}

}

void CDlg_HandlerManualMotion::ClickEbtnViewManualDispensingControl()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	if(		g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE
		&&	g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Head Select Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_VIEW_MANUAL_SUCTION_START:
		{
			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to Suction Start ?"), TRUE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
				return;
			}

			//////////////////////////////////////////////////////////////////////////
			//Syringe Air Check
			BOOL bOk = TRUE;
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] != TRUE)
				{		continue;		}

				if(g_pDevice_Part->Check_SPD_SyringeAir(iHeadNozzleNo) != TRUE)
				{		bOk = FALSE;	}
			}

			if(bOk != TRUE)
			{
				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(_T("Syringe Air Check Error"), TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;
			}
			//////////////////////////////////////////////////////////////////////////
			CString strErrMsg = _T("");

			//Head Error 초기화
			for(int i = 0; i < NOZZLE_MAX; i++)
			{
				g_prcMain.m_bHeadError[i] = FALSE;
			}

			m_dwStartTime = GetTickCount();
			m_bTimeStart[0] = TRUE;

			g_pDevice_Part->Suction_Start_SPD(FALSE);

			BOOL bErrCheck = FALSE;
			for(int i = 0; i < NOZZLE_MAX; i++)
			{
				if(		(g_prcMain.m_bUseHeadSelect[i] == TRUE)
					&&	(g_prcMain.m_bHeadError[i] == TRUE)	)
				{
					bErrCheck = TRUE;
					strErrMsg.Format(_T("Head[%d] SPD Suction Error"), i+1);
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strErrMsg);
					break;
				}
			}

			if(bErrCheck == TRUE)
			{
				m_bTimeStart[0] = FALSE;
				((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_MANUAL_DISP_SUCTION_CUR_TIME))->SetBackColor(LIGHTRED);

				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(strErrMsg, TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;
			}

			//End Check
			if(!g_pDevice_Part->Pump_StopCheck_SPD(0))
			{
				m_bTimeStart[0] = FALSE;
				((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_MANUAL_DISP_SUCTION_CUR_TIME))->SetBackColor(LIGHTRED);

				strErrMsg.Format(_T("SPD Pump Stop Check Error"));
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strErrMsg);

				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(strErrMsg, TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;
			}

			m_bTimeStart[0] = FALSE;
			((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_MANUAL_DISP_SUCTION_CUR_TIME))->SetBackColor(LIGHTGREEN_1);
		}
		break;
	case IDC_EBTN_VIEW_MANUAL_DISP_START:
		{
			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to Dispensing One Shot ?"), TRUE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
				return;
			}

			//////////////////////////////////////////////////////////////////////////
			//Syringe Air Check
			BOOL bOk = TRUE;
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] != TRUE)
				{		continue;		}

				if(g_pDevice_Part->Check_SPD_SyringeAir(iHeadNozzleNo) != TRUE)
				{		bOk = FALSE;	}
			}

			if(bOk != TRUE)
			{
				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(_T("Syringe Air Check Error"), TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;

				// 				if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
				// 				{
				// 					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
				// 					return;
				// 				}
			}
			//////////////////////////////////////////////////////////////////////////
			CString strErrMsg = _T("");

			//Head Error 초기화
			for(int i = 0; i < NOZZLE_MAX; i++)
			{
				g_prcMain.m_bHeadError[i] = FALSE;
			}

			m_dwStartTime = GetTickCount();
			m_bTimeStart[1] = TRUE;

			g_pDevice_Part->Dispensing_Start_SPD(FALSE);

			BOOL bErrCheck = FALSE;
			for(int i = 0; i < NOZZLE_MAX; i++)
			{
				if(		(g_prcMain.m_bUseHeadSelect[i] == TRUE)
					&&	(g_prcMain.m_bHeadError[i] == TRUE)	)
				{
					bErrCheck = TRUE;
					strErrMsg.Format(_T("Head[%d] SPD Dispensing Error"), i+1);
					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strErrMsg);
					break;
				}
			}

			if(bErrCheck == TRUE)
			{
				m_bTimeStart[1] = FALSE;
				((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_MANUAL_DISPENSING_TIME))->SetBackColor(LIGHTRED);

				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(strErrMsg, TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;
			}
			
			//End Check
			if(!g_pDevice_Part->Pump_StopCheck_SPD(1))
			{
				m_bTimeStart[1] = FALSE;
				((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_MANUAL_DISPENSING_TIME))->SetBackColor(LIGHTRED);

				strErrMsg.Format(_T("SPD Pump Stop Check Error"));
				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strErrMsg);

				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(strErrMsg, TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;
			}

			m_bTimeStart[1] = FALSE;
			((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_MANUAL_DISPENSING_TIME))->SetBackColor(LIGHTGREEN_1);
		}
		break;
	case IDC_EBTN_VIEW_MANUAL_VAC_ON:
		{
			BOOL bOn = g_pDevice_Dio->Dio_OutBitRead(OUT_TOPCON_VAC_SOL);
			g_pDevice_Dio->Dio_OutBitWrite(OUT_TOPCON_VAC_SOL, !bOn);

			if(!bOn != TRUE)
			{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_MANUAL_VAC_ON))->SetWindowText(_T("VAC OFF"));		}
			else
			{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_MANUAL_VAC_ON))->SetWindowText(_T("VAC ON"));		}
		}
		break;
	case IDC_EBTN_VIEW_MANUAL_PURGE_ON:
		{
			BOOL bOn[4] = {FALSE, };
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				int nPurgeIO = OUT_SPD_G1_PURGE_ON + (iHeadNozzleNo*9);
				bOn[iHeadNozzleNo] = g_pDeviceFAS_PR->Dio_OutBitRead(nPurgeIO);

				if(g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] != TRUE)
				{
					g_pDeviceFAS_PR->Dio_OutBitWrite(nPurgeIO, FALSE);
					bOn[iHeadNozzleNo] = FALSE;
				}
				else
				{
					g_pDeviceFAS_PR->Dio_OutBitWrite(nPurgeIO, !bOn[iHeadNozzleNo]);
					bOn[iHeadNozzleNo] = !bOn[iHeadNozzleNo];
				}
			}

			if(bOn[0] || bOn[1] || bOn[2] || bOn[3])
			{
				//하나라도 켜져있으면 Purge On -> OFF
				((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_MANUAL_PURGE_ON))->SetWindowText(_T("PURGE ON"));
			}
			else
			{
				((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_MANUAL_PURGE_ON))->SetWindowText(_T("PURGE OFF"));
			}
		}
		break;
	default:
		break;
	}
}

void CDlg_HandlerManualMotion::ClickEbtnViewManualJigClampControl()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	if(		g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE
		&&	g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Head Select Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_VIEW_MANUAL_DISP_JIG_CLAMP:
		{
			for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNo] == TRUE)
				{
					g_pDevice_Part->JigClamp_On(iHeadNo, TRUE, FALSE);
				}
			}
		}
		break;
	case IDC_EBTN_VIEW_MANUAL_DISP_JIG_UNCLAMP:
		{
			g_pDevice_Part->JigClamp_On(0, FALSE, FALSE);
			g_pDevice_Part->JigClamp_On(1, FALSE, FALSE);
			g_pDevice_Part->JigClamp_On(2, FALSE, FALSE);
			g_pDevice_Part->JigClamp_On(3, FALSE, FALSE);
		}
		break;
	default:
		break;
	}
}

void CDlg_HandlerManualMotion::ClickEbtnManualBalance_H1H3()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to 'Balance H1, H3' position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{	return;	}

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Balance H1, H3 Position Move Started by User"));

	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XY Move Balance H1, H3 Position Start"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	//UpdateHeadSelectData();

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Bal_Measure_Pos(m_iHeadNo, 0, TRUE))
		{
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				if(		g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] != TRUE
					||	iHeadNozzleNo == NOZZLE_2 || iHeadNozzleNo == NOZZLE_4)
				{
					continue;
				}

				if (! g_pDevice_Part->Head_Z_Move_Bal_Measure_Pos(iHeadNozzleNo, FALSE))
				{
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Balance H1, H3 position Error"));	
					return;	
				}
			}			
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Balance H1, H3 Position Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
		return;
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY Move Balance H1, H3 Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerManualMotion::ClickEbtnManualBalance_H2H4()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to 'Balance H2, H4' position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{	return;	}

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Balance H2, H4 Position Move Started by User"));

	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XY Move Balance H2, H4 Position Start"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	//UpdateHeadSelectData();

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Bal_Measure_Pos(m_iHeadNo, 1, TRUE))
		{
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				if(		g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] != TRUE
					||	iHeadNozzleNo == NOZZLE_1 || iHeadNozzleNo == NOZZLE_3)
				{
					continue;
				}

				if (! g_pDevice_Part->Head_Z_Move_Bal_Measure_Pos(iHeadNozzleNo, FALSE))
				{
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Balance H2, H4 position Error"));	
					return;	
				}
			}			
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Balance H2, H4 Position Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
		return;
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY Move Balance H2, H4 Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
}
