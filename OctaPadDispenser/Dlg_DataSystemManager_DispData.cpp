// Dlg_DataSystemManager_DispData.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_DataSystemManager_DispData.h"

#include "Control_ETC/3DBtnEnh/BtnEnh.h"
#include "Dlg_TenKey.h"

// #include "MainFrm.h"
// #include "OctaPadDispenserDoc.h"
// #include "OctaPadDispenserView.h"

// CDlg_DataSystemManager_DispData 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_DataSystemManager_DispData, CDialog)

CDlg_DataSystemManager_DispData::CDlg_DataSystemManager_DispData(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_DataSystemManager_DispData::IDD, pParent)
{

}

CDlg_DataSystemManager_DispData::~CDlg_DataSystemManager_DispData()
{
}

void CDlg_DataSystemManager_DispData::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_DataSystemManager_DispData, CDialog)
END_MESSAGE_MAP()


// CDlg_DataSystemManager_DispData 메시지 처리기입니다.

BOOL CDlg_DataSystemManager_DispData::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_DataSystemManager_DispData::OnInitDialog()
{
	CDialog::OnInitDialog();

	CString strTemp = _T("");

	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_1] == TRUE)
	{	SetDlgItemText(IDC_ELBL_DISP_DATA_HEAD_USE_1, _T("Use"));	}
	else
	{	SetDlgItemText(IDC_ELBL_DISP_DATA_HEAD_USE_1, _T("Not Use"));	}
	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_2] == TRUE)
	{	SetDlgItemText(IDC_ELBL_DISP_DATA_HEAD_USE_2, _T("Use"));	}
	else
	{	SetDlgItemText(IDC_ELBL_DISP_DATA_HEAD_USE_2, _T("Not Use"));	}
	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_3] == TRUE)
	{	SetDlgItemText(IDC_ELBL_DISP_DATA_HEAD_USE_3, _T("Use"));	}
	else
	{	SetDlgItemText(IDC_ELBL_DISP_DATA_HEAD_USE_3, _T("Not Use"));	}
	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_4] == TRUE)
	{	SetDlgItemText(IDC_ELBL_DISP_DATA_HEAD_USE_4, _T("Use"));	}
	else
	{	SetDlgItemText(IDC_ELBL_DISP_DATA_HEAD_USE_4, _T("Not Use"));	}

	strTemp.Format("%d", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_1]);
	SetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS1,strTemp);
	strTemp.Format("%d", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_2]);
	SetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS2,strTemp);
	strTemp.Format("%d", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_3]);
	SetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS3,strTemp);
	strTemp.Format("%d", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_4]);
	SetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS4,strTemp);

	//220608 smkang
	strTemp.Format("%.1f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_1]);
	SetDlgItemText(IDC_ELBL_DISP_DATA_LOW_VAC1,strTemp);
	strTemp.Format("%.1f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_2]);
	SetDlgItemText(IDC_ELBL_DISP_DATA_LOW_VAC2,strTemp);
	strTemp.Format("%.1f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_3]);
	SetDlgItemText(IDC_ELBL_DISP_DATA_LOW_VAC3,strTemp);
	strTemp.Format("%.1f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_4]);
	SetDlgItemText(IDC_ELBL_DISP_DATA_LOW_VAC4,strTemp);

	//220609 smkang
	strTemp.Format("%.1f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_1]);
	SetDlgItemText(IDC_ELBL_DISP_DATA_SUCK_BACK1,strTemp);
	strTemp.Format("%.1f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_2]);
	SetDlgItemText(IDC_ELBL_DISP_DATA_SUCK_BACK2,strTemp);
	strTemp.Format("%.1f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_3]);
	SetDlgItemText(IDC_ELBL_DISP_DATA_SUCK_BACK3,strTemp);
	strTemp.Format("%.1f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_4]);
	SetDlgItemText(IDC_ELBL_DISP_DATA_SUCK_BACK4,strTemp);

	strTemp.Format("%d", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo);
 	SetDlgItemText(IDC_ELBL_DISP_DATA_PATTERN_NO, strTemp);

	// 한번 작업 할 때 생산되는 모듈 갯수 //한꺼번에 2개 이상의 모듈을 생산할 때 사용
	strTemp.Format("%d", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nModuleCountForOneWork);
 	SetDlgItemText(IDC_ELBL_DISP_DATA_MODULE_COUNT_FOR_ONE, strTemp);

	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
	{	SetDlgItemText(IDC_ELBL_DISP_DATA_PATTERN_TYPE, _T("Point"));	}
	else
	{	SetDlgItemText(IDC_ELBL_DISP_DATA_PATTERN_TYPE, _T("Line"));	}

	strTemp.Format("%.2f", g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount);
	SetDlgItemText(IDC_ELBL_DISP_DATA_SYRINGE_AMOUNT, strTemp);

	strTemp.Format("%.1f", g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Warning_Amount);
	SetDlgItemText(IDC_ELBL_DISP_DATA_SYRINGE_WARNING_AMOUNT, strTemp);

	strTemp.Format("%d", g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_LifeTime);
	SetDlgItemText(IDC_ELBL_DISP_DATA_SYRINGE_LIMIT_TIME, strTemp);

	strTemp.Format("%d", g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_WariningTime);
	SetDlgItemText(IDC_ELBL_DISP_DATA_SYRINGE_WARNING_TIME, strTemp);

	if(g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].bEnableWarningAmount == TRUE)
	{
		SetDlgItemText(IDC_ELBL_DISP_ENABLE_SYRINGE_WARNING_AMOUNT, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_ENABLE_SYRINGE_WARNING_AMOUNT))->SetBackColor(WHITE);
	}
	else
	{
		SetDlgItemText(IDC_ELBL_DISP_ENABLE_SYRINGE_WARNING_AMOUNT, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_ENABLE_SYRINGE_WARNING_AMOUNT))->SetBackColor(ORANGERED);
	}

	//220608 smkang Dipping Offset
	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nDipping_Offset_Col);
	SetDlgItemText(IDC_ELBL_DISP_DATA_DIPPING_OFFSET_COL, strTemp);

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nDipping_Offset_Interval);
	SetDlgItemText(IDC_ELBL_DISP_DATA_DIPPING_OFFSET_INTERVAL, strTemp);

	//Manual Purge Time//
	strTemp.Format("%.1f", g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Dummy_Disp_Time);
	SetDlgItemText(IDC_ELBL_DISP_DATA_MANUAL_PURGE_TIME, strTemp);

	//Dispensing VAC //
	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bDispensingVac == TRUE)
	{	
		SetDlgItemText(IDC_ELBL_DISP_DATA_DISPENSING_VAC_ENABLE, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_DISPENSING_VAC_ENABLE))->SetBackColor(WHITE);
	}
	else
	{	
		SetDlgItemText(IDC_ELBL_DISP_DATA_DISPENSING_VAC_ENABLE, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_DISPENSING_VAC_ENABLE))->SetBackColor(ORANGERED);
	}


	//Auto Start Purge
	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bAirPurgeEnable == TRUE)
	{	
		SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_ENABLE, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_ENABLE))->SetBackColor(WHITE);
	}
	else
	{	
		SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_ENABLE, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_ENABLE))->SetBackColor(ORANGERED);
	}

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nAirPurgeCycleCount);
	SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_CYCLE, strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dAirPurgeTime);
	SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_TIME, strTemp);

	//////////////////////////////////////////////////////////////////////////
	//Niddle Clean
	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bNiddleCleanEnable == TRUE)
	{
		SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_ENABLE, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_ENABLE))->SetBackColor(WHITE);
	}
	else
	{
		SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_ENABLE, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_ENABLE))->SetBackColor(ORANGERED);
	}

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nNiddleCleanCycleCount);
	SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_CYCLE, strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dNiddleCleanShiftDist);
	SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_SHIFT_DIST, strTemp);

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nNiddleCleanShiftCount);
	SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_SHIFT_COUNT	, strTemp);


	//////////////////////////////////////////////////////////////////////////
	//Idle Purge
	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bEnableIdlePurge == TRUE)
	{	
		SetDlgItemText(IDC_ELBL_DISP_DATA_ENABLE_IDLE_PURGE, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_IDLE_PURGE))->SetBackColor(WHITE);
	}
	else
	{	
		SetDlgItemText(IDC_ELBL_DISP_DATA_ENABLE_IDLE_PURGE, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_IDLE_PURGE))->SetBackColor(ORANGERED);
	}

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nIdlePurgeCount);
	SetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_COUNT, strTemp);

	strTemp.Format(_T("%.0f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dIdlePurgeCycleTime);
	SetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_CYCLE_TIME, strTemp);

	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bEnableVacAirCheck == TRUE)
	{	
		SetDlgItemText(IDC_ELBL_DISP_DATA_ENABLE_VAC_AIR_CHECK, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_VAC_AIR_CHECK))->SetBackColor(WHITE);
	}
	else
	{	
		SetDlgItemText(IDC_ELBL_DISP_DATA_ENABLE_VAC_AIR_CHECK, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_VAC_AIR_CHECK))->SetBackColor(ORANGERED);
	}


