#pragma once

//#include "OctaPadDispenserView.h"

// AJIN 콘트롤러
#include "Device_Motion_AJIN_RM.h"
//#include "Device_Motion/AJIN_RM/include/AXHS.h"
//#include "Device_Motion/AJIN_RM/include/AXL.h"
//#include "Device_Motion/AJIN_RM/include/AXDev.h"
//#include "Device_Motion/AJIN_RM/include/AXM.h"
#include "Device_Motion/AJIN_UC/include/AXHS.h"

#include "DefCommon_Motion.h"


// CDevice_Motion

class CDevice_Motion : public CWnd
{
	DECLARE_DYNAMIC(CDevice_Motion)

public:
	CDevice_Motion();

	//CFormView* m_ptrView;
	//void SetViewPtr(CFormView* ptrView);

	// AJIN 콘트롤러
	CDevice_Motion_AJIN	*m_pDevice_Motion_AJIN;

	long m_iAxis[32];
	double m_dPos[32] ;
	double m_dVel[32] ;

	BOOL m_bBDInitStatus;

	////////////////////////////////////////////////////////////////////////////////////
	//  Basic Functions
	////////////////////////////////////////////////////////////////////////////////////
	BOOL	Motion_Board_Init(int nBdNum,BOOL bBdInit);
	BOOL	Motion_Axis_Basic_Parameter(int nBdNum);
	BOOL	Motion_Axis_Home_Parameter(int nBdNum);
	long	Get_Info_AllAxisCount();
	BOOL	Motion_Library_Close();
	void	Motion_Stop();
	BOOL	Motion_Ready();

	BOOL	ServoEnableAll( int nBdNum, BOOL ctrl);

	//BOOL	HomeStop(long axis);
	//BOOL	HomeStop_All();
	BOOL	HomeStart(long axis);
	//BOOL	HomeInit(long axis);
	DWORD	GetHomeState(long lAxisNo);

	BOOL	CheckAllAxisMotionError();
	BOOL	CheckMotionError(long axis);

	BOOL	CheckServoAlarm(long axis);
	BOOL	CheckServoEnable(long axis);
	int		CheckLimitSensor(long axis, int nSel);
	int		CheckAmpState(long axis);
	BOOL	CheckAxisRun(long axis);
	int		SetHomeState(long axis, int nStatus);
	int		waitDevice_MotionDone(long axis,int timeout);

	BOOL	CheckDevice_MotionFlag_Home(long axis);	
	BOOL	CheckDevice_MotionFlag_Gantry(long axis);	
	int		CheckBufferTimeOut(long axis);		
	BOOL	Check_Device_MotionTimeOut(long axis);		
	CString GetSerovoAlarmText(long axis);		
	CString GetAxisName(long axis);			
	BOOL GetIsMotion(long axis); //YJCHO


	BOOL	ServoEnable(long axis, BOOL ctrl);
	BOOL	CheckServoEnable(long axis, BOOL Ctrl);
	BOOL	ServoAlarmReset(long axis);
	BOOL	ServoAlarmResetAll();

	double	GetCommandPos(long axis);

	double	GetActualPos(long axis);
	double	GetActualVel( long axis);
	void	SetCounter(long axis, double cnt);
	double	GetCounter(long axis);
	BOOL	SetPosition(long axis, double pos);
	double	GetDacLevel(long axis);

	//
	BOOL	MoveJog(long axis, double vel, double acc, double dec, int dir);
	BOOL	MoveInc(long axis, double dist, double vel, WORD wait);
	BOOL	MoveInc(long axis, double dist, double vel, double acc_mm, double dec_mm, double jerk, WORD wait);	

	BOOL	MoveAbs(long axis, double pos, double vel, WORD wait);
	BOOL	MoveAbs(long axis, double pos, double vel, double acc_mm, double dec_mm, double jerk, WORD wait);

	void	MoveStop(long axis);
	void	MoveStop_Emg();
	void	MoveStop_Emg(long axis);
	void	MoveStop_All();

	void	MovePause(long axis);
	void	MoveRestart(long axis);
	
	void	SetBeginNode(int iHeadNo);
	void	SetEndNode(int iHeadNo);

	void	ContiIO_Set_Motion(long lCoord, long lSize, long lModuleType, long lpModuleNo, long lpBit, long lpOffOn, double dpDistTime, long lpDistTimeMode);

	void	SetBeginNode_4Axis(int iHeadNo);//YJCHO
	void	SetEndNode_4Axis(int iHeadNo);//YJCHO

