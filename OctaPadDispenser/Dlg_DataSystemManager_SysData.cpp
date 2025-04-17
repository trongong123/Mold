// Dlg_DataSystemManager_SysData.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_DataSystemManager_SysData.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Control_ETC/3DBtnEnh/BtnEnh.h"
#include "Dlg_Auto_CountReset_Time.h"
#include "Dlg_TenKey.h"

#include "Dlg_MessageBox_Normal.h"
#include "Dlg_Password.h"

// CDlg_DataSystemManager_SysData 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_DataSystemManager_SysData, CDialog)

CDlg_DataSystemManager_SysData::CDlg_DataSystemManager_SysData(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_DataSystemManager_SysData::IDD, pParent)
{

}

CDlg_DataSystemManager_SysData::~CDlg_DataSystemManager_SysData()
{
}

void CDlg_DataSystemManager_SysData::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_CMB_BARCODE_COMPORT_SET1,		m_ctrlCmbComport[0]);
	DDX_Control(pDX, IDC_CMB_BARCODE_COMPORT_SET2,		m_ctrlCmbComport[1]);
	DDX_Control(pDX, IDC_CMB_BARCODE_COMPORT_SET3,		m_ctrlCmbComport[2]);
	DDX_Control(pDX, IDC_CMB_BARCODE_COMPORT_SET4,		m_ctrlCmbComport[3]);
}


BEGIN_MESSAGE_MAP(CDlg_DataSystemManager_SysData, CDialog)
	ON_CBN_SELCHANGE(IDC_CMB_BARCODE_COMPORT_SET1, &CDlg_DataSystemManager_SysData::OnCbnSelchangeComboComport)
	ON_CBN_SELCHANGE(IDC_CMB_BARCODE_COMPORT_SET2, &CDlg_DataSystemManager_SysData::OnCbnSelchangeComboComport)
	ON_CBN_SELCHANGE(IDC_CMB_BARCODE_COMPORT_SET3, &CDlg_DataSystemManager_SysData::OnCbnSelchangeComboComport)
	ON_CBN_SELCHANGE(IDC_CMB_BARCODE_COMPORT_SET4, &CDlg_DataSystemManager_SysData::OnCbnSelchangeComboComport)

END_MESSAGE_MAP()


// CDlg_DataSystemManager_SysData 메시지 처리기입니다.

