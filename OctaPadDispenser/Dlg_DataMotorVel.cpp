// Dlg_DataMotorVel.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_DataMotorVel.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Dlg_TenKey.h"
#include "Dlg_MessageBox_Alarm.h"
#include "Dlg_MessageBox_Normal.h"

// CDlg_DataMotorVel 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_DataMotorVel, CDialog)

CDlg_DataMotorVel::CDlg_DataMotorVel(CWnd* pParent /*=NULL*/)
: CDialog(CDlg_DataMotorVel::IDD, pParent)
{

}

CDlg_DataMotorVel::~CDlg_DataMotorVel()
{
}

BOOL CDlg_DataMotorVel::PreTranslateMessage(MSG* pMsg)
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

void CDlg_DataMotorVel::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_DataMotorVel, CDialog)
END_MESSAGE_MAP()


// CDlg_DataMotorVel 메시지 처리기입니다.
BEGIN_EVENTSINK_MAP(CDlg_DataMotorVel, CDialog)
	ON_EVENT(CDlg_DataMotorVel, IDC_ELBL_DATA_GENERAL_VEL_X, DISPID_CLICK, CDlg_DataMotorVel::ClickElblGeneralVel, VTS_NONE)
	ON_EVENT(CDlg_DataMotorVel, IDC_ELBL_DATA_GENERAL_VEL_Y, DISPID_CLICK, CDlg_DataMotorVel::ClickElblGeneralVel, VTS_NONE)
	ON_EVENT(CDlg_DataMotorVel, IDC_ELBL_DATA_GENERAL_VEL_Z1, DISPID_CLICK, CDlg_DataMotorVel::ClickElblGeneralVel, VTS_NONE)
	ON_EVENT(CDlg_DataMotorVel, IDC_ELBL_DATA_GENERAL_VEL_Z2, DISPID_CLICK, CDlg_DataMotorVel::ClickElblGeneralVel, VTS_NONE)
	ON_EVENT(CDlg_DataMotorVel, IDC_ELBL_DATA_GENERAL_VEL_Z3, DISPID_CLICK, CDlg_DataMotorVel::ClickElblGeneralVel, VTS_NONE)
	ON_EVENT(CDlg_DataMotorVel, IDC_ELBL_DATA_GENERAL_VEL_Z4, DISPID_CLICK, CDlg_DataMotorVel::ClickElblGeneralVel, VTS_NONE)

	ON_EVENT(CDlg_DataMotorVel, IDC_ELBL_DATA_GENERAL_ACC_X, DISPID_CLICK, CDlg_DataMotorVel::ClickElblGeneralAcc, VTS_NONE)
	ON_EVENT(CDlg_DataMotorVel, IDC_ELBL_DATA_GENERAL_ACC_Y, DISPID_CLICK, CDlg_DataMotorVel::ClickElblGeneralAcc, VTS_NONE)
	ON_EVENT(CDlg_DataMotorVel, IDC_ELBL_DATA_GENERAL_ACC_Z1, DISPID_CLICK, CDlg_DataMotorVel::ClickElblGeneralAcc, VTS_NONE)
	ON_EVENT(CDlg_DataMotorVel, IDC_ELBL_DATA_GENERAL_ACC_Z2, DISPID_CLICK, CDlg_DataMotorVel::ClickElblGeneralAcc, VTS_NONE)
	ON_EVENT(CDlg_DataMotorVel, IDC_ELBL_DATA_GENERAL_ACC_Z3, DISPID_CLICK, CDlg_DataMotorVel::ClickElblGeneralAcc, VTS_NONE)
	ON_EVENT(CDlg_DataMotorVel, IDC_ELBL_DATA_GENERAL_ACC_Z4, DISPID_CLICK, CDlg_DataMotorVel::ClickElblGeneralAcc, VTS_NONE)
	ON_EVENT(CDlg_DataMotorVel, IDC_EBTN_MOTOR_VEL_CLOSE, DISPID_CLICK, CDlg_DataMotorVel::ClickEbtnMotorVelClose, VTS_NONE)
	ON_EVENT(CDlg_DataMotorVel, IDC_EBTN_MOTOR_VEL_SAVE, DISPID_CLICK, CDlg_DataMotorVel::ClickEbtnMotorVelSave, VTS_NONE)
