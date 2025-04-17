// Dlg_DataJogVel.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_DataJogVel.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Dlg_TenKey.h"
#include "Dlg_MessageBox_Alarm.h"
#include "Dlg_MessageBox_Normal.h"

#include "Dlg_Password.h"

// CDlg_DataJogVel 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_DataJogVel, CDialog)

CDlg_DataJogVel::CDlg_DataJogVel(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_DataJogVel::IDD, pParent)
{

}

CDlg_DataJogVel::~CDlg_DataJogVel()
{
}

BOOL CDlg_DataJogVel::PreTranslateMessage(MSG* pMsg)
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

void CDlg_DataJogVel::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_DataJogVel, CDialog)
END_MESSAGE_MAP()


// CDlg_DataJogVel 메시지 처리기입니다.


BOOL CDlg_DataJogVel::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rectClient;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());

	((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);

	if (pView != NULL)
	{	
		SetWindowPos(NULL, rectClient.left+3, rectClient.top+50, 1018, 718, NULL);
	}

	CString strTemp = _T("");

	// Vel[Lvl]
	UINT nID_Vel_Lvl[6] = {IDC_ELBL_DATA_JOG_VEL_1, IDC_ELBL_DATA_JOG_VEL_2, IDC_ELBL_DATA_JOG_VEL_3, IDC_ELBL_DATA_JOG_VEL_4, IDC_ELBL_DATA_JOG_VEL_5, IDC_ELBL_DATA_JOG_VEL_6};
	UINT nID_Vel_Axis[6] = {IDC_ELBL_DATA_JOG_VEL_X, IDC_ELBL_DATA_JOG_VEL_Y, IDC_ELBL_DATA_JOG_VEL_Z1, IDC_ELBL_DATA_JOG_VEL_Z2, IDC_ELBL_DATA_JOG_VEL_Z3, IDC_ELBL_DATA_JOG_VEL_Z4};

	if(_JOG_TYPE == 0)	// Old // 구간 이동
	{
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_START);
		SetDlgItemText(IDC_ELBL_DATA_JOG_VEL_X, strTemp);
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_START);
		SetDlgItemText(IDC_ELBL_DATA_JOG_VEL_Y, strTemp);
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_START);
		SetDlgItemText(IDC_ELBL_DATA_JOG_VEL_Z1, strTemp);
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_START);
		SetDlgItemText(IDC_ELBL_DATA_JOG_VEL_Z2, strTemp);
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_START);
		SetDlgItemText(IDC_ELBL_DATA_JOG_VEL_Z3, strTemp);
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_START);
		SetDlgItemText(IDC_ELBL_DATA_JOG_VEL_Z4, strTemp);

		// 숨김 // 축 순서와 무관
		GetDlgItem(IDC_EBTN_TEXT21)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EBTN_TEXT28)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EBTN_TEXT29)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EBTN_TEXT30)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EBTN_TEXT31)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EBTN_TEXT32)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EBTN_TEXT33)->ShowWindow(SW_HIDE);
		for(int i=0; i<6; i++)
		{
			GetDlgItem(nID_Vel_Lvl[i])->ShowWindow(SW_HIDE);
		}
	}
	else	// new // 누르는 동안 이동
	{
		// Velocity // 단계별 속도 // 축 순서와 무관
		for(int i=0; i<6; i++)
		{
			strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.System_Setting.dJogSpeedLvl[i]);
			SetDlgItemText(nID_Vel_Lvl[i], strTemp);

			// 숨김
			GetDlgItem(nID_Vel_Axis[i])->ShowWindow(SW_HIDE);
		}

		// 숨김
		GetDlgItem(IDC_EBTN_TEXT24)->ShowWindow(SW_HIDE);
	}

	UINT nID_Acc[6] = {IDC_ELBL_DATA_JOG_ACC_X_1, IDC_ELBL_DATA_JOG_ACC_Y_1, IDC_ELBL_DATA_JOG_ACC_Z1_1, IDC_ELBL_DATA_JOG_ACC_Z2_1, IDC_ELBL_DATA_JOG_ACC_Z3_1, IDC_ELBL_DATA_JOG_ACC_Z4_1};

	// Acc, Dec
	strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_ACCEL);
	SetDlgItemText(nID_Acc[HEAD_X_A], strTemp);

	strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_ACCEL);
	SetDlgItemText(nID_Acc[HEAD_Y_A], strTemp);

	for(int i=NOZZLE_1; i<=NOZZLE_4; i++)
	{
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].SPEED_JOG_ACCEL);
		SetDlgItemText(nID_Acc[HEAD_Z1_A+i], strTemp);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
