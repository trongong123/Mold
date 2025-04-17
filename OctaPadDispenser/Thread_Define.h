#pragma once

//#include "ProcessLoad.h"
#include "ProcessMain.h"
//#include "ProcessTest.h"
//#include "ProcessExternal.h"
//#include "ProcessHome.h"
//
////추후 삭제
//#include "Process.h"
//
//#include "Device_DIO.h"
//#include "Device_Motion.h"
//#include "Device_Part.h"
//#include "Device_UserData.h"
//#include "Device_LogCtrl.h"
//#include "Device_Comm.h"
//
//#include "Dlg_TestResultDisplay.h"
//
//#include "Dlg_ProductionRate.h"
////
//
//// TOP Vision 추가
//#include "Device_Vision/include/TopEngCMTAlignLibExt.h"
//#pragma comment(lib, "Device_Vision/lib/TopEngCMTAlign.lib")
////
//
//// 수정일자 20120813 // 수정자 : 김성곤C // 수정내용 : TOP Focus DLL추가
//// 수정일자 20120816 // 수정자 : 김성곤C // 수정내용 : TOP Focus DLL 추가
//#include "Device_Vision/include/TopEngVision_CMFinalTestLibExt.h"
//
//#ifdef _DEBUG
//#pragma comment(lib, "Device_Vision/lib/TopEngVision_CMFinalTest.lib")
//#else
//#pragma comment(lib, "Device_Vision/lib/TopEngVision_CMFinalTest.lib")
//#endif
////

//START: Thread Data
typedef struct {
	BOOL ExitFlag;			// Thread exit flag
	UINT nJobStep;			// precess step flag
	UINT nPreviousJobStep;	// Pre step flag
	BOOL bHome;				// unit Home check
	UINT nPrcStatus;		// Process status check flag
} THREADDATA;

enum {
	Thread_LOAD=0,
	Thread_MAIN,
	Thread_TEST,
	Thread_HOME,
	Thread_EXTN,

	Thread_Last,
};

////Thread Job Step
//const int THREAD_STATUS_WAIT  = 0;
//const int THREAD_STATUS_START = 100;
//const int THREAD_STATUS_ERROR = 8000;
//
//extern CCriticalSection g_ctritcal;
//extern	CCriticalSection critical_Changing_teach_data;
//
//extern CWnd *pParent;
//
////
extern THREADDATA ThreadData[Thread_Last];
////END: Thread Data
//
////START: Thread Process
//extern CProcessLoad		prcLoad;
extern CProcessMain		prcMain;
//extern CProcessTest		prcTest;
//extern CProcessExternal	prcExternal;
//extern CProcessHome		prcHome;
//
//extern int	g_nPrcStatus;
//
//// 수정일자 20120318 // 수정자 : 김성곤 // 수정내용 : Log Cotrol추가
//extern	CDevice_LogCtrl		*g_pDevice_LogCtrl;
//extern	CDevice_UserData	*g_pDevice_UserData;
//extern	CDevice_Part		*g_pDevice_Part;
//
//extern	CDevice_Motion		*g_pDevice_Motion;
//extern	CDevice_DIO			*g_pDevice_Dio;
//
//// extern	CDevice_Comm		* g_pCommImage;
//// extern	CDevice_Comm		* g_pCommDC;
//extern	CDevice_Comm		* g_pCommLaser;
//
//// 수정일자 20120524 // 수정자 : 김성곤 // 수정내용 : FOCUS DLG 제거 및 VIEW에 표시	
////extern	CDlg_TestVisionFocusTest		* g_pDlgVisionFocusTest;  
//
//extern	CDlg_HandlerHandlerEasySetting	* g_pDlgHandlerEasySetting;
//extern	CDlg_TestResultDisplay			* g_pDlgTestResultDisplay;
//extern	CDlg_ProductionRate				* g_pDlgProductionRate;
//
////////////////////////////////////////////////////////////////////////////
//// 수정일자 20120804 // 수정자 : 윤권 // 수정내용 : 2 Para -> 4 Para 변경
//
//// 수정일자 20120524 // 수정자 : 김성곤 // 수정내용 : TactTime표시
//extern	double g_dwTactTime_A_ResustTick;
//extern	DWORD g_dwTactTime_A_StartTick;
//extern	DWORD g_dwTactTime_A_EndTick;
//
//extern	double g_dwTactTime_B_ResustTick;
//extern	DWORD g_dwTactTime_B_StartTick;
//extern	DWORD g_dwTactTime_B_EndTick;
//
//extern	double g_dwTactTime_C_ResustTick;
//extern	DWORD g_dwTactTime_C_StartTick;
//extern	DWORD g_dwTactTime_C_EndTick;
//
//extern	double g_dwTactTime_D_ResustTick;
//extern	DWORD g_dwTactTime_D_StartTick;
//extern	DWORD g_dwTactTime_D_EndTick;
////
//
//// SNS Vision 추가
////extern VISION_RESULT g_result;
//
//// 수정일자 20120816 // 수정자 : 김성곤C // 수정내용 : TOP Focus DLL 추가
//extern	CReadBonChartRstForExt g_BonResult;
//
//extern	double dOffsetX;
//extern	double dOffsetY;
//extern	double dAngle;
////	
//
//extern	double g_dRotationStepMax;
//extern	double g_dRotationStepSum;
//extern	double g_dRotationStepNow;
//
//extern	int		g_nFrameIndex;
//
//extern	BOOL	g_bflagProcess;
//extern	BOOL	g_bflagProcessOrg;
//
//// 수정일자 20120903 // 수정자 : 장문주C // 수정내용 : prcMain.m_bCheckflag_Exist_CM_A 과 같은 항목을 배열로 변경.
//extern	BOOL	g_bflagSwInput_Start[4];
////////////////////////////////////////////////////////////////////////////
//
//extern	BOOL	g_bflagSwInput_Stop;
//extern	BOOL	g_bflagSwInput_Home;
//extern	BOOL	g_bflagSwInput_Step;
//
//extern	BOOL	g_bflagLogin;
//
//extern	BOOL	g_bflagSocketOpen;
//
//extern	UINT	g_nPassFail_State;
//
////////////////////////////////////////////////////////////////////////////
//// 수정일자 20120804 // 수정자 : 윤권 // 수정내용 : 2 Para -> 4 Para 변경
//
//extern BOOL g_bflagPass[4];
//extern BOOL g_bflagFail[4];
//
//extern BOOL g_bflagResultSave;
//
//extern CString g_sFailResult_A;
//extern CString g_sFailResult_B;
//extern CString g_sFailResult_C;
//extern CString g_sFailResult_D;
//
//extern CString g_strPassFail;
//extern CString g_strClear;
//extern CString g_strReady;
//
//extern CString g_strHome;
//extern CString g_strHoming;
//extern CString g_strHomeOk;
//extern CString g_strHomeFail;
//
//extern CString strFolder;
//extern CString strFile;
//extern CString strPath;
//
//
//
////////////////////////////////////////////////////////////////////////////
//
////20120711 김영일 작업
//extern BYTE  g_nPortNumber;		 // FAS COMM PORT Number (Coding)
//extern DWORD g_dwBaudrate; 
//
//extern BOOL g_bflagFocusTestOnly;
//*********************************************************user define start ****//


