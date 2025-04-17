// Device_Motion_AJIN.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "OctaPadDispenserView.h"
#include "Device_Motion_AJIN_RM.h"

#include "DefGlobal.h"
#include "MainFrm.h"

#include "math.h"

// ++ =======================================================================
// >> AXL(AjineXtek Library) 관련 Header파일 포함
// ※ [CAUTION] 
// --------------------------------------------------------------------------
// #include "Device_Motion/AJIN_RM/include/AXL.h"
// #include "Device_Motion/AJIN_RM/include/AXM.h"
// #include "Device_Motion/AJIN_RM/include/AXHS.h"
// #include "Device_Motion/AJIN_RM/include/AXDev.h"
// #include "Device_Motion/AJIN_RM/include/AxHd.h"
// #include "Device_Motion/AJIN_RM/include/AXD.h"

#include "Device_Motion/AJIN_UC/include/AXL.h"
#include "Device_Motion/AJIN_UC/include/AXM.h"
#include "Device_Motion/AJIN_UC/include/AXHS.h"
#include "Device_Motion/AJIN_UC/include/AXDev.h"
#include "Device_Motion/AJIN_UC/include/AxHd.h"
#include "Device_Motion/AJIN_UC/include/AXD.h"

// ++ =======================================================================
// >> AXL(AjineXtek Library) 관련 Library파일 Link
// ※ [CAUTION] 
// --------------------------------------------------------------------------
// #ifdef  _M_X64
// #pragma comment(lib, "Device_Motion/AJIN_RM/64Bit/AxL.lib")
// 
// #else
// #pragma comment(lib, "Device_Motion/AJIN_RM/32Bit/AxL.lib")
// #endif

#ifdef  _M_X64
#pragma comment(lib, "Device_Motion/AJIN_UC/64Bit/AxL.lib")
#else
#pragma comment(lib, "Device_Motion/AJIN_UC/32Bit/AxL.lib")
#endif


// CDevice_Motion_AJIN

IMPLEMENT_DYNAMIC(CDevice_Motion_AJIN, CWnd)

//////////////////////////////////////////////////////////////////////////
// 엔코더 사용 여부
BOOL bEncoderUse[AXIS_CNT_ALL]	=	{TRUE, TRUE, TRUE, TRUE, TRUE, TRUE};

//////////////////////////////////////////////////////////////////////////
// 1회전시 이동거리 / 1회전을 위한 펄스 수		(지령값을 mm단위가 되도록 Setting)
double dUnit[AXIS_CNT_ALL] = {1000.0, 1000.0, 1000.0, 1000.0, 1000.0, 1000.0}; //x,y,z축 파나소닉 8388608.0
//long lPulse[AXIS_CNT_ALL] = {5, 20, 5, 5, 5, 5};
long lPulse[AXIS_CNT_ALL] = {1, 1, 1, 1, 1, 1};

//////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
// Encoder 입력방식을 4체배로 설정
//DWORD uMethodEncoder[AXIS_CNT_ALL] = {ReverseSqr4Mode, ObverseSqr4Mode, ReverseSqr4Mode, ObverseSqr4Mode, ObverseSqr4Mode, ObverseSqr4Mode};
//DWORD uMethodEncoder[AXIS_CNT_ALL] = {ObverseSqr4Mode, ObverseSqr4Mode, ObverseSqr4Mode, ObverseSqr4Mode, ObverseSqr4Mode, ObverseSqr4Mode, ObverseSqr4Mode, ObverseSqr4Mode};

//////////////////////////////////////////////////////////////////////////
// 출력 프로파일 모드 설정
DWORD uProfileMode[AXIS_CNT_ALL] = {SYM_S_CURVE_MODE, SYM_S_CURVE_MODE, SYM_S_CURVE_MODE, SYM_S_CURVE_MODE, SYM_S_CURVE_MODE, SYM_S_CURVE_MODE};

//////////////////////////////////////////////////////////////////////////
//  Absolute Mode 설정
DWORD uAbsRelMode[AXIS_CNT_ALL] = {POS_ABS_MODE, POS_ABS_MODE, POS_ABS_MODE, POS_ABS_MODE, POS_ABS_MODE, POS_ABS_MODE};


//////////////////////////////////////////////////////////////////////////
// 초기속도 Setting
double dMinVelocity[AXIS_CNT_ALL] = {0.01, 0.01, 0.01, 0.01, 0.01, 0.01};
double dMaxVelocity[AXIS_CNT_ALL] = {500, 500, 200, 200, 200, 200};


//////////////////////////////////////////////////////////////////////////
// 초기속도 Setting
DWORD uAccelUnit[AXIS_CNT_ALL] = {UNIT_SEC2, UNIT_SEC2, UNIT_SEC2, UNIT_SEC2, UNIT_SEC2, UNIT_SEC2};
double dAccelJerk[AXIS_CNT_ALL] = {100.0, 100.0, 100.0, 100.0, 100.0, 100.0};
double dDecelJerk[AXIS_CNT_ALL] = {100.0, 100.0, 100.0, 100.0, 100.0, 100.0};

//////////////////////////////////////////////////////////////////////////
//// Servo Level / Alarm Level / Inposition Level
DWORD uServoOnLevel[AXIS_CNT_ALL] = {HIGH, HIGH,  HIGH, HIGH, HIGH, HIGH};
DWORD uServoAlarmLevel[AXIS_CNT_ALL] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};
DWORD uServoInposLevel[AXIS_CNT_ALL] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};

//////////////////////////////////////////////////////////////////////////
// Limit Stop Mode / (+),(-) Level
DWORD uLimitStopMode[AXIS_CNT_ALL] = {EMERGENCY_STOP, EMERGENCY_STOP, EMERGENCY_STOP, EMERGENCY_STOP, EMERGENCY_STOP, EMERGENCY_STOP};
DWORD uPositiveLevel[AXIS_CNT_ALL] = {LOW, LOW, LOW, LOW, LOW, LOW}; //파나소닉
DWORD uNegativeLevel[AXIS_CNT_ALL] = {LOW, LOW, LOW, LOW, LOW, LOW}; //파나소닉

//////////////////////////////////////////////////////////////////////////
// Emergency Stop Mode 설정
DWORD uEmgStopMode[AXIS_CNT_ALL] = {EMERGENCY_STOP, EMERGENCY_STOP, EMERGENCY_STOP, EMERGENCY_STOP, EMERGENCY_STOP, EMERGENCY_STOP};

DWORD uEmgStopLevel[AXIS_CNT_ALL] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};  //파나소닉

//////////////////////////////////////////////////////////////////////////
// Home Signal Level
DWORD uHomeSignalLevel[AXIS_CNT_ALL] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};
					
//////////////////////////////////////////////////////////////////////////
// Z 상 Level 설정
//DWORD uZPhaseLevel[AXIS_CNT_ALL] = {LOW, LOW, LOW, LOW, LOW, LOW, LOW, LOW};

//////////////////////////////////////////////////////////////////////////
// Inposition Level 설정
DWORD uInposSignalSet[AXIS_CNT_ALL] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};

CDevice_Motion_AJIN::CDevice_Motion_AJIN()
{
	strLog = _T("");

	uPositiveStatus = LOW;
	uNegativeStatus = LOW;

	// 외부에서 설정 가능하도록 입력 받는 변수 //////////////////////////////////////////////
	// 초기화 ///////////////////////////////////////////////////////////////////////////////
	//for(int i=0; i<AXIS_CNT_ALL; i++)
	//{
	//	m_lPulse[i] = 10000;		// 1회전을 위한 펄스 수
	//	m_dUnit[i] = 10.0;		// 1회전시 이동거리	
	//	m_bEncoderUse[i] = TRUE;	// 엔코더 사용 유무
	//}

	//for(int i=0; i<AXIS_CNT_ALL; i++)
	//{
	//	if((i == HEAD_Z_A) || (i == HEAD_Z_B)) //Z축
	//	{
	//		m_lPulse[i] = 20000;		// 1회전을 위한 펄스 수
	//		m_dUnit[i] = 5.0;		// 1회전시 이동거리	
	//	}
	//	else if((i == HEAD_S_A) || (i == HEAD_S_B))
	//	{
	//		m_lPulse[i] = 10000;		// 1회전을 위한 펄스 수
	//		m_dUnit[i] = 5.0;		// 1회전시 이동거리	
	//	}
	//	else
	//	{
	//		m_lPulse[i] = 1000;		// 1회전을 위한 펄스 수
	//		m_dUnit[i] = 1.0;		// 1회전시 이동거리	
	//	}
	//	m_bEncoderUse[i] = TRUE;	// 엔코더 사용 유무
	//}
	///////////////////////////////////////////////////////////////////////////////////////
}

CDevice_Motion_AJIN::~CDevice_Motion_AJIN()
{
}

BEGIN_MESSAGE_MAP(CDevice_Motion_AJIN, CWnd)
END_MESSAGE_MAP()


//////////////////////////////////////////////////////////////////////////
// Basic Fuction
//////////////////////////////////////////////////////////////////////////

BOOL CDevice_Motion_AJIN::Motion_Library_Open_Reset()
{
	// AxlOpen : AxlOpen 함수는 라이브러리를 초기화 하는 함수이다. 
	// 사용자가 인터럽트를 사용할 경우 인터럽트를 처리할 IRQ 번호를 등록한다. 
	// 특히 PCI타입의 베이스보드에서는 IRQ번호를 자동으로 생성하므로 라이브러리 초기화 시 입력한 IRQ번호는 무시된다. 

	// 라이브러리를 초기화 한다.
	// 7은 IRQ를 뜻한다. PCI에서 자동으로 IRQ가 설정되므로 무시되는 값이다.


	if (AxlOpen(7) == AXT_RT_SUCCESS) //7
	{
		strLog.Format(_T("AJIN Library(Reset) Init. Success."));
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);

		return TRUE;
	}

	strLog.Format(_T("AJIN Library(Reset) Init. Fail."));
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);

	return FALSE;
}

BOOL CDevice_Motion_AJIN::Motion_Library_Open_NoReset()
{
	// AxlOpenNoReset     : AxlOpenNoReset 함수는 라이브러리를 초기화 하는 함수이다. 
	// AxlOpen함수는 라이브러리 초시화시 내부 설정 값들을 라이브러리 초기 값으로 설정하는 반면, 
	// AxlOpenNoReset은 현재 설정 값을 유지 하기 때문에 
	// 이미 AxlOpen 된 상태에서 추가적인 프로그램 구동시 라이브러리를 사용하기 위하여 사용 한다.

	// 라이브러리를 초기화 한다.
	// 7은 IRQ를 뜻한다. PCI에서 자동으로 IRQ가 설정되므로 무시되는 값이다.

	if (AxlOpenNoReset(7) == AXT_RT_SUCCESS)
	{
		strLog.Format(_T("AJIN Library(Reset) Init. Success."));
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);

		return TRUE;
	}

	strLog.Format(_T("AJIN Library(Reset) Init. Fail."));
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);

	return FALSE;
}

BOOL CDevice_Motion_AJIN::Motion_Library_Close()
{
	// 라이브러리를 종료 한다.

	if (AxlIsOpened())
	{
		if (AxlClose())
		{
			strLog.Format(_T("AJIN Library Exit Success."));
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);

			return TRUE;
		}
		else
		{
			strLog.Format("AJIN Library Exit Error.");
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T(strLog));

			return FALSE;
		}
	}

	return TRUE;
}

