#include "stdafx.h"

//#include "DefGlobal.h"


//Thread Process function define

//user define

//lock define
CCriticalSection g_critical_bal;
CCriticalSection critical_Changing_teach_data;
CCriticalSection g_critical_Changing_data;
CCriticalSection g_critical_Changing_ProductionRate;
CCriticalSection g_ctritcal_FileOpen;


// Login 초기치 설정
BOOL	g_bflagLogin = FALSE;


//CWnd *pParent;
//
////
THREADDATA ThreadData[Thread_Last];
////END: Thread Data

//START: Thread Process


CProcessMain		g_prcMain;
CProcessExternal	g_prcExternal;
CProcessDisp		g_prcDisp;

CControl_Log		*g_pDevice_LogCtrl	= (CControl_Log *)new CControl_Log;
CDevice_UserData	*g_pDevice_UserData = (CDevice_UserData *)new CDevice_UserData;
CDevice_Part		*g_pDevice_Part		= (CDevice_Part *)new CDevice_Part;

CDevice_Motion		*g_pDevice_Motion	= (CDevice_Motion *)new CDevice_Motion;

CDevice_DIO			*g_pDevice_Dio		= (CDevice_DIO *)new CDevice_DIO;

CDevice_Comm_Laser	*g_pCommLaser		= (CDevice_Comm_Laser *)new CDevice_Comm_Laser[HEAD_MAX];

//CShareMem			*m_pShareMem		= (CShareMem *)new CShareMem;

CHLG1Comm			*g_pHLG1Comm		= (CHLG1Comm *)new CHLG1Comm;
CDevice_Motion_FAS_PR			*g_pDeviceFAS_PR		= (CDevice_Motion_FAS_PR *)new CDevice_Motion_FAS_PR;
CDevice_Comm_Balance		*g_pDevice_CommBalance		= (CDevice_Comm_Balance *)new CDevice_Comm_Balance[2];	//	0: H1~H2, 1: H3~H4
CDevice_Comm_Barcode		*g_pDevice_CommBarcode		= (CDevice_Comm_Barcode *)new CDevice_Comm_Barcode[4];

BOOL g_bflagProcessOrg[6] = {FALSE, FALSE, FALSE, FALSE, FALSE, FALSE};
BOOL g_bflagProcessOrgSPD[4][2] = {{FALSE, FALSE}, {FALSE, FALSE}, {FALSE, FALSE}, {FALSE, FALSE}};

BOOL g_bflagSwInput_Start = FALSE;
BOOL g_bflagSwInput_Stop = FALSE;
BOOL g_bflagSwInput_Home = FALSE;
BOOL g_bflagSwInput_Step = FALSE;

BYTE	g_nPortNumber = 2; //10;
DWORD	g_dwBaudrate = 115200; // 460800;//921600  115200	460800; 


CFormView* g_ptrView;

long axisX[HEAD_MAX] = {HEAD_X_A}; 
long axisY[HEAD_MAX] = {HEAD_Y_A}; 
long axisZ[NOZZLE_MAX] = {HEAD_Z1_A, HEAD_Z2_A, HEAD_Z3_A, HEAD_Z4_A}; 

long axisXY[HEAD_MAX][2] = {{HEAD_X_A, HEAD_Y_A}};
long axisXYZ[HEAD_MAX][6] = {{HEAD_X_A, HEAD_Y_A, HEAD_Z1_A, HEAD_Z2_A, HEAD_Z3_A, HEAD_Z4_A}};

long axisZ_All[1][4] = {HEAD_Z1_A, HEAD_Z2_A, HEAD_Z3_A, HEAD_Z4_A}; 
long axisXY_All[1][2] = {HEAD_X_A, HEAD_Y_A};
long axisX_All[1][1] = {HEAD_X_A};


//Dispensing Trigger
long g_lSize[NOZZLE_MAX] = {0, 0, 0, 0};
DWORD g_dwNodeNum[NOZZLE_MAX][DOTTING_MAX] = {{0,}, {0,}, {0,}, {0,}};
DWORD g_dwIOState[NOZZLE_MAX][DOTTING_MAX] = {{FALSE,}, {FALSE,}, {FALSE,}, {FALSE,}};

DWORD axisDispIO[NOZZLE_MAX] = {OUT_DISPENSING_START_1, OUT_DISPENSING_START_2, OUT_DISPENSING_START_3, OUT_DISPENSING_START_4};

double dUsedGap[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};

CTopCon3 g_TopCon3; //YJCHO


//보간 축 구분, dsjung
WORD nInterpolation_AxisCount = 6;
long (*Interpolation_Axis)[6] = axisXYZ;


BOOL g_bHomeFirstStartMode = TRUE;			//MJJANG // 초기 원점창에서 모든축을 원점 잡을때 True. // 개별축일 경우 False.
BOOL g_bHomeEnableAxisList[6] = {TRUE, TRUE, TRUE, TRUE, TRUE, TRUE};	//MJJANG // 개별 홈구동 시, 축 리스트

int g_nDippingCount;

//END: Thread Process
//*********************************************************user define end ****//