BOOL CDlg_DataSystemManager_SysData::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_DataSystemManager_SysData::OnInitDialog()
{
	CDialog::OnInitDialog();

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	// 	CRect rectClient;
	//
	// 	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	// 	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());
	// 	if (pView != NULL)
	// 	{	
	// 		((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);
	// 		SetWindowPos(NULL, rectClient.left+3, rectClient.top+50, 1018, 550, NULL);
	// 	}


	CString strTemp = _T("");

	strTemp.Format("%.2f", pDoc->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin);
	SetDlgItemText(IDC_ELBL_SYS_DATA_LASER_SPEC_MIN, strTemp);
	strTemp.Format("%.2f", pDoc->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax);
	SetDlgItemText(IDC_ELBL_SYS_DATA_LASER_SPEC_MAX, strTemp);

	strTemp.Format("%.2f", pDoc->m_TesterTeach.Process_Teach[HEAD_A].dNiddleSpecMin);
	SetDlgItemText(IDC_ELBL_SYS_DATA_NDL_SPEC_MIN, strTemp);
	strTemp.Format("%.2f", pDoc->m_TesterTeach.Process_Teach[HEAD_A].dNiddleSpecMax);
	SetDlgItemText(IDC_ELBL_SYS_DATA_NDL_SPEC_MAX, strTemp);

	// Count reset //
	if(		pDoc->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour == 99 
		||	pDoc->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute == 99)
	{
		GetDlgItem(IDC_ELBL_SYS_DATA_RESET)->SetWindowText(_T("Manual"));
		GetDlgItem(IDC_ELBL_SYS_DATA_AUTO_RESET_TIME)->EnableWindow(FALSE);
		//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is disabled by User"));
	}
	else
	{
		GetDlgItem(IDC_ELBL_SYS_DATA_FLOW_RATE)->SetWindowText(_T("Auto"));
		//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is Enabled by User"));
	}

	if(g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour == 99 || g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute == 99)
	{
		strTemp.Format(_T("Manual"));
	}
	else	// 초기값은 저장된 값을 불러와 초기화 해야함.
	{
		strTemp.Format("%02d:%02d %s", 
			pDoc->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour%12, 
			pDoc->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute, 
			((pDoc->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour/12)>0 ? _T("PM") : _T("AM")) );
	}
	GetDlgItem(IDC_ELBL_SYS_DATA_AUTO_RESET_TIME)->SetWindowText(strTemp);

	// Jig detect //
	if(	pDoc->m_TesterRecipe.Recipe_Information.bUsedJigDetect == TRUE)
	{
		SetDlgItemText(IDC_ELBL_SYS_DATA_JIG_SENSOR_USE, _T("Use"));
	}
	else
	{
		SetDlgItemText(IDC_ELBL_SYS_DATA_JIG_SENSOR_USE, _T("Not Use"));
	}
	// Jig 감지센서 중, 센서 1로 Head1,2 대응, 센서 3으로 Head3,4 대응함.
	if(	pDoc->m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13 == TRUE)
	{
		SetDlgItemText(IDC_ELBL_SYS_DATA_JIG_SENSOR_USE_ONLY_1_3, _T("On"));
	}
	else
	{
		SetDlgItemText(IDC_ELBL_SYS_DATA_JIG_SENSOR_USE_ONLY_1_3, _T("Off"));
	}

	if(	pDoc->m_TesterRecipe.Recipe_Information.bUsedEpoxyDetect == TRUE)
	{
		SetDlgItemText(IDC_ELBL_SYS_DATA_EPOXY_SENSOR_USE, _T("Use"));
	}
	else
	{
		SetDlgItemText(IDC_ELBL_SYS_DATA_EPOXY_SENSOR_USE, _T("Not Use"));
	}

	//////////////////////////////////////////////////////////////////////////
	// Barcode
	if(pDoc->m_TesterRecipe.Recipe_Information.bEnableBarcode == TRUE)
	{	
		SetDlgItemText(IDC_ELBL_SYS_DATA_BARCODE_ENABLE, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_SYS_DATA_BARCODE_ENABLE))->SetBackColor(WHITE);
	}
	else
	{	
		SetDlgItemText(IDC_ELBL_SYS_DATA_BARCODE_ENABLE, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_SYS_DATA_BARCODE_ENABLE))->SetBackColor(ORANGERED);
	}

	if(pDoc->m_TesterRecipe.Recipe_Information.bEnableBarcodeSaveCSV == TRUE)
	{	
		SetDlgItemText(IDC_ELBL_SYS_DATA_BARCODE_SAVE_CSV_ENABLE, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_SYS_DATA_BARCODE_SAVE_CSV_ENABLE))->SetBackColor(WHITE);
	}
	else
	{	
		SetDlgItemText(IDC_ELBL_SYS_DATA_BARCODE_SAVE_CSV_ENABLE, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_SYS_DATA_BARCODE_SAVE_CSV_ENABLE))->SetBackColor(ORANGERED);
	}


	//////////////////////////////////////////////////////////////////////////
	if(pDoc->m_TesterRecipe.Recipe_Information.bEnableSeqDoneBuzzer == TRUE)
	{	
		SetDlgItemText(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_ENABLE, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_ENABLE))->SetBackColor(WHITE);
	}
	else
	{	
		SetDlgItemText(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_ENABLE, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_ENABLE))->SetBackColor(ORANGERED);
	}

	strTemp.Format("%d", pDoc->m_TesterRecipe.Recipe_Information.nSeqDoneBuzzerTime);
	SetDlgItemText(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TIME, strTemp);

	if(pDoc->m_TesterRecipe.Recipe_Information.nSeqDoneBuzzerType == 1)			{		strTemp = _T("Type_1");		}
	else if(pDoc->m_TesterRecipe.Recipe_Information.nSeqDoneBuzzerType == 2)	{		strTemp = _T("Type_2");		}
	else																		{		strTemp = _T("Type_3");		}
	SetDlgItemText(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TYPE, strTemp);

	//////////////////////////////////////////////////////////////////////////

	
	//Area sensor//
	if(	pDoc->m_TesterTeach.System_Setting.bAreaSensor_Type == TRUE)
	{
		SetDlgItemText(IDC_ELBL_SYS_DATA_AREA_SENSOR_TYPE, _T("NPN"));
	}
	else
	{
		SetDlgItemText(IDC_ELBL_SYS_DATA_AREA_SENSOR_TYPE, _T("PNP"));
	}

	strTemp.Format("%d", pDoc->m_TesterTeach.System_Setting.nAreaSensor_CheckCount);
	SetDlgItemText(IDC_ELBL_SYS_DATA_AREA_SENSOR_CHECKCOUNT, strTemp);

	UpdateResetTime();


	//Combo

	Func_Init_CMB_Box();
	UpdateDisplay();

	m_bComportSetEnable = FALSE;
	//COmport 셋팅 Disable Default
	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		m_ctrlCmbComport[iHeadNo].EnableWindow(FALSE);
	}
	




	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