BOOL CDevice_Motion_AJIN::Motion_Check_Axis_Status()
{
    // 해당 축이 제어가 가능한 상태인지 반환한다.
    //DWORD    __stdcall AxmInfoGetAxisStatus(long lAxisNo);

	DWORD dwRet;
	long lAxisNo[6] = {0, 1, 2, 3, 4, 5};

	for(int i=0; i<6; i++)
	{
		dwRet = AxmInfoGetAxisStatus(lAxisNo[i]);
		if(dwRet != 0)
		{
			return FALSE;
		}
	}
	return TRUE;
}

BOOL CDevice_Motion_AJIN::Motion_Module_Check_Exist()
{
	// AxmInfoIsMotionModule : AxmInfoIsMotionModule함수는 실제 모션모듈의 존재 여부를 확인하는 함수이다. 
	// 모션관련 함수를 사용하기 전에 모션모듈이 있는지를 먼저 확인하기 위해 사용한다. 

	DWORD dwStatus;    
	AxmInfoIsMotionModule(&dwStatus);

	if (dwStatus == STATUS_EXIST)
	{
		strLog.Format(_T("[MOTION] Motion Module Exist Confirm. Complete."));
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);

		return TRUE;
	}

	strLog.Format(_T("[MOTION] Motion Module Exist Confirm. Complete."));
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);

	return FALSE;
}

long CDevice_Motion_AJIN::Motion_Info_Get_Axis_Count()
{
	// AxmInfoGetAxisCount : AxmInfoGetAxisCount함수는 전체 시스템에 장착되어 있는 축의 개수를 확인하는 함수이다. 

	long lAxisCount;
	AxmInfoGetAxisCount(&lAxisCount);

	strLog.Format(_T("[MOTION] 시스템에 장착된 축 개수 : %d"),lAxisCount);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);	

	return lAxisCount;
}

long CDevice_Motion_AJIN::Motion_Info_Get_Module(int iBdNo, long lAxisNo)
{
	// AxmInfoGetAxis : AxmInfoGetAxis함수는 지정한 축의 보드번호, 모듈위치, 모듈 ID를 확인하는 함수이다. 

	//0번 축의 보드번호, 모듈위치, 모듈 ID를  확인한다
	long lBoardNo, lModulePos;
	DWORD dwModuleID;

	AxmInfoGetAxis(iBdNo, &lBoardNo, &lModulePos, &dwModuleID);

	strLog.Format(_T("[MOTION] %d번 모듈의 보드번호 : %x, 모듈위치 : %x, 모듈 ID : %x"), iBdNo, lBoardNo, lModulePos, dwModuleID);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);

	// 수정필요
	return 1;
}

BOOL CDevice_Motion_AJIN::Motion_Board_Init(int iBdNo, BOOL bBdInit)
{		
	BOOL bRet = FALSE;

	// AxlIsOpened : AxlIsOpened 함수는 라이브러리의 초기화 여부를 확인하는 함수이다. 
	// 이 함수는 에러코드가 아닌 BOOL값을 리턴한다. 라이브러리가 초기화되어 있다면, 
	// TRUE를 반환하고, 초기화되어 있지 않다면 FALSE를 리턴한다.
	if(AxlIsOpened() == FALSE)
	{
		bRet = Motion_Library_Open_Reset();
		if (bRet == TRUE)
		{
			Sleep(500);
			if(bRet = Motion_Module_Check_Exist())
			{
				strLog.Format(_T("[MOTION] Library Init. Success."));
				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);

				return TRUE;
			}
			else
			{
				strLog.Format(_T("[MOTION] Library Init. Fail."));
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);

				return FALSE;
			}
		}
		else
		{
			strLog.Format(_T("[MOTION] Library Init. Fail."));
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);

			return FALSE;
		}
	}
	else
	{
		return TRUE;
	}
	return FALSE;
}

BOOL CDevice_Motion_AJIN::Save_BoardParameter(char * pFileName)
{
	AxmMotSaveParaAll(pFileName);
	return TRUE;
}

BOOL CDevice_Motion_AJIN::Load_BoardParameter(char * pFileName)
{
	AxmMotLoadParaAll(pFileName);
	return  TRUE;
}

//////////////////////////////////////////////////////////////////////////
// Basic Motion Parameter Value
//////////////////////////////////////////////////////////////////////////

// 외부에서 설정 가능하도록 입력 받는 변수에 대해 변경 후, 함수 호출 /////
BOOL CDevice_Motion_AJIN::Motion_Axis_Basic_Parameter(int iBdNo)
{
	// 외부에서 설정 가능하도록 입력 받는 변수 //////////////////////////////////////////////
	// 내부 변수에도 적용 ///////////////////////////////////////////////////////////////////
	for(int i=0; i<AXIS_CNT_ALL; i++)
	{
		lPulse[i] = m_lPulse[i];			// 1회전을 위한 펄스 수
		dUnit[i] = m_dUnit[i];				// 1회전시 이동거리	
		bEncoderUse[i] = m_bEncoderUse[i];	// 엔코더 사용 유무
	}
	/////////////////////////////////////////////////////////////////////////////////////////

	long lAxisCnt = Motion_Info_Get_Axis_Count();
	if(lAxisCnt != AXIS_CNT_ALL)
	{
		strLog.Format(_T("[MOTION] The Axis No.is different."));
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);
		return FALSE;
	}

	for(int iAxisNo = 0; iAxisNo < AXIS_CNT_ALL; iAxisNo++)
	{
		// 지정 축의 펄스 출력 방식을 설정한다.
		//uMethod  0 :OneHighLowHigh, 1 :OneHighHighLow, 2 :OneLowLowHigh, 3 :OneLowHighLow, 4 :TwoCcwCwHigh
		//         5 :TwoCcwCwLow,    6 :TwoCwCcwHigh,   7 :TwoCwCcwLow,   8 :TwoPhase,      9 :TwoPhaseReverse
		//    OneHighLowHigh      = 0x0,           // 1펄스 방식, PULSE(Active High), 정방향(DIR=Low)  / 역방향(DIR=High)
		//    OneHighHighLow      = 0x1,           // 1펄스 방식, PULSE(Active High), 정방향(DIR=High) / 역방향(DIR=Low)
		//    OneLowLowHigh       = 0x2,           // 1펄스 방식, PULSE(Active Low),  정방향(DIR=Low)  / 역방향(DIR=High)
		//    OneLowHighLow       = 0x3,           // 1펄스 방식, PULSE(Active Low),  정방향(DIR=High) / 역방향(DIR=Low)
		//    TwoCcwCwHigh        = 0x4,           // 2펄스 방식, PULSE(CCW:역방향),  DIR(CW:정방향),  Active High     
		//    TwoCcwCwLow         = 0x5,           // 2펄스 방식, PULSE(CCW:역방향),  DIR(CW:정방향),  Active Low     
		//    TwoCwCcwHigh        = 0x6,           // 2펄스 방식, PULSE(CW:정방향),   DIR(CCW:역방향), Active High
		//    TwoCwCcwLow         = 0x7,           // 2펄스 방식, PULSE(CW:정방향),   DIR(CCW:역방향), Active Low
		//    TwoPhase            = 0x8,           // 2상(90' 위상차),  PULSE lead DIR(CW: 정방향), PULSE lag DIR(CCW:역방향)
		//    TwoPhaseReverse     = 0x9            // 2상(90' 위상차),  PULSE lead DIR(CCW: 정방향), PULSE lag DIR(CW:역방향)
		//AxmMotSetPulseOutMethod(iAxisNo, uMethodPulse[iAxisNo]);

		// 지정 축의 외부(Actual) 카운트의 증가 방향 설정을 포함하여 지정 축의 Encoder 입력 방식을 설정한다.
		// uMethod : 0 - 7 설정.
		// ObverseUpDownMode    = 0x0,            // 정방향 Up/Down
		// ObverseSqr1Mode      = 0x1,            // 정방향 1체배
		// ObverseSqr2Mode      = 0x2,            // 정방향 2체배
		// ObverseSqr4Mode      = 0x3,            // 정방향 4체배
		// ReverseUpDownMode    = 0x4,            // 역방향 Up/Down
		// ReverseSqr1Mode      = 0x5,            // 역방향 1체배
		// ReverseSqr2Mode      = 0x6,            // 역방향 2체배
		// ReverseSqr4Mode      = 0x7             // 역방향 4체배
		//AxmMotSetEncInputMethod(iAxisNo, uMethodEncoder[iAxisNo]);

		// 지정 축의 구동 속도 프로파일 모드를 설정한다.
		// ProfileMode : SYM_TRAPEZOIDE_MODE    '0' - 대칭 Trapezode
		//               ASYM_TRAPEZOIDE_MODE   '1' - 비대칭 Trapezode
		//               QUASI_S_CURVE_MODE     '2' - 대칭 Quasi-S Curve
		//               SYM_S_CURVE_MODE       '3' - 대칭 S Curve
		//               ASYM_S_CURVE_MODE      '4' - 비대칭 S Curve
		//AxmMotSetProfileMode(iAxisNo, uProfileMode[iAxisNo]);

		// 설정 속도 단위가 RPM(Revolution Per Minute)으로 맞추고 싶다면.
		// ex>    rpm 계산:
		// 4500 rpm ?
		// unit/ pulse = 1 : 1이면      pulse/ sec 초당 펄스수가 되는데
		// 4500 rpm에 맞추고 싶다면     4500 / 60 초 : 75회전/ 1초
		// 모터가 1회전에 몇 펄스인지 알아야 된다. 이것은 Encoder에 Z상을 검색해보면 알수있다.
		// 1회전:1800 펄스라면 75 x 1800 = 135000 펄스가 필요하게 된다.
		// AxmMotSetMoveUnitPerPulse에 Unit = 1, Pulse = 1800 넣어 동작시킨다.
		// 주의사항 : rpm으로 제어하게 된다면 속도와 가속도 도 rpm단위 값으로 생각하여야 한다.

		// 지정 축의 펄스 당 움직이는 거리를 설정한다.
		AxmMotSetMoveUnitPerPulse(iAxisNo, dUnit[iAxisNo], lPulse[iAxisNo]);

		// 지정된 좌표계에 연속보간 축 절대/상대 모드를 설정한다.
		// (주의점 : 반드시 축맵핑 하고 사용가능)
		// 지정 축의 이동 거리 계산 모드를 설정한다.
		//uAbsRelMode : POS_ABS_MODE '0' - 절대 좌표계
		//              POS_REL_MODE '1' - 상대 좌표계
		AxmContiSetAbsRelMode(iAxisNo, uAbsRelMode[iAxisNo]);

		// 지정 축에 초기 속도를 설정한다.
		// 주의사항: 최소속도를 UNIT/PULSE 보다 작게할 경우 최소단위가 UNIT/PULSE로 맞추어지기때문에 최소 속도가 UNIT/PULSE 가 된다.
		AxmMotSetMinVel(iAxisNo, dMinVelocity[iAxisNo]);
		// 지정 축에 대한 모든 구동 함수의 최고 속도 제한 값 UNIT 기준으로 설정한다.
		// 주의사항 : 입력 최대 속도 값이 PPS가 아니라 UNIT 이다.
		// ex) 최대 출력 주파수(PCI-N804/404 : 10 MPPS)
		// ex) 최대 출력 Unit/Sec(PCI-N804/404 : 10MPPS * Unit/Pulse)
		AxmMotSetMaxVel(iAxisNo, dMaxVelocity[iAxisNo]);

		//지정 축의 가속도 단위를 설정한다.
		//AccelUnit : UNIT_SEC2   '0' - 가감속 단위를 unit/sec2 사용
		//            SEC         '1' - 가감속 단위를 sec 사용
		AxmMotSetAccelUnit(iAxisNo, uAccelUnit[iAxisNo]);

		// 지정 축의 가속 저크값을 설정한다.[%].
		AxmMotSetAccelJerk(iAxisNo, dAccelJerk[iAxisNo]);

		// 지정 축의 감속 저크값을 설정한다.[%].
		AxmMotSetDecelJerk(iAxisNo, dDecelJerk[iAxisNo]);

		// 지정 축의 Servo-On신호의 출력 레벨을 설정한다.
		// uLevel : LOW(0), HIGH(1)
		//AxmSignalSetServoOnLevel(iAxisNo, uServoOnLevel[iAxisNo]);

		// 지정 축의 알람 신호 입력 시 비상 정지의 사용 여부 및 신호 입력 레벨을 설정한다.
		// uLevel : LOW(0), HIGH(1), UNUSED(2), USED(3)
		//AxmSignalSetServoAlarm(iAxisNo, uServoAlarmLevel[iAxisNo]);

		// 지정 축의 Inpositon 신호 사용 여부 및 신호 입력 레벨을 설정한다
		// uLevel : LOW(0), HIGH(1), UNUSED(2), USED(3)
		AxmSignalSetInpos(iAxisNo, uServoInposLevel[iAxisNo]);

		// 지정 축의 end limit sensor의 사용 유무 및 신호의 입력 레벨을 설정한다. 
		// end limit sensor 신호 입력 시 감속정지 또는 급정지에 대한 설정도 가능하다.
		// uStopMode: EMERGENCY_STOP(0), SLOWDOWN_STOP(1)
		// uPositiveLevel, uNegativeLevel : LOW(0), HIGH(1), UNUSED(2), USED(3)
		AxmSignalSetLimit(iAxisNo, uLimitStopMode[iAxisNo], uPositiveLevel[iAxisNo], uNegativeLevel[iAxisNo]);

		// 비상 정지 신호의 정지 방법 (급정지/감속정지) 또는 사용 유무를 설정한다.
		// uStopMode  : EMERGENCY_STOP(0), SLOWDOWN_STOP(1)
		// uLevel : LOW(0), HIGH(1), UNUSED(2), USED(3)
		AxmSignalSetStop(iAxisNo, uEmgStopMode[iAxisNo], uEmgStopLevel[iAxisNo]);

		// 지정 축의 Z 상 Level을 설정한다.
		// uLevel : LOW(0), HIGH(1)
		//AxmSignalSetZphaseLevel(iAxisNo, uZPhaseLevel[iAxisNo]);

		// 지정 축의 Home 센서 Level 을 설정한다.
		// uLevel : LOW(0), HIGH(1)
		//AxmHomeSetSignalLevel(iAxisNo, uHomeSignalLevel[iAxisNo]);

		// 지정 축의 Inpositon 신호 사용 여부 및 신호 입력 레벨을 설정한다
		// uLevel : LOW(0), HIGH(1), UNUSED(2), USED(3)
		//DWORD    __stdcall AxmSignalSetInpos(long lAxisNo, DWORD uUse);
		// 지정 축의 Inpositon 신호 사용 여부 및 신호 입력 레벨을 반환한다.
		//DWORD    __stdcall AxmSignalGetInpos(long lAxisNo, DWORD *upUse);
		// 지정 축의 Inpositon 신호 입력 상태를 반환한다.
		//DWORD    __stdcall AxmSignalReadInpos(long lAxisNo, DWORD *upStatus);
		AxmSignalSetInpos(iAxisNo, uInposSignalSet[iAxisNo]);
	}	

	return TRUE;
}

