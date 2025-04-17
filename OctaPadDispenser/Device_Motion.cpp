// Device_Motion.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"

#include "Mainfrm.h"


//#include "DefGlobal.h"

#define MOTION_DONE_CHECK_DELAY_TIME	30
#define Max_

IMPLEMENT_DYNAMIC(CDevice_Motion, CWnd)

CDevice_Motion::CDevice_Motion()
{
	//Ajin Motion Board Init.
	m_pDevice_Motion_AJIN = (CDevice_Motion_AJIN*) new CDevice_Motion_AJIN; 


	for(int i = 0; i < AXIS_CNT_ALL ; i++)
	{
		m_iAxis[i] = i;
		m_dPos[i] = m_dVel[i] = 0.0; 	
	}

	m_bBDInitStatus = FALSE;
}

CDevice_Motion::~CDevice_Motion()
{
	Motion_Stop();

	delete m_pDevice_Motion_AJIN; 
}


BEGIN_MESSAGE_MAP(CDevice_Motion, CWnd)
END_MESSAGE_MAP()


// CDevice_Motion 메시지 처리기입니다.


BOOL CDevice_Motion::Motion_Board_Init(int iBdNo, BOOL bBdInit)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	BOOL ret = FALSE;

	ret = m_pDevice_Motion_AJIN->Motion_Board_Init(iBdNo, bBdInit);	// AJIN 모션 보드 초기화 

	if(ret == TRUE)
	{
		//Alarm 초기화
		g_pDevice_Motion->ServoAlarmResetAll();
		pFrame->XSleep(500);

		ret = Motion_Axis_Basic_Parameter(iBdNo);
	}
	else
	{
		return FALSE;	
	}

	if(ret == TRUE)
	{
		pFrame->XSleep(500);
		ret = Motion_Axis_Home_Parameter(iBdNo);
	}
	else
	{
		return FALSE; 
	}		

	
	pFrame->XSleep(500);

	return TRUE;
}

BOOL CDevice_Motion::Motion_Axis_Basic_Parameter( int nBdNum )
{
	CString strAxisName[AXIS_CNT_GROUP] = {_T("Head X"), _T("Head Y"), _T("Head Z1"), _T("Head Z2"), _T("Head Z3"), _T("Head Z4")};
	for(int i=0; i<AXIS_CNT_GROUP; i++) 
	{
		m_pDevice_Motion_AJIN->m_lPulse[i] = g_pDevice_UserData->m_TesterTeach.Device_Setting.RESOLUTION_1_CYCLE[i];
		m_pDevice_Motion_AJIN->m_dUnit[i] = g_pDevice_UserData->m_TesterTeach.Device_Setting.DISTANCE_1_CYCLE[i];
		m_pDevice_Motion_AJIN->m_bEncoderUse[i] = (BOOL)g_pDevice_UserData->m_TesterTeach.Device_Setting.ENCODER_USE[i];
		m_pDevice_Motion_AJIN->m_strAxisName[i] = strAxisName[i];
	}

	return m_pDevice_Motion_AJIN->Motion_Axis_Basic_Parameter(nBdNum);
}

BOOL CDevice_Motion::Motion_Axis_Home_Parameter( int nBdNum )
{
	return m_pDevice_Motion_AJIN->Motion_Axis_Home_Parameter(nBdNum);
}

long CDevice_Motion::Get_Info_AllAxisCount()
{
	return m_pDevice_Motion_AJIN->Motion_Info_Get_Axis_Count();
}

BOOL CDevice_Motion::Motion_Library_Close()
{
	BOOL ret = FALSE;

	ret = m_pDevice_Motion_AJIN->Motion_Library_Close();	// AJIN 모션 보드 종료 

	return ret;
}

BOOL CDevice_Motion::Gantry_Set_Enable(long Axis_Master, long Axis_Slave)
{
	BOOL ret = FALSE;

	ret = m_pDevice_Motion_AJIN->GantrySet(Axis_Master, Axis_Slave);	// Ajin Gantry SetEnable

	if(ret == TRUE)
	{
		return TRUE;
	}
	else
	{
		return FALSE;	
	}
}

BOOL CDevice_Motion::Gantry_Set_Disable(long Axis_Master, long Axis_Slave)
{
	BOOL ret = FALSE;

	
	ret = m_pDevice_Motion_AJIN->GantrySetDisable(Axis_Master, Axis_Slave);	// Ajin Gantry SetEnable

	if(ret == TRUE)
	{
		return TRUE;
	}
	else
	{
		return FALSE;	
	}
}


BOOL CDevice_Motion::Gantry_Get_Enable(long Axis_Master)
{
	BOOL ret = FALSE;

	ret = m_pDevice_Motion_AJIN->GantryGet(Axis_Master);	// Ajin Gantry GetEnable

	if(ret == TRUE)
	{
		return TRUE;
	}
	else
	{
		return FALSE;	
	}	
}


BOOL CDevice_Motion::Motion_Ready()
{
	//Screw Motor Pulse 쌓이는것을 방지하자...//
	m_pDevice_Motion_AJIN->ServoClearPositionAll();		

	//if(ServoEnableAll(0, TRUE) == FALSE)
	//{
	//	return FALSE ;
	//}

	return TRUE;
}

