#pragma once

#include "afxwin.h"
//#include "DefCommon_Motion.h"

//#define LOW                         0
//#define HIGH                        1
//#define NOUSED                      2
//#define USED                        3
//#define DISABLE                     0
//#define ENABLE                      1

class CDevice_Motion_AJIN : public CWnd
{
	DECLARE_DYNAMIC(CDevice_Motion_AJIN)

public:
	CDevice_Motion_AJIN();
	virtual ~CDevice_Motion_AJIN();


	////////////////////////////////////////////////////////////////////////////////////////
	// 	long	m_nHmDir[AXIS_CNT_ALL];			// 원점검색 1단계의 이동방향, (-)방향을 입력
	// 	DWORD	m_uBySignal[AXIS_CNT_ALL];		// 신호검색구동에서의 신호들을 사용
	// 	DWORD   m_uZphas[AXIS_CNT_ALL];			// Z상 검출유무, 1:검출, 0: 검출안함
	// 	double	m_dSpeed[AXIS_CNT_ALL];			// 원점검색 속도
	// 	double  m_dAcceltime[AXIS_CNT_ALL];		// 가속시간
	// 	double  m_dHomeOffset[AXIS_CNT_ALL];	// 원점검색이후, Offset값만큼 추가적으로 이동
	// 	UINT8	m_cMethods[AXIS_CNT_ALL][4];	// 원점검색 방법
	/////////////////////////////////////////////////////////////////////////////////////////

	// 외부에서 설정 가능하도록 입력 받는 변수 //////////////////////////////////////////////
	//지령값을 mm단위가 되도록 Setting. /////////////////////////////////////////////////////
	long m_lPulse[32];			// 1회전을 위한 펄스 수
	double m_dUnit[32];			// 1회전시 이동거리	
	BOOL m_bEncoderUse[32];		// 엔코더 사용 유무
	CString m_strAxisName[32];	// 각 축별 이름
	/////////////////////////////////////////////////////////////////////////////////////////

	CString strLog;

	DWORD uPositiveStatus;
	DWORD uNegativeStatus;


	//////////////////////////////////////////////////////////////////////////
	// Basic Function
	//////////////////////////////////////////////////////////////////////////

	BOOL	Motion_Library_Open_Reset();
	BOOL	Motion_Library_Open_NoReset();
	BOOL	Motion_Library_Close();
	BOOL	Motion_Module_Check_Exist();
	BOOL	Motion_Check_Axis_Status();
	long	Motion_Info_Get_Axis_Count();
	long	Motion_Info_Get_Module(int iBdNo, long lAxisNo);

	BOOL	Motion_Board_Init(int iBdNo, BOOL bBdInit);

	BOOL	Save_BoardParameter(char * pFileName);
	BOOL	Load_BoardParameter(char * pFileName);

	BOOL	Motion_Axis_Basic_Parameter(int iBdNum);
	BOOL	Motion_Axis_Home_Parameter(int iBdNum);

	BOOL	HomeStart(long lAxisNo);
	BOOL	CheckHomeEnd(long lAxisNo);

	BOOL	ServoEnable(long lAxisNo, BOOL bServoOn);
	BOOL	CheckServoEnable(long lAxisNo);
	DWORD	GetHomeState(long lAxisNo);

	void	SetHWNegLimit_Polarity(long iAxisNo, BOOL bLevel);
	void	SetHWPosLimit_Polarity(long iAxisNo, BOOL bLevel);
	double	GetDacLevel(long lAxisNo);
	BOOL   SetVelocity(long lAxisNo);
	BOOL   SetAcceleration(long lAxisNo);
	BOOL   SetDeceleration(long lAxisNo);
	BOOL   SetJerk(long lAxisNo);
	double 	GetDevice_MotionFlag(long lAxisNo);
	BOOL	CheckServoAlarm(long lAxisNo);
	BOOL	ServoAlarmReset(long lAxisNo);
	BOOL	ServoAlarmResetAll();
	BOOL GetIsMotion(long lAxisNo);//YJCHO

	BOOL	CheckAxisRun(long lAxisNo);
	int	CheckAmpState(long lAxisNo);
	int	CheckLimitSensor(long lAxisNo, int No);
	int     CheckMotorError(long lAxisNo);
	int	SetHomeState(long lAxisNo, int nStatus);

	void	ServoClearPosition(long lAxisNo);
	BOOL	ServoClearPositionAll();
	double	GetCommandPos(long lAxisNo);
	double	GetActualPos(long lAxisNo);
	double	GetActualVel(long lAxisNo);
	BOOL	SetCommandPos(long lAxisNo, double dPos);
	BOOL	SetMaxVel(long lAxisNo, double dVel);