// 	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bDummyDispIdle == TRUE)
// 	{	
// 		SetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_ENABLE, _T("Enable"));
// 		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_ENABLE))->SetBackColor(WHITE);
// 	}
// 	else
// 	{	
// 		SetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_ENABLE, _T("Disable"));
// 		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_ENABLE))->SetBackColor(ORANGERED);
// 	}
// 
// 	strTemp.Format(_T("%.0f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDummyDispWaitTime_Idle);
// 	SetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_IDLE_TIME, strTemp);
// 
// 	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDummyDispTime_Idle);
// 	SetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_TIME, strTemp);

	//////////////////////////////////////////////////////////////////////////

	//221003 smkang
// 	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bLaserMeasurementDirection == TRUE)
// 	{	
// 		SetDlgItemText(IDC_ELBL_DISP_DATA_LASER_MEASURE_DIRECTION, _T("Reverse"));
// 	}
// 	else
// 	{	
// 		SetDlgItemText(IDC_ELBL_DISP_DATA_LASER_MEASURE_DIRECTION, _T("Forward"));
// 	}

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMoldSpecTarget);
	SetDlgItemText(IDC_ELBL_DISP_DATA_MOLDING_SPEC_TARGET, strTemp);
	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMoldSpecGap);
	SetDlgItemText(IDC_ELBL_DISP_DATA_MOLDING_SPEC_GAP, strTemp);
	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMoldSpecTime);
	SetDlgItemText(IDC_ELBL_DISP_DATA_MOLDING_SPEC_TIME, strTemp);

	strTemp.Format(_T("%.2f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dNiddlePitchDistance);
	SetDlgItemText(IDC_ELBL_DISP_DATA_NZL_PITCH_DIST, strTemp);

	ButtonActivation();


// 	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bDummyDispIdle == TRUE)
// 	{	((CButton*)GetDlgItem(IDC_CHECK_DUMMY_DISP_IDLE))->SetCheck(TRUE);	}
// 	else
// 	{	((CButton*)GetDlgItem(IDC_CHECK_DUMMY_DISP_IDLE))->SetCheck(FALSE);	}
// 
// 	strTemp.Format(_T("%.0f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDummyDispWaitTime_Idle);
// 	SetDlgItemText(IDC_EDIT_IDLE_TIME, strTemp);
// 
// 	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDummyDispTime_Idle);
// 	SetDlgItemText(IDC_EDIT_IDLE_DUMMY_TIME, strTemp);

// 	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bDummyDispBeforeStart == TRUE)
// 	{	((CButton*)GetDlgItem(IDC_CHECK_DUMMY_DISP_BF_START))->SetCheck(TRUE);	}
// 	else
// 	{	((CButton*)GetDlgItem(IDC_CHECK_DUMMY_DISP_BF_START))->SetCheck(FALSE);	}
// 
// 	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDummyDispTime_BeforeStart);
// 	SetDlgItemText(IDC_EDIT_IDLE_DUMMY_TIME_BF_START, strTemp);





	//by shin//2017.11.16//niddle depth recipe
	//	strTemp.Format(_T("%.3f"), (-1)*g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dNiddleDepth_Z);
	g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dNiddleDepth_Z = 0.0;
	//strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dNiddleDepth_Z);
	//SetDlgItemText(IDC_EDIT_NOZZLE_DEPTH, strTemp);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BEGIN_EVENTSINK_MAP(CDlg_DataSystemManager_DispData, CDialog)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_HEAD_USE_1, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickHeadUse, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_HEAD_USE_2, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickHeadUse, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_HEAD_USE_3, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickHeadUse, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_HEAD_USE_4, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickHeadUse, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_DISP_PRESS1, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickDispPress, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_DISP_PRESS2, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickDispPress, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_DISP_PRESS3, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickDispPress, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_DISP_PRESS4, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickDispPress, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_PATTERN_NO, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickDispInfo, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_PATTERN_TYPE, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickDispInfo, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_SYRINGE_AMOUNT, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickSyringeAmount, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_SYRINGE_WARNING_AMOUNT, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickSyringeAmount, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_SYRINGE_LIMIT_TIME, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickSyringeAmount, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_SYRINGE_WARNING_TIME, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickSyringeAmount, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_MANUAL_PURGE_TIME, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataManualPurgeTime, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_AUTO_START_PURGE_ENABLE, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartPurgeEnable, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_AUTO_START_PURGE_TIME, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartPurgeTime, VTS_NONE)

	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_ENABLE, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartNiddleCleanEnable, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_CYCLE, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartNiddleCleanCycle, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_SHIFT_DIST, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartNiddleCleanShiftDist, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_SHIFT_COUNT, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartNiddleCleanShiftCnt, VTS_NONE)


	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_ENABLE_IDLE_PURGE, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataEnableIdlePurge, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_IDLE_PURGE_COUNT, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataIdlePurgeCount, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_IDLE_PURGE_CYCLE_TIME, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataIdlePurgeCycleTime, VTS_NONE)

	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_ENABLE_VAC_AIR_CHECK, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataEnableVacAirCheck, VTS_NONE)

