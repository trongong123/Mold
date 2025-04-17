#ifndef __DEFGLOBAL_H__
#define	__DEFGLOBAL_H__


#include "ProcessMain.h"
#include "ProcessExternal.h"
#include "ProcessDisp.h"
//
////추후 삭제
//#include "Process.h"
//


#include "Device_DIO.h"
#include "Device_Motion.h"
#include "Device_Part.h"
#include "Device_UserData.h"
#include "Device_Cam_LED_GL.h"
#include "Device_Comm_Laser_IL.h"
#include "ShareMem.h"
#include "TopCon3.h" //YJCHO	
#include "HLG1Comm.h"

#include "Device_Motion_FAS_PR.h"
#include "Device_Comm_Balance.h"
#include "Device_Comm_Barcode.h"


// mjjang // Log Control
#ifdef  _M_X64
#include "Control_ETC/Control_Log/Control_Log.h"
#ifndef  _DEBUG
#pragma comment(lib, "Control_ETC/Control_Log/Control_Log_x64.lib")
#else
#pragma comment(lib, "Control_ETC/Control_Log/Control_Log_x64D.lib")
#endif//  _DEBUG
#else//  _M_X86
#include "Control_ETC/Control_Log/Control_Log.h"
#ifndef  _DEBUG
#pragma comment(lib, "Control_ETC/Control_Log/Control_Log_x32.lib")
#else
#pragma comment(lib, "Control_ETC/Control_Log/Control_Log_x32D.lib")
#endif//  _DEBUG
#endif

//////////////////////////////////////////////////////////////////////////
#define _PC_TYPE						1		// 0 : NoteBook  // 1 : Machine
#define _JOG_TYPE						0		// 0 : Old Jog	 // 1 : New Jog
#define _VISION							0
#define _GAP_CHECK						0		//1 : All Path Gap 측정 및 확인 동작 //0: 확인 동작 없음//

//////////////////////////////////////////////////////////////////////////
#define _FIRST_Z_UP						TRUE			//First Z Up 구분인자				
#define _PROCESSING_USE					TRUE			//Processing 에서 쓰이는지 유무 확인 인자
#define _Head_Z_Up						TRUE			//Up 동작
#define _Head_Z_Down					FALSE			//Down 동작	
//////////////////////////////////////////////////////////////////////////
#define _LASER_INTERLOCK				4.0

#define LASER_MEASURE_All_POINT			0
#define LASER_MEASURE_10_POINT			1
#define LASER_MEASURE_1_POINT			2

//////////////////////////////////////////////////////////////////////////
#define _MULTI_NOZZLE					1

#define _1_NOZZLE						1
#define _2_NOZZLE						2
#define _3_NOZZLE						3
#define _4_NOZZLE						4

//////////////////////////////////////////////////////////////////////////
#define _ALIGN_SKIP_ENABLE				0			//TRUE가 되면 Align Skip
#define _DROP_SKIP_ENABLE				0			//TRUE가 되면 Drop Skip

#define MAX_CUP_WEIGHT					28     //꼬깔이 넘치지 않을 정도...//교체 용이 하게 하기 위해
#define INIT_CUP_WEIGHT					15     //Empty CUP + 꼬깔 
#define	MAX_TIME						120

#define LIGHT_PORT						0
#define LASER_PORT						1
#define BALANCE1_PORT					2
#define BALANCE2_PORT					3

#define SCREW1_PORT						4
#define SCREW2_PORT						5

#define BALANCE_MAKER			        1	  //1 : METTLER, 0: SATORIOUS
#define BALANCE_RESOLUTION				1	  //1 : 0.1mg , 0 : 0.01mg
#define BALANCE1						0
#define BALANCE2						1
#define BALANCE_COUNT					2



//////////////////////////////////////////////////////////////////////////
extern CCriticalSection g_critical_bal;
extern CCriticalSection critical_Changing_teach_data;
extern CCriticalSection g_critical_Changing_data;
extern CCriticalSection g_critical_Changing_ProductionRate;
extern CCriticalSection g_ctritcal_FileOpen;

extern THREADDATA ThreadData[Thread_Last];

//START: Thread Process
extern CProcessMain		g_prcMain;
extern CProcessDisp		g_prcDisp;
extern CProcessExternal	g_prcExternal;

//// 수정일자 20120318 // 수정자 : 김성곤 // 수정내용 : Log Cotrol추가
extern	CControl_Log		*g_pDevice_LogCtrl;
extern	CDevice_UserData	*g_pDevice_UserData;
extern	CDevice_Part		*g_pDevice_Part;

extern	CDevice_Motion		*g_pDevice_Motion;
extern	CDevice_DIO			*g_pDevice_Dio;
extern	CDevice_Comm_Laser	*g_pCommLaser;
extern	CHLG1Comm			*g_pHLG1Comm;
extern  CDevice_Motion_FAS_PR		*g_pDeviceFAS_PR;
extern	CDevice_Comm_Balance		*g_pDevice_CommBalance;
extern	CDevice_Comm_Barcode		*g_pDevice_CommBarcode;

//extern	CShareMem *m_pShareMem;
extern	BOOL	g_bflagProcessOrg[6];
extern	BOOL	g_bflagProcessOrgSPD[4][2];


extern	BOOL	g_bflagSwInput_Start;
extern	BOOL	g_bflagSwInput_Stop;
extern	BOOL	g_bflagSwInput_Home;
extern	BOOL	g_bflagSwInput_Step;

////////////////////////////////////////////////////////////////////////////
extern BYTE  g_nPortNumber;		 // FAS COMM PORT Number (Coding)
extern DWORD g_dwBaudrate; 


extern BOOL g_bflagLogin;


extern CFormView* g_ptrView;


extern long axisX[HEAD_MAX]; 
extern long axisY[HEAD_MAX]; 
extern long axisZ[NOZZLE_MAX]; 
extern long axisXY[HEAD_MAX][2];
extern long axisXYZ[HEAD_MAX][6];

//보간 축 구분, dsjung
extern WORD nInterpolation_AxisCount;
extern long (*Interpolation_Axis)[6];


extern long axisZ_All[1][4]; 
extern long axisXY_All[1][2];
extern long axisX_All[1][1];

extern double dUsedGap[NOZZLE_MAX];

//Dispensing Trigger
extern long g_lSize[NOZZLE_MAX];
extern DWORD g_dwNodeNum[NOZZLE_MAX][DOTTING_MAX];
extern DWORD g_dwIOState[NOZZLE_MAX][DOTTING_MAX];

extern DWORD axisDispIO[NOZZLE_MAX];

extern CTopCon3 g_TopCon3; //YJCHO


extern BOOL g_bHomeFirstStartMode;			//MJJANG // 초기 원점창에서 모든축을 원점 잡을때 True. // 개별축일 경우 False.
extern BOOL g_bHomeEnableAxisList[6];	//MJJANG // 개별 홈구동 시, 축 리스트

extern int g_nDippingCount;

#endif