BEGIN_EVENTSINK_MAP(CDlg_DataSystemManager_SysData, CDialog)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_AUTO_RESET_TIME, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickAutoResetTime, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_RESET, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickAutoReset, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_LASER_SPEC_MIN, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickLaserSpec, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_LASER_SPEC_MAX, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickLaserSpec, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_NDL_SPEC_MIN, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickNdlSpec, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_NDL_SPEC_MAX, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickNdlSpec, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_FLOW_RATE, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickFlowRate, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_FLOW_RATE_CYCLE, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickElblSysDataFlowRateCycle, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_JIG_SENSOR_USE, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickElblSysDataJigSensorUse, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_JIG_SENSOR_USE_ONLY_1_3, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickElblSysDataJigSensorUseOnly13, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_EPOXY_SENSOR_USE, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickElblSysDataEpoxySensorUse, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_AREA_SENSOR_TYPE, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickElblSysDataAreaSensorType, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_AREA_SENSOR_CHECKCOUNT, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickElblSysDataAreaSensorCheckcount, VTS_NONE)

	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_BARCODE_ENABLE, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickElblSysDataBarcodeInfo, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_BARCODE_SAVE_CSV_ENABLE, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickElblSysDataBarcodeInfo, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_BARCOD_COMPORT_ENABLE, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickElblSysDataComportEnable, VTS_NONE)

	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_ENABLE, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickElblSysDataSeqDoneBuzzer, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TIME, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickElblSysDataSeqDoneBuzzer, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TYPE, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickElblSysDataSeqDoneBuzzer, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_SysData, IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TYPE_PLAY, DISPID_CLICK, CDlg_DataSystemManager_SysData::ClickElblSysDataSeqDoneBuzzer, VTS_NONE)
END_EVENTSINK_MAP()


void CDlg_DataSystemManager_SysData::Func_Init_CMB_Box()
{
	m_Font.CreatePointFont(162, "Tahoma");


	CString strTemp;

	for(int i = 0; i < 21; i++)
	{
		if(i == 0)
		{
			m_ctrlCmbComport[0].SetFont(&m_Font);
			m_ctrlCmbComport[1].SetFont(&m_Font);
			m_ctrlCmbComport[2].SetFont(&m_Font);
			m_ctrlCmbComport[3].SetFont(&m_Font);

			m_ctrlCmbComport[0].AddString(_T("NONE"));
			m_ctrlCmbComport[1].AddString(_T("NONE"));
			m_ctrlCmbComport[2].AddString(_T("NONE"));
			m_ctrlCmbComport[3].AddString(_T("NONE"));
		}
		strTemp.Format(_T("COM%d"), i+1);
		m_ctrlCmbComport[0].AddString(strTemp);
		m_ctrlCmbComport[1].AddString(strTemp);
		m_ctrlCmbComport[2].AddString(strTemp);
		m_ctrlCmbComport[3].AddString(strTemp);
	}
}

void CDlg_DataSystemManager_SysData::UpdateDisplay()
{
	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		int nPortNo = g_pDevice_UserData->m_TesterTeach.Device_Setting.COMPORT_BARCODE[iHeadNo];

		if(nPortNo > 0 && nPortNo < 21)
		{
			m_ctrlCmbComport[iHeadNo].SetCurSel(nPortNo);
		}
		else
		{
			m_ctrlCmbComport[iHeadNo].SetCurSel(0);	//None
		}
	}
}

void CDlg_DataSystemManager_SysData::OnCbnSelchangeComboComport()
{
	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		m_nComportNum[iHeadNo] = m_ctrlCmbComport[iHeadNo].GetCurSel();
	}
// 
// 	switch(m_ctrlCmbComport[0].GetCurSel())
// 	{
// 	case 0:	m_nComportNum[m_nTesterNo] = 1;	break;
// 	case 1:	m_nComportNum[m_nTesterNo] = 2;	break;
// 	case 2:	m_nComportNum[m_nTesterNo] = 3;	break;
// 	case 3:	m_nComportNum[m_nTesterNo] = 4;	break;
// 	case 4:	m_nComportNum[m_nTesterNo] = 5;	break;
// 	case 5:	m_nComportNum[m_nTesterNo] = 6;	break;
// 	case 6:	m_nComportNum[m_nTesterNo] = 7;	break;
// 	case 7:	m_nComportNum[m_nTesterNo] = 8;	break;
// 	default: break;
// 	}

}