// 	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_IDLE_PURGE_ENABLE, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataIdlePurgeEnable, VTS_NONE)
// 	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_IDLE_PURGE_IDLE_TIME, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataIdlePurgeIdleTime, VTS_NONE)
// 	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_IDLE_PURGE_TIME, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataIdlePurgeTime, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_MODULE_COUNT_FOR_ONE, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickDispInfo, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_AUTO_START_PURGE_CYCLE, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartPurgeCycle, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_DIPPING_OFFSET_COL, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataDippingOffsetCol, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_DIPPING_OFFSET_INTERVAL, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataDippingOffsetInterval, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_LOW_VAC1, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataLowVac1, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_LOW_VAC2, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataLowVac2, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_LOW_VAC3, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataLowVac3, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_LOW_VAC4, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataLowVac4, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_SUCK_BACK1, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataSuckBack1, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_SUCK_BACK2, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataSuckBack2, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_SUCK_BACK3, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataSuckBack3, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_SUCK_BACK4, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataSuckBack4, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_DISPENSING_VAC_ENABLE, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataDispensingVacEnable, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_NZL_PITCH_DIST, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataNiddlePitch, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_ENABLE_SYRINGE_WARNING_AMOUNT, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispWarningAmountEnable, VTS_NONE)

	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_MOLDING_SPEC_TARGET, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataMoldSpec, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_MOLDING_SPEC_GAP, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataMoldSpec, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_DispData, IDC_ELBL_DISP_DATA_MOLDING_SPEC_TIME, DISPID_CLICK, CDlg_DataSystemManager_DispData::ClickElblDispDataMoldSpec, VTS_NONE)