BOOL CDevice_Motion_AJIN::Motion_Axis_Home_Parameter(int iBdNo)
{
	// 09=[HOME_SIGNAL         ]: 4 - Home in0 , 0 :PosEndLimit , 1 : NegEndLimit // _HOME_SIGNAL참조.
	// 10=[HOME_LEVEL          ]: 0 = A접점 1= B접점 2 = 사용안함. 3 = 기존상태 유지
	// 11=[HOME_DIR            ]: 홈 방향(HOME DIRECTION) 1:+방향, 0:-방향
	// 12=[ZPHASE_LEVEL        ]: 0 = A접점 1= B접점 2 = 사용안함. 3 = 기존상태 유지
	// 13=[ZPHASE_USE          ]: Z상사용여부. 0: 사용안함 , 1: +방향, 2: -방향 
	// 14=[STOP_SIGNAL_MODE    ]: ESTOP, SSTOP 사용시 모드 0:감속정지, 1:급정지 
	// 15=[STOP_SIGNAL_LEVEL   ]: ESTOP, SSTOP 사용 레벨.  0 = A접점 1= B접점 2 = 사용안함. 3 = 기존상태 유지 
	// 16=[HOME_FIRST_VELOCITY ]: 1차구동속도 
	// 17=[HOME_SECOND_VELOCITY]: 검출후속도 
	// 18=[HOME_THIRD_VELOCITY ]: 마지막 속도 
	// 19=[HOME_LAST_VELOCITY  ]: index검색및 정밀하게 검색하기위한 속도. 
	// 20=[HOME_FIRST_ACCEL    ]: 1차 가속도 , 21=[HOME_SECOND_ACCEL   ] : 2차 가속도 
	// 22=[HOME_END_CLEAR_TIME ]: 원점 검색 Enc 값 Set하기 위한 대기시간,  23=[HOME_END_OFFSET] : 원점검출후 Offset만큼 이동.
	// 24=[NEG_SOFT_LIMIT      ]: - SoftWare Limit 같게 설정하면 사용안함, 25=[POS_SOFT_LIMIT ]: + SoftWare Limit 같게 설정하면 사용안함.

	// 원점검색 방법을 설정하는 함수

	long nHmDir[AXIS_CNT_ALL];			// 원점검색 1단계의 이동방향, (-)방향을 입력 
	DWORD uHomeSignal[AXIS_CNT_ALL];	// 신호검색구동에서의 신호들을 사용
	DWORD uZphas[AXIS_CNT_ALL];			// Z상 검출 유무, 1이면 검출 하고, 0이면 안함
	double dHomeClrTime[AXIS_CNT_ALL];	// 원점 검색 Enc 값 Set하기 위한 대기시간
	double dHomeOffset[AXIS_CNT_ALL];	// 원점검색후 Offset값만큼 추가적으로 이동 

	// Z상 원점방식 : dwZphas = 1(사용), 0(미사용)
	// 원점센서 선택 : lHmsig = 1(N Limit), 0(P Limit), 2(Home 센서)
	// 원점복귀 방향 : lHmDir = 0(-방향), 1(+방향)

	//X-Axis
	nHmDir[HEAD_X_A]										= 0;
	uHomeSignal[HEAD_X_A]									= NegEndLimit;
	uZphas[HEAD_X_A]										= 0;
	dHomeClrTime[HEAD_X_A]									= 2000.0;
	dHomeOffset[HEAD_X_A]									= 1.0;

    //Y-Axis
	nHmDir[HEAD_Y_A]										= 0;
	uHomeSignal[HEAD_Y_A]									= NegEndLimit;   
	uZphas[HEAD_Y_A]										= 0;					
	dHomeClrTime[HEAD_Y_A]									= 2000.0;		
	dHomeOffset[HEAD_Y_A]									= 1.0;	

	//Z1-Axis
	nHmDir[HEAD_Z1_A]										= 0;
	uHomeSignal[HEAD_Z1_A]									= NegEndLimit;   
	uZphas[HEAD_Z1_A]										= 0;					
	dHomeClrTime[HEAD_Z1_A]									= 2000.0;		
	dHomeOffset[HEAD_Z1_A]									= 1.0;	

	//Z2-Axis
	nHmDir[HEAD_Z2_A]										= 0;
	uHomeSignal[HEAD_Z2_A]									= NegEndLimit;   
	uZphas[HEAD_Z2_A]										= 0;					
	dHomeClrTime[HEAD_Z2_A]									= 2000.0;		
	dHomeOffset[HEAD_Z2_A]									= 1.0;	

	//Z3-Axis
	nHmDir[HEAD_Z3_A]										= 0;
	uHomeSignal[HEAD_Z3_A]									= NegEndLimit;   
	uZphas[HEAD_Z3_A]										= 0;					
	dHomeClrTime[HEAD_Z3_A]									= 2000.0;		
	dHomeOffset[HEAD_Z3_A]									= 1.0;	

	//Z4-Axis
	nHmDir[HEAD_Z4_A]										= 0;
	uHomeSignal[HEAD_Z4_A]									= NegEndLimit;   
	uZphas[HEAD_Z4_A]										= 0;					
	dHomeClrTime[HEAD_Z4_A]									= 2000.0;		
	dHomeOffset[HEAD_Z4_A]									= 1.0;	


	// 원점검색시 사용될 속도를 설정
	double dVelFirst[AXIS_CNT_ALL];    // 1단계에서의 속도
	double dVelSecond[AXIS_CNT_ALL];   // 2단계에서의 속도
	double dVelThird[AXIS_CNT_ALL];    // 3단계에서의 속도
	double dvelLast[AXIS_CNT_ALL];     // index검색및 정밀하게 검색하기위한 속도 (Offset값 이동시 적용)
	double dAccFirst[AXIS_CNT_ALL];    // 1단계에서의 가속도
	double dAccSecond[AXIS_CNT_ALL];	// 2단계에서의 가속도

	// 축별로 계속.....
	//X-Axis
	dVelFirst[HEAD_X_A]								= 15; 
	dVelSecond[HEAD_X_A]							= 1;
	dVelThird[HEAD_X_A]								= 1; 
	dvelLast[HEAD_X_A]								= 1;  
	dAccFirst[HEAD_X_A]								= 50; 
	dAccSecond[HEAD_X_A]							= 50;

	//Y-Axis
	dVelFirst[HEAD_Y_A]								= 50; 
	dVelSecond[HEAD_Y_A]							= 1;
	dVelThird[HEAD_Y_A]								= 1; 
	dvelLast[HEAD_Y_A]								= 1;  
	dAccFirst[HEAD_Y_A]								= 500; 
	dAccSecond[HEAD_Y_A]							= 50;

	//Z1-Axis
	dVelFirst[HEAD_Z1_A]							= 15; 
	dVelSecond[HEAD_Z1_A]							= 10;
	dVelThird[HEAD_Z1_A]							= 1; 
	dvelLast[HEAD_Z1_A]								= 1;  
	dAccFirst[HEAD_Z1_A]							= 50; 
	dAccSecond[HEAD_Z1_A]							= 50;

	//Z2-Axis
	dVelFirst[HEAD_Z2_A]							= 15; 
	dVelSecond[HEAD_Z2_A]							= 10;
	dVelThird[HEAD_Z2_A]							= 1; 
	dvelLast[HEAD_Z2_A]								= 1;  
	dAccFirst[HEAD_Z2_A]							= 50; 
	dAccSecond[HEAD_Z2_A]							= 50;

	//Z3-Axis
	dVelFirst[HEAD_Z3_A]							= 15; 
	dVelSecond[HEAD_Z3_A]							= 10;
	dVelThird[HEAD_Z3_A]							= 1; 
	dvelLast[HEAD_Z3_A]								= 1;  
	dAccFirst[HEAD_Z3_A]							= 50; 
	dAccSecond[HEAD_Z3_A]							= 50;

	//Z4-Axis
	dVelFirst[HEAD_Z4_A]							= 15; 
	dVelSecond[HEAD_Z4_A]							= 10;
	dVelThird[HEAD_Z4_A]							= 1; 
	dvelLast[HEAD_Z4_A]								= 1;  
	dAccFirst[HEAD_Z4_A]							= 50; 
	dAccSecond[HEAD_Z4_A]							= 50;



	for(long lAxisNo = 0; lAxisNo < AXIS_CNT_ALL; lAxisNo++)
	{
		// 해당 축의 원점검색을 수행하기 위해서는 반드시 원점 검색관련 파라메타들이 설정되어 있어야 됩니다. 
		// 만약 MotionPara설정 파일을 이용해 초기화가 정상적으로 수행됐다면 별도의 설정은 필요하지 않다. 
		// 원점검색 방법 설정에는 검색 진행방향, 원점으로 사용할 신호, 원점센서 Active Level, 엔코더 Z상 검출 여부 등을 설정 한다.
		// 주의사항 : 레벨을 잘못 설정시 -방향으로 설정해도  +방향으로 동작할수 있으며, 홈을 찾는데 있어 문제가 될수있다.
		// (자세한 내용은 AxmMotSaveParaAll 설명 부분 참조)
		// 홈레벨은 AxmSignalSetHomeLevel 사용한다.
		// HClrTim : HomeClear Time : 원점 검색 Encoder 값 Set하기 위한 대기시간 
		// HmDir(홈 방향): DIR_CCW (0) -방향 , DIR_CW(1) +방향
		// HOffset - 원점검출후 이동거리.
		// uZphas: 1차 원점검색 완료 후 엔코더 Z상 검출 유무 설정  0: 사용안함 , 1: HmDir과 반대 방향, 2: HmDir과 같은 방향
		// HmSig :  PosEndLimit(0) -> +Limit
		//          NegEndLimit(1) -> -Limit
		//          HomeSensor (4) -> 원점센서(범용 입력 0)
		AxmHomeSetMethod(lAxisNo
			,nHmDir[lAxisNo]
		,uHomeSignal[lAxisNo]
		,uZphas[lAxisNo]
		,dHomeClrTime[lAxisNo]
		,dHomeOffset[lAxisNo]);

		// 원점을 빠르고 정밀하게 검색하기 위해 여러 단계의 스탭으로 검출한다. 이때 각 스탭에 사용 될 속도를 설정한다. 
		// 이 속도들의 설정값에 따라 원점검색 시간과, 원점검색 정밀도가 결정된다. 
		// 각 스탭별 속도들을 적절히 바꿔가면서 각 축의 원점검색 속도를 설정하면 된다. 
		// (자세한 내용은 AxmMotSaveParaAll 설명 부분 참조)
		// 원점검색시 사용될 속도를 설정하는 함수
		// [dVelFirst]- 1차구동속도   [dVelSecond]-검출후속도   [dVelThird]- 마지막 속도  [dvelLast]- index검색및 정밀하게 검색하기위해. 
		// [dAccFirst]- 1차구동가속도 [dAccSecond]-검출후가속도  
		
		AxmHomeSetVel(lAxisNo
			,dVelFirst[lAxisNo]
		,dVelSecond[lAxisNo]
		,dVelThird[lAxisNo]
		,dvelLast[lAxisNo]
		,dAccFirst[lAxisNo]
		,dAccSecond[lAxisNo]);
	}

	//by shin//2018.11.27//
	//Inposition Range Set//
	double dInposRange = 10; //±5pulse
	for(long lAxisNo = 0; lAxisNo < AXIS_CNT_ALL; lAxisNo++)
	{
		AxmSignalSetInposRange(lAxisNo, dInposRange);
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////

BOOL CDevice_Motion_AJIN::HomeStart(long lAxisNo)
{
	AxmHomeSetStart(lAxisNo);

	return TRUE;
}

DWORD CDevice_Motion_AJIN::GetHomeState(long lAxisNo)
{
	// uHomeResult 설정
	// HOME_SUCCESS          = 0x01    // 홈 완료
	// HOME_SEARCHING        = 0x02    // 홈검색중
	// HOME_ERR_GNT_RANGE    = 0x10    // 홈 검색 범위를 벗어났을경우
	// HOME_ERR_USER_BREAK   = 0x11    // 속도 유저가 임의로 정지명령을 내렸을경우
	// HOME_ERR_VELOCITY     = 0x12    // 속도 설정 잘못했을경우
	// HOME_ERR_AMP_FAULT    = 0x13    // 서보팩 알람 발생 에러
	// HOME_ERR_NEG_LIMIT    = 0x14    // (-)방향 구동중 (+)리미트 센서 감지 에러    
	// HOME_ERR_POS_LIMIT    = 0x15    // (+)방향 구동중 (-)리미트 센서 감지 에러
	// HOME_ERR_NOT_DETECT   = 0x16    // 지정한 신호 검출하지 못 할 경우 에러
	// HOME_ERR_UNKNOWN      = 0xFF

	DWORD uHomeResult;
	AxmHomeGetResult(lAxisNo,&uHomeResult);
	/*
	CString strTempAxisStatus = _T("");

	switch(uHomeResult)
	{
	case HOME_SUCCESS:
	{		
	;
	}
	break;
	case HOME_SEARCHING:
	{

	}
	break;
	case HOME_ERR_GNT_RANGE:
	{
	strLog.Format(_T("[MOTION] %s[%d]  Home Sequence Error - HOME_ERR_GNT_RANGE"), m_strAxisName[lAxisNo], lAxisNo);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);
	}
	break;
	case HOME_ERR_USER_BREAK:
	{
	strLog.Format(_T("[MOTION] %s[%d]  Home Sequence Error - HOME_ERR_USER_BREAK"), m_strAxisName[lAxisNo], lAxisNo);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);
	}
	break;
	case HOME_ERR_VELOCITY:
	{
	strLog.Format(_T("[MOTION] %s[%d]  Home Sequence Error - HOME_ERR_VELOCITY"), m_strAxisName[lAxisNo], lAxisNo);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);
	}
	break;
	case HOME_ERR_AMP_FAULT:
	{
	strLog.Format(_T("[MOTION] %s[%d]  Home Sequence Error - HOME_ERR_AMP_FAULT"), m_strAxisName[lAxisNo], lAxisNo);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);
	}
	break;
	case HOME_ERR_NEG_LIMIT:
	{
	strLog.Format(_T("[MOTION] %s[%d]  Home Sequence Error - HOME_ERR_NEG_LIMIT"), m_strAxisName[lAxisNo], lAxisNo);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);
	}
	break;
	case HOME_ERR_POS_LIMIT:
	{
	strLog.Format(_T("[MOTION] %s[%d]  Home Sequence Error - HOME_ERR_POS_LIMIT"), m_strAxisName[lAxisNo], lAxisNo);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);
	}
	break;
	case HOME_ERR_NOT_DETECT:
	{
	strLog.Format(_T("[MOTION] %s[%d]  Home Sequence Error - HOME_ERR_NOT_DETECT"), m_strAxisName[lAxisNo], lAxisNo);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);
	}
	break;
	case HOME_ERR_UNKNOWN:
	{
	strLog.Format(_T("[MOTION] %s[%d]  Home Sequence Error - HOME_ERR_UNKNOWN"), m_strAxisName[lAxisNo], lAxisNo);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);
	}
	break;
	default:
	break;
	}
	*/
	return uHomeResult;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



BOOL CDevice_Motion_AJIN::GetIsMotion(long lAxisNo)
{

	DWORD uResult;

	AxmStatusReadMotion(lAxisNo, &uResult);

	 
	if( (uResult&QIDRIVE_STATUS_0) == QIDRIVE_STATUS_0 )
	{
		return TRUE;
	}

	return FALSE;

}

BOOL CDevice_Motion_AJIN::ServoEnable(long lAxisNo, BOOL bServoOn)
{
	AxmSignalServoOn(lAxisNo, bServoOn);
	return TRUE;
}

BOOL CDevice_Motion_AJIN::CheckServoEnable(long lAxisNo)
{
	DWORD level;
	AxmSignalIsServoOn(lAxisNo, &level);
	if(level)
		return TRUE;
	else
		return FALSE;
	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void CDevice_Motion_AJIN::SetHWNegLimit_Polarity(long iAxisNo, BOOL bLevel)
{
	uNegativeStatus = bLevel;
	AxmSignalReadLimit(iAxisNo, &uPositiveStatus, &uNegativeStatus);
}

void CDevice_Motion_AJIN::SetHWPosLimit_Polarity(long iAxisNo, BOOL bLevel)
{
	uPositiveStatus = bLevel;
	AxmSignalReadLimit(iAxisNo, &uPositiveStatus, &uNegativeStatus);
}

double CDevice_Motion_AJIN::GetDacLevel(long lAxisNo)
{
	return FALSE;
}

BOOL CDevice_Motion_AJIN::SetVelocity(long lAxisNo)
{
	return FALSE;
}

BOOL CDevice_Motion_AJIN::SetAcceleration(long lAxisNo)
{
	return FALSE;
}

BOOL CDevice_Motion_AJIN::SetDeceleration(long lAxisNo)
{
	return FALSE;
}

BOOL CDevice_Motion_AJIN::SetJerk(long lAxisNo)
{
	return FALSE;
}

double 	CDevice_Motion_AJIN::GetDevice_MotionFlag(long lAxisNo)
{
	double AnalogInputs_First = 1.0;


	return AnalogInputs_First;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL CDevice_Motion_AJIN::CheckServoAlarm(long lAxisNo)
{
	//if(m_bEncoderUse[lAxisNo] == TRUE)
	//{
	//	;
	//}

	DWORD upStatus;
	//AxmSignalGetServoAlarm(lAxisNo, &upStatus);
	AxmSignalReadServoAlarm(lAxisNo, &upStatus);


	if(lAxisNo == HEAD_Z1_A || lAxisNo == HEAD_Z2_A || lAxisNo == HEAD_Z3_A || lAxisNo == HEAD_Z4_A) //CIPG 본딩 축 상태 확인 후 설정 필요..
	{
		if(upStatus == ACTIVE) 
		{
			return TRUE;
		}
		else 
		{
			return FALSE;
		}
	}
	else
	{
		if(upStatus == ACTIVE)
		{
			return TRUE;
		}
		else
		{
			return FALSE;
		}
	}

	return FALSE;
}

BOOL CDevice_Motion_AJIN::ServoAlarmReset(long lAxisNo)
{
	AxmSignalServoAlarmReset(lAxisNo, ENABLE);
	Sleep(200);
	AxmSignalServoAlarmReset(lAxisNo, DISABLE);

	return TRUE;
}

BOOL CDevice_Motion_AJIN::ServoAlarmResetAll()
{
	long lAxisNo;

	for(lAxisNo = 0; lAxisNo < AXIS_CNT_ALL; lAxisNo++)
	{
		AxmSignalServoAlarmReset(lAxisNo, ENABLE);
		Sleep(200);
		AxmSignalServoAlarmReset(lAxisNo, DISABLE);
	}

	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int CDevice_Motion_AJIN::CheckAmpState(long lAxisNo)
{
	return 0;
}

BOOL CDevice_Motion_AJIN::CheckAxisRun(long lAxisNo)
{
	DWORD wBusyStatus;
	AxmStatusReadInMotion(lAxisNo, &wBusyStatus);

	if(wBusyStatus)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}

	return TRUE;
}

BOOL CDevice_Motion_AJIN::CheckHomeEnd(long lAxisNo)
{
	DWORD uHomeResult;
	AxmHomeGetResult(lAxisNo, &uHomeResult);

	if(uHomeResult == HOME_SUCCESS)
	{
		//strLog.Format("[MOTION] Home 완료 축번호 : %d", lAxisNo);
		//g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T(strLog));

		return TRUE;
	}

	//strLog.Format("[MOTION] Home 실패 축번호 :%d", lAxisNo);
	//g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);

	return FALSE;
}

int CDevice_Motion_AJIN::SetHomeState(long lAxisNo, int nStatus)
{
	return 0;
}

int CDevice_Motion_AJIN::CheckLimitSensor(long lAxisNo, int No)
{
	DWORD upPositiveStatus;
	DWORD upNegativeStatus;
	// 지정축의 end limit sensor의 입력 상태를 반환한다.
	AxmSignalReadLimit(lAxisNo, &upPositiveStatus, &upNegativeStatus);

	if(No == ERR_ALL_LIMIT && upPositiveStatus && upNegativeStatus)
	{
		return ERR_ALL_LIMIT;
	}

	if (No == ERR_P_LIMIT && upPositiveStatus)
	{
		return ERR_P_LIMIT;
	} 

	if (No == ERR_N_LIMIT && upNegativeStatus)
	{
		return ERR_N_LIMIT;
	}

	return FALSE;
}

int CDevice_Motion_AJIN::CheckMotorError(long lAxisNo)
{
	return 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void CDevice_Motion_AJIN::ServoClearPosition(long lAxisNo)
{
//	if(AxmInfoIsInvalidAxisNo(lAxisNo))
//	{
		AxmStatusSetCmdPos(lAxisNo, 0.0);
		AxmStatusSetActPos(lAxisNo, 0.0);
//	}

	return ;
}

BOOL CDevice_Motion_AJIN::ServoClearPositionAll()
{
	//long lAxisNo;

	//Screw 모터 pulse 쌓이는 것 방지
	//for(lAxisNo = 0; lAxisNo < HEAD_MAX; lAxisNo++)
	//{
	//	ServoClearPosition(axisS[lAxisNo]);
	//}
	
	return TRUE;
}

double CDevice_Motion_AJIN::GetCommandPos(long lAxisNo)
{
	double Pos = 0.0;
	AxmStatusGetCmdPos(lAxisNo, &Pos);
	return Pos;
}

double CDevice_Motion_AJIN::GetActualPos(long lAxisNo)
{
	double Pos = 0.0;
	AxmStatusGetActPos(lAxisNo, &Pos);
	return Pos;
}

double CDevice_Motion_AJIN::GetActualVel( long lAxisNo)
{
	double velocity = 0.0;
	AxmStatusReadVel(lAxisNo, &velocity);
	return velocity;
}

BOOL CDevice_Motion_AJIN::SetCommandPos(long lAxisNo, double dPos)
{
	AxmStatusSetCmdPos(lAxisNo, dPos);
	AxmStatusSetActPos(lAxisNo, dPos);
	return TRUE;
}

BOOL CDevice_Motion_AJIN::SetMaxVel(long lAxisNo, double dVel)
{
	AxmMotSetMaxVel(lAxisNo, dVel);
	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void CDevice_Motion_AJIN::MoveStop(long lAxisNo)
{
	//double dDecel = 100.0;
	
	//AxmMoveStop(lAxisNo, dDecel);	
	AxmMoveSStop(lAxisNo);	


//	AxmMoveEStop(lAxisNo);
	//return ;
}

void CDevice_Motion_AJIN::MoveStop_All()
{
	long lAxisNo;
	for(lAxisNo = 0; lAxisNo < AXIS_CNT_ALL; lAxisNo++)
	{
		MoveStop(lAxisNo); //AxmMoveStop(lAxisNo, 100.0f);
	}
	return ;
}

void CDevice_Motion_AJIN::MoveStop_Emg()
{
	long lAxisNo;
	for(lAxisNo = 0; lAxisNo < AXIS_CNT_ALL; lAxisNo++)
	{
		AxmMoveEStop(lAxisNo); 
	}
	return ;


//	AxmMoveEStop(lAxisNo);
}

void CDevice_Motion_AJIN::MoveStop_Emg(long lAxisNo)
{
	AxmMoveEStop(lAxisNo); 
	return ;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// *---------------------------------------------------------------------------------------------------------------------------------------------*
// l	// 지정 축의 이동 거리 계산 모드를 설정한다.
// l	//uAbsRelMode : POS_ABS_MODE '0' - 절대 좌표계
// l	//              POS_REL_MODE '1' - 상대 좌표계
// l	DWORD    __stdcall AxmMotSetAbsRelMode(long lAxisNo, DWORD uAbsRelMode);
// l	
// l	// 설정한 거리만큼 또는 위치까지 이동한다.
// l	// 지정 축의 절대 좌표/ 상대좌표 로 설정된 위치까지 설정된 속도와 가속율로 구동을 한다.
// l	// 속도 프로파일은 AxmMotSetProfileMode 함수에서 설정한다.
// l	// 펄스가 출력되는 시점에서 함수를 벗어난다.
// l	// AxmMotSetAccelUnit(lAxisNo, 1) 일경우 dAccel -> dAccelTime , dDecel -> dDecelTime 으로 바뀐다.
// l	DWORD    __stdcall AxmMoveStartPos(long lAxisNo, double dPos, double dVel, double dAccel, double dDecel);
// l	
// l	// 파라메타 28 - 31번까지 사용자가 프로그램내에서  이 함수를 이용해 설정 한다
// l	DWORD    __stdcall AxmMotSetParaLoad(long lAxisNo, double dInitPos, double dInitVel, double dInitAccel, double dInitDecel); 
// l	
// l	DWORD    __stdcall AxmMotSetAbsRelMode(long lAxisNo, DWORD uAbsRelMode);
// l	DWORD    __stdcall AxmMoveStartPos(long lAxisNo, double dPos, double dVel, double dAccelTime_Sec, double dDecelTime_Sec);
// l	DWORD    __stdcall AxmMotSetParaLoad(long lAxisNo, double dInitPos, double dInitVel, double dInitAccel, double dInitDecel);
// *---------------------------------------------------------------------------------------------------------------------------------------------*
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL CDevice_Motion_AJIN::MoveJog(long lAxisNo, double speed, double acc, double dec, int dir) //shshin
{
	if(dir == 1) // (+)
	{	
		AxmMoveVel(lAxisNo, speed, acc, dec);
	}
	else // (-)
	{
		AxmMoveVel(lAxisNo, (-1)*speed, acc, dec);
	}

	return TRUE;
}

BOOL CDevice_Motion_AJIN::MoveInc(long lAxisNo, double dist, double vel, double acc, double dec, double jerk, WORD wait)
{	
	double dAccel	= acc;
	double dDecel	= dec;

	AxmMotSetAbsRelMode(lAxisNo, POS_REL_MODE);

	AxmMoveStartPos(lAxisNo, dist, vel, dAccel, dDecel);

	return TRUE;
}

BOOL CDevice_Motion_AJIN::MoveIncMulti(WORD nAxisCount, long *axis_in, double *pos_in, double *vel_in, 
									   double *acc_in, double *dec_in, double *jerk_in, WORD wait)
{
	int i=0;
	long	lAxis[32] = {0,};
	double	dMPos[32] = {0.0,}, dMVel[32] = {0.0,}, dMAcc[32] = {0.0,}, dMDec[32] = {0.0,};

	for(i = 0 ; i < nAxisCount ; i++)
	{
		lAxis[i] = axis_in[i];

		dMPos[i] = pos_in[i];
		dMVel[i] = vel_in[i];
		dMAcc[i] = acc_in[i];
		dMDec[i] = dec_in[i];

		AxmMotSetAbsRelMode(axis_in[i], POS_REL_MODE);
	}

	AxmMoveStartMultiPos(nAxisCount, lAxis, dMPos, dMVel, dMAcc, dMDec);

	return TRUE;
}

BOOL CDevice_Motion_AJIN::MoveIncLinear(WORD nAxisCount, long *lAxisNo, double *dist, double vel, double acc, double dec, double jerk, WORD wait)
{
	CString strMsg;
	long    lAxis[2];
	double  dPos[2] = {{0.0},};
	DWORD	uErrorCode;
	int COORD_NO = 0;

	for (int i = 0; i < nAxisCount; i++)
	{
		lAxis[i] = lAxisNo[i];
		dPos[i] = dist[i];
	}

	COORD_NO = lAxis[0];

	AxmContiSetAxisMap(COORD_NO, nAxisCount, lAxis);
	AxmContiWriteClear(COORD_NO);

	//SetCoordMovePara();
	//ProfileMode: '0' - symmetry Trapezode
	//             '1' - asymmetry Trapezode
	//             '2' - symmetry Quasi-S Curve
	//             '3' - symmetry S Curve
	//             '4' - asymmetry S Curve

	//AxmContiSetAbsRelMode(COORD_NO, POS_ABS_MODE);
	AxmContiSetAbsRelMode(COORD_NO, POS_REL_MODE);

	uErrorCode = AxmLineMove(COORD_NO, dPos, vel, acc, dec);

	strMsg.Format("[Motion] Linear Error Code: %d", uErrorCode);
	if(uErrorCode != AXT_RT_SUCCESS)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strMsg);
//		AfxMessageBox(strMsg);
		return FALSE;
	}

	return TRUE;
}

BOOL CDevice_Motion_AJIN::MoveAbsLinear(WORD nAxisCount, long *lAxisNo, double *dist, double vel, double acc, double dec, double jerk, WORD wait)
{
	CString strMsg;
	long    lAxis[3];
	double  dPos[3] = {{0.0},};
	DWORD	uErrorCode;
	int COORD_NO = 0;

	for (int i = 0; i < nAxisCount; i++)
	{
		lAxis[i] = lAxisNo[i];
		dPos[i] = dist[i];
	}

	COORD_NO = lAxis[0];

	//SetCoordMovePara();
	//ProfileMode: '0' - symmetry Trapezode
	//             '1' - asymmetry Trapezode
	//             '2' - symmetry Quasi-S Curve
	//             '3' - symmetry S Curve
	//             '4' - asymmetry S Curve

	//AxmContiSetAbsRelMode(COORD_NO, POS_REL_MODE);

	uErrorCode = AxmLineMove(COORD_NO, dPos, vel, acc, dec);

	strMsg.Format("[Motion] Linear Error Code: %d", uErrorCode);	
	if(uErrorCode != AXT_RT_SUCCESS)	
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strMsg);
//		AfxMessageBox(strMsg);
		return FALSE;
	}

	return TRUE;
}

//YJCHO	
BOOL CDevice_Motion_AJIN::MoveAbsLinear_4Axis(WORD nAxisCount, long *lAxisNo, double *dist, double vel, double acc, double dec, double jerk, WORD wait)
{
	long    lAxis[4];
	double  dPos[4] = {{0.0},};


	CString strMsg;
	DWORD	uErrorCode;
	int COORD_NO = 0;

	for (int i = 0; i < nAxisCount; i++)
	{
		lAxis[i] = lAxisNo[i];
		dPos[i] = dist[i];
	}

	COORD_NO = lAxis[0];

	// AxmLineMoveWithAxes( MapID, Main Axis Number,  All Sync Axis, All Sync Pos,....)
	uErrorCode =AxmLineMoveWithAxes(COORD_NO, 2, lAxis, dPos, vel, acc, dec);

	strMsg.Format("[Motion] Linear Error Code: %d", uErrorCode);	
	if(uErrorCode != AXT_RT_SUCCESS)	
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strMsg);
		return FALSE;
	}

	return TRUE;
}


BOOL CDevice_Motion_AJIN::MoveCirCleMid(WORD nAxisCount,long *lAxisNo, double *pos_mid, double *pos_end, double vel_in, double acc, double dec, DWORD uCWDir, WORD wait)
{
	CString strMsg;
	long    lAxis[2];
	double  dPos_Mid[2] = {{0.0},};
	double	dPos_End[2] = {(0.0),};
	DWORD	uErrorCode;
	int COORD_NO = 0;

	for (int i = 0; i < nAxisCount; i++)
	{
		lAxis[i] = lAxisNo[i];
		dPos_Mid[i] = pos_mid[i];
		dPos_End[i] = pos_end[i];
	}

	COORD_NO = lAxis[0];

	//AxmContiSetAxisMap(COORD_NO, nAxisCount, lAxis);
	//AxmContiWriteClear(COORD_NO);

	////SetCoordMovePara();
	////ProfileMode: '0' - symmetry Trapezode
	////             '1' - asymmetry Trapezode
	////             '2' - symmetry Quasi-S Curve
	////             '3' - symmetry S Curve
	////             '4' - asymmetry S Curve

	//AxmContiSetAbsRelMode(COORD_NO, POS_ABS_MODE);
	////AxmContiSetAbsRelMode(COORD_NO, POS_REL_MODE);

	uErrorCode = AxmCircleCenterMove(COORD_NO, lAxis, dPos_Mid, dPos_End ,vel_in, acc, dec, 1);

	strMsg.Format("[Motion] Linear Error Code: %d", uErrorCode);	
	if(uErrorCode != AXT_RT_SUCCESS)	
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strMsg);
//		AfxMessageBox(strMsg);
		return FALSE;
	}

	return TRUE;
}


