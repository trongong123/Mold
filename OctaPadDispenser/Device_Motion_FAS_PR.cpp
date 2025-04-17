#include "StdAfx.h"
#include "Device_Motion_FAS_PR.h"
#include "OctaPadDispenserDoc.h"
#include "MainFrm.h"

CDevice_Motion_FAS_PR::CDevice_Motion_FAS_PR()
{
	InitializeCriticalSection(&critical_LockAxis);

	for(int iAxisNo = 0; iAxisNo < SPD_AXIS_MAX; iAxisNo++)
	{
		//Parameter Init
		// [HOME_SEQUENCE] -> 0: Origin Sensor 1: Z Origin 2: Limit Origin 3: Torque Origin 4: Torque Z Origin
		// [HOME_DIRECTION] -> 0 :CW , 1 : CCW
		// [MOTOR_DIRECTION] -> 0 :CW , 1 : CCW
		if(iAxisNo < SPD_AXIS_G1)
		{
			//P축
			m_InitParameter.RESOLUTION_1_CYCLE[iAxisNo] = 1;
			m_InitParameter.DISTANCE_1_CYCLE[iAxisNo] = 1.0;
			//---------------------------------------------------
			m_InitParameter.HOME_SPEED[iAxisNo] = 10000;
			m_InitParameter.HOME_SEARCHSPEED[iAxisNo] = 500;
			m_InitParameter.HOME_ACCDECTIME[iAxisNo] = 100;
			m_InitParameter.HOME_SEQUENCE[iAxisNo] = 2;
			m_InitParameter.HOME_DIRECTION[iAxisNo] = 1;
			m_InitParameter.HOME_OFFSET[iAxisNo] = 0;
			m_InitParameter.HOME_POSITIONSET[iAxisNo] = 0;

			//---------------------------------------------------
			m_InitParameter.MOTOR_DIRECTION[iAxisNo] = 0;
		}
		else
		{
			//G축
			m_InitParameter.RESOLUTION_1_CYCLE[iAxisNo] = 1;
			m_InitParameter.DISTANCE_1_CYCLE[iAxisNo] = 1.0;
			//---------------------------------------------------

			m_InitParameter.HOME_SPEED[iAxisNo] = 500;
			m_InitParameter.HOME_SEARCHSPEED[iAxisNo] = 1;
			m_InitParameter.HOME_ACCDECTIME[iAxisNo] = 100;
			m_InitParameter.HOME_SEQUENCE[iAxisNo] = 0;
			m_InitParameter.HOME_DIRECTION[iAxisNo] = 0;
			m_InitParameter.HOME_OFFSET[iAxisNo] = 50;
			m_InitParameter.HOME_POSITIONSET[iAxisNo] = 0;

			//---------------------------------------------------
			m_InitParameter.MOTOR_DIRECTION[iAxisNo] = 0;
		}
	}
}

CDevice_Motion_FAS_PR::~CDevice_Motion_FAS_PR()
{
	DeleteCriticalSection(&critical_LockAxis);
}

BOOL CDevice_Motion_FAS_PR::Motion_Port_Open()
{
	m_nPortNumber = g_pDevice_UserData->m_TesterTeach.Device_Setting.SPD_COMPORTNO;
	m_dwBaudrate = g_pDevice_UserData->m_TesterTeach.Device_Setting.SPD_BAUDRATE;

	CString strTmp = _T("");

	CString strPath = PATH_LOG_MOTION_SERIAL;
	FAS_SetLogPath((LPCTSTR)strPath);

	if(!FAS_Connect(m_nPortNumber, m_dwBaudrate))
	{
		AfxMessageBox(_T("connection failed."));
		return FALSE;
	}
	else
	{
		for(int i = 0; i < 20; i++)
		{
			if (FAS_IsSlaveExist(m_nPortNumber, static_cast<BYTE>(i)))
			{
				strTmp.Format(_T("FAS Port Open Slave Found : %d") , i);
				g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTmp);
			}
		}
	}

	return TRUE;
}

BOOL CDevice_Motion_FAS_PR::Motion_Port_Close()
{
	FAS_Close(m_nPortNumber);
	return TRUE;
}