END_EVENTSINK_MAP()

void CDlg_DataSystemManager_DispData::ClickHeadUse()
{
	CString strTemp = _T("");

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_ELBL_DISP_DATA_HEAD_USE_1:	
		{	
			GetDlgItemText(IDC_ELBL_DISP_DATA_HEAD_USE_1, strTemp);
			if(strTemp == _T("Use"))
			{
				GetDlgItem(IDC_ELBL_DISP_DATA_HEAD_USE_1)->SetWindowText(_T("Not Use"));
				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is disabled by User"));
			}
			else
			{
				GetDlgItem(IDC_ELBL_DISP_DATA_HEAD_USE_1)->SetWindowText(_T("Use"));
				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is Enabled by User"));
			}
		}	
		break;

	case IDC_ELBL_DISP_DATA_HEAD_USE_2:	
		{	
			GetDlgItemText(IDC_ELBL_DISP_DATA_HEAD_USE_2, strTemp);
			if(strTemp == _T("Use"))
			{
				GetDlgItem(IDC_ELBL_DISP_DATA_HEAD_USE_2)->SetWindowText(_T("Not Use"));
				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 2 is disabled by User"));
			}
			else
			{
				GetDlgItem(IDC_ELBL_DISP_DATA_HEAD_USE_2)->SetWindowText(_T("Use"));
				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 2 is Enabled by User"));
			}
		}	
		break;

	case IDC_ELBL_DISP_DATA_HEAD_USE_3:	
		{	
			GetDlgItemText(IDC_ELBL_DISP_DATA_HEAD_USE_3, strTemp);
			if(strTemp == _T("Use"))
			{
				GetDlgItem(IDC_ELBL_DISP_DATA_HEAD_USE_3)->SetWindowText(_T("Not Use"));
				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 3 is disabled by User"));
			}
			else
			{
				GetDlgItem(IDC_ELBL_DISP_DATA_HEAD_USE_3)->SetWindowText(_T("Use"));
				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 3 is Enabled by User"));
			}
		}	
		break;

	case IDC_ELBL_DISP_DATA_HEAD_USE_4:	
		{	
			GetDlgItemText(IDC_ELBL_DISP_DATA_HEAD_USE_4, strTemp);
			if(strTemp == _T("Use"))
			{
				GetDlgItem(IDC_ELBL_DISP_DATA_HEAD_USE_4)->SetWindowText(_T("Not Use"));
				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 4 is disabled by User"));
			}
			else
			{
				GetDlgItem(IDC_ELBL_DISP_DATA_HEAD_USE_4)->SetWindowText(_T("Use"));
				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 4 is Enabled by User"));
			}
		}	
		break;

	default:
		return;
	}
}