void CDevice_Motion::Motion_Stop()
{
	m_pDevice_Motion_AJIN->MoveStop_All();

	return;
}

CString CDevice_Motion::GetAxisName(long lAxisNo)
{
	CString sAxisName;

	sAxisName = m_pDevice_Motion_AJIN->m_strAxisName[lAxisNo];

	return	sAxisName;
}

/////////////////////////////////////////////////////////////////////////////////////////////////
BOOL CDevice_Motion::Check_Device_MotionTimeOut(long axis)
{	
	return FALSE;
}

BOOL CDevice_Motion::ServoEnableAll( int nBdNum, BOOL ctrl )
{
	int nAxis = 0 ;

	if(nBdNum == 0)
	{
		if(!m_pDevice_Motion_AJIN->ServoEnable(HEAD_X_A, ctrl))		return FALSE;
		if(!m_pDevice_Motion_AJIN->ServoEnable(HEAD_Y_A, ctrl))		return FALSE;
		if(!m_pDevice_Motion_AJIN->ServoEnable(HEAD_Z1_A, ctrl))	return FALSE;
		if(!m_pDevice_Motion_AJIN->ServoEnable(HEAD_Z2_A, ctrl))	return FALSE;
		if(!m_pDevice_Motion_AJIN->ServoEnable(HEAD_Z3_A, ctrl))	return FALSE;
		if(!m_pDevice_Motion_AJIN->ServoEnable(HEAD_Z4_A, ctrl))	return FALSE;
	}
	else if(nBdNum == 1)
	{	
	}
	return TRUE;
}


//단위 :mm/s
BOOL CDevice_Motion::MoveJog(long axis, double vel, double acc, double dec, int dir)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	double pos = 0.0;	

	// Moving 시작 후 바로 Device_Motion end check 시 오류 발생함.
	if(m_pDevice_Motion_AJIN->MoveJog(axis, vel, acc, dec, dir) == FALSE)
	{
		return FALSE;
	}

	pFrame->XSleep(10);

	return TRUE; 
}

// mm 단위 입력 
BOOL CDevice_Motion::MoveInc(long axis, double dist, double vel, WORD wait)
{
	return MoveInc(axis, dist, vel, 500.0, 500.0, 70.0, wait);
}

// mm 단위 입력 
BOOL CDevice_Motion::MoveInc(long axis, double dist, double vel, double acc_mm, double dec_mm, double jerk, WORD wait)
{
	// 가감속 범위 제한..
	// 	if(1.5<acc_g)	acc_g = 1.5;
	// 	if(acc_g<0.1)	acc_g = 0.1;
	// 	if(1.5<dec_g)	dec_g = 1.5;
	// 	if(dec_g<0.1)	dec_g = 0.1;
	// 
	// 	// 1G = 9800.0 mm/sec^2
	// 	double acc = acc_g*9800.0;
	// 	double dec = dec_g*9800.0;

	BOOL ret = FALSE;

	ret = m_pDevice_Motion_AJIN->MoveInc(axis, dist, vel, acc_mm, dec_mm, jerk, FALSE);
	if( ret == FALSE)
	{
		MoveStop(axis);
		return FALSE;
	}

	if((wait == TRUE) && (ret == TRUE))
	{
		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
		pFrame->XSleep(20);

		return CheckMotionDone(axis, wait);
	}

	return ret;
}

// mm 단위 입력 
BOOL CDevice_Motion::MoveAbs(long axis, double pos, double vel, WORD wait)
{
	BOOL ret = TRUE;

	ret = m_pDevice_Motion_AJIN->MoveAbs(axis, pos, vel, FALSE);
	if( ret == FALSE)
	{
		MoveStop(axis);
		return FALSE;
	}

	if((wait == TRUE) && (ret == TRUE))
	{
		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
		pFrame->XSleep(20);

		return CheckMotionDone(axis, wait);
	}

	return ret;
}

BOOL CDevice_Motion::MoveAbs(long axis, double pos, double vel, double acc_mm, double dec_mm, double jerk, WORD wait)
{
	BOOL ret = FALSE;

	ret = m_pDevice_Motion_AJIN->MoveAbs(axis, pos, vel, acc_mm, dec_mm, jerk, FALSE);
	if( ret == FALSE)
	{
		MoveStop(axis);
		return FALSE;
	}

	if((wait == TRUE) && (ret == TRUE))
	{
		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
		pFrame->XSleep(20);

		return CheckMotionDone(axis, wait);
	}

	return ret;
}
void CDevice_Motion::MovePause(long axis)
{
	//	m_pDevice_Motion_AJIN->MovePause(axis);
}

void CDevice_Motion::MoveRestart(long axis)
{
	//	m_pDevice_Motion_AJIN->MoveRestart(axis);
}

void CDevice_Motion::MoveStop(long axis)
{	
	//TRACE("%d Stop Input\n",axis);
	m_pDevice_Motion_AJIN->MoveStop(axis);
}