void CDlg_DataSystemManager_SysData::UpdateResetTime()
{
	CString strTemp;

	if(g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour == 99 || g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute == 99)
	{
		strTemp.Format(_T("Manual"));
	}
	else
	{
		strTemp.Format("%02d:%02d %s", 
			g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour%12, 
			g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute, 
			((g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour/12)>0 ? _T("PM") : _T("AM")) );
	}
	GetDlgItem(IDC_ELBL_SYS_DATA_AUTO_RESET_TIME)->SetWindowText(strTemp);
}

void CDlg_DataSystemManager_SysData::ClickAutoResetTime()
{
	CDlg_Auto_CountReset_Time Dlg_Auto_CountReset_Time;

	Dlg_Auto_CountReset_Time.m_iResetTime_Hour   = g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour;
	Dlg_Auto_CountReset_Time.m_iResetTime_Minute = g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute;

	Dlg_Auto_CountReset_Time.DoModal();

	g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour   = Dlg_Auto_CountReset_Time.m_iResetTime_Hour;
	g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute = Dlg_Auto_CountReset_Time.m_iResetTime_Minute;

	GetDlgItem(IDC_ELBL_SYS_DATA_AUTO_RESET_TIME)->SetWindowText(Dlg_Auto_CountReset_Time.m_strReturn);

	CString strTemp;
	strTemp.Format("Auto Reset time is changed by User. (%s)", Dlg_Auto_CountReset_Time.m_strReturn);
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, strTemp);
}

void CDlg_DataSystemManager_SysData::ClickAutoReset()
{
	CString strTemp = _T("");

	GetDlgItemText(IDC_ELBL_SYS_DATA_RESET, strTemp);
	if(strTemp == _T("Auto"))
	{
		GetDlgItem(IDC_ELBL_SYS_DATA_RESET)->SetWindowText(_T("Manual"));
		GetDlgItem(IDC_ELBL_SYS_DATA_AUTO_RESET_TIME)->EnableWindow(FALSE);
		GetDlgItem(IDC_ELBL_SYS_DATA_AUTO_RESET_TIME)->SetWindowText(_T("Manual"));
		g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour   = 99;
		g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute = 99;
		//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is disabled by User"));
	}
	else
	{
		GetDlgItem(IDC_ELBL_SYS_DATA_RESET)->SetWindowText(_T("Auto"));
		GetDlgItem(IDC_ELBL_SYS_DATA_AUTO_RESET_TIME)->EnableWindow(TRUE);
		g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour   = 8;
		g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute = 0;
		//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is Enabled by User"));
	}
	UpdateResetTime();
}

void CDlg_DataSystemManager_SysData::ClickLaserSpec()
{
	//CString strTemp = _T("");

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_ELBL_SYS_DATA_LASER_SPEC_MIN:	
		{	
			CDlg_TenKey m_Dlg_TenKey;
			GetDlgItemText(IDC_ELBL_SYS_DATA_LASER_SPEC_MIN, m_Dlg_TenKey.m_strOldData);
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				if(atof(m_Dlg_TenKey.m_strNewData) <= -1.2)
				{
					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(_T("Input data is Low"), FALSE, TRUE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();
					return;
				}

				SetDlgItemText(IDC_ELBL_SYS_DATA_LASER_SPEC_MIN, m_Dlg_TenKey.m_strNewData);
			}
		}	
		break;

	case IDC_ELBL_SYS_DATA_LASER_SPEC_MAX:	
		{	
			CDlg_TenKey m_Dlg_TenKey;
			GetDlgItemText(IDC_ELBL_SYS_DATA_LASER_SPEC_MAX, m_Dlg_TenKey.m_strOldData);
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				if(1.2 <= atof(m_Dlg_TenKey.m_strNewData))
				{
					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(_T("Input data is High"), FALSE, TRUE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();
					return;
				}

				SetDlgItemText(IDC_ELBL_SYS_DATA_LASER_SPEC_MAX, m_Dlg_TenKey.m_strNewData);
			}
		}	
		break;

	default:
		return;
	}
}