void CDlg_DataSystemManager_DispData::ClickDispPress()
{
	//CString strTemp = _T("");

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_ELBL_DISP_DATA_DISP_PRESS1:	
		{	
			CDlg_TenKey m_Dlg_TenKey;
			GetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS1, m_Dlg_TenKey.m_strOldData); // _T("");
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				//if(atoi(m_Dlg_TenKey.m_strNewData) < 200)
				//{	SetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS1, _T("200"));	}
				//else
				{	SetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS1, m_Dlg_TenKey.m_strNewData);	}
			}
		}	
		break;

	case IDC_ELBL_DISP_DATA_DISP_PRESS2:	
		{	
			CDlg_TenKey m_Dlg_TenKey;
			GetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS2, m_Dlg_TenKey.m_strOldData); // _T("");
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				//if(atoi(m_Dlg_TenKey.m_strNewData) < 200)
				//{	SetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS2, _T("200"));	}
				//else
				{	SetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS2, m_Dlg_TenKey.m_strNewData);	}
			}
		}	
		break;

	case IDC_ELBL_DISP_DATA_DISP_PRESS3:	
		{	
			CDlg_TenKey m_Dlg_TenKey;
			GetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS3, m_Dlg_TenKey.m_strOldData); // _T("");
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				//if(atoi(m_Dlg_TenKey.m_strNewData) < 200)
				//{	SetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS3, _T("200"));	}
				//else
				{	SetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS3, m_Dlg_TenKey.m_strNewData);	}
			}
		}	
		break;

	case IDC_ELBL_DISP_DATA_DISP_PRESS4:	
		{	
			CDlg_TenKey m_Dlg_TenKey;
			GetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS4, m_Dlg_TenKey.m_strOldData); // _T("");
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				//if(atoi(m_Dlg_TenKey.m_strNewData) < 200)
				//{	SetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS4, _T("200"));	}
				//else
				{	SetDlgItemText(IDC_ELBL_DISP_DATA_DISP_PRESS4, m_Dlg_TenKey.m_strNewData);	}
			}
		}	
		break;

	default:
		return;
	}
}

void CDlg_DataSystemManager_DispData::ClickDispInfo()
{
	CString strTemp = _T("");

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_ELBL_DISP_DATA_PATTERN_NO:	
		{	
			CDlg_TenKey m_Dlg_TenKey;
			GetDlgItemText(IDC_ELBL_DISP_DATA_PATTERN_NO, m_Dlg_TenKey.m_strOldData);
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				SetDlgItemText(IDC_ELBL_DISP_DATA_PATTERN_NO, m_Dlg_TenKey.m_strNewData);
			}
		}	
		break;

	case IDC_ELBL_DISP_DATA_MODULE_COUNT_FOR_ONE:	
		{	
			CDlg_TenKey m_Dlg_TenKey;
			GetDlgItemText(IDC_ELBL_DISP_DATA_MODULE_COUNT_FOR_ONE, m_Dlg_TenKey.m_strOldData);
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				if(atoi(m_Dlg_TenKey.m_strNewData) > 0)
				{
					SetDlgItemText(IDC_ELBL_DISP_DATA_MODULE_COUNT_FOR_ONE, m_Dlg_TenKey.m_strNewData);
				}
			}
		}	
		break;

	case IDC_ELBL_DISP_DATA_PATTERN_TYPE:	
		{	
// 			GetDlgItemText(IDC_ELBL_DISP_DATA_PATTERN_TYPE, strTemp);
// 			if(strTemp == _T("Point")) 
// 			{
// 				SetDlgItemText(IDC_ELBL_DISP_DATA_PATTERN_TYPE, _T("Line"));
// 			}
// 			else
// 			{
// 				SetDlgItemText(IDC_ELBL_DISP_DATA_PATTERN_TYPE, _T("Point"));
// 			}
		}	
		break;

	default:
		return;
	}
}