void CDevice_Motion::MoveStop_All()
{
	m_pDevice_Motion_AJIN->MoveStop_All();
}

// 콜모겐 앰프 사용 시 반드시 servo Off 해야함...
void CDevice_Motion::MoveStop_Emg()
{
	m_pDevice_Motion_AJIN->MoveStop_Emg();
}

void CDevice_Motion::MoveStop_Emg(long lAxis)
{
	m_pDevice_Motion_AJIN->MoveStop_Emg(lAxis);
}

BOOL CDevice_Motion::CheckMotionDone(long axis, BOOL wait, int WaitTimeSec)
{
	if(wait == FALSE)
	{
		if (m_pDevice_Motion_AJIN->CheckMotionDone(axis))
		{
			return TRUE;
		}
	}
	else
	{
		CTime StartTime, CurrentTime;
		StartTime = CTime::GetCurrentTime();

		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

		while(TRUE)
		{
			pFrame->XSleep(10);

			if(g_pDevice_Motion->CheckServoAlarm(axis) == TRUE || g_pDevice_Motion->CheckServoEnable(axis) == FALSE)
			{
				MoveStop(axis);	
				return FALSE;
			}					

			if ((!g_pDevice_Part->CheckStopInputEvent(HEAD_A))) 
			{
				MoveStop(axis);	
				return FALSE;
			}

			if (m_pDevice_Motion_AJIN->CheckMotionDone(axis))
			{
				return TRUE;
			}	

			if( 0 < WaitTimeSec )
			{
				CurrentTime = CTime::GetCurrentTime();
				if((CurrentTime - StartTime) > WaitTimeSec)
				{
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Waiting for Motion End is Done (Time over)")); 
					MoveStop(axis);	
					return FALSE;
				}
			}
		}
	}

	return FALSE;
}
BOOL CDevice_Motion::CheckMotionDonePos(long axis, BOOL wait, int WaitTimeSec, double Pos)
{
	if(wait == FALSE)
	{
		if (m_pDevice_Motion_AJIN->CheckMotionDone(axis))
		{
			return TRUE;
		}
	}
	else
	{
		CTime StartTime, CurrentTime;
		StartTime = CTime::GetCurrentTime();

		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

		while(TRUE)
		{
			pFrame->XSleep(10);

			if(g_pDevice_Motion->CheckServoAlarm(axis) == TRUE || g_pDevice_Motion->CheckServoEnable(axis) == FALSE)
			{
				MoveStop(axis);	
				return FALSE;
			}					

			if ((!g_pDevice_Part->CheckStopInputEvent(HEAD_A))) 
			{
				MoveStop(axis);	
				return FALSE;
			}

			if (m_pDevice_Motion_AJIN->CheckMotionDone(axis))
			{

				if(g_pDevice_Motion->GetActualPos(axis) < Pos + 1.0 || g_pDevice_Motion->GetActualPos(axis) > Pos - 1.0)
			//	if(g_pDevice_Motion->GetCommandPos(axis) < Pos + 1.0 || g_pDevice_Motion->GetCommandPos(axis) > Pos - 1.0)
					return TRUE;
			//	else
			//		return FALSE;

			}	

			if( 0 < WaitTimeSec )
			{
				CurrentTime = CTime::GetCurrentTime();
				if((CurrentTime - StartTime) > WaitTimeSec)
				{
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Waiting for Motion End is Done (Time over)")); 
					MoveStop(axis);	
					return FALSE;
				}
			}
		}
	}

	return FALSE;
}

BOOL CDevice_Motion::MoveJogMulti(WORD nAxisCount, long *axis_in, double *vel_in, double *acc_in, double *dec_in, int *dir)
{
	double pos = 0.0;

	for(int i = 0 ; i < nAxisCount ; i++)
	{		
		m_pDevice_Motion_AJIN->MoveJog(axis_in[i],vel_in[i], acc_in[i], dec_in[i], dir[i]);
	}

	return TRUE;
}


BOOL CDevice_Motion::MoveIncMulti(WORD nAxisCount, long *axis_in, double *pos_in, double *vel_in, double *acc, double *dec, double *jerk, WORD wait)
{
	BOOL ret = TRUE;

	ret = m_pDevice_Motion_AJIN->MoveIncMulti(nAxisCount, axis_in, pos_in, vel_in, acc, dec, jerk, FALSE);

	if((wait == TRUE) && (ret == TRUE))
	{
		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
		pFrame->XSleep(20);

		return CheckMotionDoneMulti(nAxisCount, axis_in, wait);
	}

	return ret;
}

BOOL CDevice_Motion::MoveAbsMulti(WORD nAxisCount, long *axis_in, double *pos_in, double *vel_in, WORD wait)
{
	BOOL ret = TRUE;

	for(int i = 0 ; i < nAxisCount ; i++)
	{
		ret = m_pDevice_Motion_AJIN->MoveAbs(axis_in[i], pos_in[i], vel_in[i], FALSE);
	}

	if((wait == TRUE) && (ret == TRUE))
	{
		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
		pFrame->XSleep(20);

		return CheckMotionDoneMulti(nAxisCount, axis_in, wait);
	}

	return ret;
}