void CDlg_DataSystemManager_SysData::ClickNdlSpec()
{
	//CString strTemp = _T("");

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_ELBL_SYS_DATA_NDL_SPEC_MIN:	
		{	
			CDlg_TenKey m_Dlg_TenKey;
			GetDlgItemText(IDC_ELBL_SYS_DATA_NDL_SPEC_MIN, m_Dlg_TenKey.m_strOldData);
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				SetDlgItemText(IDC_ELBL_SYS_DATA_NDL_SPEC_MIN, m_Dlg_TenKey.m_strNewData);
			}
		}	
		break;

	case IDC_ELBL_SYS_DATA_NDL_SPEC_MAX:	
		{	
			CDlg_TenKey m_Dlg_TenKey;
			GetDlgItemText(IDC_ELBL_SYS_DATA_NDL_SPEC_MAX, m_Dlg_TenKey.m_strOldData);
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				SetDlgItemText(IDC_ELBL_SYS_DATA_NDL_SPEC_MAX, m_Dlg_TenKey.m_strNewData);
			}
		}	
		break;

	default:
		return;
	}
}

void CDlg_DataSystemManager_SysData::ClickFlowRate()
{
	CString strTemp = _T("");

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_ELBL_SYS_DATA_FLOW_RATE:	
		{	
			GetDlgItemText(IDC_ELBL_SYS_DATA_FLOW_RATE, strTemp);
			if(strTemp == _T("Auto"))
			{
				GetDlgItem(IDC_ELBL_SYS_DATA_FLOW_RATE)->SetWindowText(_T("Manual"));
				//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is disabled by User"));
			}
			else
			{
				GetDlgItem(IDC_ELBL_SYS_DATA_FLOW_RATE)->SetWindowText(_T("Auto"));
				//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is Enabled by User"));
			}
		}	
		break;

	case IDC_ELBL_SYS_DATA_FLOW_RATE_CYCLE:	
		{	
			CDlg_TenKey m_Dlg_TenKey;
			GetDlgItemText(IDC_ELBL_SYS_DATA_FLOW_RATE_CYCLE, m_Dlg_TenKey.m_strOldData);
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				SetDlgItemText(IDC_ELBL_SYS_DATA_FLOW_RATE_CYCLE, m_Dlg_TenKey.m_strNewData);
			}
		}	
		break;

	default:
		return;
	}
}

void CDlg_DataSystemManager_SysData::ClickElblSysDataFlowRateCycle()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_SYS_DATA_FLOW_RATE_CYCLE, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_SYS_DATA_FLOW_RATE_CYCLE, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_SysData::ClickElblSysDataJigSensorUse()
{
	CString strTemp = _T("");

	GetDlgItemText(IDC_ELBL_SYS_DATA_JIG_SENSOR_USE, strTemp);
	if(strTemp == _T("Use"))
	{
		GetDlgItem(IDC_ELBL_SYS_DATA_JIG_SENSOR_USE)->SetWindowText(_T("Not Use"));
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Jig Sensor is disabled by User"));
	}
	else
	{
		GetDlgItem(IDC_ELBL_SYS_DATA_JIG_SENSOR_USE)->SetWindowText(_T("Use"));
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Jig Sensor is Enabled by User"));
	}
}

void CDlg_DataSystemManager_SysData::ClickElblSysDataJigSensorUseOnly13()
{
	CString strTemp = _T("");

	GetDlgItemText(IDC_ELBL_SYS_DATA_JIG_SENSOR_USE_ONLY_1_3, strTemp);
	if(strTemp == _T("On"))
	{
		GetDlgItem(IDC_ELBL_SYS_DATA_JIG_SENSOR_USE_ONLY_1_3)->SetWindowText(_T("Off"));
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Using Jig Sensor Only 1,3 is disabled by User"));
	}
	else
	{
		GetDlgItem(IDC_ELBL_SYS_DATA_JIG_SENSOR_USE_ONLY_1_3)->SetWindowText(_T("On"));
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Using Jig Sensor Only 1,3 is Enabled by User"));
	}
}

void CDlg_DataSystemManager_SysData::ClickElblSysDataEpoxySensorUse()
{
	CString strTemp = _T("");

	GetDlgItemText(IDC_ELBL_SYS_DATA_EPOXY_SENSOR_USE, strTemp);
	if(strTemp == _T("Use"))
	{
		GetDlgItem(IDC_ELBL_SYS_DATA_EPOXY_SENSOR_USE)->SetWindowText(_T("Not Use"));
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Epxoy Sensor is disabled by User"));
	}
	else
	{
		GetDlgItem(IDC_ELBL_SYS_DATA_EPOXY_SENSOR_USE)->SetWindowText(_T("Use"));
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Epxoy Sensor is Enabled by User"));
	}
}