void CDlg_DataSystemManager_DispData::ClickSyringeAmount()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataManualPurgeTime()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_MANUAL_PURGE_TIME, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_DISP_DATA_MANUAL_PURGE_TIME, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartPurgeEnable()
{
	CString strTemp = _T("");

	GetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_ENABLE, strTemp);
	if(strTemp == _T("Enable"))
	{
		GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_ENABLE)->SetWindowText(_T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_ENABLE))->SetBackColor(ORANGERED);
		//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is disabled by User"));
	}
	else
	{
		GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_ENABLE)->SetWindowText(_T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_ENABLE))->SetBackColor(WHITE);
		//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is Enabled by User"));
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartPurgeTime()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_TIME, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_TIME, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartNiddleCleanEnable()
{
	CString strTemp = _T("");

	GetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_ENABLE, strTemp);
	if(strTemp == _T("Enable"))
	{
		GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_ENABLE)->SetWindowText(_T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_ENABLE))->SetBackColor(ORANGERED);
		//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is disabled by User"));
	}
	else
	{
		GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_ENABLE)->SetWindowText(_T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_ENABLE))->SetBackColor(WHITE);
		//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is Enabled by User"));
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartNiddleCleanCycle()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_CYCLE, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_CYCLE, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartNiddleCleanShiftDist()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_SHIFT_DIST, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_SHIFT_DIST, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartNiddleCleanShiftCnt()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_SHIFT_COUNT, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_SHIFT_COUNT, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataEnableIdlePurge()
{
	CString strTemp = _T("");

	GetDlgItemText(IDC_ELBL_DISP_DATA_ENABLE_IDLE_PURGE, strTemp);
	if(strTemp == _T("Enable"))
	{
		GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_IDLE_PURGE)->SetWindowText(_T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_IDLE_PURGE))->SetBackColor(ORANGERED);
	}
	else
	{
		GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_IDLE_PURGE)->SetWindowText(_T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_IDLE_PURGE))->SetBackColor(WHITE);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataIdlePurgeCount()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_COUNT, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_COUNT, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataIdlePurgeCycleTime()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_CYCLE_TIME, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_CYCLE_TIME, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataEnableVacAirCheck()
{
	CString strTemp = _T("");

	GetDlgItemText(IDC_ELBL_DISP_DATA_ENABLE_VAC_AIR_CHECK, strTemp);
	if(strTemp == _T("Enable"))
	{
		GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_VAC_AIR_CHECK)->SetWindowText(_T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_VAC_AIR_CHECK))->SetBackColor(ORANGERED);
	}
	else
	{
		GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_VAC_AIR_CHECK)->SetWindowText(_T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_VAC_AIR_CHECK))->SetBackColor(WHITE);
	}
}

// void CDlg_DataSystemManager_DispData::ClickElblDispDataIdlePurgeEnable()
// {
// 	CString strTemp = _T("");
// 
// 	GetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_ENABLE, strTemp);
// 	if(strTemp == _T("Enable"))
// 	{
// 		GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_ENABLE)->SetWindowText(_T("Disable"));
// 		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_ENABLE))->SetBackColor(ORANGERED);
// 		//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is disabled by User"));
// 	}
// 	else
// 	{
// 		GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_ENABLE)->SetWindowText(_T("Enable"));
// 		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_ENABLE))->SetBackColor(WHITE);
// 		//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is Enabled by User"));
// 	}
// }
// 
// void CDlg_DataSystemManager_DispData::ClickElblDispDataIdlePurgeIdleTime()
// {
// 	CDlg_TenKey m_Dlg_TenKey;
// 	GetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_IDLE_TIME, m_Dlg_TenKey.m_strOldData);
// 	if(m_Dlg_TenKey.DoModal() == IDOK) 
// 	{
// 		SetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_IDLE_TIME, m_Dlg_TenKey.m_strNewData);
// 	}
// }
// 
// void CDlg_DataSystemManager_DispData::ClickElblDispDataIdlePurgeTime()
// {
// 	CDlg_TenKey m_Dlg_TenKey;
// 	GetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_TIME, m_Dlg_TenKey.m_strOldData);
// 	if(m_Dlg_TenKey.DoModal() == IDOK) 
// 	{
// 		SetDlgItemText(IDC_ELBL_DISP_DATA_IDLE_PURGE_TIME, m_Dlg_TenKey.m_strNewData);
// 	}
// 	/*
// 	//Manual Purge
// 	Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_MANUAL_PURGE_TIME)->GetWindowText(str);
// 	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Dummy_Disp_Time = atof(str);
// 
// 	//Auto Start Purge
// 	Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_ENABLE)->GetWindowText(str);
// 	if( str == _T("Enable") )
// 	{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispBeforeStart = TRUE;		} 
// 	else
// 	{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispBeforeStart = FALSE;		} 
// 
// 	Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_TIME)->GetWindowText(str);
// 	pDoc->m_TesterRecipe.Recipe_Information.dDummyDispTime_BeforeStart = atof(str);
// 
// 	//IDLE Purge
// 	Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_ENABLE)->GetWindowText(str);
// 	if( str == _T("Enable") )
// 	{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispIdle = TRUE;		} 
// 	else
// 	{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispIdle = FALSE;		} 
// 
// 	Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_IDLE_TIME)->GetWindowText(str);
// 	pDoc->m_TesterRecipe.Recipe_Information.dDummyDispWaitTime_Idle = atof(str);
// 
// 	Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_TIME)->GetWindowText(str);
// 	pDoc->m_TesterRecipe.Recipe_Information.dDummyDispTime_Idle = atof(str);
// 	*/
// }