BOOL CDevice_Motion_FAS_PR::Motion_Axis_Basic_Parameter()
{
	CString strTemp = _T("");
	int nReturn = RETURN_ERROR;

	for(int iAxisNo = 0; iAxisNo < SPD_AXIS_MAX; iAxisNo++)
	{
		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		// Gear Ratio 설정
		m_InitParameter.RESOLUTION_1_CYCLE[iAxisNo] = g_pDevice_UserData->m_TesterTeach.Device_Setting.RESOLUTION_1_CYCLE_SPD[iAxisNo];
		m_InitParameter.DISTANCE_1_CYCLE[iAxisNo] = g_pDevice_UserData->m_TesterTeach.Device_Setting.DISTANCE_1_CYCLE_SPD[iAxisNo];
		m_InitParameter.ENCODER_USE[iAxisNo] = g_pDevice_UserData->m_TesterTeach.Device_Setting.ENCODER_USE_SPD[iAxisNo];

		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		// Home speed 설정 
		nReturn = FAS_SetParameter(m_nPortNumber, iAxisNo, SERVO_ORGSPEED, m_InitParameter.HOME_SPEED[iAxisNo]);
		if (nReturn == FMM_OK)
		{
			strTemp.Format(_T("FAS_SetParameter Motor Home speed : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
		}
		else
		{
			strTemp.Format(_T("FAS_SetParameter Motor Home speed Error : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
			return FALSE;
		}

		// Home search speed 설정 
		nReturn = FAS_SetParameter(m_nPortNumber, iAxisNo, SERVO_ORGSEARCHSPEED, m_InitParameter.HOME_SEARCHSPEED[iAxisNo]);
		if (nReturn == FMM_OK)
		{
			strTemp.Format(_T("FAS_SetParameter Motor Home search speed : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
		}
		else
		{
			strTemp.Format(_T("FAS_SetParameter Motor Home search speed Error : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
			return FALSE;
		}

		// Home acc time 설정 
		nReturn = FAS_SetParameter(m_nPortNumber, iAxisNo, SERVO_ORGACCDECTIME, m_InitParameter.HOME_ACCDECTIME[iAxisNo]);
		if (nReturn == FMM_OK)
		{
			strTemp.Format(_T("FAS_SetParameter Motor Home acc time : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
		}
		else
		{
			strTemp.Format(_T("FAS_SetParameter Motor Home acc time Error : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
			return FALSE;
		}

		nReturn = FAS_SetParameter(m_nPortNumber, iAxisNo, SERVO_ORGMETHOD, m_InitParameter.HOME_SEQUENCE[iAxisNo]);
		if (nReturn == FMM_OK)
		{
			strTemp.Format(_T("FAS_SetParameter Motor Home Sequence : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
		}
		else
		{
			strTemp.Format(_T("FAS_SetParameter Motor Home Sequence Error : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
			return FALSE;
		}

		nReturn = FAS_SetParameter(m_nPortNumber, iAxisNo, SERVO_ORGDIR, m_InitParameter.HOME_DIRECTION[iAxisNo]);
		if (nReturn == FMM_OK)
		{
			strTemp.Format(_T("FAS_SetParameter Motor Homing Direction : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
		}
		else
		{
			strTemp.Format(_T("FAS_SetParameter Motor Homing Direction Error : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
			return FALSE;
		}

		// Homing Offset
		nReturn = FAS_SetParameter(m_nPortNumber, iAxisNo, SERVO_ORGOFFSET, m_InitParameter.HOME_OFFSET[iAxisNo]);
		if (nReturn == FMM_OK)
		{
			strTemp.Format(_T("FAS_SetParameter Motor Home Offset : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
		}
		else
		{
			strTemp.Format(_T("FAS_SetParameter Motor Home Offset Error : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
			return FALSE;
		}

		// Home Position Set
		nReturn = FAS_SetParameter(m_nPortNumber, iAxisNo, SERVO_ORGPOSITIONSET, m_InitParameter.HOME_POSITIONSET[iAxisNo]);
		if (nReturn == FMM_OK)
		{
			strTemp.Format(_T("FAS_SetParameter Motor Home Position Set : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
		}
		else
		{
			strTemp.Format(_T("FAS_SetParameter Motor Home Position Set Error : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
			return FALSE;
		}
		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

		nReturn = FAS_SetParameter(m_nPortNumber, iAxisNo, SERVO_INPOSITIONVALUE, 1);
		if (nReturn == FMM_OK)
		{
			strTemp.Format(_T("FAS_SetParameter Motor Direction : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
		}
		else
		{
			strTemp.Format(_T("FAS_SetParameter Motor Direction Error : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
			return FALSE;
		}

		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////		
		nReturn = FAS_SetParameter(m_nPortNumber, iAxisNo, SERVO_MOTIONDIR, m_InitParameter.MOTOR_DIRECTION[iAxisNo]);
		if (nReturn == FMM_OK)
		{
			strTemp.Format(_T("FAS_SetParameter Motor Direction : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
		}
		else
		{
			strTemp.Format(_T("FAS_SetParameter Motor Direction Error : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
			return FALSE;
		}

		
		// Motor ACCEL
		//nRtn = FAS_SetParameter(nPortNumber, i, 3, m_InitParameter.ACC[i]);
		//if (nRtn == FMM_OK)
		//{
		//	strtmp.Format(_T("FAS_SetParameter Motor Acc : %d"),nRtn);
		//	//pView->SaveLog(LOG_EVENT, JOB_STEP_TEMP,strtmp);
		//}
		//else
		//{
		//	strtmp.Format(_T("FAS_SetParameter Motor Acc Error : %d"),nRtn);
		//	//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
		//	return FALSE;
		//}
		//// Motor DECEL
		//nRtn = FAS_SetParameter(nPortNumber, i, 4, m_InitParameter.DEC[i]);
		//if (nRtn == FMM_OK)
		//{
		//	strtmp.Format(_T("FAS_SetParameter Motor Dcc : %d"),nRtn);
		//	//pView->SaveLog(LOG_EVENT, JOB_STEP_TEMP,strtmp);
		//}
		//else
		//{
		//	strtmp.Format(_T("FAS_SetParameter Motor Dcc Error : %d"),nRtn);
		//	//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
		//	return FALSE;
		//}
		//// Motor JOG SPEED
		//nRtn = FAS_SetParameter(nPortNumber, i, 6, m_InitParameter.SPEED[i]);
		//if (nRtn == FMM_OK)
		//{
		//	strtmp.Format(_T("FAS_SetParameter Motor JOG SPEED : %d"),nRtn);
		//	//pView->SaveLog(LOG_EVENT, JOB_STEP_TEMP,strtmp);
		//}
		//else
		//{
		//	strtmp.Format(_T("FAS_SetParameter Motor JOG SPEED Error : %d"),nRtn);
		//	strtmp.Format(_T("FAS_SetParameter Motor JOG SPEED Error : %d"),nRtn);
		//	//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
		//	return FALSE;
		//}
		//// Motor JOG ACCEL / DECEL
		//nRtn = FAS_SetParameter(nPortNumber, i, 8, m_InitParameter.ACC[i]);
		//if (nRtn == FMM_OK)
		//{
		//	strtmp.Format(_T("FAS_SetParameter Motor JOG ACCEL / DECEL : %d"),nRtn);
		//	//pView->SaveLog(LOG_EVENT, JOB_STEP_TEMP,strtmp);
		//}
		//else
		//{
		//	strtmp.Format(_T("FAS_SetParameter Motor JOG ACCEL / DECEL Error : %d"),nRtn);
		//	//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
		//	return FALSE;
		//}
		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		// 수정일자 20160518 // 수정자 : 유건길S // 수정내용 : Limit Level B접점으로 수정
		// Limit Sensor A/B 접점 설정 TRUE:Act High  FAILE:Act Low
		nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 1, SERVO_IN_BITMASK_LIMITN, LEVEL_LOW_ACTIVE);
		if (nReturn == FMM_OK)
		{
			strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_LIMIT : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
		}
		else
		{
			strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_LIMIT Error : %d"), nReturn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
			return FALSE;
		}

		//////////////////////////////////////////////////////////////////////////
		//IO PinMap 설정 ( User I/O Setting)
		switch(iAxisNo/4)
		{
		case 0:		//P축 (Plus_R)
			{
				// Input 1
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 3, SERVO_IN_BITMASK_USERIN0, FALSE);
				if (nReturn == FMM_OK)  
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN0 : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN0 Error : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Input 2
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 4, SERVO_IN_BITMASK_USERIN1, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN1 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN1 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Input 3
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 5, SERVO_IN_BITMASK_USERIN2, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN2 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN2 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, strTemp);
					return FALSE;
				}
				// Input 4
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 6, SERVO_IN_BITMASK_USERIN3, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN3 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN3 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Input 5
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 7, SERVO_IN_BITMASK_USERIN4,FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN4 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN4 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Input 6
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 8, SERVO_IN_BITMASK_USERIN5, FALSE);
				if(nReturn == FMM_OK) 
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN5 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN5 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Input 7
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 9, SERVO_IN_BITMASK_PTA5, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN6 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN6 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Input 8
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 10, SERVO_IN_BITMASK_PTA6, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN7 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN7 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Input 9
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 11, SERVO_IN_BITMASK_PTA7, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN8 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN8 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}

				//////////////////////////////////////////////////////////////////////////
				// Output 1
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 13,SERVO_OUT_BITMASK_USEROUT0, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT0 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT0 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Output 2
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 14, SERVO_OUT_BITMASK_USEROUT1, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT1 : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT1 Error : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Output 3
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 15, SERVO_OUT_BITMASK_USEROUT2, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT2 : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT2 Error : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Output 4
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 16, SERVO_OUT_BITMASK_USEROUT3, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT3 : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT3 Error : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Output 5
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 17, SERVO_OUT_BITMASK_USEROUT4,FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT4 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT4 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Output 6
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 18, SERVO_OUT_BITMASK_USEROUT5, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT5 : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT5 Error : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Output 7
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 19, SERVO_OUT_BITMASK_USEROUT6, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT6 : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT6 Error : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Output 8
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 20, SERVO_OUT_BITMASK_USEROUT7, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT7 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT7 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Output 9
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 21, SERVO_OUT_BITMASK_USEROUT8, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT8 : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT8 Error : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
			}
			break;
		case 1:		//G축 (Plus_R_Mini)
			{
				// Input 1
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 3, SERVO_IN_BITMASK_USERIN0, FALSE);
				if (nReturn == FMM_OK)  
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN0 : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN0 Error : %d"),nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Input 2
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 4, SERVO_IN_BITMASK_USERIN1, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN1 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN1 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Input 3
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 5, SERVO_IN_BITMASK_USERIN2, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN2 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN2 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, strTemp);
					return FALSE;
				}
				// Input 4
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 6, SERVO_IN_BITMASK_USERIN3, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN3 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN3 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Input 5
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 7, SERVO_IN_BITMASK_USERIN4,FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN4 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN4 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Input 6
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 8, SERVO_IN_BITMASK_USERIN5, FALSE);
				if(nReturn == FMM_OK) 
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN5 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN5 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}
				// Input 7
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 9, SERVO_IN_BITMASK_PTA5, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN6 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap SERVO_IN_BITMASK_USERIN6 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}

				//////////////////////////////////////////////////////////////////////////
				// Output 1
				nReturn = FAS_SetIOAssignMap(m_nPortNumber, iAxisNo, 11,SERVO_OUT_BITMASK_USEROUT0, FALSE);
				if (nReturn == FMM_OK)
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT0 : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP,strTemp);
				}
				else
				{
					strTemp.Format(_T("FAS_SetIOAssignMap STEP_OUT_BITMASK_USEROUT0 Error : %d"), nReturn);
					g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
					return FALSE;
				}				
			}	
			break;
		default:
			return FALSE;
		}
	}

	return TRUE;
}

BOOL CDevice_Motion_FAS_PR::Dio_OutBitWrite(unsigned short BitAddr, BOOL bOnOff)
{
	int		nRtn = RETURN_ERROR;
	DWORD	dwOUT_BITMASK[9] = {SERVO_OUT_BITMASK_USEROUT0, SERVO_OUT_BITMASK_USEROUT1, SERVO_OUT_BITMASK_USEROUT2, SERVO_OUT_BITMASK_USEROUT3, SERVO_OUT_BITMASK_USEROUT4, SERVO_OUT_BITMASK_USEROUT5, SERVO_OUT_BITMASK_USEROUT6, SERVO_OUT_BITMASK_USEROUT7, SERVO_OUT_BITMASK_USEROUT8};
	
	// 출력(Output) 포트로에 1비트의 데이터를 써 넣는다.
	if(bOnOff == TRUE)
	{
		if(BitAddr > 35)
		{
			BitAddr = BitAddr - 36;
			nRtn = FAS_SetIOOutput(m_nPortNumber, (4 + BitAddr), dwOUT_BITMASK[0], 0x00000000);

		}
		else
		{
			// 모듈이 전부 I/O 9ea로만 구성되어 있을 경우임..
			nRtn = FAS_SetIOOutput(m_nPortNumber, BitAddr/9, dwOUT_BITMASK[BitAddr%9], 0x00000000);
		}		
	}
	else
	{
		if(BitAddr > 35)
		{
			BitAddr = BitAddr - 36;
			nRtn = FAS_SetIOOutput(m_nPortNumber, (4 + BitAddr), 0x00000000, dwOUT_BITMASK[0]);
		}
		else
		{
			// 모듈이 전부 I/O 9ea로만 구성되어 있을 경우임..
			nRtn = FAS_SetIOOutput(m_nPortNumber, BitAddr/9, 0x00000000, dwOUT_BITMASK[BitAddr%9]);
		}		
	}

	return (nRtn == FMM_OK) ? TRUE : FALSE;
}

BOOL CDevice_Motion_FAS_PR::Dio_OutBitRead(unsigned short BitAddr)
{
	int		nRtn = RETURN_ERROR;
	BOOL	bResult = FALSE;
	DWORD	dwOutput;
	DWORD	dwOUT_BITMASK[9] = {SERVO_OUT_BITMASK_USEROUT0, SERVO_OUT_BITMASK_USEROUT1, SERVO_OUT_BITMASK_USEROUT2, SERVO_OUT_BITMASK_USEROUT3, SERVO_OUT_BITMASK_USEROUT4, SERVO_OUT_BITMASK_USEROUT5, SERVO_OUT_BITMASK_USEROUT6, SERVO_OUT_BITMASK_USEROUT7, SERVO_OUT_BITMASK_USEROUT8};

	
	if(BitAddr > 35)
	{
		BitAddr = BitAddr - 36;
		nRtn = FAS_GetIOOutput(m_nPortNumber, (4 + BitAddr), &dwOutput);
		bResult = (dwOutput & dwOUT_BITMASK[0]) ? TRUE : FALSE;
	}
	else
	{
		// 모듈이 전부 I/O 9ea로만 구성되어 있을 경우임..
		nRtn = FAS_GetIOOutput(m_nPortNumber, BitAddr/9, &dwOutput);
		bResult = (dwOutput & dwOUT_BITMASK[BitAddr%9]) ? TRUE : FALSE;
	}
	
	return ((nRtn == FMM_OK) && (bResult)) ? TRUE : FALSE;		
}

BOOL CDevice_Motion_FAS_PR::Dio_InBitRead(unsigned short BitAddr)
{
	int		nRtn = RETURN_ERROR;
	BOOL	bResult = FALSE;
	DWORD	dwInput;
	DWORD	dwIN_BITMASK[9] = {SERVO_IN_BITMASK_USERIN0, SERVO_IN_BITMASK_USERIN1, SERVO_IN_BITMASK_USERIN2, SERVO_IN_BITMASK_USERIN3, SERVO_IN_BITMASK_USERIN4, SERVO_IN_BITMASK_USERIN5, SERVO_IN_BITMASK_PTA5, SERVO_IN_BITMASK_PTA6, SERVO_IN_BITMASK_PTA7};

	// 모듈이 전부 I/O 9ea로만 구성되어 있을 경우임..
	if(BitAddr > 35)
	{
		BitAddr = BitAddr - 36;
		nRtn = FAS_GetIOInput(m_nPortNumber, (4 + BitAddr/7), &dwInput);
		bResult = (dwInput & dwIN_BITMASK[BitAddr%7]) ? TRUE : FALSE;
	}
	else
	{
		nRtn = FAS_GetIOInput(m_nPortNumber, BitAddr/9, &dwInput);
		bResult = (dwInput & dwIN_BITMASK[BitAddr%9]) ? TRUE : FALSE;
	}

	return ((nRtn == FMM_OK) && (bResult)) ? TRUE : FALSE;	
}

BOOL CDevice_Motion_FAS_PR::GetServoEnable( long lAxisNo )
{
	DWORD dwAxisStatus;
	int nRtn;
	CString strLog = _T("");

	if(lAxisNo < SPD_AXIS_G1)
	{
		EZISERVO_AXISSTATUS stAxisStatus;

		nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxisNo, &dwAxisStatus);
		stAxisStatus.dwValue = dwAxisStatus;

		if(nRtn != FMM_OK)
		{
			strLog.Format(_T("GetServoEnable Error. : %d"), nRtn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, strLog);
			return FALSE;
		}
		
		return (stAxisStatus.FFLAG_SERVOON == TRUE) ? TRUE : FALSE;
	}
	else
	{
		EZISTEP_MINI_AXISSTATUS stAxisStatus;

		nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxisNo, &dwAxisStatus);
		stAxisStatus.dwValue = dwAxisStatus;

		if(nRtn != FMM_OK)
		{
			strLog.Format(_T("GetServoEnable Error. : %d"), nRtn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, strLog);
			return FALSE;
		}

		return (stAxisStatus.FFLAG_ALARMRESET != TRUE) ? TRUE : FALSE;
	}
}

BOOL CDevice_Motion_FAS_PR::ServoEnable(long lAxisNo, BOOL bServoON)
{
	CString strTemp = _T("");
	int	 nRtn = RETURN_ERROR;

	FAS_StepAlarmReset(m_nPortNumber, (BYTE)lAxisNo, !bServoON);

	nRtn = FAS_ServoEnable(m_nPortNumber, (BYTE)lAxisNo, bServoON);

	if (nRtn != FMM_OK)
	{
		strTemp.Format(_T("ServoEnable Error. : %d"),nRtn);
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
		return FALSE;
	}
	return TRUE;
}


BOOL CDevice_Motion_FAS_PR::ServoEnableAll(BOOL bServoON)
{
	CString strTemp = _T("");

	for(int iAxisNo = 0; iAxisNo < SPD_AXIS_MAX; iAxisNo++)
	{
		ServoEnable(iAxisNo, bServoON);
	}

	return TRUE;
}

BOOL CDevice_Motion_FAS_PR::Motion_Home_Start(long lAxisNo)
{
	CString strTemp = _T("");
	int	 nRtn = RETURN_ERROR;

	nRtn = FAS_MoveOriginSingleAxis(m_nPortNumber, (BYTE)lAxisNo);

	if(nRtn != FMM_OK)
	{
		strTemp.Format(_T("Motion_Home_Start Error. : %d"),nRtn);
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
		return FALSE;
	}

	return TRUE;
}


BOOL CDevice_Motion_FAS_PR::GetServoAlarm( long lAxisNo )
{
	DWORD dwAxisStatus;
	int nRtn;
	CString strLog = _T("");

	if(lAxisNo < SPD_AXIS_G1)
	{
		EZISERVO_AXISSTATUS stAxisStatus;


		nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxisNo, &dwAxisStatus);
		stAxisStatus.dwValue = dwAxisStatus;

		if(nRtn != FMM_OK)
		{
			strLog.Format(_T("GetServoAlarm Error. : %d"), nRtn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, strLog);
			return FALSE;
		}

		return (stAxisStatus.FFLAG_ERRORALL == TRUE) ? TRUE : FALSE;
	}
	else
	{
		EZISTEP_MINI_AXISSTATUS stAxisStatus;

		nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxisNo, &dwAxisStatus);
		stAxisStatus.dwValue = dwAxisStatus;

		if(nRtn != FMM_OK)
		{
			strLog.Format(_T("GetServoAlarm Error. : %d"), nRtn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, strLog);
			return FALSE;
		}

		return (stAxisStatus.FFLAG_ERRORALL == TRUE) ? TRUE : FALSE;
	}	
}

BOOL CDevice_Motion_FAS_PR::ServoAlarmReset(long lAxisNo)
{
	CString strTemp = _T("");
	int	 nRtn = RETURN_ERROR;

	if(lAxisNo < SPD_AXIS_G1)
	{
		nRtn = FAS_ServoAlarmReset(m_nPortNumber, (BYTE)lAxisNo);
	}
	else
	{
		nRtn = FAS_StepAlarmReset(m_nPortNumber, (BYTE)lAxisNo,TRUE);
		Sleep(10);
		nRtn = FAS_StepAlarmReset(m_nPortNumber, (BYTE)lAxisNo,FALSE);
	}

	

	if(nRtn != FMM_OK)
	{
		strTemp.Format(_T("ServoAlarmReset Error. Axis: %d Err: %d"),lAxisNo ,nRtn);
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
		return FALSE;
	}
	return TRUE;
}
BOOL CDevice_Motion_FAS_PR::ServoAlarmResetAll()
{
	CString strTemp = _T("");
	int	 nRtn = RETURN_ERROR;
	BYTE lAxisNo;

	for(lAxisNo = 0 ; lAxisNo < SPD_AXIS_MAX;  lAxisNo++)
	{
		nRtn = FAS_StepAlarmReset(m_nPortNumber, (BYTE)lAxisNo, TRUE);
		Sleep(10);
		nRtn = FAS_StepAlarmReset(m_nPortNumber, (BYTE)lAxisNo, FALSE);

		nRtn = FAS_ServoAlarmReset(m_nPortNumber, (BYTE)lAxisNo);

		if(nRtn != FMM_OK)
		{
			strTemp.Format(_T("ServoAlarmResetAll Error. Axis: %d Err: %d"),lAxisNo ,nRtn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);
			return FALSE;
		}
	}
	return TRUE;
}

void CDevice_Motion_FAS_PR::ServoClearPosition(long lAxisNo)
{
	CString strTemp = _T("");
	int	 nRtn = RETURN_ERROR;

	nRtn = FAS_ClearPosition(m_nPortNumber, (BYTE)lAxisNo);

	if (nRtn != FMM_OK)
	{
		strTemp.Format(_T("ServoClearPosition Error. Axis: %d Err: %d"),lAxisNo ,nRtn);
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);	
	}	
}

void CDevice_Motion_FAS_PR::ServoClearPositionAll()
{
	CString strTemp = _T("");
	int	 nRtn = RETURN_ERROR;
	BYTE lAxisNo;

	for(lAxisNo = 0 ; lAxisNo < SPD_AXIS_MAX; lAxisNo++)
	{
		nRtn = FAS_ClearPosition(m_nPortNumber, (BYTE)lAxisNo);

		if (nRtn != FMM_OK)
		{
			strTemp.Format(_T("ServoClearPositionAll Error. Axis: %d Err: %d"),lAxisNo ,nRtn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strTemp);			
		}
	}
}

BOOL CDevice_Motion_FAS_PR::GetCommandPos(long lAxisNo, double* dPos, BOOL bGetPulseValue)
{
	CString strtmp = _T("");
	int	 nRtn = RETURN_ERROR;
	long lValue;

	nRtn = FAS_GetCommandPos(m_nPortNumber, (BYTE)lAxisNo, &lValue);

	if(nRtn == FMM_OK)
	{
		if(bGetPulseValue == TRUE)
		{	*dPos = lValue;	}
		else
		{	*dPos = PosConvertercnttomm(lAxisNo, lValue);	}
		
		return TRUE;
	}

	return FALSE;
}

BOOL CDevice_Motion_FAS_PR::SetCommandPos(long lAxisNo, double dPos, BOOL bSetPulseValue)
{
	CString strtmp = _T("");
	int	 nRtn = RETURN_ERROR;
	long lValue = 0;

	if(bSetPulseValue == TRUE)
	{	lValue = dPos;	}
	else
	{	lValue = PosConvertermmtocnt(lAxisNo, dPos);	}

	nRtn = FAS_SetCommandPos(m_nPortNumber, (BYTE)lAxisNo, lValue);

	if (nRtn == FMM_OK)
	{
		return TRUE;
	}
	else
	{
		strtmp.Format(_T("SetCommandPos Error. Axis: %d Err: %d"),lAxisNo ,nRtn);
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, strtmp);
		return FALSE;
	}
}

BOOL CDevice_Motion_FAS_PR::GetActualPos(long lAxisNo, double* dPos, BOOL bGetPulseValue)
{
	CString strtmp = _T("");
	int	 nRtn = RETURN_ERROR;
	long lValue;

	nRtn = FAS_GetActualPos(m_nPortNumber, (BYTE)lAxisNo, &lValue);

	if(nRtn == FMM_OK)
	{
		if(bGetPulseValue == TRUE)
		{	*dPos = lValue;	}
		else
		{	*dPos = PosConvertercnttomm(lAxisNo , lValue);	}
		
		return TRUE;
	}

	return FALSE;
}

BOOL CDevice_Motion_FAS_PR::GetActualVel(long lAxisNo, double* dPos)
{
	int	 nRtn = RETURN_ERROR;
	long lValue;

	nRtn = FAS_GetActualVel(m_nPortNumber, (BYTE)lAxisNo, &lValue);

	if(nRtn == FMM_OK)
	{
		*dPos = VelConvertercnttomm(lAxisNo ,lValue);
		return TRUE;
	}

	return FALSE;
}

void CDevice_Motion_FAS_PR::MoveStop(long lAxisNo)
{
	CString strtmp = _T("");
	int	 nRtn = RETURN_ERROR;

	nRtn = FAS_MoveStop(m_nPortNumber, (BYTE)lAxisNo);

	if(nRtn != FMM_OK)
	{
		strtmp.Format(_T("FAS_MoveStop Error. Axis: %d Err: %d"),lAxisNo ,nRtn);
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strtmp);
	}	
}

void CDevice_Motion_FAS_PR::MoveStop_Emg(long lAxisNo)
{
	CString strtmp = _T("");
	int	 nRtn = RETURN_ERROR;

	nRtn = FAS_EmergencyStop(m_nPortNumber, (BYTE)lAxisNo);

	if (nRtn != FMM_OK)
	{
		strtmp.Format(_T("MoveStop_Emg Error happended Axis: %d Err: %d"),lAxisNo ,nRtn);
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strtmp);
	}
}

void CDevice_Motion_FAS_PR::MoveStop_All()
{
	CString strtmp = _T("");
	int	 nRtn = RETURN_ERROR;
	BYTE lAxisNo;

	for(lAxisNo = 0; lAxisNo < SPD_AXIS_MAX; lAxisNo++)
	{	
		nRtn = FAS_MoveStop(m_nPortNumber, (BYTE)lAxisNo);

		if(nRtn != FMM_OK)
		{
			strtmp.Format(_T("MoveStop_All Error happended Axis: %d Err: %d"),lAxisNo ,nRtn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strtmp);
		}	

		Sleep(5);
	}
}

void CDevice_Motion_FAS_PR::MoveStop_All_Emg()
{
	CString strtmp = _T("");
	int	 nRtn = RETURN_ERROR;
	BYTE lAxisNo;

	for(lAxisNo = 0; lAxisNo < SPD_AXIS_MAX; lAxisNo++)
	{
		nRtn = FAS_EmergencyStop(m_nPortNumber, (BYTE)lAxisNo);

		if (nRtn != FMM_OK)
		{
			strtmp.Format(_T("MoveStop_All_Emg Error happended Axis: %d Err: %d"),lAxisNo ,nRtn);
			g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP,strtmp);
		}
	}
}

BOOL CDevice_Motion_FAS_PR::GetAxisMotionEnd(long lAxisNo)
{
	DWORD dwAxisStatus;
	int	 nRtn = RETURN_ERROR;
	CString strLog = _T("");

	if(lAxisNo < SPD_AXIS_G1)
	{
		EZISERVO_AXISSTATUS stAxisStatus;
		
		nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxisNo, &dwAxisStatus);
		stAxisStatus.dwValue = dwAxisStatus;

		if(nRtn != FMM_OK)
		{
			return FALSE;
		}

		return ((nRtn == FMM_OK) && (stAxisStatus.FFLAG_MOTIONING != TRUE)) ? TRUE : FALSE;
	}
	else
	{
		EZISTEP_MINI_AXISSTATUS stAxisStatus;

		nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxisNo, &dwAxisStatus);
		stAxisStatus.dwValue = dwAxisStatus;

		return ((nRtn == FMM_OK) && (stAxisStatus.FFLAG_MOTIONING != TRUE)) ? TRUE : FALSE;
	}
}

BOOL CDevice_Motion_FAS_PR::GetAxisState(long lAxisNo, BOOL* bError, BOOL* bHomeEnd, int* iLimit)
{
	DWORD dwAxisStatus;
	int	 nRtn = RETURN_ERROR;
	CString strLog = _T("");

	if(lAxisNo < SPD_AXIS_G1)
	{
		EZISERVO_AXISSTATUS stAxisStatus;

		nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxisNo, &dwAxisStatus);
		stAxisStatus.dwValue = dwAxisStatus;

		if(nRtn != FMM_OK)
		{
			return FALSE;
		}

		(stAxisStatus.FFLAG_ERRORALL == TRUE)		? *bError = TRUE	: *bError = FALSE;
		(stAxisStatus.FFLAG_ORIGINRETOK == TRUE)	? *bHomeEnd = TRUE	: *bHomeEnd = FALSE;

		if(stAxisStatus.FFLAG_HWPOSILMT == TRUE && stAxisStatus.FFLAG_HWNEGALMT == FALSE)
		{
			*iLimit = LIMIT_P;
		}
		else if(stAxisStatus.FFLAG_HWPOSILMT == FALSE && stAxisStatus.FFLAG_HWNEGALMT == TRUE)
		{
			*iLimit = LIMIT_N;
		}
		else if(stAxisStatus.FFLAG_HWPOSILMT == TRUE && stAxisStatus.FFLAG_HWNEGALMT == TRUE)
		{
			*iLimit = LIMIT_ALL;
		}
		else
		{
			*iLimit = LIMIT_NO;
		}
	}
	else
	{
		EZISTEP_MINI_AXISSTATUS stAxisStatus;

		nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxisNo, &dwAxisStatus);
		stAxisStatus.dwValue = dwAxisStatus;

		if(nRtn != FMM_OK)
		{
			return FALSE;
		}

		(stAxisStatus.FFLAG_ERRORALL == TRUE)		? *bError = TRUE	: *bError = FALSE;
		(stAxisStatus.FFLAG_ORIGINRETOK == TRUE)	? *bHomeEnd = TRUE	: *bHomeEnd = FALSE;

		*iLimit = LIMIT_NO;
	}

	return TRUE;
}

// BOOL CDevice_Motion_FAS_PR::MoveInc(long lAxisNo, double dist, double vel, BYTE wait)
// {
// 	CString strtmp = _T("");
// 	int	 nRtn = RETURN_ERROR;
// 	long tmp_dist = 0;
// 	DWORD tmp_vel = 0;
// 	DWORD dwAxisStatus;
// 	EZISERVO_AXISSTATUS stAxisStatus;
// 
// 	tmp_dist = PosConvertermmtocnt(lAxisNo, dist);
// 	tmp_vel = VelConvertermmtocnt(lAxisNo, vel);
// 
// 	nRtn = FAS_MoveSingleAxisIncPos(nPortNumber, (BYTE)lAxisNo, tmp_dist, tmp_vel );
// 
// 	if (nRtn != FMM_OK)
// 	{
// 		strtmp.Format(_T("MoveInc happended : %d"),nRtn);
// 		//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
// 		return FALSE;
// 	}
// 	if(wait == TRUE)
// 	{
// 		while(1)
// 		{
// 			nRtn = FAS_GetAxisStatus(nPortNumber, (BYTE)lAxisNo, &dwAxisStatus);
// 			stAxisStatus.dwValue = dwAxisStatus;
// 
// 			if (nRtn != FMM_OK)
// 			{
// 				strtmp.Format(_T("MoveInc GetAxisStatus happended : %d"),nRtn);
// 				//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
// 				return FALSE;
// 			}
// 
// 			if (stAxisStatus.FFLAG_MOTIONING != TRUE)
// 			{
// 				//strtmp.Format("MotionInc Moving End: %d",lAxisNo);
// 				////pView->SaveLog(LOG_EVENT, JOB_STEP_TEMP,strtmp);
// 				return TRUE;
// 			}		
// 			Sleep(10);
// 		}
// 	}
// 
// 	return TRUE;
// }

// 가감속 단위 : msec (가감속 하는데 걸리는 시간을 나타내며, 클수록 느림 / 하한 1 / 상한 9,999)
BOOL CDevice_Motion_FAS_PR::MoveInc(long lAxisNo, double dPos, double dVel, double dAccel, double dDecel, BYTE wait)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	CString strtmp = _T("");
	int	 nRtn = RETURN_ERROR;
	long tmp_dist = 0;
	DWORD tmp_vel = 0;
	DWORD dwAxisStatus;
	MOTION_OPTION_EX Opt = {0};

	tmp_dist = PosConvertermmtocnt(lAxisNo, dPos);
	tmp_vel = VelConvertermmtocnt(lAxisNo, dVel);

	Opt.flagOption.BIT_USE_CUSTOMACCEL = TRUE;
	Opt.flagOption.BIT_USE_CUSTOMDECEL = TRUE;

	Opt.wCustomAccelTime = (WORD)dAccel;
	Opt.wCustomDecelTime = (WORD)dDecel;

	nRtn = FAS_MoveSingleAxisIncPosEx(m_nPortNumber, (BYTE)lAxisNo, tmp_dist, tmp_vel, &Opt);

	if(nRtn != FMM_OK)
	{
		strtmp.Format(_T("MoveInc happended : %d"),nRtn);
		//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
		return FALSE;
	}

	if(lAxisNo < SPD_AXIS_G1)
	{
		EZISERVO_AXISSTATUS stAxisStatus;

		if(wait == TRUE)
		{
			while(1)
			{
				nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxisNo, &dwAxisStatus);
				stAxisStatus.dwValue = dwAxisStatus;

				if(nRtn != FMM_OK)
				{
// 					strtmp.Format(_T("MoveInc GetAxisStatus happended : %d"),nRtn);
					//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
					return FALSE;
				}

				if(stAxisStatus.FFLAG_MOTIONING != TRUE)
				{
					//strtmp.Format("MotionInc Moving End: %d",lAxisNo);
					////pView->SaveLog(LOG_EVENT, JOB_STEP_TEMP,strtmp);
					break;
				}

				//pFrame->XSleep(10);
			}
		}
	}
	else
	{
		EZISTEP_MINI_AXISSTATUS stAxisStatus;

		if(wait == TRUE)
		{
			while(1)
			{
				nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxisNo, &dwAxisStatus);
				stAxisStatus.dwValue = dwAxisStatus;

				if(nRtn != FMM_OK)
				{
					// 					strtmp.Format(_T("MoveInc GetAxisStatus happended : %d"),nRtn);
					//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
					return FALSE;
				}

				if(stAxisStatus.FFLAG_MOTIONING != TRUE)
				{
					//strtmp.Format("MotionInc Moving End: %d",lAxisNo);
					////pView->SaveLog(LOG_EVENT, JOB_STEP_TEMP,strtmp);
					break;
				}

				//pFrame->XSleep(10);
			}
		}
	}

	return TRUE;
}

// 가감속 단위 : msec (가감속 하는데 걸리는 시간을 나타내며, 클수록 느림 / 하한 1 / 상한 9,999)
BOOL CDevice_Motion_FAS_PR::MoveAbs(long lAxisNo, double dPos, double dVel, double dAccel, double dDecel, BYTE wait)
{
	CString strtmp = _T("");
	int	 nRtn = RETURN_ERROR;
	long tmp_pos = 0;
	DWORD tmp_vel = 0;
	DWORD dwAxisStatus;
	MOTION_OPTION_EX Opt = {0};

	tmp_pos = PosConvertermmtocnt(lAxisNo, dPos);
	tmp_vel = VelConvertermmtocnt(lAxisNo, dVel);

	Opt.flagOption.BIT_USE_CUSTOMACCEL = TRUE;
	Opt.flagOption.BIT_USE_CUSTOMDECEL = TRUE;

	Opt.wCustomAccelTime = (WORD)dAccel;
	Opt.wCustomDecelTime = (WORD)dDecel;

	nRtn = FAS_MoveSingleAxisAbsPosEx(m_nPortNumber, (BYTE)lAxisNo, tmp_pos , tmp_vel, &Opt);

	if (nRtn != FMM_OK)
	{
// 		strtmp.Format(_T("MoveAbs Error happended : %d"),nRtn);
		//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
		return FALSE;
	}

	if(lAxisNo < SPD_AXIS_G1)
	{
		EZISERVO_AXISSTATUS stAxisStatus;

		if(wait == TRUE)
		{
			while(1)
			{
				nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxisNo, &dwAxisStatus);
				stAxisStatus.dwValue = dwAxisStatus;

				if(nRtn != FMM_OK)
				{
// 					strtmp.Format(_T("MoveAbs Err happended : %d"),nRtn);
					//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
					return FALSE;
				}

				if(stAxisStatus.FFLAG_MOTIONING != TRUE)
				{
					//strtmp.Format("MoveAbs Moving End: %d",lAxisNo);
					////pView->SaveLog(LOG_EVENT, JOB_STEP_TEMP,_T(strtmp));
					break;
				}	
				//Sleep(10);
			}
		}
	}
	else
	{
		EZISTEP_MINI_AXISSTATUS stAxisStatus;

		if(wait == TRUE)
		{
			while(1)
			{
				nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxisNo, &dwAxisStatus);
				stAxisStatus.dwValue = dwAxisStatus;

				if(nRtn != FMM_OK)
				{
					//strtmp.Format(_T("MoveAbs Err happended : %d"),nRtn);
					//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
					return FALSE;
				}

				if(stAxisStatus.FFLAG_MOTIONING != TRUE)
				{
					//strtmp.Format("MoveAbs Moving End: %d",lAxisNo);
					//pView->SaveLog(LOG_EVENT, JOB_STEP_TEMP,_T(strtmp));
					break;
				}	
				//Sleep(10);
			}
		}
	}

	return TRUE;
}

BOOL CDevice_Motion_FAS_PR::MoveAbsMulti(WORD nAxisCount, long *lAxisNo, double *dPos, double *dVel, double *dAccel, double *dDecel, WORD wait)
{
	CString strtmp = _T("");
	int nRtn;
	int i=0;
	long	lAxis[32] = {0,};
	double	dMPos[32] = {0.0,}, dMVel[32] = {0.0,}, dMAcc[32] = {0.0,}, dMDec[32] = {0.0,};
	DWORD dwAxisStatus;

	for(i = 0 ; i < nAxisCount ; i++)
	{
		lAxis[i] = lAxisNo[i];

		dMPos[i] = dPos[i];
		dMVel[i] = dVel[i];
		dMAcc[i] = dAccel[i];
		dMDec[i] = dDecel[i];

		if(MoveAbs(lAxis[i], dMPos[i], dMVel[i], dMAcc[i], dMDec[i], static_cast<BYTE>(FALSE)) == FALSE)
		{	return FALSE;	}
	}

	if(wait == TRUE)
	{
		for(i = 0 ; i < nAxisCount ; i++)
		{
			if(lAxis[i] < SPD_AXIS_G1)
			{
				EZISERVO_AXISSTATUS stAxisStatus;
				while(1)
				{					
					nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxis[i], &dwAxisStatus);
					stAxisStatus.dwValue = dwAxisStatus;

					if(nRtn != FMM_OK)
					{
						//strtmp.Format(_T("MoveAbs Err happended : %d"),nRtn);
						//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
						return FALSE;
					}

					if(stAxisStatus.FFLAG_MOTIONING != TRUE)
					{
						//strtmp.Format("MoveAbs Moving End: %d",lAxisNo);
						////pView->SaveLog(LOG_EVENT, JOB_STEP_TEMP,_T(strtmp));
						break;
					}	
					//Sleep(10);
				}
			}
			else
			{
				EZISTEP_MINI_AXISSTATUS stAxisStatus;
				while(1)
				{
					nRtn = FAS_GetAxisStatus(m_nPortNumber, (BYTE)lAxis[i], &dwAxisStatus);
					stAxisStatus.dwValue = dwAxisStatus;

					if(nRtn != FMM_OK)
					{
						//strtmp.Format(_T("MoveAbs Err happended : %d"),nRtn);
						//pView->SaveLog(LOG_ERROR, JOB_STEP_TEMP,strtmp);
						return FALSE;
					}

					if(stAxisStatus.FFLAG_MOTIONING != TRUE)
					{
						//strtmp.Format("MoveAbs Moving End: %d",lAxisNo);
						////pView->SaveLog(LOG_EVENT, JOB_STEP_TEMP,_T(strtmp));
						break;
					}	
					//Sleep(10);
				}
			}			
		}
	}

	return TRUE;
}





//////////////////////////////////////////////////////////////////////////
long CDevice_Motion_FAS_PR::PosConvertermmtocnt(long lAxisNo, double pos)
{
	//단위 mm -> Pulse cnt
	//단위 Theta -> pulse cnt

	long ret =(long)((double)(m_InitParameter.RESOLUTION_1_CYCLE[lAxisNo])*(pos/m_InitParameter.DISTANCE_1_CYCLE[lAxisNo]));
	return ret;
}

long CDevice_Motion_FAS_PR::VelConvertermmtocnt(long lAxisNo, double vel)
{
	//단위	mm -> Pulse cnt
	//단위	초당 theta 회전 -> Pulse cnt

	return (long)((double)(m_InitParameter.RESOLUTION_1_CYCLE[lAxisNo])*(vel/m_InitParameter.DISTANCE_1_CYCLE[lAxisNo]));
}

double CDevice_Motion_FAS_PR::PosConvertercnttomm(long lAxisNo, long cnt)
{
	//단위	pulse -> mm
	//단위	pulse -> theta

	return (m_InitParameter.DISTANCE_1_CYCLE[lAxisNo])*(((double)cnt)/((double)m_InitParameter.RESOLUTION_1_CYCLE[lAxisNo]));
}

double CDevice_Motion_FAS_PR::VelConvertercnttomm(long lAxisNo, long cnt)
{
	//단위	pulse -> mm
	//단위	pulse -> 초당 theta 회전

	return (m_InitParameter.DISTANCE_1_CYCLE[lAxisNo])*(((double)cnt)/((double)m_InitParameter.RESOLUTION_1_CYCLE[lAxisNo]));
}