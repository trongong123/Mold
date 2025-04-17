#include "stdafx.h"
//Thread Process function define

//user define

//lock define
//CCriticalSection g_ctritcal;
//CCriticalSection critical_Changing_teach_data;
//
//CWnd *pParent;
//
////
THREADDATA ThreadData[Thread_Last];
//END: Thread Data

//START: Thread Process
//CProcessLoad		prcLoad;
CProcessMain		prcMain;
//CProcessTest		prcTest;
//CProcessExternal	prcExternal;
//CProcessHome		prcHome;
//
//int g_nPrcStatus = 0; // 변경 #define Step_All	JOB_STEP_TEMP = Step_Load = Step_Test = Step_Manu
//
//// 수정일자 20120318 // 수정자 : 김성곤 // 수정내용 : Log Cotrol추가
//CDevice_LogCtrl		*g_pDevice_LogCtrl	= (CDevice_LogCtrl *)new CDevice_LogCtrl;
//CDevice_UserData	*g_pDevice_UserData = (CDevice_UserData *)new CDevice_UserData;
//CDevice_Part		*g_pDevice_Part		= (CDevice_Part *)new CDevice_Part;
//
//CDevice_Motion		*g_pDevice_Motion;
//CDevice_DIO			*g_pDevice_Dio		= (CDevice_DIO *)new CDevice_DIO;
//
//// CDevice_Comm		* g_pCommImage = (CDevice_Comm *)new CDevice_Comm;
//// CDevice_Comm		* g_pCommDC = (CDevice_Comm *)new CDevice_Comm;
//CDevice_Comm		* g_pCommLaser = (CDevice_Comm *)new CDevice_Comm;
//
//// 수정일자 20120524 // 수정자 : 김성곤 // 수정내용 : FOCUS DLG 제거 및 VIEW에 표시	
////CDlg_TestVisionFocusTest		* g_pDlgVisionFocusTest = (CDlg_TestVisionFocusTest *)new CDlg_TestVisionFocusTest;
//
//CDlg_HandlerHandlerEasySetting	* g_pDlgHandlerEasySetting = (CDlg_HandlerHandlerEasySetting *)new CDlg_HandlerHandlerEasySetting;
//CDlg_TestResultDisplay			* g_pDlgTestResultDisplay = (CDlg_TestResultDisplay *)new CDlg_TestResultDisplay;
//
//CDlg_ProductionRate		* g_pDlgProductionRate = (CDlg_ProductionRate *)new CDlg_ProductionRate;
//// 
//
////////////////////////////////////////////////////////////////////////////
//// 수정일자 20120804 // 수정자 : 윤권 // 수정내용 : 2 Para -> 4 Para 변경
//// 수정일자 20120524 // 수정자 : 김성곤 // 수정내용 : TactTime표시
//double g_dwTactTime_A_ResustTick = 0.0;
//DWORD g_dwTactTime_A_StartTick = 0;
//DWORD g_dwTactTime_A_EndTick = 0;
//
//double g_dwTactTime_B_ResustTick = 0.0;
//DWORD g_dwTactTime_B_StartTick = 0;
//DWORD g_dwTactTime_B_EndTick = 0;
//
//double g_dwTactTime_C_ResustTick = 0.0;
//DWORD g_dwTactTime_C_StartTick = 0;
//DWORD g_dwTactTime_C_EndTick = 0;
//
//double g_dwTactTime_D_ResustTick = 0.0;
//DWORD g_dwTactTime_D_StartTick = 0;
//DWORD g_dwTactTime_D_EndTick = 0;
////
//
//// 수정일자 20120816 // 수정자 : 김성곤C // 수정내용 : TOP Focus DLL 추가
//CReadBonChartRstForExt g_BonResult;
//
//double dOffsetX = 0.0;
//double dOffsetY = 0.0;
//double dAngle = 0.0;
////	
//
//double g_dRotationStepMax = 0.0;
//double g_dRotationStepSum = 0.0;
//double g_dRotationStepNow = 0.0;
//
//int g_nFrameIndex = 0;
//
////
//BOOL g_bflagProcess = FALSE;
//BOOL g_bflagProcessOrg = FALSE;
////
//
////////////////////////////////////////////////////////////////////////////
//// 수정일자 20120804 // 수정자 : 윤권 // 수정내용 : 2 Para -> 4 Para 변경
//BOOL g_bflagSwInput_Start[4] = {FALSE,};
////
//
//BOOL g_bflagSwInput_Stop = FALSE;
//BOOL g_bflagSwInput_Home = FALSE;
//BOOL g_bflagSwInput_Step = FALSE;
//
//BOOL g_bflagLogin = FALSE;
//
//BOOL g_bflagSocketOpen = FALSE;
//
//UINT g_nPassFail_State = 0;
//
////////////////////////////////////////////////////////////////////////////
//// 수정일자 20120804 // 수정자 : 윤권 // 수정내용 : 2 Para -> 4 Para 변경
//
//BOOL g_bflagPass[4] = {FALSE,};
//BOOL g_bflagFail[4] = {FALSE,};
//
//BOOL g_bflagResultSave = TRUE;
//
//CString g_sFailResult_A = _T("");
//CString g_sFailResult_B = _T("");
//CString g_sFailResult_C = _T("");
//CString g_sFailResult_D = _T("");
//
//CString g_strPassFail = _T("Fail");
//CString g_strClear = _T("Clear");
//CString g_strReady = _T("Ready");
//
//CString g_strHome = _T("Home");
//CString g_strHoming = _T("Homing");
//CString g_strHomeOk = _T("Home OK");
//CString g_strHomeFail = _T("HomeFail");
//
//CString strFolder = _T("");
//CString strFile = _T("");
//CString strPath = _T("");	
//
////20120711 김영일 작업
// BYTE	g_nPortNumber = 10;
// DWORD	g_dwBaudrate = 921600;
//
////BYTE	g_nPortNumber = 9;
////DWORD	g_dwBaudrate = 115200;
//
//BOOL g_bflagFocusTestOnly = TRUE;

//END: Thread Process
//*********************************************************user define end ****//