BOOL CDevice_Motion_AJIN::MoveAbsRealCirCle(WORD nAxisCount, long *lAxisNo, double *distCenter, double distAngle, double vel, double acc, double dec, double jerk, WORD wait)
{
	long    lAxis[4];
	double dCenPos[4] = {{0.0},};

	CString strMsg;
	DWORD	uErrorCode;
	int COORD_NO = 0;
	DWORD uCWDIR = 1; // [0] Ccw방향 [1] Cw방향   //시계방향

	if(distAngle < 0)
	{
		distAngle = fabs(distAngle);
		uCWDIR = 0;
	}

	for (int i = 0; i < nAxisCount; i++)
	{
		lAxis[i] = lAxisNo[i];
		dCenPos[i] = distCenter[i];
	}

	COORD_NO = lAxis[0];

//	DWORD uProfileMode = 3;
	double dAngle = 360;
	dAngle = distAngle;

	long lArraySize = 2; // XY 2축 보간 
	long lArcCircle = 1;

	//AxmContiWriteClear(COORD_NO);
	//AxmContiSetAxisMap(COORD_NO, (long)nAxisCount, lAxis);

	//AxmContiSetAbsRelMode(COORD_NO, POS_REL_MODE);

	
	uErrorCode = AxmCircleAngleMoveWithAxes(COORD_NO, lArraySize, lAxis, dCenPos, dAngle, vel, acc, dec, uCWDIR);


	strMsg.Format("[Motion] Circle Error Code: %d", uErrorCode);	
	if(uErrorCode != AXT_RT_SUCCESS)	
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strMsg);
		return FALSE;
	}

	return TRUE;
}