END_EVENTSINK_MAP()


BOOL CDlg_DataMotorVel::OnInitDialog()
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

	UINT nID_Vel[6] = {IDC_ELBL_DATA_GENERAL_VEL_X, IDC_ELBL_DATA_GENERAL_VEL_Y, IDC_ELBL_DATA_GENERAL_VEL_Z1, IDC_ELBL_DATA_GENERAL_VEL_Z2, IDC_ELBL_DATA_GENERAL_VEL_Z3, IDC_ELBL_DATA_GENERAL_VEL_Z4};
	UINT nID_Acc[4] = {IDC_ELBL_DATA_GENERAL_ACC_Z1, IDC_ELBL_DATA_GENERAL_ACC_Z2, IDC_ELBL_DATA_GENERAL_ACC_Z3, IDC_ELBL_DATA_GENERAL_ACC_Z4};
	CString strTemp = _T("");

	// Velocity
	strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_START);
	SetDlgItemText(nID_Vel[HEAD_X_A], strTemp);

	strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_START);
	SetDlgItemText(nID_Vel[HEAD_Y_A], strTemp);

	for(int i=NOZZLE_1; i<=NOZZLE_4; i++)
	{
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].SPEED_START);
		SetDlgItemText(nID_Vel[HEAD_Z1_A+i], strTemp);
	}

	// Acc, Dec
	strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_ACCEL);
	SetDlgItemText(IDC_ELBL_DATA_GENERAL_ACC_X, strTemp);

	strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_ACCEL);
	SetDlgItemText(IDC_ELBL_DATA_GENERAL_ACC_Y, strTemp);

	for(int i=NOZZLE_1; i<=NOZZLE_4; i++)
	{
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].SPEED_ACCEL);
		SetDlgItemText(nID_Acc[i], strTemp);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CDlg_DataMotorVel::ClickEbtnMotorVelClose()
{
	OnCancel();
}