BOOL CDevice_Motion::MoveAbsMulti(WORD nAxisCount, long *axis_in, double *pos_in, double *vel_in, double *acc, double *dec, double *jerk, WORD wait)
{
	BOOL ret = TRUE;

	long lAxisCount = nAxisCount;

	ret = m_pDevice_Motion_AJIN->MoveAbsMulti(nAxisCount, axis_in, pos_in, vel_in, acc, dec, jerk, FALSE);

	if((wait == TRUE) && (ret == TRUE))
	{
		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
		pFrame->XSleep(50);

		return CheckMotionDoneMulti(nAxisCount, axis_in, wait);
	}

	return ret;
}

BOOL CDevice_Motion::MoveAbsLinear(WORD nAxisCount, long *axis_in, double *pos_in, double vel_in, double acc, double dec, double jerk, WORD wait)
{
	BOOL ret = TRUE;

	ret = m_pDevice_Motion_AJIN->MoveAbsLinear(nAxisCount, axis_in, pos_in, vel_in, acc, dec, jerk, FALSE);

	/*if((wait == TRUE) && (ret == TRUE))
	{
		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
		pFrame->XSleep(20);

		return CheckMotionDoneLinear(nAxisCount, axis_in, wait);
	}*/

	return ret;
}

//YJCHO
BOOL CDevice_Motion::MoveAbsLinear_4Axis(WORD nAxisCount, long *axis_in, double *pos_in, double vel_in, double acc, double dec, double jerk, WORD wait)
{
	BOOL ret = TRUE;

	ret = m_pDevice_Motion_AJIN->MoveAbsLinear_4Axis(nAxisCount, axis_in, pos_in, vel_in, acc, dec, jerk, FALSE);

	return ret;
}


BOOL CDevice_Motion::MoveCirCleMid(WORD nAxisCount, long *axis_in, double *pos_mid, double *pos_end, double vel_in, double acc, double dec, DWORD uCWDir, WORD wait)
{
	BOOL ret = TRUE;

	ret = m_pDevice_Motion_AJIN->MoveCirCleMid(nAxisCount, axis_in, pos_mid, pos_end, vel_in, acc, dec, 1, FALSE);

	/*if((wait == TRUE) && (ret == TRUE))
	{
		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
		pFrame->XSleep(20);

		return CheckMotionDoneLinear(nAxisCount, axis_in, wait);
	}*/

	return ret;
}



BOOL CDevice_Motion::MoveAbsRealCirCle(WORD nAxisCount, long *axis_in, double *CenterPos_in, double Angle_in, double vel_in, double acc, double dec, double jerk, WORD wait)
{
	BOOL ret = TRUE;

	ret = m_pDevice_Motion_AJIN->MoveAbsRealCirCle(nAxisCount, axis_in, CenterPos_in, Angle_in, vel_in, acc, dec, jerk, FALSE);

	//연속보간 테스트
	/*if((wait == TRUE) && (ret == TRUE))
	{
		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
		pFrame->XSleep(20);

		return CheckMotionDoneLinear(nAxisCount, axis_in, wait);
	}*/

	return ret;
}

BOOL CDevice_Motion::MoveStopMulti(WORD nAxisCount, long *axis_in)
{
	for(int i = 0 ; i < nAxisCount ; i++)
	{	
		m_pDevice_Motion_AJIN->MoveStop(axis_in[i]);
	}

	return TRUE;
}

// TRUE: Motion end  // FALSE: Moving
BOOL CDevice_Motion::CheckMotionDoneMulti(WORD nAxisCount, long *axis_in, BOOL wait, int WaitTimeSec)
{
	int i, j;
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	CString tempLog;

	if(wait == TRUE)
	{
		CTime StartTime, CurrentTime;
		StartTime = CTime::GetCurrentTime();
		for( i = 0 ; i < nAxisCount ; i++)
		{
			while(TRUE)
			{
				pFrame->XSleep(5);

				// 수정일자 20110711 // 수정자 : 김성곤C // 수정내용 : 	CDevice_Motion::CheckMotionDoneMulti 서보알람 감시 인터락 추가 
				for(j=0; j<nAxisCount; j++)
				{
					if(g_pDevice_Motion->CheckServoAlarm(axis_in[j]) == TRUE || g_pDevice_Motion->CheckServoEnable(axis_in[j]) == FALSE)
					{
						for(j=0; j<nAxisCount; j++)
						{	
							MoveStop(axis_in[j]);	
						}
						return FALSE;
					}					
				}

				if ((!g_pDevice_Part->CheckStopInputEvent(HEAD_A))) 
				{
					for(j=0; j<nAxisCount; j++)
					{	
						MoveStop(axis_in[j]);	
					}
					return FALSE;
				}

				if( CheckMotionDone(axis_in[i]) == TRUE)
				{
					break;
				}		

				if( 0 < WaitTimeSec )
				{
					CurrentTime = CTime::GetCurrentTime();
					if((CurrentTime - StartTime) > WaitTimeSec)
					{
						//g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Motion End Waiting Time over")); 
						for(j=0; j<nAxisCount; j++)
						{	
							MoveStop(axis_in[j]);	
						}
						return FALSE;
					}
				}
			}
		}
	}
	else
	{
		BOOL ret = TRUE;
		for( i = 0 ; i < nAxisCount ; i++)
		{
			if( CheckMotionDone(axis_in[i]) == FALSE)	
				ret = FALSE;
		}
		return ret;
	}

	return TRUE;
}