BOOL CDevice_Motion_AJIN::MoveAbs(long lAxisNo, double pos, double vel, WORD wait)
{
	// 이 함수 사용할려면... 가감속 재정의 해서 사용해야함...
	double	dAccel		= 500.0f;
	double	dDecel		= 500.0f;

	AxmMotSetAbsRelMode(lAxisNo, POS_ABS_MODE);

	AxmMoveStartPos(lAxisNo, pos, vel, dAccel, dDecel);

	return TRUE;
}

BOOL CDevice_Motion_AJIN::MoveAbs(long lAxisNo, double pos, double vel, double acc, double dec, double jerk, WORD wait)
{
	double	dAccel		= acc;
	double	dDecel		= dec;

	AxmMotSetAbsRelMode(lAxisNo, POS_ABS_MODE);

	AxmMoveStartPos(lAxisNo, pos, vel, dAccel, dDecel);

	return TRUE;
}

BOOL CDevice_Motion_AJIN::MoveAbsMulti(WORD nAxisCount, long *axis_in, double *pos_in, double *vel_in, 
									   double *acc_in, double *dec_in, double *jerk_in, WORD wait)
{
	int i=0;
	long	lAxis[32] = {0,};
	double	dMPos[32] = {0.0,}, dMVel[32] = {0.0,}, dMAcc[32] = {0.0,}, dMDec[32] = {0.0,};

	for(i = 0 ; i < nAxisCount ; i++)
	{
		lAxis[i] = axis_in[i];

		dMPos[i] = pos_in[i];
		dMVel[i] = vel_in[i];
		dMAcc[i] = acc_in[i];
		dMDec[i] = dec_in[i];

		AxmMotSetAbsRelMode(axis_in[i], POS_ABS_MODE);
	}

	AxmMoveStartMultiPos(nAxisCount, lAxis, dMPos, dMVel, dMAcc, dMDec);
	//	AxmMotSetParaLoad(m_lAxis, dPosition, dVelocity, dAccel, dDecel);	

	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL CDevice_Motion_AJIN::CheckMotionDone(long lAxisNo)
{
	// 지정 축의 Inpositon 신호 사용 여부 및 신호 입력 레벨을 설정한다
	// uLevel : LOW(0), HIGH(1), UNUSED(2), USED(3)
	//DWORD    __stdcall AxmSignalSetInpos(long lAxisNo, DWORD uUse);
	// 지정 축의 Inpositon 신호 사용 여부 및 신호 입력 레벨을 반환한다.
	//DWORD    __stdcall AxmSignalGetInpos(long lAxisNo, DWORD *upUse);
	// 지정 축의 Inpositon 신호 입력 상태를 반환한다.
	//DWORD    __stdcall AxmSignalReadInpos(long lAxisNo, DWORD *upStatus);

	DWORD upStatus;
	//AxmSignalReadInpos (lAxisNo, &upStatus);
	AxmStatusReadInMotion(lAxisNo, &upStatus);
	if ( upStatus == HIGH )
	{
		return FALSE;
	} 
	else
	{
		return TRUE;
	}	

	return TRUE;
}

void CDevice_Motion_AJIN::SetBeginNode(WORD nAxisCount, long *lAxisNo)
{
	int COORD = 0;

	long lAxis[3];
	int COORD_NO = 0;
	DWORD IsContiMotion;

	////큐에 데이터 쌓기 시작 전 연속보간 함수 변수 확인 , Return == 1 이면 연속보간 중, 
	//AxmContiIsMotion(COORD_NO, &IsContiMotion);
	
	for (int i = 0; i < nAxisCount; i++)
	{
		lAxis[i] = lAxisNo[i];
	}

	COORD_NO = lAxis[0];

	//큐에 데이터 쌓기 시작 전 연속보간 함수 변수 확인 , Return == 1 이면 연속보간 중, 
	AxmContiIsMotion(COORD_NO, &IsContiMotion);


	AxmContiWriteClear(COORD_NO);
	
	AxmContiSetAxisMap(COORD_NO, nAxisCount, lAxis);
//	AxmContiWriteClear(COORD_NO);

	//SetCoordMovePara();
	//ProfileMode: '0' - symmetry Trapezode
	//             '1' - asymmetry Trapezode
	//             '2' - symmetry Quasi-S Curve
	//             '3' - symmetry S Curve
	//             '4' - asymmetry S Curve

	AxmContiSetAbsRelMode(COORD_NO, POS_ABS_MODE);
	//AxmContiSetAbsRelMode(COORD_NO, POS_REL_MODE);
	
	AxmContiBeginNode(COORD_NO);	
}
void CDevice_Motion_AJIN::SetEndNode(WORD nAxisCount, long *lAxisNo)
{
	
	long lAxis[3];
	int COORD_NO = 0;
	DWORD uProfileset = 0; // 자동가감속모드
	DWORD IsContiMotion;
	//long lpNodeNum1;

	for (int i = 0; i < nAxisCount; i++)
	{
		lAxis[i] = lAxisNo[i];
	}

	COORD_NO = lAxis[0];
	
	//큐에 데이터 값 전달 종료
	AxmContiEndNode(COORD_NO);	
	
	//연속 보간 시작 명령
	AxmContiStart(COORD_NO, uProfileset, 0);
	
	// 연속보간 동작 여부 확인 함수
	AxmContiIsMotion(COORD_NO, &IsContiMotion);
	

	//보간 종료 여부 확인을 위한 루프
	//while(1)
	//{		
	//	AxmContiIsMotion(COORD_NO, &IsContiMotion);
	//	AxmContiGetTotalNodeNum(0, &lpNodeNum1);
	//	if(IsContiMotion!=1)
	//	{
	//		//MessageBox("연속보간 종료");	
	//		break;
	//	}
	//}


	/*if(IsContiMotion)
	{
		//큐에 저장 된 노드의 수 확인
		AxmContiGetTotalNodeNum(0, &lpNodeNum1);
	
	}*/
	//AxmMoveSStop(COORD_NO);
	
}

//Dual Head 구동//보간 구동 종료 여부 확인//
void CDevice_Motion_AJIN::GetInterpolationComplete(WORD nAxisCount, long *lAxisNo)
{
	long lAxis[3];
	int COORD_NO = 0;
	DWORD IsContiMotion;
	long lpNodeNum1;

	for (int i = 0; i < nAxisCount; i++)
	{
		lAxis[i] = lAxisNo[i];
	}

	COORD_NO = lAxis[0];

	//보간 종료 여부 확인을 위한 루프
	while(1)
	{		
		AxmContiIsMotion(COORD_NO, &IsContiMotion);
		AxmContiGetTotalNodeNum(0, &lpNodeNum1);
		if(IsContiMotion!=1)
		{
			break;
		}
	}
}

void CDevice_Motion_AJIN::GetInterpolationComplete_4Axis(WORD nAxisCount, long *lAxisNo)
{
	long lAxis[4];
	int COORD_NO = 0;
	DWORD IsContiMotion;
	long lpNodeNum1;

	for (int i = 0; i < nAxisCount; i++)
	{
		lAxis[i] = lAxisNo[i];
	}

	COORD_NO = lAxis[0];

	//보간 종료 여부 확인을 위한 루프
	while(1)
	{		
		AxmContiIsMotion(COORD_NO, &IsContiMotion);
		AxmContiGetTotalNodeNum(0, &lpNodeNum1);
		if(IsContiMotion!=1)
		{
			break;
		}
	}
}

void CDevice_Motion_AJIN::SetBeginNode_4Axis(WORD nAxisCount, long *lAxisNo)//YJCHO
{
	int COORD = 0;

	long lAxis[4];
	int COORD_NO = 0;
	DWORD IsContiMotion;

	//큐에 데이터 쌓기 시작 전 연속보간 함수 변수 확인 , Return == 1 이면 연속보간 중, 
	
	for (int i = 0; i < nAxisCount; i++)
	{
		lAxis[i] = lAxisNo[i];
	}

	COORD_NO = lAxis[0];	

	AxmContiIsMotion(COORD_NO, &IsContiMotion);


	AxmContiWriteClear(COORD_NO);
	
	AxmContiSetAxisMap(COORD_NO, nAxisCount, lAxis);
//	AxmContiWriteClear(COORD_NO);

	//SetCoordMovePara();
	//ProfileMode: '0' - symmetry Trapezode
	//             '1' - asymmetry Trapezode
	//             '2' - symmetry Quasi-S Curve
	//             '3' - symmetry S Curve
	//             '4' - asymmetry S Curve

	AxmContiSetAbsRelMode(COORD_NO, POS_ABS_MODE);
	//AxmContiSetAbsRelMode(COORD_NO, POS_REL_MODE);
	
	AxmContiBeginNode(COORD_NO);	
}
void CDevice_Motion_AJIN::SetEndNode_4Axis(WORD nAxisCount, long *lAxisNo)//YJCHO
{
	
	long lAxis[4];
	int COORD_NO = 0;
	DWORD uProfileset = 0; // 자동가감속모드
	DWORD IsContiMotion;
	//long lpNodeNum1;

	for (int i = 0; i < nAxisCount; i++)
	{
		lAxis[i] = lAxisNo[i];
	}

	COORD_NO = lAxis[0];
	
	//큐에 데이터 값 전달 종료
	AxmContiEndNode(COORD_NO);	
	
	//연속 보간 시작 명령
	AxmContiStart(COORD_NO, uProfileset, 0);

	
	// 연속보간 동작 여부 확인 함수
	AxmContiIsMotion(COORD_NO, &IsContiMotion);
	

	//보간 종료 여부 확인을 위한 루프
	//while(1)
	//{		
	//	AxmContiIsMotion(COORD_NO, &IsContiMotion);
	//	AxmContiGetTotalNodeNum(0, &lpNodeNum1);
	//	if(IsContiMotion!=1)
	//	{
	//		//MessageBox("연속보간 종료");	
	//		break;
	//	}
	//}


	/*if(IsContiMotion)
	{
		//큐에 저장 된 노드의 수 확인
		AxmContiGetTotalNodeNum(0, &lpNodeNum1);
	
	}*/
	//AxmMoveSStop(COORD_NO);
	
}




//아진 Trigger 제어를 위한 함수 추가, 2018.05.01 오은환

#define CMDMODE					0
#define ACTMODE					1
#define AXIS_QUR(AXIS)			((AXIS) % 4)
#define SCR_CMD(AXIS, CMD)		(((CMD) << (AXIS_QUR(AXIS) * 8)) | (0xCFCFCFCF & ~(0x000000FF << (AXIS_QUR(AXIS) * 8))))
#define IO_EVENT_FULLCOUNT		2 
#define MAX_SCR_COUNT			10


int FloatToInt(float f)
{
	int i;

	_asm
	{
		fld f;
		fistp i;
	}
	return i;
}


UINT ContiIO_EventSet_Thread(LPVOID pFuncData)
{
	long	lDataCnt = 0;
	DWORD	dwData = 0;
	DWORD	wSCRCON, wSCRCMD;
	double  dDelayTime = 0;

	CDevice_Motion_AJIN *pClass = (CDevice_Motion_AJIN*)pFuncData; 
	long	lAxis = pClass->m_ContiIO.lAxis;
	long    lIOAxis = pClass->m_ContiIO.lIOAxis;

	lDataCnt = pClass->m_ContiIO.lDataCounter;
	dDelayTime = pClass->m_ContiIO.dDelayTime;

	while((pClass->m_bContiIOActiveThread) && (pClass->m_ContiIO.lSize > lDataCnt))
	{
		AxmGetCommandData32Qi(lAxis, QiSCRSTAT2Read, &dwData);
		dwData = (dwData & 0x00000f00) >> 8; 


		if(dwData < MAX_SCR_COUNT)
		{
			//=================================================================================================================== 1Cycle
			//비교기 변경.
			wSCRCON = QI_OPERATION_ONCE_RUN | 
				QI_INTERRUPT_GEN_DISABLE | 
				QI_OPERATION_EVENT_NONE|
				QI_SND_EVENT_AXIS(lAxis) |
				QI_FST_EVENT_AXIS(lAxis) |		
				QI_OPERATION_EVENT_2(EVENT_QIALWAYS) |
				QI_OPERATION_EVENT_1(EVENT_QIALWAYS);

			wSCRCMD = SCR_CMD(lAxis, QiCNTC5Write);
			AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD,pClass->m_ContiIO.pdwNodeNum[lDataCnt]);

			//Dummy
			wSCRCON = QI_OPERATION_ONCE_RUN | 
				QI_INTERRUPT_GEN_DISABLE | 
				QI_OPERATION_EVENT_NONE |
				QI_SND_EVENT_AXIS(lAxis) |
				QI_FST_EVENT_AXIS(lAxis) |		
				QI_OPERATION_EVENT_2(EVENT_QIALWAYS) |
				QI_OPERATION_EVENT_1(EVENT_QIALWAYS);

			wSCRCMD = SCR_CMD(lAxis, QiNoOperation_20);
			AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD,0);

			wSCRCON = QI_OPERATION_ONCE_RUN | 
				QI_INTERRUPT_GEN_DISABLE | 
				QI_OPERATION_EVENT_NONE |
				QI_SND_EVENT_AXIS(lAxis) |
				QI_FST_EVENT_AXIS(lAxis) |		
				QI_OPERATION_EVENT_2(EVENT_QIALWAYS) |
				QI_OPERATION_EVENT_1(EVENT_QIALWAYS);

			wSCRCMD = SCR_CMD(lAxis, QiNoOperation_20);
			AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD,0);


			if(dDelayTime > 0)		
			{
				//Script Event 초기 등록.
				wSCRCON = QI_OPERATION_ONCE_RUN | 
					QI_INTERRUPT_GEN_DISABLE | 
					QI_OPERATION_EVENT_OR |
					QI_SND_EVENT_AXIS(lAxis) |
					QI_FST_EVENT_AXIS(lAxis) |		
					QI_OPERATION_EVENT_2(EVENT_QINOOP) |
					QI_OPERATION_EVENT_1(EVENT_QICNT5E);

				wSCRCMD = SCR_CMD(lAxis, QiTMR2GENstart);
				AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD, 0);

				//Timer Event 
				wSCRCON = QI_OPERATION_ONCE_RUN | 
					QI_INTERRUPT_GEN_DISABLE | 
					QI_OPERATION_EVENT_OR |
					QI_SND_EVENT_AXIS(lAxis) |
					QI_FST_EVENT_AXIS(lAxis) |		
					QI_OPERATION_EVENT_2(EVENT_QINOOP)|
					QI_OPERATION_EVENT_1(EVENT_QITMR2EX);

				if(pClass->m_ContiIO.dwIoNum == 5)wSCRCMD = SCR_CMD(lIOAxis, QiTRGPWWrite);
				else wSCRCMD = SCR_CMD(lIOAxis, QiUIOWrite);

				AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD, pClass->m_ContiIO.pdwIOState[lDataCnt]);
				lDataCnt++;
			}
			else
			{
				//IO Event
				wSCRCON = QI_OPERATION_ONCE_RUN | 
					QI_INTERRUPT_GEN_DISABLE | 
					QI_OPERATION_EVENT_OR |
					QI_SND_EVENT_AXIS(lAxis) |
					QI_FST_EVENT_AXIS(lAxis) |		
					QI_OPERATION_EVENT_2(EVENT_QINOOP) |
					QI_OPERATION_EVENT_1(EVENT_QICNT5E);

				if(pClass->m_ContiIO.dwIoNum == 5)wSCRCMD = SCR_CMD(lIOAxis, QiTRGPWWrite);
				else wSCRCMD = SCR_CMD(lIOAxis, QiUIOWrite);

				AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD, pClass->m_ContiIO.pdwIOState[lDataCnt]);
				lDataCnt++;
			}

			//===================================================================================================================	
		}
		Sleep(1);
	}

	wSCRCON = QI_OPERATION_ONCE_RUN | 
		QI_INTERRUPT_GEN_DISABLE | 
		QI_OPERATION_EVENT_NONE |
		QI_SND_EVENT_AXIS(lAxis) |
		QI_FST_EVENT_AXIS(lAxis) |		
		QI_OPERATION_EVENT_2(EVENT_QIALWAYS) |
		QI_OPERATION_EVENT_1(EVENT_QIALWAYS);

	wSCRCMD = SCR_CMD(lAxis, QiCNTCF1Write);
	AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD, 25160);

	pClass->m_bContiIOActiveThread = false;
	pClass->m_hContiThread = NULL;
	return 0;
}