//smkang 220601
void CDlg_DataSystemManager_DispData::ClickElblDispDataAutoStartPurgeCycle()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_CYCLE, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_CYCLE, m_Dlg_TenKey.m_strNewData);
	}
}

//220608 smkang Dipping Offset 추가
void CDlg_DataSystemManager_DispData::ClickElblDispDataDippingOffsetCol()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_DIPPING_OFFSET_COL, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_DISP_DATA_DIPPING_OFFSET_COL, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataDippingOffsetInterval()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_DIPPING_OFFSET_INTERVAL, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_DISP_DATA_DIPPING_OFFSET_INTERVAL, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataLowVac1()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_LOW_VAC1, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		double dNewData = atof(m_Dlg_TenKey.m_strNewData);
		
		if(dNewData > 0.0)
			m_Dlg_TenKey.m_strNewData = '-'+m_Dlg_TenKey.m_strNewData;
		SetDlgItemText(IDC_ELBL_DISP_DATA_LOW_VAC1, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataLowVac2()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_LOW_VAC2, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		double dNewData = atof(m_Dlg_TenKey.m_strNewData);
		
		if(dNewData > 0.0)
			m_Dlg_TenKey.m_strNewData = '-'+m_Dlg_TenKey.m_strNewData;
		SetDlgItemText(IDC_ELBL_DISP_DATA_LOW_VAC2, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataLowVac3()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_LOW_VAC3, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		double dNewData = atof(m_Dlg_TenKey.m_strNewData);
		
		if(dNewData > 0.0)
			m_Dlg_TenKey.m_strNewData = '-'+m_Dlg_TenKey.m_strNewData;
		SetDlgItemText(IDC_ELBL_DISP_DATA_LOW_VAC3, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataLowVac4()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_LOW_VAC4, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		double dNewData = atof(m_Dlg_TenKey.m_strNewData);
		
		if(dNewData > 0.0)
			m_Dlg_TenKey.m_strNewData = '-'+m_Dlg_TenKey.m_strNewData;
		SetDlgItemText(IDC_ELBL_DISP_DATA_LOW_VAC4, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataSuckBack1()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_SUCK_BACK1, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		double dNewData = atof(m_Dlg_TenKey.m_strNewData);
		
		if(dNewData > 0.0)
			m_Dlg_TenKey.m_strNewData = '-'+m_Dlg_TenKey.m_strNewData;

		SetDlgItemText(IDC_ELBL_DISP_DATA_SUCK_BACK1, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataSuckBack2()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_SUCK_BACK2, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		double dNewData = atof(m_Dlg_TenKey.m_strNewData);
		
		if(dNewData > 0.0)
			m_Dlg_TenKey.m_strNewData = '-'+m_Dlg_TenKey.m_strNewData;
		SetDlgItemText(IDC_ELBL_DISP_DATA_SUCK_BACK2, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataSuckBack3()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_SUCK_BACK3, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		double dNewData = atof(m_Dlg_TenKey.m_strNewData);
		
		if(dNewData > 0.0)
			m_Dlg_TenKey.m_strNewData = '-'+m_Dlg_TenKey.m_strNewData;
		SetDlgItemText(IDC_ELBL_DISP_DATA_SUCK_BACK3, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataSuckBack4()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_SUCK_BACK4, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		double dNewData = atof(m_Dlg_TenKey.m_strNewData);
		
		if(dNewData > 0.0)
			m_Dlg_TenKey.m_strNewData = '-'+m_Dlg_TenKey.m_strNewData;
		SetDlgItemText(IDC_ELBL_DISP_DATA_SUCK_BACK4, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispDataDispensingVacEnable()
{
	CString strTemp = _T("");

	GetDlgItemText(IDC_ELBL_DISP_DATA_DISPENSING_VAC_ENABLE, strTemp);
	if(strTemp == _T("Enable"))
	{
		GetDlgItem(IDC_ELBL_DISP_DATA_DISPENSING_VAC_ENABLE)->SetWindowText(_T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_DISPENSING_VAC_ENABLE))->SetBackColor(ORANGERED);
		//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is disabled by User"));
	}
	else
	{
		GetDlgItem(IDC_ELBL_DISP_DATA_DISPENSING_VAC_ENABLE)->SetWindowText(_T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_ELBL_DISP_DATA_DISPENSING_VAC_ENABLE))->SetBackColor(WHITE);
		//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is Enabled by User"));
	}
}

void CDlg_DataSystemManager_DispData::ClickElblDispWarningAmountEnable()
{
	CString strTemp = _T("");
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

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

void CDlg_DataSystemManager_DispData::ClickElblDispDataMoldSpec()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	CString strTemp = _T("");

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(nIDEvent, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_DataSystemManager_DispData::ButtonActivation()
{

	if(!g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bDispensingVac)
	{
		GetDlgItem(IDC_EBTN_DISP_DATA_HEAD_SUCK_BACK)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_EBTN_DISP_DATA_LOW_VAC)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_LOW_VAC1)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_LOW_VAC2)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_LOW_VAC3)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_LOW_VAC4)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_SUCK_BACK1)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_SUCK_BACK2)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_SUCK_BACK3)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_SUCK_BACK4)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);

		g_pDevice_Dio->Dio_OutBitWrite(OUT_TOPCON_VAC_SOL, FALSE);
	}
	else
	{
		GetDlgItem(IDC_EBTN_DISP_DATA_HEAD_SUCK_BACK)->SetWindowPos(NULL, 165,152,84,52, SWP_NOMOVE |SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_EBTN_DISP_DATA_LOW_VAC)->SetWindowPos(NULL, 213,152,84,52, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_LOW_VAC1)->SetWindowPos(NULL, 213,176,84,52, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_LOW_VAC2)->SetWindowPos(NULL, 213,201,84,52, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_LOW_VAC3)->SetWindowPos(NULL, 213,226,84,52, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_LOW_VAC4)->SetWindowPos(NULL, 213,251,84,52, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_SUCK_BACK1)->SetWindowPos(NULL, 165,176,84,52, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_SUCK_BACK2)->SetWindowPos(NULL,165,201,84,52, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_SUCK_BACK3)->SetWindowPos(NULL, 165,226,84,52, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);
		GetDlgItem(IDC_ELBL_DISP_DATA_SUCK_BACK4)->SetWindowPos(NULL, 165,251,84,52, SWP_NOMOVE | SWP_SHOWWINDOW | SWP_NOZORDER);

		g_pDevice_Dio->Dio_OutBitWrite(OUT_TOPCON_VAC_SOL, TRUE);
	}
}

// void CDlg_DataSystemManager_DispData::ClickElblDispDataLaserMeasureDirection()
// {
// 	CString strTemp = _T("");
// 
// 	GetDlgItemText(IDC_ELBL_DISP_DATA_LASER_MEASURE_DIRECTION, strTemp);
// 	if(strTemp == _T("Forward"))
// 	{
// 		GetDlgItem(IDC_ELBL_DISP_DATA_LASER_MEASURE_DIRECTION)->SetWindowText(_T("Reverse"));
// 	}
// 	else
// 	{
// 		GetDlgItem(IDC_ELBL_DISP_DATA_LASER_MEASURE_DIRECTION)->SetWindowText(_T("Forward"));
// 	}
// }

void CDlg_DataSystemManager_DispData::ClickElblDispDataNiddlePitch()
{
	CString strTemp = _T("");

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_DISP_DATA_NZL_PITCH_DIST, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_DISP_DATA_NZL_PITCH_DIST, m_Dlg_TenKey.m_strNewData);
	}
}