// TRUE: Motion end  // FALSE: Moving
BOOL CDevice_Motion::CheckMotionDoneLinear(WORD nAxisCount, long *axis_in, BOOL wait, int WaitTimeSec)
{
	int i, j;
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	CString tempLog;

	if(wait == TRUE)
	{
		CTime StartTime, CurrentTime;
		StartTime = CTime::GetCurrentTime();
		for( i = 0 ; i < nAxisCount ; i++)
		{
			while(TRUE)
			{
				pFrame->XSleep(5);

				for(j=0; j<nAxisCount; j++)
				{
					if(g_pDevice_Motion->CheckServoAlarm(axis_in[j]) == TRUE || g_pDevice_Motion->CheckServoEnable(axis_in[j]) == FALSE)
					{
						for(j=0; j<nAxisCount; j++)
						{
							MoveStop(axis_in[j]);
						}
						return FALSE;
					}
				}

				if ((!g_pDevice_Part->CheckStopInputEvent(HEAD_A))) 
				{
					for(j=0; j<nAxisCount; j++)
					{
						MoveStop(axis_in[j]);
					}
					return FALSE;
				}

				if( CheckMotionDone(axis_in[i]) == TRUE)
				{
					break;
				}

				if( 0 < WaitTimeSec )
				{
					CurrentTime = CTime::GetCurrentTime();
					if((CurrentTime - StartTime) > WaitTimeSec)
					{
						//g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Motion End Waiting Time over"));
						for(j=0; j<nAxisCount; j++)
						{
							MoveStop(axis_in[j]);
						}
						return FALSE;
					}
				}
			}
		}
	}
	else
	{
		BOOL ret = TRUE;
		for( i = 0 ; i < nAxisCount ; i++)
		{
			if( CheckMotionDone(axis_in[i]) == FALSE)
				ret = FALSE;
		}
		return ret;
	}

	return TRUE;
}

// returns a TRUE if the Motion is idle, a FALSE if it is not.
BOOL CDevice_Motion::ServoEnable(long axis, BOOL ctrl)
{	
	if( m_pDevice_Motion_AJIN->ServoEnable(axis, ctrl) == FALSE )
		return FALSE; 

	return TRUE;
}

BOOL CDevice_Motion::CheckServoEnable(long axis, BOOL Ctrl)
{
	if(m_pDevice_Motion_AJIN->CheckServoEnable(axis) == FALSE)
		return FALSE;

	return TRUE;
}

BOOL CDevice_Motion::ServoAlarmReset(long axis)
{
	BOOL ret = FALSE;

	ret = m_pDevice_Motion_AJIN->ServoAlarmReset(axis);

	return ret;
}

BOOL CDevice_Motion::ServoAlarmResetAll()
{
	BOOL ret = FALSE;

	ret = m_pDevice_Motion_AJIN->ServoAlarmResetAll();

	return ret;
}

// cnt 단위 입력 ..
void CDevice_Motion::SetCounter(long axis, double cnt)
{	
//	m_pDevice_Motion_AJIN->SetCounter(axis, cnt);
	
	return;
}

// cnt 단위 출력 ..
double CDevice_Motion::GetCounter(long axis)
{
	double ret = 0.0;

	//	ret = m_pDevice_Motion_AJIN->GetCounter(axis);

	return ret;
}

// mm 단위 출력 ..
double CDevice_Motion::GetCommandPos(long axis)
{
	double pos = 0.0, vel = 0.0;

	pos = m_pDevice_Motion_AJIN->GetCommandPos(axis); 

	// Unit: mm
	//	ConvertCount2MM(axis,&pos,&vel);
	//

	return pos;
}

// mm 단위 출력 ..
double CDevice_Motion::GetActualPos(long axis)
{
	double pos = 0.0, vel = 0.0;

	pos = m_pDevice_Motion_AJIN->GetActualPos(axis); 

	// Unit: mm
	//	ConvertCount2MM(axis,&pos,&vel);
	//

	return pos;
}

// cnt 단위 출력 ..
double CDevice_Motion::GetDacLevel(long axis)
{
	double dacLevel = 0.0;

	dacLevel = m_pDevice_Motion_AJIN->GetDacLevel(axis);
	return dacLevel;
}

BOOL CDevice_Motion::CheckServoEnable(long axis)
{
	DWORD ret = FALSE;

	ret = m_pDevice_Motion_AJIN->CheckServoEnable(axis);
	return ret;
}

