// Dlg_HandlerAlarmSetting.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"

#include "Dlg_HandlerAlarmSetting.h"


// CDlg_HandlerAlarmSetting 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_HandlerAlarmSetting, CDialog)

CDlg_HandlerAlarmSetting::CDlg_HandlerAlarmSetting(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_HandlerAlarmSetting::IDD, pParent)
{
	m_bTeachChanged = FALSE;

	// 수정일자 201602017 // 수정자 : 유건길S // 수정내용 : TowerLamp 작동 Time 추가
	m_strBuzzerTime = _T("");
}

CDlg_HandlerAlarmSetting::~CDlg_HandlerAlarmSetting()
{
}

void CDlg_HandlerAlarmSetting::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_BTN_H_ALARM_SETTING_INITIALIZE, m_ctrlBtnTowerLampInitialize);
	DDX_Control(pDX, IDC_BTN_H_ALARM_SETTING_RUN, m_ctrlBtnTowerLampRun);
	DDX_Control(pDX, IDC_BTN_H_ALARM_SETTING_STOP, m_ctrlBtnTowerLampStop);
	DDX_Control(pDX, IDC_BTN_H_ALARM_SETTING_EMERGENCY, m_ctrlBtnTowerLampEmergency);
	DDX_Control(pDX, IDC_BTN_H_ALARM_SETTING_HOME, m_ctrlBtnTowerLampHome);
	DDX_Control(pDX, IDC_BTN_H_ALARM_SETTING_ERROR, m_ctrlBtnTowerLampError);

	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_INITIALIZE_RED, m_ctrlCmbTowerLampInitializeRed);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_INITIALIZE_YELLOW, m_ctrlCmbTowerLampInitializeYellow);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_INITIALIZE_GREEN, m_ctrlCmbTowerLampInitializeGreen);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_INITIALIZE_BUZZER, m_ctrlCmbTowerLampInitializeBuzzer);

	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_RUN_RED, m_ctrlCmbTowerLampRunRed);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_RUN_YELLOW, m_ctrlCmbTowerLampRunYellow);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_RUN_GREEN, m_ctrlCmbTowerLampRunGreen);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_RUN_BUZZER, m_ctrlCmbTowerLampRunBuzzer);

	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_FINISH_RED, m_ctrlCmbTowerLampFinishRed);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_FINISH_YELLOW, m_ctrlCmbTowerLampFinishYellow);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_FINISH_GREEN, m_ctrlCmbTowerLampFinishGreen);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_FINISH_BUZZER, m_ctrlCmbTowerLampFinishBuzzer);

	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_STOP_RED, m_ctrlCmbTowerLampStopRed);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_STOP_YELLOW, m_ctrlCmbTowerLampStopYellow);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_STOP_GREEN, m_ctrlCmbTowerLampStopGreen);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_STOP_BUZZER, m_ctrlCmbTowerLampStopBuzzer);

	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_EMERGENCY_RED, m_ctrlCmbTowerLampEmergencyRed);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_EMERGENCY_YELLOW, m_ctrlCmbTowerLampEmergencyYellow);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_EMERGENCY_GREEN, m_ctrlCmbTowerLampEmergencyGreen);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_EMERGENCY_BUZZER, m_ctrlCmbTowerLampEmergencyBuzzer);

	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_HOME_RED, m_ctrlCmbTowerLampHomeRed);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_HOME_YELLOW, m_ctrlCmbTowerLampHomeYellow);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_HOME_GREEN, m_ctrlCmbTowerLampHomeGreen);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_HOME_BUZZER, m_ctrlCmbTowerLampHomeBuzzer);

	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_ERROR_RED, m_ctrlCmbTowerLampErrorRed);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_ERROR_YELLOW, m_ctrlCmbTowerLampErrorYellow);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_ERROR_GREEN, m_ctrlCmbTowerLampErrorGreen);
	DDX_Control(pDX, IDC_CMB_H_ALARM_SETTING_ERROR_BUZZER, m_ctrlCmbTowerLampErrorBuzzer);
}