BEGIN_EVENTSINK_MAP(CDlg_DataJogVel, CDialog)
	ON_EVENT(CDlg_DataJogVel, IDC_EBTN_JOG_VEL_CLOSE, DISPID_CLICK, CDlg_DataJogVel::ClickEbtnJogVelClose, VTS_NONE)

	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_VEL_1, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogVel, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_VEL_2, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogVel, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_VEL_3, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogVel, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_VEL_4, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogVel, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_VEL_5, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogVel, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_VEL_6, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogVel, VTS_NONE)

	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_ACC_X_1, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogAcc, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_ACC_Y_1, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogAcc, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_ACC_Z1_1, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogAcc, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_ACC_Z2_1, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogAcc, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_ACC_Z3_1, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogAcc, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_ACC_Z4_1, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogAcc, VTS_NONE)

	ON_EVENT(CDlg_DataJogVel, IDC_EBTN_JOG_VEL_SAVE, DISPID_CLICK, CDlg_DataJogVel::ClickEbtnJogVelSave, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_VEL_X, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogVel_Axis, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_VEL_Y, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogVel_Axis, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_VEL_Z1, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogVel_Axis, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_VEL_Z2, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogVel_Axis, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_VEL_Z3, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogVel_Axis, VTS_NONE)
	ON_EVENT(CDlg_DataJogVel, IDC_ELBL_DATA_JOG_VEL_Z4, DISPID_CLICK, CDlg_DataJogVel::ClickElblDataJogVel_Axis, VTS_NONE)
END_EVENTSINK_MAP()

void CDlg_DataJogVel::ClickEbtnJogVelClose()
{
	OnCancel();
}