CString CDevice_Motion::GetSerovoAlarmText(long axis)
{
	CString ErrorText = _T("");
	int nError = 0;

	nError = m_pDevice_Motion_AJIN->CheckMotorError(axis);

	if (nError == 0)
	{
		ErrorText = "";
	}
	else if (nError == 10)
	{
		ErrorText = "Axis No. Fail";
	}
	else if (nError >= 5003)
	{
		//		ErrorText = m_pDevice_Motion_AJIN->CheckMotorErrorText(nError);
	}
	else
	{
		ErrorText = "NONE";
	}

	//예외 처리가 들어 가야 하는데.. 어떻게 걸어야 하려나....

	return ErrorText;
}

BOOL CDevice_Motion::GetIsMotion(long axis) //YJCHO
{

	if( m_pDevice_Motion_AJIN->GetIsMotion(axis) == TRUE ) return TRUE;

	return FALSE;
}



BOOL CDevice_Motion::CheckAllAxisMotionError()
{
	for(int i=0 ; i < AXIS_CNT_ALL ; i++)
	{
		// 각 축의 상태 측정
		if (CheckMotionError(i) == TRUE)
		{
			// 에러이면 return TRUE
			return TRUE;
		}
	}

	return FALSE;
}

//BOOL CDevice_Motion::CheckMotionStatus(long axis)


// Check Multi Status of Single Axis
BOOL CDevice_Motion::CheckMotionError(long axis)
{
	int ret = 0;
	int nError = 0;
	CString strLog = _T("");
	CString strAxisTemp = _T("");

	if(m_pDevice_Motion_AJIN->m_bEncoderUse[axis] == TRUE)
	{
		ret = m_pDevice_Motion_AJIN->CheckServoAlarm(axis);

		//////////////////////////////////////////////////////////////////////////

		if (ret == TRUE)
		{
			// Stop		(Move All Stop)

			//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T(strLog));

			//			Display_AlarmMessage(Display_Alarm_Motor_AmpFault, strTemp);

			return TRUE;
		}
	}
	else
	{
		return FALSE;
	}

	return FALSE;
}

BOOL CDevice_Motion::CheckServoAlarm(long axis)
{
	BOOL ret = FALSE;
	int nError = 0;

	ret = m_pDevice_Motion_AJIN->CheckServoAlarm(axis);
	return ret;
}


// 0: +PLIM // 1: +MLIM  // 2: +- All LIM
int CDevice_Motion::CheckLimitSensor(long axis, int nSel)
{
	BOOL ret = FALSE;

	ret = m_pDevice_Motion_AJIN->CheckLimitSensor(axis, nSel);

	return ret;
}

int	CDevice_Motion::CheckAmpState(long axis)
{	
	return m_pDevice_Motion_AJIN->CheckAmpState(axis);
}

BOOL	CDevice_Motion::CheckAxisRun(long axis)
{
	return m_pDevice_Motion_AJIN->CheckAxisRun(axis);
}

int	CDevice_Motion::CheckBufferTimeOut(long axis)
{
	//	return m_pDevice_Motion_AJIN->CheckBufferTimeOut(axis);

	return 1;
}

int	CDevice_Motion::SetHomeState(long axis, int nStatus)
{	
	return m_pDevice_Motion_AJIN->SetHomeState(axis, nStatus);
}


BOOL CDevice_Motion::CheckDevice_MotionFlag_Home(long axis)
{
	// # MFLAG #
	//0 OFF Dummy Axis (#DUMMY)
	//1 OFF Open Loop Control (#OPEN)
	//2 OFF Microstepper mode (#MICRO)
	//3 OFF Homing OK (Absolute Feedback) (#HOME)
	//4 OFF P/D Stepper (#STEPPER)
	//5 OFF Stepper-To-Encoder Loop (#ENCLOOP)
	//6 OFF Stepper with Encoder Feedback (#STEPENC)
	//7 OFF NanoDevice_Motion Piezoceramic Motor (#NANO)
	//8 ON  Brushless Motor (#BRUSHL)
	//9 ON  Brushless Commutation OK (#BRUSHOK)
	//10 OFF 2 Phase Motor (#PHASE2)
	//11 OFF Dynamic Brake Mode (#DBRAKE)
	//12 OFF Invert Encoder Direction (#INVENC)
	//13 OFF Invert Driver Output (#INVDOUT)
	//14 OFF Enable Notch Filter (#NOTCH)
	//15 OFF Disable Second Order Filter (#NOFILT)
	//16 OFF Enable BI-Quad Filter (#BI_QUAD)
	//17 ON  Default Connection (#DEFCON)
	//19 ON  Protracted ENABLE (#ENMOD)
	//20 OFF Dual Loop Control (#DUALLOOP)
	//21 OFF Linear Motor (#LINEAR)
	//22 OFF Absolute Encoder Commutation (#ABSCOMM)12
	//23 OFF Mechanical Brake (#BRAKE)
	//24 OFF Remote HSSI Drive (#HSSI)
	//25 ON  Gantry (#GANTRY)
	//26 OFF PI Control Algorithm (#PI)
	//27 OFF Hall Commutation (#HALL)
	//28 OFF Invert Hall Direction (#INVHALL)
	//29 OFF Modulo Axis (#MODULO)
	//30 OFF User Bit 1 (#USER1)
	//31 OFF User Bit 2 (#USER2)


	double dMFLAGS; 
	dMFLAGS = m_pDevice_Motion_AJIN->GetDevice_MotionFlag(axis);

	// 4번째(HOME 상태) Bit의 값을 확인.
	if ((INT(dMFLAGS) & 0x8) == 0x8)
	{
		// "Homing OK" 상태값 ON
		return TRUE;
	}
	else
	{
		// "Homing OK" 상태값 OFF
		return FALSE;
	}
}