BEGIN_MESSAGE_MAP(CDlg_HandlerAlarmSetting, CDialog)
	ON_BN_CLICKED(IDC_BTN_H_ALARM_SETTING_INITIALIZE, &CDlg_HandlerAlarmSetting::OnBnClickedBtnHAlarmSettingInitialize)
	ON_BN_CLICKED(IDC_BTN_H_ALARM_SETTING_RUN, &CDlg_HandlerAlarmSetting::OnBnClickedBtnHAlarmSettingRun)
	ON_BN_CLICKED(IDC_BTN_H_ALARM_SETTING_STOP, &CDlg_HandlerAlarmSetting::OnBnClickedBtnHAlarmSettingStop)
	ON_BN_CLICKED(IDC_BTN_H_ALARM_SETTING_EMERGENCY, &CDlg_HandlerAlarmSetting::OnBnClickedBtnHAlarmSettingEmergency)
	ON_BN_CLICKED(IDC_BTN_H_ALARM_SETTING_HOME, &CDlg_HandlerAlarmSetting::OnBnClickedBtnHAlarmSettingHome)
	ON_BN_CLICKED(IDC_BTN_H_ALARM_SETTING_ERROR, &CDlg_HandlerAlarmSetting::OnBnClickedBtnHAlarmSettingError)

	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_INITIALIZE_RED, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingInitializeRed)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_INITIALIZE_YELLOW, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingInitializeYellow)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_INITIALIZE_GREEN, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingInitializeGreen)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_INITIALIZE_BUZZER, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingInitializeBuzzer)

	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_RUN_RED, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingRunRed)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_RUN_YELLOW, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingRunYellow)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_RUN_GREEN, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingRunGreen)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_RUN_BUZZER, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingRunBuzzer)

	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_FINISH_RED, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingFinishRed)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_FINISH_YELLOW, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingFinishYellow)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_FINISH_GREEN, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingFinishGreen)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_FINISH_BUZZER, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingFinishBuzzer)

	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_STOP_RED, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingStopRed)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_STOP_YELLOW, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingStopYellow)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_STOP_GREEN, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingStopGreen)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_STOP_BUZZER, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingStopBuzzer)

	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_EMERGENCY_RED, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingEmergencyRed)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_EMERGENCY_YELLOW, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingEmergencyYellow)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_EMERGENCY_GREEN, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingEmergencyGreen)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_EMERGENCY_BUZZER, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingEmergencyBuzzer)

	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_HOME_RED, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingHomeRed)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_HOME_YELLOW, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingHomeYellow)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_HOME_GREEN, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingHomeGreen)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_HOME_BUZZER, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingHomeBuzzer)

	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_ERROR_RED, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingErrorRed)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_ERROR_YELLOW, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingErrorYellow)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_ERROR_GREEN, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingErrorGreen)
	ON_CBN_SELCHANGE(IDC_CMB_H_ALARM_SETTING_ERROR_BUZZER, &CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingErrorBuzzer)

	// 수정일자 201602017 // 수정자 : 유건길S // 수정내용 : TowerLamp 작동 Time 추가
	ON_EN_UPDATE(IDC_EDIT_H_OPERATOR_CALL_TIME, &CDlg_HandlerAlarmSetting::OnEnUpdateEditHOperatorCallTime)

	ON_BN_CLICKED(IDOK, &CDlg_HandlerAlarmSetting::OnBnClickedOk)
END_MESSAGE_MAP()


// CDlg_HandlerAlarmSetting 메시지 처리기입니다.