DWORD CDevice_Motion_AJIN::ContiIOSet(long lAxis, long lIOAxis, DWORD *pdwNodeNum, DWORD *pdwIOState, long lSize, DWORD dwIONum, double dDelayTime)
{
	DWORD	wSCRCON, wSCRCMD;	

	DWORD	dwTime;
	DWORD	dwTRTMCFRead = 0;

	DWORD	dwCounterRegiState;
	DWORD   dwIOState;

	long	lDataCnt = 0;
	unsigned long ThreadID;

	// Data Copy
	memcpy(m_ContiIO.pdwNodeNum,pdwNodeNum,sizeof(DWORD)*lSize);
	memcpy(m_ContiIO.pdwIOState,pdwIOState,sizeof(DWORD)*lSize);

	m_ContiIO.dwIoNum = dwIONum;
	m_ContiIO.lSize = lSize;
	m_ContiIO.lAxis = lAxis;
	m_ContiIO.lIOAxis = lIOAxis;
	m_ContiIO.dDelayTime = dDelayTime;

	//Timer#2 주기 설정
	dwTime = FloatToInt((dDelayTime / 1000.0) / (1.0 / 39321600));
	AxmSetCommandData32Qi(lAxis, QiTMRP2Write, dwTime);

	//Timer2 1번만 동작 설정.
	AxmGetCommandData32Qi(lAxis, QiTRTMCFRead, &dwTRTMCFRead);
	AxmSetCommandData32Qi(lAxis, QiTRTMCFWrite, (dwTRTMCFRead & 0xfffffdff));


	//Script2 Clear
	AxmSetCommandData16Qi(lAxis, QiINITSQWrite, 0x02);

	//IO State Set
	AxmGetCommandData32Qi(lIOAxis, QiUIORead, &dwIOState);
	for(int i = 0; i < lSize ; i++)
	{
		switch(m_ContiIO.dwIoNum)
		{
		case 2:
			if(pdwIOState[i])dwIOState = dwIOState | 0x00004;
			else dwIOState = dwIOState & 0xfffffffb;
			break;

		case 3:
			if(pdwIOState[i])dwIOState = dwIOState | 0x00008;
			else dwIOState = dwIOState & 0xfffffff7;
			break;

		case 4:
			if(pdwIOState[i])dwIOState = dwIOState | 0x00010;
			else dwIOState = dwIOState & 0xffffffef;
			break;

		case 5: // TRG

			AxmGetCommandData32Qi(lAxis, QiTRGPWRead, &dwIOState);
			dwIOState = dwIOState  & 0xffffffef;
			AxmSetCommandData32Qi(lAxis, QiTRGPWWrite, dwIOState);

			if(pdwIOState[i])dwIOState = dwIOState | 0x00010;
			else pdwIOState[i] = dwIOState & 0xffffffef;

			break;

		}
		m_ContiIO.pdwIOState[i] = dwIOState;
	}

	// Counter5 Interpolation Event Counter Set
	AxmSetCommandData32Qi(lAxis,QiCNT5Write,0);

	AxmGetCommandData32Qi(lAxis,QiCNTCF1Read,&dwCounterRegiState);
	dwCounterRegiState = (dwCounterRegiState & 0xffff8fff)| 0x00003000;
	dwCounterRegiState = (dwCounterRegiState & 0xff00ffff)| 0x00B30000; 
	AxmSetCommandData32Qi(lAxis,QiCNTCF1Write,dwCounterRegiState);

	//Counter 비교기 등록.
	AxmSetCommandData32Qi(lAxis, QiCNTC5Write, m_ContiIO.pdwNodeNum[lDataCnt]);

	if(dDelayTime > 0)		
	{
		//Script Event 초기 등록.
		wSCRCON = QI_OPERATION_ONCE_RUN | 
			QI_INTERRUPT_GEN_DISABLE | 
			QI_OPERATION_EVENT_OR |
			QI_SND_EVENT_AXIS(lAxis) |
			QI_FST_EVENT_AXIS(lAxis) |		
			QI_OPERATION_EVENT_2(EVENT_QINOOP) |
			QI_OPERATION_EVENT_1(EVENT_QICNT5E);

		wSCRCMD = SCR_CMD(lAxis, QiTMR2GENstart);
		AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD, 0);

		//Timer Event 
		wSCRCON = QI_OPERATION_ONCE_RUN | 
			QI_INTERRUPT_GEN_DISABLE | 
			QI_OPERATION_EVENT_OR |
			QI_SND_EVENT_AXIS(lAxis) |
			QI_FST_EVENT_AXIS(lAxis) |		
			QI_OPERATION_EVENT_2(EVENT_QINOOP)|
			QI_OPERATION_EVENT_1(EVENT_QITMR2EX);
		
		if(m_ContiIO.dwIoNum == 5)wSCRCMD = SCR_CMD(lIOAxis, QiTRGPWWrite);
		else wSCRCMD = SCR_CMD(lIOAxis, QiUIOWrite);

		AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD, m_ContiIO.pdwIOState[lDataCnt]);
		lDataCnt++;
	}
	else
	{
		//Script Event 초기 등록.
		wSCRCON = QI_OPERATION_ONCE_RUN | 
			QI_INTERRUPT_GEN_DISABLE | 
			QI_OPERATION_EVENT_OR |
			QI_SND_EVENT_AXIS(lAxis) |
			QI_FST_EVENT_AXIS(lAxis) |		
			QI_OPERATION_EVENT_2(EVENT_QINOOP) |
			QI_OPERATION_EVENT_1(EVENT_QICNT5E);

		if(m_ContiIO.dwIoNum == 5) 
			wSCRCMD = SCR_CMD(lIOAxis, QiTRGPWWrite);
		else 
			wSCRCMD = SCR_CMD(lIOAxis, QiUIOWrite);

		AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD, m_ContiIO.pdwIOState[lDataCnt]);
		lDataCnt++;
	}


	for(int i=1; i<m_ContiIO.lSize; i++)
	{
		//=================================================================================================================== 1Cycle
		//비교기 변경.
		wSCRCON = QI_OPERATION_ONCE_RUN | 
			QI_INTERRUPT_GEN_DISABLE | 
			QI_OPERATION_EVENT_NONE|
			QI_SND_EVENT_AXIS(lAxis) |
			QI_FST_EVENT_AXIS(lAxis) |		
			QI_OPERATION_EVENT_2(EVENT_QIALWAYS) |
			QI_OPERATION_EVENT_1(EVENT_QIALWAYS);

		wSCRCMD = SCR_CMD(lAxis, QiCNTC5Write);
		AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD,m_ContiIO.pdwNodeNum[i]);

		//Dummy
		wSCRCON = QI_OPERATION_ONCE_RUN | 
			QI_INTERRUPT_GEN_DISABLE | 
			QI_OPERATION_EVENT_NONE |
			QI_SND_EVENT_AXIS(lAxis) |
			QI_FST_EVENT_AXIS(lAxis) |		
			QI_OPERATION_EVENT_2(EVENT_QIALWAYS) |
			QI_OPERATION_EVENT_1(EVENT_QIALWAYS);

		wSCRCMD = SCR_CMD(lAxis, QiNoOperation_20);
		AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD,0);

		wSCRCON = QI_OPERATION_ONCE_RUN | 
			QI_INTERRUPT_GEN_DISABLE | 
			QI_OPERATION_EVENT_NONE |
			QI_SND_EVENT_AXIS(lAxis) |
			QI_FST_EVENT_AXIS(lAxis) |		
			QI_OPERATION_EVENT_2(EVENT_QIALWAYS) |
			QI_OPERATION_EVENT_1(EVENT_QIALWAYS);

		wSCRCMD = SCR_CMD(lAxis, QiNoOperation_20);
		AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD,0);

		
		if(dDelayTime > 0)		
		{
			//Script Event 초기 등록.
			wSCRCON = QI_OPERATION_ONCE_RUN | 
				QI_INTERRUPT_GEN_DISABLE | 
				QI_OPERATION_EVENT_OR |
				QI_SND_EVENT_AXIS(lAxis) |
				QI_FST_EVENT_AXIS(lAxis) |		
				QI_OPERATION_EVENT_2(EVENT_QINOOP) |
				QI_OPERATION_EVENT_1(EVENT_QICNT5E);

			wSCRCMD = SCR_CMD(lAxis, QiTMR2GENstart);
			AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD, 0);

			//Timer Event 
			wSCRCON = QI_OPERATION_ONCE_RUN | 
				QI_INTERRUPT_GEN_DISABLE | 
				QI_OPERATION_EVENT_OR |
				QI_SND_EVENT_AXIS(lAxis) |
				QI_FST_EVENT_AXIS(lAxis) |		
				QI_OPERATION_EVENT_2(EVENT_QINOOP)|
				QI_OPERATION_EVENT_1(EVENT_QITMR2EX);

			if(m_ContiIO.dwIoNum == 5)wSCRCMD = SCR_CMD(lIOAxis, QiTRGPWWrite);
			else wSCRCMD = SCR_CMD(lIOAxis, QiUIOWrite);

			AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD, m_ContiIO.pdwIOState[i]);
			lDataCnt++;
		}
		else
		{
			//IO Event
			wSCRCON = QI_OPERATION_ONCE_RUN | 
				QI_INTERRUPT_GEN_DISABLE | 
				QI_OPERATION_EVENT_OR |
				QI_SND_EVENT_AXIS(lAxis) |
				QI_FST_EVENT_AXIS(lAxis) |		
				QI_OPERATION_EVENT_2(EVENT_QINOOP) |
				QI_OPERATION_EVENT_1(EVENT_QICNT5E);

			if(m_ContiIO.dwIoNum == 5)wSCRCMD = SCR_CMD(lIOAxis, QiTRGPWWrite);
			else wSCRCMD = SCR_CMD(lIOAxis, QiUIOWrite);

			AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD, m_ContiIO.pdwIOState[i]);
			lDataCnt++;
		}

		//===================================================================================================================	
		if(lDataCnt == IO_EVENT_FULLCOUNT)break;
	}
	

	//Thread Start

	if(m_ContiIO.lSize > IO_EVENT_FULLCOUNT)
	{
 		m_ContiIO.lDataCounter = lDataCnt;
	 
 		if(!m_bContiIOActiveThread)
 		{
 			m_bContiIOActiveThread = TRUE;
 			if (m_hContiThread == NULL)
 				m_hContiThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)ContiIO_EventSet_Thread, this, NULL, &ThreadID);	
 		}
	}
	else
	{
		// Event Counter 원복. //25160
		wSCRCON = QI_OPERATION_ONCE_RUN | 
			QI_INTERRUPT_GEN_DISABLE | 
			QI_OPERATION_EVENT_NONE |
			QI_SND_EVENT_AXIS(lAxis) |
			QI_FST_EVENT_AXIS(lAxis) |		
			QI_OPERATION_EVENT_2(EVENT_QIALWAYS) |
			QI_OPERATION_EVENT_1(EVENT_QIALWAYS);

		wSCRCMD = SCR_CMD(lAxis, QiCNTCF1Write);
		AxmSetScriptCaptionQi(lAxis, QI_SCR_REG2, wSCRCON, wSCRCMD, 25160);
	}
	return 0;
}