BOOL CDevice_Motion::CheckDevice_MotionFlag_Gantry(long axis)
{
	// # MFLAG #
	//0 OFF Dummy Axis (#DUMMY)
	//1 OFF Open Loop Control (#OPEN)
	//2 OFF Microstepper mode (#MICRO)
	//3 OFF Homing OK (Absolute Feedback) (#HOME)
	//4 OFF P/D Stepper (#STEPPER)
	//5 OFF Stepper-To-Encoder Loop (#ENCLOOP)
	//6 OFF Stepper with Encoder Feedback (#STEPENC)
	//7 OFF NanoDevice_Motion Piezoceramic Motor (#NANO)
	//8 ON  Brushless Motor (#BRUSHL)
	//9 ON  Brushless Commutation OK (#BRUSHOK)
	//10 OFF 2 Phase Motor (#PHASE2)
	//11 OFF Dynamic Brake Mode (#DBRAKE)
	//12 OFF Invert Encoder Direction (#INVENC)
	//13 OFF Invert Driver Output (#INVDOUT)
	//14 OFF Enable Notch Filter (#NOTCH)
	//15 OFF Disable Second Order Filter (#NOFILT)
	//16 OFF Enable BI-Quad Filter (#BI_QUAD)
	//17 ON  Default Connection (#DEFCON)
	//19 ON  Protracted ENABLE (#ENMOD)
	//20 OFF Dual Loop Control (#DUALLOOP)
	//21 OFF Linear Motor (#LINEAR)
	//22 OFF Absolute Encoder Commutation (#ABSCOMM)
	//23 OFF Mechanical Brake (#BRAKE)
	//24 OFF Remote HSSI Drive (#HSSI)
	//25 ON  Gantry (#GANTRY)
	//26 OFF PI Control Algorithm (#PI)
	//27 OFF Hall Commutation (#HALL)
	//28 OFF Invert Hall Direction (#INVHALL)
	//29 OFF Modulo Axis (#MODULO)
	//30 OFF User Bit 1 (#USER1)
	//31 OFF User Bit 2 (#USER2)


	double dMFLAGS; 
	dMFLAGS = m_pDevice_Motion_AJIN->GetDevice_MotionFlag(axis);

	// 26번째(Gantry) Bit의 값을 확인.
	if ((INT(dMFLAGS) & 0x2000000) == 0x2000000)
	{
		// Gantry 상태값 ON
		return TRUE;
	}
	else
	{
		// Gantry 상태값 OFF
		return FALSE;
	}
}

int CDevice_Motion::waitDevice_MotionDone(long axis,int timeout)
{
	int done = FALSE;

	//	done = m_pDevice_Motion_AJIN->waitDevice_MotionDone(axis,timeout);

	return done;
}

// Head target point가 가동 범위 안에 있는지 검사함...
// 1mm 단위 
BOOL CDevice_Motion::CheckDist_HeadX(int No, double Dist)
{
	return FALSE;
}

BOOL CDevice_Motion::HomeStart(long axis)
{
	if(m_pDevice_Motion_AJIN->HomeStart(axis) == TRUE)
	{
		return TRUE;
	}

	return FALSE;
}

int CDevice_Motion::CheckHomeEnd(long lAxisNo)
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

	int nRet = HOME_ERR_UNKNOWN;
	nRet = m_pDevice_Motion_AJIN->CheckHomeEnd(lAxisNo);

	return nRet;
}

DWORD CDevice_Motion::GetHomeState(long lAxisNo)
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

	return m_pDevice_Motion_AJIN->GetHomeState(lAxisNo);
}

// 수정일자 20120817 // 수정자 : 윤권 // 수정내용 : 턴 동작 구현
// mm 단위 입력 
BOOL CDevice_Motion::SetPosition(long axis, double pos)
{
	//m_pDevice_Motion_AJIN->SetCounter(axis, pos);

	return TRUE;
}



void CDevice_Motion::SetBeginNode(int iHeadNo)
{	
	//if(iHeadNo != HEAD_MAX)
	//{
	//	m_pDevice_Motion_AJIN->SetBeginNode(3,axisXYZ[iHeadNo]);
	//}
	//else
	//{
	//	m_pDevice_Motion_AJIN->SetBeginNode(3,axisXYZ[HEAD_A]);
	//	m_pDevice_Motion_AJIN->SetBeginNode(3,axisXYZ[HEAD_A]);
	//}
	
	m_pDevice_Motion_AJIN->SetBeginNode(6,axisXYZ[iHeadNo]);
}