BOOL CDlg_HandlerAlarmSetting::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_HandlerAlarmSetting::OnInitDialog()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	CDialog::OnInitDialog();

	//////////////////////////////////////////////////////////////////////////
	// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
	// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
	// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
	if(pDoc->ReadTeachData(HEAD_A, ALARM_MODE_FILE, _T(" ")) == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Alarm Mode File Read Error"));
		AfxMessageBox(_T("Alarm_Mode_Setting.INI File Read Error"));
		return FALSE;
	}
	//////////////////////////////////////////////////////////////////////////

	m_bTeachChanged = FALSE;

	//////////////////////////////////////////////////////////////////////////

	m_ctrlCmbTowerLampInitializeRed.AddString(_T("OFF"));
	m_ctrlCmbTowerLampInitializeRed.AddString(_T("ON"));
	m_ctrlCmbTowerLampInitializeRed.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_RED == TRUE)
	{	m_ctrlCmbTowerLampInitializeRed.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_RED == TRUE)
	{	m_ctrlCmbTowerLampInitializeRed.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampInitializeRed.SetCurSel(0);	}

	m_ctrlCmbTowerLampInitializeYellow.AddString(_T("OFF"));
	m_ctrlCmbTowerLampInitializeYellow.AddString(_T("ON"));
	m_ctrlCmbTowerLampInitializeYellow.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_WHITE == TRUE)
	{	m_ctrlCmbTowerLampInitializeYellow.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_WHITE == TRUE)
	{	m_ctrlCmbTowerLampInitializeYellow.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampInitializeYellow.SetCurSel(0);	}

	m_ctrlCmbTowerLampInitializeGreen.AddString(_T("OFF"));
	m_ctrlCmbTowerLampInitializeGreen.AddString(_T("ON"));
	m_ctrlCmbTowerLampInitializeGreen.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_GREEN == TRUE)
	{	m_ctrlCmbTowerLampInitializeGreen.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_GREEN == TRUE)
	{	m_ctrlCmbTowerLampInitializeGreen.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampInitializeGreen.SetCurSel(0);	}

	m_ctrlCmbTowerLampInitializeBuzzer.AddString(_T("OFF"));
	m_ctrlCmbTowerLampInitializeBuzzer.AddString(_T("BUZZER_1"));
	m_ctrlCmbTowerLampInitializeBuzzer.AddString(_T("BUZZER_2"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_1 == TRUE)
	{	m_ctrlCmbTowerLampInitializeBuzzer.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_2 == TRUE)
	{	m_ctrlCmbTowerLampInitializeBuzzer.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampInitializeBuzzer.SetCurSel(0);	}

	//////////////////////////////////////////////////////////////////////////

	m_ctrlCmbTowerLampRunRed.AddString(_T("OFF"));
	m_ctrlCmbTowerLampRunRed.AddString(_T("ON"));
	m_ctrlCmbTowerLampRunRed.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_RED == TRUE)
	{	m_ctrlCmbTowerLampRunRed.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_RED == TRUE)
	{	m_ctrlCmbTowerLampRunRed.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampRunRed.SetCurSel(0);	}

	m_ctrlCmbTowerLampRunYellow.AddString(_T("OFF"));
	m_ctrlCmbTowerLampRunYellow.AddString(_T("ON"));
	m_ctrlCmbTowerLampRunYellow.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_WHITE == TRUE)
	{	m_ctrlCmbTowerLampRunYellow.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_WHITE == TRUE)
	{	m_ctrlCmbTowerLampRunYellow.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampRunYellow.SetCurSel(0);	}

	m_ctrlCmbTowerLampRunGreen.AddString(_T("OFF"));
	m_ctrlCmbTowerLampRunGreen.AddString(_T("ON"));
	m_ctrlCmbTowerLampRunGreen.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_GREEN == TRUE)
	{	m_ctrlCmbTowerLampRunGreen.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_GREEN == TRUE)
	{	m_ctrlCmbTowerLampRunGreen.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampRunGreen.SetCurSel(0);	}

	m_ctrlCmbTowerLampRunBuzzer.AddString(_T("OFF"));
	m_ctrlCmbTowerLampRunBuzzer.AddString(_T("BUZZER_1"));
	m_ctrlCmbTowerLampRunBuzzer.AddString(_T("BUZZER_2"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_1 == TRUE)
	{	m_ctrlCmbTowerLampRunBuzzer.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_2 == TRUE)
	{	m_ctrlCmbTowerLampRunBuzzer.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampRunBuzzer.SetCurSel(0);	}

	//////////////////////////////////////////////////////////////////////////

	m_ctrlCmbTowerLampFinishRed.AddString(_T("OFF"));
	m_ctrlCmbTowerLampFinishRed.AddString(_T("ON"));
	m_ctrlCmbTowerLampFinishRed.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_RED == TRUE)
	{	m_ctrlCmbTowerLampFinishRed.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_RED == TRUE)
	{	m_ctrlCmbTowerLampFinishRed.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampFinishRed.SetCurSel(0);	}

	m_ctrlCmbTowerLampFinishYellow.AddString(_T("OFF"));
	m_ctrlCmbTowerLampFinishYellow.AddString(_T("ON"));
	m_ctrlCmbTowerLampFinishYellow.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_WHITE == TRUE)
	{	m_ctrlCmbTowerLampFinishYellow.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_WHITE == TRUE)
	{	m_ctrlCmbTowerLampFinishYellow.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampFinishYellow.SetCurSel(0);	}

	m_ctrlCmbTowerLampFinishGreen.AddString(_T("OFF"));
	m_ctrlCmbTowerLampFinishGreen.AddString(_T("ON"));
	m_ctrlCmbTowerLampFinishGreen.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_GREEN == TRUE)
	{	m_ctrlCmbTowerLampFinishGreen.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_GREEN == TRUE)
	{	m_ctrlCmbTowerLampFinishGreen.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampFinishGreen.SetCurSel(0);	}

	m_ctrlCmbTowerLampFinishBuzzer.AddString(_T("OFF"));
	m_ctrlCmbTowerLampFinishBuzzer.AddString(_T("BUZZER_1"));
	m_ctrlCmbTowerLampFinishBuzzer.AddString(_T("BUZZER_2"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_1 == TRUE)
	{	m_ctrlCmbTowerLampFinishBuzzer.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_2 == TRUE)
	{	m_ctrlCmbTowerLampFinishBuzzer.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampFinishBuzzer.SetCurSel(0);	}

	//////////////////////////////////////////////////////////////////////////

	m_ctrlCmbTowerLampStopRed.AddString(_T("OFF"));
	m_ctrlCmbTowerLampStopRed.AddString(_T("ON"));
	m_ctrlCmbTowerLampStopRed.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_RED == TRUE)
	{	m_ctrlCmbTowerLampStopRed.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_RED == TRUE)
	{	m_ctrlCmbTowerLampStopRed.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampStopRed.SetCurSel(0);	}

	m_ctrlCmbTowerLampStopYellow.AddString(_T("OFF"));
	m_ctrlCmbTowerLampStopYellow.AddString(_T("ON"));
	m_ctrlCmbTowerLampStopYellow.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_WHITE == TRUE)
	{	m_ctrlCmbTowerLampStopYellow.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_WHITE == TRUE)
	{	m_ctrlCmbTowerLampStopYellow.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampStopYellow.SetCurSel(0);	}

	m_ctrlCmbTowerLampStopGreen.AddString(_T("OFF"));
	m_ctrlCmbTowerLampStopGreen.AddString(_T("ON"));
	m_ctrlCmbTowerLampStopGreen.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_GREEN == TRUE)
	{	m_ctrlCmbTowerLampStopGreen.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_GREEN == TRUE)
	{	m_ctrlCmbTowerLampStopGreen.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampStopGreen.SetCurSel(0);	}

	m_ctrlCmbTowerLampStopBuzzer.AddString(_T("OFF"));
	m_ctrlCmbTowerLampStopBuzzer.AddString(_T("BUZZER_1"));
	m_ctrlCmbTowerLampStopBuzzer.AddString(_T("BUZZER_2"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_1 == TRUE)
	{	m_ctrlCmbTowerLampStopBuzzer.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_2 == TRUE)
	{	m_ctrlCmbTowerLampStopBuzzer.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampStopBuzzer.SetCurSel(0);	}

	//////////////////////////////////////////////////////////////////////////

	m_ctrlCmbTowerLampEmergencyRed.AddString(_T("OFF"));
	m_ctrlCmbTowerLampEmergencyRed.AddString(_T("ON"));
	m_ctrlCmbTowerLampEmergencyRed.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_RED == TRUE)
	{	m_ctrlCmbTowerLampEmergencyRed.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_RED == TRUE)
	{	m_ctrlCmbTowerLampEmergencyRed.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampEmergencyRed.SetCurSel(0);	}

	m_ctrlCmbTowerLampEmergencyYellow.AddString(_T("OFF"));
	m_ctrlCmbTowerLampEmergencyYellow.AddString(_T("ON"));
	m_ctrlCmbTowerLampEmergencyYellow.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_WHITE == TRUE)
	{	m_ctrlCmbTowerLampEmergencyYellow.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_WHITE == TRUE)
	{	m_ctrlCmbTowerLampEmergencyYellow.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampEmergencyYellow.SetCurSel(0);	}

	m_ctrlCmbTowerLampEmergencyGreen.AddString(_T("OFF"));
	m_ctrlCmbTowerLampEmergencyGreen.AddString(_T("ON"));
	m_ctrlCmbTowerLampEmergencyGreen.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_GREEN == TRUE)
	{	m_ctrlCmbTowerLampEmergencyGreen.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_GREEN == TRUE)
	{	m_ctrlCmbTowerLampEmergencyGreen.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampEmergencyGreen.SetCurSel(0);	}

	m_ctrlCmbTowerLampEmergencyBuzzer.AddString(_T("OFF"));
	m_ctrlCmbTowerLampEmergencyBuzzer.AddString(_T("BUZZER_1"));
	m_ctrlCmbTowerLampEmergencyBuzzer.AddString(_T("BUZZER_2"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_1 == TRUE)
	{	m_ctrlCmbTowerLampEmergencyBuzzer.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_2 == TRUE)
	{	m_ctrlCmbTowerLampEmergencyBuzzer.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampEmergencyBuzzer.SetCurSel(0);	}

	//////////////////////////////////////////////////////////////////////////

	m_ctrlCmbTowerLampHomeRed.AddString(_T("OFF"));
	m_ctrlCmbTowerLampHomeRed.AddString(_T("ON"));
	m_ctrlCmbTowerLampHomeRed.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_RED == TRUE)
	{	m_ctrlCmbTowerLampHomeRed.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_RED == TRUE)
	{	m_ctrlCmbTowerLampHomeRed.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampHomeRed.SetCurSel(0);	}

	m_ctrlCmbTowerLampHomeYellow.AddString(_T("OFF"));
	m_ctrlCmbTowerLampHomeYellow.AddString(_T("ON"));
	m_ctrlCmbTowerLampHomeYellow.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_WHITE == TRUE)
	{	m_ctrlCmbTowerLampHomeYellow.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_WHITE == TRUE)
	{	m_ctrlCmbTowerLampHomeYellow.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampHomeYellow.SetCurSel(0);	}

	m_ctrlCmbTowerLampHomeGreen.AddString(_T("OFF"));
	m_ctrlCmbTowerLampHomeGreen.AddString(_T("ON"));
	m_ctrlCmbTowerLampHomeGreen.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_GREEN == TRUE)
	{	m_ctrlCmbTowerLampHomeGreen.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_GREEN == TRUE)
	{	m_ctrlCmbTowerLampHomeGreen.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampHomeGreen.SetCurSel(0);	}

	m_ctrlCmbTowerLampHomeBuzzer.AddString(_T("OFF"));
	m_ctrlCmbTowerLampHomeBuzzer.AddString(_T("BUZZER_1"));
	m_ctrlCmbTowerLampHomeBuzzer.AddString(_T("BUZZER_2"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_1 == TRUE)
	{	m_ctrlCmbTowerLampHomeBuzzer.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_2 == TRUE)
	{	m_ctrlCmbTowerLampHomeBuzzer.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampHomeBuzzer.SetCurSel(0);	}

	//////////////////////////////////////////////////////////////////////////

	m_ctrlCmbTowerLampErrorRed.AddString(_T("OFF"));
	m_ctrlCmbTowerLampErrorRed.AddString(_T("ON"));
	m_ctrlCmbTowerLampErrorRed.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_RED == TRUE)
	{	m_ctrlCmbTowerLampErrorRed.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_RED == TRUE)
	{	m_ctrlCmbTowerLampErrorRed.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampErrorRed.SetCurSel(0);	}

	m_ctrlCmbTowerLampErrorYellow.AddString(_T("OFF"));
	m_ctrlCmbTowerLampErrorYellow.AddString(_T("ON"));
	m_ctrlCmbTowerLampErrorYellow.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_WHITE == TRUE)
	{	m_ctrlCmbTowerLampErrorYellow.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_WHITE == TRUE)
	{	m_ctrlCmbTowerLampErrorYellow.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampErrorYellow.SetCurSel(0);	}

	m_ctrlCmbTowerLampErrorGreen.AddString(_T("OFF"));
	m_ctrlCmbTowerLampErrorGreen.AddString(_T("ON"));
	m_ctrlCmbTowerLampErrorGreen.AddString(_T("FLICKER"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_GREEN == TRUE)
	{	m_ctrlCmbTowerLampErrorGreen.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_GREEN == TRUE)
	{	m_ctrlCmbTowerLampErrorGreen.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampErrorGreen.SetCurSel(0);	}

	m_ctrlCmbTowerLampErrorBuzzer.AddString(_T("OFF"));
	m_ctrlCmbTowerLampErrorBuzzer.AddString(_T("BUZZER_1"));
	m_ctrlCmbTowerLampErrorBuzzer.AddString(_T("BUZZER_2"));
	if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_1 == TRUE)
	{	m_ctrlCmbTowerLampErrorBuzzer.SetCurSel(1);	}
	else if(g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_2 == TRUE)
	{	m_ctrlCmbTowerLampErrorBuzzer.SetCurSel(2);	}
	else
	{	m_ctrlCmbTowerLampErrorBuzzer.SetCurSel(0);	}

	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// 수정일자 201602017 // 수정자 : 유건길S // 수정내용 : TowerLamp 작동 Time 추가
	m_strBuzzerTime.Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.BUZZER_TIME);
	SetDlgItemText(IDC_EDIT_H_OPERATOR_CALL_TIME, m_strBuzzerTime);
	//////////////////////////////////////////////////////////////////////////

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_HandlerAlarmSetting::DestroyWindow()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	return CDialog::DestroyWindow();
}