void CDlg_DataSystemManager_SysData::ClickElblSysDataAreaSensorType()
{
	CString strTemp = _T("");

	GetDlgItemText(IDC_ELBL_SYS_DATA_AREA_SENSOR_TYPE, strTemp);
	if(strTemp == _T("PNP"))
	{
		GetDlgItem(IDC_ELBL_SYS_DATA_AREA_SENSOR_TYPE)->SetWindowText(_T("NPN"));
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Area Sensor Type changed NPN by User"));
	}
	else
	{
		GetDlgItem(IDC_ELBL_SYS_DATA_AREA_SENSOR_TYPE)->SetWindowText(_T("PNP"));
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Area Sensor Type changed PNP by User"));

	}
}
void CDlg_DataSystemManager_SysData::ClickElblSysDataAreaSensorCheckcount()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_SYS_DATA_AREA_SENSOR_CHECKCOUNT, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_SYS_DATA_AREA_SENSOR_CHECKCOUNT, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_SysData::ClickElblSysDataBarcodeInfo()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
	CString strTemp = _T("");

	GetDlgItemText(nIDEvent, strTemp);
	if(strTemp == _T("Enable"))
	{
		GetDlgItem(nIDEvent)->SetWindowText(_T("Disable"));
		((CBtnEnh*)GetDlgItem(nIDEvent))->SetBackColor(ORANGERED);
	}
	else
	{
		GetDlgItem(nIDEvent)->SetWindowText(_T("Enable"));
		((CBtnEnh*)GetDlgItem(nIDEvent))->SetBackColor(WHITE);
	}
}

void CDlg_DataSystemManager_SysData::ClickElblSysDataSeqDoneBuzzer()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
	CString strTemp = _T("");

	switch(nIDEvent)
	{
	case IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_ENABLE:
		{
			GetDlgItemText(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_ENABLE, strTemp);
			if(strTemp == _T("Enable"))
			{
				GetDlgItem(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_ENABLE)->SetWindowText(_T("Disable"));
				((CBtnEnh*)GetDlgItem(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_ENABLE))->SetBackColor(ORANGERED);
			}
			else
			{
				GetDlgItem(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_ENABLE)->SetWindowText(_T("Enable"));
				((CBtnEnh*)GetDlgItem(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_ENABLE))->SetBackColor(WHITE);
			}
		}
		break;
	case IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TIME:
		{
			CDlg_TenKey m_Dlg_TenKey;
			GetDlgItemText(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TIME, m_Dlg_TenKey.m_strOldData);
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				SetDlgItemText(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TIME, m_Dlg_TenKey.m_strNewData);
			}
		}
		break;
	case IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TYPE:
		{
			GetDlgItemText(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TYPE, strTemp);
			if(strTemp == _T("Type_1"))
			{
				GetDlgItem(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TYPE)->SetWindowText(_T("Type_2"));				
			}
			else if(strTemp == _T("Type_2"))
			{
				GetDlgItem(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TYPE)->SetWindowText(_T("Type_3"));	
			}
			else
			{
				GetDlgItem(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TYPE)->SetWindowText(_T("Type_1"));				
			}
		}
		break;
	case IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TYPE_PLAY:
		{
			GetDlgItemText(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TYPE, strTemp);

			int nType = 0;
			int nIOIndex[3] = {OUT_BUZZER_2, OUT_BUZZER_3, OUT_BUZZER_4};

			if(strTemp == _T("Type_1"))			{		nType = 0;		}
			else if(strTemp == _T("Type_2"))	{		nType = 1;		}
			else								{		nType = 2;		}

			g_pDevice_Dio->Dio_OutBitWrite(nIOIndex[nType], TRUE);
			pFrame->XSleep(1000);
			g_pDevice_Dio->Dio_OutBitWrite(nIOIndex[nType], FALSE);
		}
		break;
	default:
		break;
	}
}

void CDlg_DataSystemManager_SysData::ClickElblSysDataComportEnable()
{
	if(m_bComportSetEnable != TRUE)
	{
		CDlg_Password Password;
		Password.DoModal();

		if(Password.m_bPasswordOkFlag == FALSE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("User canceled"));

			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("User canceled"), TRUE, FALSE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();
			return;
		}
	}
	
	m_bComportSetEnable = TRUE;

	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		m_ctrlCmbComport[iHeadNo].EnableWindow(TRUE);
	}
}