void CDlg_DataMotorVel::ClickElblGeneralVel()
{
	//CString strTemp = _T("");

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		// Max치 초과 여부 확인
		if(		((nIDEvent == IDC_ELBL_DATA_GENERAL_VEL_X) && (g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_MAX < atof(m_Dlg_TenKey.m_strNewData)) )
			||  ((nIDEvent == IDC_ELBL_DATA_GENERAL_VEL_Y) && (g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_MAX < atof(m_Dlg_TenKey.m_strNewData)) )
			||  ((nIDEvent == IDC_ELBL_DATA_GENERAL_VEL_Z1) && (g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_MAX < atof(m_Dlg_TenKey.m_strNewData)) )
			||  ((nIDEvent == IDC_ELBL_DATA_GENERAL_VEL_Z2) && (g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_MAX < atof(m_Dlg_TenKey.m_strNewData)) )
			||  ((nIDEvent == IDC_ELBL_DATA_GENERAL_VEL_Z3) && (g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_MAX < atof(m_Dlg_TenKey.m_strNewData)) )
			||  ((nIDEvent == IDC_ELBL_DATA_GENERAL_VEL_Z4) && (g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_MAX < atof(m_Dlg_TenKey.m_strNewData)) )
			)
		{
			CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
			Dlg_MSG_Alarm.Set_MB_Param(_T("Input value is too Big !"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
			Dlg_MSG_Alarm.DoModal();
			return;
		}
		SetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataMotorVel::ClickElblGeneralAcc()
{
	//CString strTemp = _T("");

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		// Max치 초과 여부 확인
		if(		((nIDEvent == IDC_ELBL_DATA_GENERAL_ACC_X) && (1000.0 < atof(m_Dlg_TenKey.m_strNewData)) )
			||  ((nIDEvent == IDC_ELBL_DATA_GENERAL_ACC_Y) && (1000.0 < atof(m_Dlg_TenKey.m_strNewData)) )
			||  ((nIDEvent == IDC_ELBL_DATA_GENERAL_ACC_Z1) && (1000.0 < atof(m_Dlg_TenKey.m_strNewData)) )
			||  ((nIDEvent == IDC_ELBL_DATA_GENERAL_ACC_Z2) && (1000.0 < atof(m_Dlg_TenKey.m_strNewData)) )
			||  ((nIDEvent == IDC_ELBL_DATA_GENERAL_ACC_Z3) && (1000.0 < atof(m_Dlg_TenKey.m_strNewData)) )
			||  ((nIDEvent == IDC_ELBL_DATA_GENERAL_ACC_Z4) && (1000.0 < atof(m_Dlg_TenKey.m_strNewData)) )
			)
		{
			CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
			Dlg_MSG_Alarm.Set_MB_Param(_T("Input value is too Big !"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
			Dlg_MSG_Alarm.DoModal();
			return;
		}
		SetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataMotorVel::ClickEbtnMotorVelSave()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Motor Velocity data saving is Started by User"));

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Motor velocity data to this Value?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	CString str = _T("");
	CString strTemp = _T("");

	g_critical_Changing_data.Lock();

	// Teaching Data 업데이트 시작 ////////////////////////////////////////////////////////////////////////
	UINT nID_Vel[4] = {IDC_ELBL_DATA_GENERAL_VEL_Z1, IDC_ELBL_DATA_GENERAL_VEL_Z2, IDC_ELBL_DATA_GENERAL_VEL_Z3, IDC_ELBL_DATA_GENERAL_VEL_Z4};
	UINT nID_Acc[4] = {IDC_ELBL_DATA_GENERAL_ACC_Z1, IDC_ELBL_DATA_GENERAL_ACC_Z2, IDC_ELBL_DATA_GENERAL_ACC_Z3, IDC_ELBL_DATA_GENERAL_ACC_Z4};

	// Velocity
	GetDlgItem(IDC_ELBL_DATA_GENERAL_VEL_X)->GetWindowText(str);
	pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_START = atof(str);

	GetDlgItem(IDC_ELBL_DATA_GENERAL_VEL_Y)->GetWindowText(str);
	pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_START = atof(str);

	for(int i=NOZZLE_1; i<=NOZZLE_4; i++)
	{
		GetDlgItem(nID_Vel[i])->GetWindowText(str);
		pDoc->m_TesterTeach.Head_Z_Teach[i].SPEED_START = atof(str);
	}

	// Acc, Dec
	GetDlgItem(IDC_ELBL_DATA_GENERAL_ACC_X)->GetWindowText(str);
	pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_ACCEL = pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_DECEL = atof(str);

	GetDlgItem(IDC_ELBL_DATA_GENERAL_ACC_Y)->GetWindowText(str);
	pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_ACCEL = pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_DECEL = atof(str);

	for(int i=NOZZLE_1; i<=NOZZLE_4; i++)
	{
		GetDlgItem(nID_Acc[i])->GetWindowText(str);
		pDoc->m_TesterTeach.Head_Z_Teach[i].SPEED_ACCEL = pDoc->m_TesterTeach.Head_Z_Teach[i].SPEED_DECEL = atof(str);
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
	g_pDevice_LogCtrl->SaveLog(HEAD_A, LOG_USER, BTN_END, _T("IDD_DATA_MOTOR_VELOCITY"), _T("Save Teach"));
	// Teaching 파일 로딩 완료 ////////////////////////////////////////////////////////////////////////

	pDoc->SaveLastData(FALSE);

	g_critical_Changing_data.Unlock();
}