//////////////////////////////////////////////////////////////////////////

void CDlg_HandlerAlarmSetting::OnBnClickedBtnHAlarmSettingInitialize()
{
	g_pDevice_Part->TowerLampControl(LAMP_INITIALIZE);	
}

void CDlg_HandlerAlarmSetting::OnBnClickedBtnHAlarmSettingRun()
{
	g_pDevice_Part->TowerLampControl(LAMP_RUN);
}

void CDlg_HandlerAlarmSetting::OnBnClickedBtnHAlarmSettingFinish()
{
	g_pDevice_Part->TowerLampControl(LAMP_FINISH);
}

void CDlg_HandlerAlarmSetting::OnBnClickedBtnHAlarmSettingStop()
{
	g_pDevice_Part->TowerLampControl(LAMP_STOP);
}

void CDlg_HandlerAlarmSetting::OnBnClickedBtnHAlarmSettingEmergency()
{
	g_pDevice_Part->TowerLampControl(LAMP_EMERGENCY);
}

void CDlg_HandlerAlarmSetting::OnBnClickedBtnHAlarmSettingHome()
{
	g_pDevice_Part->TowerLampControl(LAMP_HOME);
}

void CDlg_HandlerAlarmSetting::OnBnClickedBtnHAlarmSettingError()
{
	g_pDevice_Part->TowerLampControl(LAMP_ERROR);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingInitializeRed()
{
	int nCurSel = m_ctrlCmbTowerLampInitializeRed.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_RED = FALSE;

	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_RED = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_RED = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_RED = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingInitializeYellow()
{
	int nCurSel = m_ctrlCmbTowerLampInitializeYellow.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_WHITE = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_WHITE = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingInitializeGreen()
{
	int nCurSel = m_ctrlCmbTowerLampInitializeGreen.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_GREEN = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_GREEN = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingInitializeBuzzer()
{
	int nCurSel = m_ctrlCmbTowerLampInitializeBuzzer.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_2	= FALSE;
	}
	else if (nCurSel == 1)					// Buzzer 1 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_1 = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_2 = FALSE;
	}
	else if (nCurSel == 2)					// Buzzer 2 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_2 = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingRunRed()
{
	int nCurSel = m_ctrlCmbTowerLampRunRed.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_RED = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_RED = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_RED = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_RED = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingRunYellow()
{
	int nCurSel = m_ctrlCmbTowerLampRunYellow.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_WHITE = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_WHITE = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingRunGreen()
{
	int nCurSel = m_ctrlCmbTowerLampRunGreen.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_GREEN = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_GREEN = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingRunBuzzer()
{
	int nCurSel = m_ctrlCmbTowerLampRunBuzzer.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_2 = FALSE;
	}
	else if (nCurSel == 1)					// Buzzer 1 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_1 = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_2 = FALSE;
	}
	else if (nCurSel == 2)					// Buzzer 2 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_2 = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingFinishRed()
{
	int nCurSel = m_ctrlCmbTowerLampFinishRed.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_RED = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_RED = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_RED = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_RED = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingFinishYellow()
{
	int nCurSel = m_ctrlCmbTowerLampFinishYellow.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_WHITE = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_WHITE = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingFinishGreen()
{
	int nCurSel = m_ctrlCmbTowerLampFinishGreen.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_GREEN = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_GREEN = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingFinishBuzzer()
{
	int nCurSel = m_ctrlCmbTowerLampFinishBuzzer.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_2 = FALSE;
	}
	else if (nCurSel == 1)					// Buzzer 1 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_1 = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_2 = FALSE;
	}
	else if (nCurSel == 2)					// Buzzer 2 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_2 = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingStopRed()
{
	int nCurSel = m_ctrlCmbTowerLampStopRed.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_RED = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_RED = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_RED = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_RED = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingStopYellow()
{
	int nCurSel = m_ctrlCmbTowerLampStopYellow.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_WHITE = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_WHITE = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingStopGreen()
{
	int nCurSel = m_ctrlCmbTowerLampStopGreen.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_GREEN = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_GREEN = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingStopBuzzer()
{
	int nCurSel = m_ctrlCmbTowerLampStopBuzzer.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_2 = FALSE;
	}
	else if (nCurSel == 1)					// Buzzer 1 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_1 = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_2 = FALSE;
	}
	else if (nCurSel == 2)					// Buzzer 2 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_2 = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingEmergencyRed()
{
	int nCurSel = m_ctrlCmbTowerLampEmergencyRed.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_RED = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_RED = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_RED = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_RED = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingEmergencyYellow()
{
	int nCurSel = m_ctrlCmbTowerLampEmergencyYellow.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_WHITE = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_WHITE = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingEmergencyGreen()
{
	int nCurSel = m_ctrlCmbTowerLampEmergencyGreen.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_GREEN = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_GREEN = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingEmergencyBuzzer()
{
	int nCurSel = m_ctrlCmbTowerLampEmergencyBuzzer.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_2 = FALSE;
	}
	else if (nCurSel == 1)					// Buzzer 1 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_1 = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_2 = FALSE;
	}
	else if (nCurSel == 2)					// Buzzer 2 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_2 = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingHomeRed()
{
	int nCurSel = m_ctrlCmbTowerLampHomeRed.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_RED = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_RED = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_RED = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_RED = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingHomeYellow()
{
	int nCurSel = m_ctrlCmbTowerLampHomeYellow.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_WHITE = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_WHITE = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingHomeGreen()
{
	int nCurSel = m_ctrlCmbTowerLampHomeGreen.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_GREEN = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_GREEN = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingHomeBuzzer()
{
	int nCurSel = m_ctrlCmbTowerLampHomeBuzzer.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_2 = FALSE;
	}
	else if (nCurSel == 1)					// Buzzer 1 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_1 = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_2 = FALSE;
	}
	else if (nCurSel == 2)					// Buzzer 2 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_2 = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingErrorRed()
{
	int nCurSel = m_ctrlCmbTowerLampErrorRed.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_RED = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_RED = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_RED = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_RED = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_RED = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingErrorYellow()
{
	int nCurSel = m_ctrlCmbTowerLampErrorYellow.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_WHITE = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_WHITE = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_WHITE = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_WHITE = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingErrorGreen()
{
	int nCurSel = m_ctrlCmbTowerLampErrorGreen.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 1)					// On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_GREEN = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_GREEN = FALSE;
	}
	else if (nCurSel == 2)					// Flick On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_GREEN = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_GREEN = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnCbnSelchangeCmbHAlarmSettingErrorBuzzer()
{
	int nCurSel = m_ctrlCmbTowerLampErrorBuzzer.GetCurSel();

	if (nCurSel == 0)						// Off
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_2 = FALSE;
	}
	else if (nCurSel == 1)					// Buzzer 1 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_1 = TRUE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_2 = FALSE;
	}
	else if (nCurSel == 2)					// Buzzer 2 On
	{
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_1 = FALSE;
		g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_2 = TRUE;
	}

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

// 수정일자 201602017 // 수정자 : 유건길S // 수정내용 : TowerLamp 작동 Time 추가
void CDlg_HandlerAlarmSetting::OnEnUpdateEditHOperatorCallTime()
{
	GetDlgItemText(IDC_EDIT_H_OPERATOR_CALL_TIME, m_strBuzzerTime);
	g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.BUZZER_TIME = atoi(m_strBuzzerTime);

	m_bTeachChanged = TRUE;

	UpdateData(TRUE);
}

void CDlg_HandlerAlarmSetting::OnBnClickedOk()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	if(m_bTeachChanged == TRUE)
	{
		if (AfxMessageBox(_T("Data was changed.\n\n Save changed data ?"), MB_YESNO|MB_ICONQUESTION, NULL) == IDYES)
		{
			pDoc->m_TesterTeach.Device_Alarm_Mode = g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode;
			m_bTeachChanged = FALSE;

			//////////////////////////////////////////////////////////////////////////
			// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
			// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
			// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
			if( pDoc->SaveTeachData(HEAD_A, ALARM_MODE_FILE) == FALSE )	
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Alarm Mode File Save Error"));
				AfxMessageBox(_T("Alarm_Mode_Setting.INI file save error"));
				return;
			}
			//////////////////////////////////////////////////////////////////////////
		}
		else
		{
			m_bTeachChanged = FALSE;
		}
	}
	g_pDevice_Part->TowerLampControl(LAMP_ALL_OFF);
	OnOK();
}