DWORD CDevice_Motion_AJIN::ContiIOReSet(long lAxis)
{
	// Event Counter 원복. //25160
	AxmSetCommandData32Qi(lAxis, QiCNTCF1Write, 25160);
	m_bContiIOActiveThread = false;

	m_hContiThread = NULL;
	AxmSetCommandData16Qi(lAxis, QiINITSQWrite, 0x02);
	return 0;
}

//Gantry 제어함수 추가//...
BOOL CDevice_Motion_AJIN::GantrySet(long lMasterAxis, long lSlaveAxis)
{
	CString strMsg;
	DWORD	uErrorCode;
	
	/*long lMasterAxisNo = 0;
	long lSlaveAxisNo = 3;*/
	DWORD bSIHomeUse = FALSE;

	double dSIOffset = 0;
	double dSIOffsetRange = 10;
	

	//lMasterAxisNo = lMasterAxis;
	//lSlaveAxisNo = lSlaveAxis;

	uErrorCode = AxmGantrySetEnable(lMasterAxis, lSlaveAxis, bSIHomeUse, dSIOffset, dSIOffsetRange);


	strMsg.Format("[Motion] Gantry Set Error Code: %d", uErrorCode);	
	if(uErrorCode != AXT_RT_SUCCESS)	
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strMsg);
		return FALSE;
	}

	return TRUE;
}