	BOOL	CheckMotionDone(long axis, BOOL wait=FALSE, int WaitTimeSec=100);
	BOOL	CheckMotionDonePos(long axis, BOOL wait=FALSE, int WaitTimeSec=100, double Pos=0.0);
	BOOL	CheckMotionDoneMulti(WORD nAxisCount, long *axis_in, BOOL wait, int WaitTimeSec=100);
	BOOL	CheckMotionDoneLinear(WORD nAxisCount, long *axis_in, BOOL wait, int WaitTimeSec=100);

	// for multi Motion	
	BOOL	CheckOrderHeadX(double *dSetPos, long *wAxis);
	BOOL	CheckOrderBLUX(double *dSetPos, long *wAxis);

	BOOL	MoveJogMulti(WORD nAxisCount, long *axis_in,  double *vel_in,  double *acc_in,  double *dec_in, int *dir);
	BOOL	MoveIncMulti(WORD nAxisCount, long *axis_in, double *dist_in, double *vel_in, WORD wait);
	BOOL	MoveIncMulti(WORD nAxisCount, long *axis_in, double *pos_in, double *vel_in, double *acc, double *dec, double *jerk, WORD wait);
	

	BOOL	MoveAbsRealCirCle(WORD nAxisCount, long *axis_in, double *CenterPos_in, double Angle_in, double vel_in, double acc, double dec, double jerk, WORD wait);
	BOOL    MoveCirCleMid(WORD nAxisCount, long *axis_in, double *dpos_mid, double *dpos_end, double vel_in, double acc, double dec, DWORD uCWDir, WORD wait);

	BOOL	MoveAbsMulti(WORD nAxisCount, long *axis_in, double *pos_in, double *vel_in, WORD wait);	
	BOOL	MoveAbsMulti(WORD nAxisCount, long *axis_in, double *pos_in, double *vel_in, double *acc, double *dec, double *jerk, WORD wait);
	BOOL	MoveAbsLinear(WORD nAxisCount, long *axis_in, double *pos_in, double vel_in, double acc, double dec, double jerk, WORD wait);	
	BOOL	MoveAbsLinear_4Axis(WORD nAxisCount, long *axis_in, double *pos_in, double vel_in, double acc, double dec, double jerk, WORD wait);//YJCHO

	BOOL	MoveStopMulti(WORD nAxisCount, long *axis_in);

	////////////////////////////////////////////////////////////////////////////////////
	//  Check Functions
	////////////////////////////////////////////////////////////////////////////////////
	BOOL CheckDist_HeadX(int No, double Dist);

	////////////////////////////////////////////////////////////////////////////////////
	//  Position Move Functions
	////////////////////////////////////////////////////////////////////////////////////
	int	 CheckHomeEnd(long axis);

	//BOOL HomeMotion_SignalSearch(long axis, BOOL wait);	

	BOOL Motion_Board_Init_Fastech();

	BOOL _set_io(int nIndex, bool bOn);
	BOOL _get_io(int nIndex);
	BOOL _get_io_Output(int nIndex);

	int _motion_Velocity(UINT8 axis, long velocity, int dir);
	int _motion_Velocity_Override(UINT8 axis, long velocity);

	int _motion_stop(UINT8 axis);
	int _set_position(UINT8 axis, long position);

	int _servo_control(UINT8 axis, bool control);

	
	// 보간 중 IO 제어 Event 등록
	// lAxis : 보간 구동 축들중 가장 빠른 축.
    // lIOAxis :IO를 출력할 축 번호.
	// pdwNodeNum : IO 출력 Node 번호 배열, 해당 Node 시작 타이밍에 IO On/Off. 
	// pdwIOState : 선택한 노드 별 IO 상태 배열.
	// lSize : 개수.
	// dwIONum : 제어할 IO Num (2,3,4) 5 : Trigger
	// dDelayTime : Event 발생후 설정 Delay 만큼 대기후 IO On/Off (msec 단위)
	BOOL ContiIOSet(int iHeadNo);

    // 보간 중 IO 제어 Event Reset
	DWORD ContiIOReSet(long lAxis);

	BOOL Gantry_Set_Enable(long Axis_Master, long Axis_Slave);
	BOOL Gantry_Get_Enable(long Axis_Master);
	BOOL Gantry_Set_Disable(long Axis_Master, long Axis_Slave);

	int _get_Gap_Result(UINT8 axis, int iHeadNo);

	virtual ~CDevice_Motion();

protected:
	DECLARE_MESSAGE_MAP()
};


