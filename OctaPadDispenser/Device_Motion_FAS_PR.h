#pragma once

#ifdef  _M_X64
#include "Device_Motion/FAS_PLUS_R/64Bit/ReturnCodes_Define.h"
#include "Device_Motion/FAS_PLUS_R/64Bit/MOTION_DEFINE.h"
#include "Device_Motion/FAS_PLUS_R/64Bit/MOTION_EziSERVO_DEFINE.h"
#include "Device_Motion/FAS_PLUS_R/64Bit/MOTION_EziSTEP_DEFINE.h"
#include "Device_Motion/FAS_PLUS_R/64Bit/COMM_Define.h"
#include "Device_Motion/FAS_PLUS_R/64Bit/FAS_EziMOTIONPlusR.h"
#pragma comment(lib, "Device_Motion/FAS_PLUS_R/64Bit/EziMOTIONPlusRx64.lib")

#else
#include "Device_Motion/FAS_PLUS_R/32Bit/ReturnCodes_Define.h"
//#include "Device_Motion/FAS_PLUS_R/32Bit/MOTION_DEFINE.h"
//#include "Device_Motion/FAS_PLUS_R/32Bit/MOTION_EziSERVO_DEFINE.h"
//#include "Device_Motion/FAS_PLUS_R/32Bit/MOTION_EziSTEP_DEFINE.h"
//#include "Device_Motion/FAS_PLUS_R/32Bit/COMM_Define.h"
#include "Device_Motion/FAS_PLUS_R/32Bit/FAS_EziMOTIONPlusR.h"
#pragma comment(lib, "EziMOTIONPlusR.lib")
//#pragma comment(lib, "Device_Motion/FAS_PLUS_R/32Bit/EziMOTIONPlusR.lib")
#endif

//=================================================================================================
// Init Parameter // 반드시 모션 초기화 이전에 아래 값을 모두 지정해야 함. // mm 단위 입력
//=================================================================================================
typedef struct _INIT_PARAMETER {
	BYTE   nPortNumber;
	DWORD  dwBaudrate;

	int		RESOLUTION_1_CYCLE[32];	// 1회전을 위한 펄스 수
	double	DISTANCE_1_CYCLE[32];	// 1회전시 이동거리	
	BOOL	ENCODER_USE[32];		// 엔코더 사용 유무

	// Home //////////////////////////////////////////
	int		HOME_SPEED[32];
	int		HOME_SEARCHSPEED[32];
	int		HOME_ACCDECTIME[32];
	int		HOME_SEQUENCE[32];		// Home 방법 설정 0: Origin Sensor 1: Z Origin 2: Limit Origin 3: Torque Origin 4: Torque Z Origin
	int		HOME_DIRECTION[32];		// Homing Direction TRUE :CW , FAILSE : CCW
	int		HOME_OFFSET[32];
	int		HOME_POSITIONSET[32];
	//////////////////////////////////////////////////

	int		MOTOR_DIRECTION[32];		// Motor Direction TRUE :CW , FAILSE : CCW

} INIT_PARAMETER;


class CDevice_Motion_FAS_PR
{
public:
	CDevice_Motion_FAS_PR();
	virtual ~CDevice_Motion_FAS_PR();


public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Variable --------------------------//
	CRITICAL_SECTION critical_LockAxis;
	INIT_PARAMETER	m_InitParameter;

	BYTE   m_nPortNumber;
	DWORD  m_dwBaudrate;



	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Function --------------------------//	

	BOOL	Motion_Port_Open();
	BOOL	Motion_Port_Close();
	BOOL	Motion_Axis_Basic_Parameter();


	BOOL	Dio_OutBitWrite(unsigned short BitAddr, BOOL bOnOff);
	BOOL	Dio_OutBitRead(unsigned short BitAddr);
	BOOL	Dio_InBitRead(unsigned short BitAddr);


	BOOL	GetServoEnable(long lAxisNo);
	BOOL	ServoEnable(long lAxisNo, BOOL bServoON);
	BOOL	ServoEnableAll(BOOL bServoON);

	BOOL	Motion_Home_Start(long lAxisNo);

	BOOL	GetServoAlarm(long lAxisNo);
	BOOL	ServoAlarmReset(long lAxisNo);
	BOOL	ServoAlarmResetAll();
	void	ServoClearPosition(long lAxisNo);
	void	ServoClearPositionAll();

	BOOL	GetCommandPos(long lAxisNo, double* dPos, BOOL bGetPulseValue=FALSE);
	BOOL	SetCommandPos(long lAxisNo, double dPos, BOOL bSetPulseValue=FALSE);

	BOOL	GetActualPos(long lAxisNo, double* dPos, BOOL bGetPulseValue=FALSE);
	BOOL	GetActualVel(long lAxisNo, double* dPos);

	void	MoveStop(long lAxisNo);
	void	MoveStop_Emg(long lAxisNo);
	void	MoveStop_All();
	void	MoveStop_All_Emg();

	BOOL	GetAxisMotionEnd(long lAxisNo);
	BOOL	GetAxisState(long lAxisNo, BOOL* bError, BOOL* bHomeEnd, int* iLimit);

	BOOL	MoveInc(long lAxisNo, double dPos, double dVel, double dAccel, double dDecel, BYTE wait);
	BOOL	MoveAbs(long lAxisNo, double dPos, double dVel, double dAccel, double dDecel, BYTE wait);
	BOOL	MoveAbsMulti(WORD nAxisCount, long *lAxisNo, double *dPos, double *dVel, double *dAccel, double *dDecel, WORD wait);


	long	PosConvertermmtocnt(long lAxisNo, double pos);
	long	VelConvertermmtocnt(long lAxisNo, double vel);

	double	PosConvertercnttomm(long lAxisNo, long cnt);
	double	VelConvertercnttomm(long lAxisNo, long cnt);

	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

};