void CDevice_Motion::SetEndNode(int iHeadNo)
{
	//if(iHeadNo != HEAD_MAX)
	//{
	//	m_pDevice_Motion_AJIN->SetEndNode(3,axisXYZ[iHeadNo]);

	//	//보간 동작 완료 확인//
	//	m_pDevice_Motion_AJIN->GetInterpolationComplete(3,axisXYZ[iHeadNo]);

	//}
	//else
	//{
	//	m_pDevice_Motion_AJIN->SetEndNode(3,axisXYZ[HEAD_A]);
	//	m_pDevice_Motion_AJIN->SetEndNode(3,axisXYZ[HEAD_A]);

	//	//보간 동작 완료 확인//
	//	m_pDevice_Motion_AJIN->GetInterpolationComplete(3,axisXYZ[HEAD_A]);
	//	m_pDevice_Motion_AJIN->GetInterpolationComplete(3,axisXYZ[HEAD_A]);
	//}

		m_pDevice_Motion_AJIN->SetEndNode(6,axisXYZ[iHeadNo]);

		//보간 동작 완료 확인//
		m_pDevice_Motion_AJIN->GetInterpolationComplete(6,axisXYZ[iHeadNo]);
}



void CDevice_Motion::SetBeginNode_4Axis(int iHeadNo)//YJCHO
{	
	//if(iHeadNo != HEAD_MAX)
	//{
	//	m_pDevice_Motion_AJIN->SetBeginNode_4Axis(4,axisXYZS[iHeadNo]);
	//}
	//else
	//{
	//	m_pDevice_Motion_AJIN->SetBeginNode_4Axis(4,axisXYZS[HEAD_A]);
	//	m_pDevice_Motion_AJIN->SetBeginNode_4Axis(4,axisXYZS[HEAD_A]);
	//}

	m_pDevice_Motion_AJIN->SetBeginNode_4Axis(6,axisXYZ[iHeadNo]);
}

void CDevice_Motion::SetEndNode_4Axis(int iHeadNo)//YJCHO
{
	//if(iHeadNo != HEAD_MAX)
	//{
	//	m_pDevice_Motion_AJIN->SetEndNode_4Axis(4,axisXYZS[iHeadNo]);

	//	//보간 동작 완료 확인//
	//	m_pDevice_Motion_AJIN->GetInterpolationComplete_4Axis(4,axisXYZS[iHeadNo]);

	//}
	//else
	//{
	//	m_pDevice_Motion_AJIN->SetEndNode_4Axis(4,axisXYZS[HEAD_A]);
	//	m_pDevice_Motion_AJIN->SetEndNode_4Axis(4,axisXYZS[HEAD_A]);

	//	//보간 동작 완료 확인//
	//	m_pDevice_Motion_AJIN->GetInterpolationComplete_4Axis(4,axisXYZS[HEAD_A]);
	//	m_pDevice_Motion_AJIN->GetInterpolationComplete_4Axis(4,axisXYZS[HEAD_A]);
	//}

	m_pDevice_Motion_AJIN->SetEndNode_4Axis(6,axisXYZ[iHeadNo]);

	//보간 동작 완료 확인//
	m_pDevice_Motion_AJIN->GetInterpolationComplete_4Axis(6,axisXYZ[iHeadNo]);
}


//보간구동 중 Trigger 신호 제어를 위한 함수 추가, 2018.05.01 오은환
BOOL CDevice_Motion::ContiIOSet(int iHeadNo)
{

//	long lIOAxis = 2; // Trigger I/O 속한 축 번호 , Z축 (2)
//	DWORD dwIONum = 4; // Trigger IO 번호 
	DWORD dwIONum = axisDispIO[iHeadNo]; // Trigger IO 번호 
	double dDelayTime = 0; // Trigger IO 사용 Delay Time 
	long lAxis = axisX[iHeadNo];
	long lIOAxis = axisZ[iHeadNo]; // Trigger I/O 속한 축 번호 , Z1축 (2), Z2축 (6)

	DWORD dwNodeNum[DOTTING_MAX] = {0,};
	DWORD dwIOState[DOTTING_MAX] = {FALSE,};
	long lSize = g_lSize[iHeadNo];

	for(int i = 0; i < lSize; i++)
	{
		dwNodeNum[i] = g_dwNodeNum[iHeadNo][i];
		dwIOState[i] = g_dwIOState[iHeadNo][i];
	}

//	m_pDevice_Motion_AJIN->ContiIOReSet(lAxis); // Trigger Event 등록 전 기존에 등록된 IO On/Off 정보 Reset 

	//EHOH
	m_pDevice_Motion_AJIN->ContiIOSet(lAxis, lIOAxis, dwNodeNum, dwIOState, lSize, dwIONum, dDelayTime);

	return 0;
}


void CDevice_Motion ::ContiIO_Set_Motion(long lCoord, long lSize, long lModuleType, long lpModuleNo, long lpBit, long lpOffOn, double dpDistTime, long lpDistTimeMode)
{
	m_pDevice_Motion_AJIN->ContiIO_Set(lCoord, lSize, lModuleType, &lpModuleNo, &lpBit, &lpOffOn, &dpDistTime, &lpDistTimeMode);
}