void CDlg_DataJogVel::ClickElblDataJogVel()
{
	//CString strTemp = _T("");

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		// Max치 초과 여부 확인
		if(g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_X_A].SPEED_MAX < atof(m_Dlg_TenKey.m_strNewData))
		{
			CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
			Dlg_MSG_Alarm.Set_MB_Param(_T("Input value is too Big !"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
			Dlg_MSG_Alarm.DoModal();
			return;
		}
		SetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataJogVel::ClickElblDataJogAcc()
{
	//CString strTemp = _T("");

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		// Max치 초과 여부 확인
		if(1000.0 < atof(m_Dlg_TenKey.m_strNewData))
		{
			CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
			Dlg_MSG_Alarm.Set_MB_Param(_T("Input value is too Big !"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
			Dlg_MSG_Alarm.DoModal();
			return;
		}
		SetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataJogVel::ClickEbtnJogVelSave()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	//COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Jog Velocity data saving is Started by User"));

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Jog velocity data to this Value?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	CDlg_Password Password;
	Password.DoModal();

	if(Password.m_bPasswordOkFlag == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Jog velocity data is canceled"));

		CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
		Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving Jog velocity data is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Alarm.DoModal();
		return;
	}

	CString str = _T("");
	CString strTemp = _T("");

	g_critical_Changing_data.Lock();

	// Teaching Data 업데이트 시작 ////////////////////////////////////////////////////////////////////////
	UINT nID_Vel[6] = {IDC_ELBL_DATA_JOG_VEL_1, IDC_ELBL_DATA_JOG_VEL_2, IDC_ELBL_DATA_JOG_VEL_3, IDC_ELBL_DATA_JOG_VEL_4, IDC_ELBL_DATA_JOG_VEL_5, IDC_ELBL_DATA_JOG_VEL_6};
	UINT nID_Vel_Axis[6] = {IDC_ELBL_DATA_JOG_VEL_X, IDC_ELBL_DATA_JOG_VEL_Y, IDC_ELBL_DATA_JOG_VEL_Z1, IDC_ELBL_DATA_JOG_VEL_Z2, IDC_ELBL_DATA_JOG_VEL_Z3, IDC_ELBL_DATA_JOG_VEL_Z4};
	UINT nID_Acc[4] = {IDC_ELBL_DATA_JOG_ACC_Z1_1, IDC_ELBL_DATA_JOG_ACC_Z2_1, IDC_ELBL_DATA_JOG_ACC_Z3_1, IDC_ELBL_DATA_JOG_ACC_Z4_1};

	// Velocity
	if(_JOG_TYPE == 0)	// Old // 구간 이동
	{
		GetDlgItem(IDC_ELBL_DATA_JOG_VEL_X)->GetWindowText(str);
		pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_START = atof(str);
		GetDlgItem(IDC_ELBL_DATA_JOG_VEL_Y)->GetWindowText(str);
		pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_START = atof(str);
		GetDlgItem(IDC_ELBL_DATA_JOG_VEL_Z1)->GetWindowText(str);
		pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_START = atof(str);
		GetDlgItem(IDC_ELBL_DATA_JOG_VEL_Z2)->GetWindowText(str);
		pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_START = atof(str);
		GetDlgItem(IDC_ELBL_DATA_JOG_VEL_Z3)->GetWindowText(str);
		pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_START = atof(str);
		GetDlgItem(IDC_ELBL_DATA_JOG_VEL_Z4)->GetWindowText(str);
		pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_START = atof(str);
	}
	else
	{
		for(int i=0; i<6; i++)
		{
			GetDlgItem(nID_Vel[i])->GetWindowText(str);
			pDoc->m_TesterTeach.System_Setting.dJogSpeedLvl[i] = atof(str);
		}
	}

	// Acc, Dec
	GetDlgItem(IDC_ELBL_DATA_JOG_ACC_X_1)->GetWindowText(str);
	pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_ACCEL = pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_DECEL = atof(str);

	GetDlgItem(IDC_ELBL_DATA_JOG_ACC_Y_1)->GetWindowText(str);
	pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_ACCEL = pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_DECEL = atof(str);

	for(int i=NOZZLE_1; i<=NOZZLE_4; i++)
	{
		GetDlgItem(nID_Acc[i])->GetWindowText(str);
		pDoc->m_TesterTeach.Head_Z_Teach[i].SPEED_JOG_ACCEL = pDoc->m_TesterTeach.Head_Z_Teach[i].SPEED_JOG_DECEL = atof(str);
	}
	// Teaching Data 업데이트 완료 ////////////////////////////////////////////////////////////////////////
	
	// Teaching 파일 저장 시작 ////////////////////////////////////////////////////////////////////////
	for(int iHeadNo = HEAD_A; iHeadNo < HEAD_MAX; iHeadNo++)
	{
		if( pDoc->SaveTeachData(iHeadNo, HEAD_FILE) == FALSE )	
		{
			g_critical_Changing_data.Unlock();
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Teaching file saveing Error"));
			AfxMessageBox(_T("Head Teaching file saving error"));
			return;
		}
	}

	// System_Setting.ini 파일은 호기 전개 시, 복사하지 않음.
	if( pDoc->SaveTeachData(HEAD_A, SYSTEM_SETTING_FILE) == FALSE )	
	{
		g_critical_Changing_data.Unlock();
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("SYSTEM_SETTING file saveing Error"));
		AfxMessageBox(_T("SYSTEM SETTING file saving error"));
		return;
	}	
	// Teaching 파일 저장 완료 ////////////////////////////////////////////////////////////////////////

	// Teaching 파일 로딩 시작 ////////////////////////////////////////////////////////////////////////
	EnterCriticalSection(critical_Changing_teach_data);
	if ( !pDoc->ReadTeachDataAll() )
	{
		LeaveCriticalSection(critical_Changing_teach_data);
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Teach Data Read Error"));
		AfxMessageBox(_T("Teach Data Read Error"));	 
		return;	
	}
	LeaveCriticalSection(critical_Changing_teach_data);
	/////

	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Save Teach Complete"));
	g_pDevice_LogCtrl->SaveLog(HEAD_A, LOG_USER, BTN_END, _T("IDD_DATA_JOG_VELOCITY"), _T("Save Teach"));
	// Teaching 파일 로딩 완료 ////////////////////////////////////////////////////////////////////////

	pDoc->SaveLastData(FALSE);

	g_critical_Changing_data.Unlock();
}

void CDlg_DataJogVel::ClickElblDataJogVel_Axis()
{
	//UINT nID_Vel_Axis[6] = {IDC_ELBL_DATA_JOG_VEL_X, IDC_ELBL_DATA_JOG_VEL_Y, IDC_ELBL_DATA_JOG_VEL_Z1, IDC_ELBL_DATA_JOG_VEL_Z2, IDC_ELBL_DATA_JOG_VEL_Z3, IDC_ELBL_DATA_JOG_VEL_Z4};
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		// Max치 초과 여부 확인
		if(300.0 < atof(m_Dlg_TenKey.m_strNewData))
		{
			CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
			Dlg_MSG_Alarm.Set_MB_Param(_T("Input value is too Big !"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
			Dlg_MSG_Alarm.DoModal();
			return;
		}
		SetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strNewData);
	}
}