	void	MoveStop(long lAxisNo);
	void	MoveStop_Emg();
	void	MoveStop_Emg(long lAxisNo);
	void	MoveStop_All();

	void	SetBeginNode(WORD nAxisCount, long *lAxisNo);
	void	SetEndNode(WORD nAxisCount, long *lAxisNo);

	void	SetBeginNode_4Axis(WORD nAxisCount, long *lAxisNo);//YJCHO
	void	SetEndNode_4Axis(WORD nAxisCount, long *lAxisNo);//YJCHO

	void	ContiIO_Set(long lCoord, long lSize, long lModuleType, long* lpModuleNo, long* lpBit, long* lpOffOn, double* dpDistTime, long* lpDistTimeMode);


	void	GetInterpolationComplete(WORD nAxisCount, long *lAxisNo);	
	void	GetInterpolationComplete_4Axis(WORD nAxisCount, long *lAxisNo);


	BOOL	MoveJog(long lAxisNo, double speed, double acc, double dec, int dir);
	BOOL	MoveInc(long lAxisNo, double dist, double vel, double acc, double dec, double jerk, WORD wait);
	BOOL	MoveIncMulti(WORD nAxisCount, long *axis_in, double *pos_in, double *vel_in, double *acc_in, double *dec_in, double *jerk_in, WORD wait);
	BOOL	MoveIncLinear(WORD nAxisCount, long *lAxisNo, double *dist, double vel, double acc, double dec, double jerk, WORD wait);


	BOOL	MoveAbsRealCirCle(WORD nAxisCount, long *lAxisNo, double *distCenter, double distAngle, double vel, double acc, double dec, double jerk, WORD wait);
	BOOL    MoveCirCleMid(WORD nAxisCount, long *axis_in, double *dpos_mid, double *dpos_end, double vel_in, double acc, double dec, DWORD uCWDir, WORD wait);

	BOOL	MoveAbs(long lAxisNo, double pos, double vel, WORD wait);
	BOOL	MoveAbs(long lAxisNo, double pos, double vel, double acc, double dec, double jerk, WORD wait);
	BOOL	MoveAbsMulti(WORD nAxisCount, long *axis_in, double *pos_in, double *vel_in, double *acc_in, double *dec_in, double *jerk_in, WORD wait);
	BOOL	MoveAbsLinear(WORD nAxisCount, long *lAxisNo, double *dist, double vel, double acc, double dec, double jerk, WORD wait);
	BOOL	MoveAbsLinear_4Axis(WORD nAxisCount, long *lAxisNo, double *dist, double vel, double acc, double dec, double jerk, WORD wait);//YJCHO	

	BOOL	CheckMotionDone(long lAxisNo);

	//아진 Trigger 제어를 위한 함수 추가 , 2018.05.01 오은환
	typedef struct CONTI_IO_DATA
	{
		long   lAxis;
		long   lIOAxis;
		DWORD  dwIoNum;
		long   lSize;
		DWORD  pdwIOState[1000];
		DWORD  pdwNodeNum[1000];
		long   lDataCounter;
		double dDelayTime;
	}CONTIIO;

	CONTIIO	m_ContiIO;
	BOOL	m_bContiIOActiveThread;
	HANDLE	m_hContiThread;
	
	// 보간 중 IO 제어 Event 등록
	// lAxis : 보간 구동 축들중 가장 빠른 축.
    // lIOAxis :IO를 출력할 축 번호.
	// pdwNodeNum : IO 출력 Node 번호 배열, 해당 Node 시작 타이밍에 IO On/Off. 
	// pdwIOState : 선택한 노드 별 IO 상태 배열.
	// lSize : 개수.
	// dwIONum : 제어할 IO Num (2,3,4) 5 : Trigger
	// dDelayTime : Event 발생후 설정 Delay 만큼 대기후 IO On/Off (msec 단위)
	DWORD ContiIOSet(long lAxis, long lIOAxis, DWORD *pdwNodeNum, DWORD *pdwIOState, long lSize, DWORD dwIONum, double dDelayTime);

    // 보간 중 IO 제어 Event Reset
	DWORD ContiIOReSet(long lAxis);

	BOOL GantrySet(long lMasterAxis, long lSlaveAxis);

	BOOL GantryGet(long lMasterAxis);

	BOOL GantrySetDisable(long lMasterAxis, long lSlaveAxis);

 protected:
 	DECLARE_MESSAGE_MAP()
};