//Gantry 제어함수 추가//...
BOOL CDevice_Motion_AJIN::GantryGet(long lMasterAxis)
{
	CString strMsg;
	DWORD	uErrorCode;
	
	DWORD uSIHomeUse, uGantryOn;

	double dSIOffset, dSIORange; 


	uErrorCode = AxmGantryGetEnable(lMasterAxis, &uSIHomeUse, &dSIOffset, &dSIORange, &uGantryOn);


	strMsg.Format("[Motion] Gantry Get Error Code: %d", uErrorCode);	
	if(uErrorCode != AXT_RT_SUCCESS)	
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strMsg);
		return FALSE;
	}
	else
	{
		//
		if((uSIHomeUse != 0) || (dSIOffset != 0.0) || (dSIORange != 10.0) || (uGantryOn != 1)) //정상적으로 Gantry Set이 안된경우...//
		{
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strMsg);

			return FALSE;
		}
		else 
		{
			return TRUE;
		}
	}	
}

BOOL CDevice_Motion_AJIN::GantrySetDisable(long lMasterAxis, long lSlaveAxis)
{
	CString strMsg;
	DWORD	uErrorCode;
	

	//lMasterAxisNo = lMasterAxis;
	//lSlaveAxisNo = lSlaveAxis;

	uErrorCode = AxmGantrySetDisable(lMasterAxis, lSlaveAxis);


	strMsg.Format("[Motion] Gantry Set Error Code: %d", uErrorCode);	
	if(uErrorCode != AXT_RT_SUCCESS)	
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strMsg);
		return FALSE;
	}

	return TRUE;


}

void CDevice_Motion_AJIN::ContiIO_Set(long lCoord, long lSize, long lModuleType, long* lpModuleNo, long* lpBit, long* lpOffOn, double* dpDistTime, long* lpDistTimeMode)
{
	AxmContiDigitalOutputBit(lCoord, lSize, lModuleType, lpModuleNo, lpBit, lpOffOn, dpDistTime, lpDistTimeMode);
}
