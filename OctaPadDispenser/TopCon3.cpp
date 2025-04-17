#include "StdAfx.h"
#include "TopCon3.h"
#include "stdafx.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

CTopCon3::CTopCon3(void)
{
}

CTopCon3::~CTopCon3(void)
{
}

bool CTopCon3::TopErrorReset(int m_nTopID)
{
	WORD wErrorMask = ERROR_VACUUM | ERROR_EXHAUST | ERROR_FLUIDVALUE | ERROR_REMOTE | ERROR_PRESSURELOW | ERROR_SBLOW | ERROR_CHANNELERR;

	if(!m_Inter.DoResetError(m_nTopID, wErrorMask)) return false;

	return true;
}

bool CTopCon3::MakeTCPSocket(int m_nTopNo)
{
	m_Inter.RemoveBrokenSocket();

	DWORD m_dwState;
	int nEndCnt=0;
	int i;

	//for( i=0;i<m_nTopNo;i++)
	//{
	//	m_Inter.MakeNewSocket(192, 168, 0, 100+i, 5000, i);
	//	m_dwSocketState[i] = SOCKET_BEFORECONN;
	//}


	for( i=0;i<NOZZLE_MAX;i++)
	{
		m_Inter.MakeNewSocket(192, 168, 0, 100+i, 5000, (BYTE)i);
		m_dwSocketState[i] = SOCKET_BEFORECONN;
	}
	
	nEndCnt = 0;

	while(1)
	{
		//Sleep(10);
		//for(i=0;i<m_nTopNo;i++)
		for(i=0;i<NOZZLE_MAX;i++)
		{
			m_dwState = m_Inter.GetSocketState(i);

			if(m_dwState==m_dwSocketState[i])	continue;

			switch(m_dwState)
			{
			case SOCKET_EXIT:
			case SOCKET_BEFORECONN:
				nEndCnt++;
				break;
			case SOCKET_CLOSE:
				nEndCnt++;
				break;
			case SOCKET_DISCONN:
				nEndCnt++;
				break;
			case SOCKET_UNPLUGED:
				break;
			case SOCKET_TRYCONN:
				break;
			case SOCKET_CONNECTED:
				nEndCnt++;
				break;
			}
			m_dwSocketState[i] = m_dwState;
		}
//		if(nEndCnt==m_nTopNo)	break;
		if(nEndCnt==NOZZLE_MAX)	break;
		Sleep(100);
	}

	int nSuccess = 0;

	//for(i=0;i<m_nTopNo;i++)
	for(i=0;i<NOZZLE_MAX;i++)
	{
		if(SOCKET_CONNECTED==m_dwSocketState[i])	
			nSuccess++;
	}

	//if(nSuccess==m_nTopNo)
	if(nSuccess==NOZZLE_MAX)
	{
		return true;
	}
	else
		return false;


	return true;
}

bool CTopCon3::MakeTCPSocketByIP(int m_nHeadID)
{
	DWORD m_dwState;
	int nEndCnt=0;

	m_Inter.MakeNewSocket(192, 168, 0, 100+m_nHeadID, 5000, m_nHeadID);
	m_dwSocketState[m_nHeadID] = SOCKET_BEFORECONN;

	while(1)
	{
		m_dwState = m_Inter.GetSocketState(m_nHeadID);

		switch(m_dwState)
		{
		case SOCKET_EXIT:
		case SOCKET_BEFORECONN:
			//		nEndCnt++;
			break;
		case SOCKET_CLOSE:
			return FALSE;
			break;
		case SOCKET_DISCONN:
			return FALSE;
			break;
		case SOCKET_UNPLUGED:
			return FALSE;
			break;
		case SOCKET_TRYCONN:
			break;
		case SOCKET_CONNECTED:
			return TRUE;
			break;
		}
		m_dwSocketState[m_nHeadID] = m_dwState;
	}

	if(m_dwSocketState[m_nHeadID] ==SOCKET_CONNECTED )
		return true;
	else
		return false;

	return true;
}

bool CTopCon3::ReconnectTCPSocket(int m_nTopID)
{

	m_Inter.RemoveBrokenSocket();

	if(!MakeTCPSocket(m_nTopID))
		return false;
	else
		return true;

	return true;
}

bool CTopCon3::ReconnectTCPBrokenSocket(int m_nHeadID)
{
	m_Inter.RemoveBrokenSocket();
	Sleep(20);

	if(TOPCON3_MAX_HEAD == m_nHeadID)
	{
		if(!MakeTCPSocket(MAX_HEAD))
			return false;
		else
			return true;
	}
	else
	{
		if(!MakeTCPSocketByIP(m_nHeadID))
			return false;
		else
			return true;
	}
	return true;
}

bool CTopCon3::GetTopProgram(int m_nTopID, WORD Channel, LPINT pParam)
{
	if(!m_Inter.DoGetProgram(m_nTopID, Channel, &m_CurrParam.param))	
		return FALSE;

	m_CurrParam.param.mode = 0;

	for(int i=0;i<_MAX_TOP_PARAM;i++)
	{
		switch(i)
		{
		case _TOP_SEAL_AG:
			(m_CurrParam.param.mode &= MODE_PULSEORCONT)  ? pParam[i] = 1 : 1;			break;
		case _TOP_REMAINING_CHECK:
			if(m_CurrParam.param.mode &= MODE_REMAININGCHECK) pParam[i] = 1;
			break;
		case _TOP_VACUUM_CONTROL:
			if(m_CurrParam.param.mode & (MODE_VACUUMCONTROL|MODE_EXHORVACUUM)) pParam[i] = 0;
			else if(m_CurrParam.param.mode &= MODE_VACUUMCONTROL) pParam[i] = 1;
			else if(m_CurrParam.param.mode &= MODE_EXHORVACUUM) pParam[i] = 2;
			break;
		case _TOP_SBC_REMAINING:
			if(m_CurrParam.param.mode &= MODE_SBCREMAINING) pParam[i] = 1;
			break;
		case _TOP_CONTROL_RISING:
			if(m_CurrParam.param.mode &= MODE_CONTROLRISING) pParam[i] = 1;
			break;
		case _TOP_CONTROL_FALLING:
			if(m_CurrParam.param.mode &= MODE_CONTROLFALLING) pParam[i] = 1;
			break;				
		case _TOP_ENABLE_DISPENSER:
			if(m_CurrParam.param.mode &= MODE_EXHORVACUUM) pParam[i] = 1;
			break;
		case _TOP_STATIC_PRESSURE:
			pParam[i] = m_CurrParam.param.staticpressure;
			break;
		case _TOP_DISPENSING_TIME:
			pParam[i] = m_CurrParam.param.dispensingtime;
			break;
		case _TOP_FULL_VACUUM:
			pParam[i] = m_CurrParam.param.empty_vacuum;
			break;
		case _TOP_FLUID_ALARM:
			pParam[i] = m_CurrParam.param.fluid_alarm*0.01;
			break;
		case _TOP_FULL_SB_TIME:
			pParam[i] = m_CurrParam.param.full_sbtime;
			break;
		case _TOP_EXH_BEFORE_SB:
			pParam[i] = m_CurrParam.param.exh_beforesb;
			break;
		case _TOP_EXH_AFTER_SB:
			pParam[i] = m_CurrParam.param.exh_aftersb;
			break;
		case _TOP_VACUUM_DEADZONE:
			pParam[i] = m_CurrParam.param.vacuum_deadzone;
			break;
		case _TOP_VACUUM_CTRL_TIME:
			pParam[i] = m_CurrParam.param.Vac_Ctrl_Time;
			break;
		case _TOP_VACUUM_SET_TIME:
			pParam[i] = m_CurrParam.param.Vac_Set_Time;
			break;
		case _TOP_VACUUM_ERR_TIME:
			pParam[i] = m_CurrParam.param.Vac_Err_Time;
			break;
		case _TOP_EXH_ERR_TIME:
			pParam[i] = m_CurrParam.param.Exh_Err_Time;
			break;
		case _TOP_PRESSURE_DIV:
			pParam[i] = m_CurrParam.param.Pressure_Div;
			break;
		case _TOP_TIME_MUL:
			pParam[i] = m_CurrParam.param.Time_Mul;
			break;
		case _TOP_ERR_MASK:
			pParam[i] = m_CurrParam.param.Err_Mask;
			break;
		case _TOP_FLUID_CHECK_PRESSURE:
			pParam[i] = m_CurrParam.param.Fluid_Checklength;
			break;
		case _TOP_RISINGTIME_AFTER_CHECK:
			pParam[i] = m_CurrParam.param.Time_Aftercheck;
			break;
		case _TOP_FALLING_TIME:
			pParam[i] = m_CurrParam.param.Time_Falling;
			break;
		case _TOP_END_PRESSURE:
			pParam[i] = m_CurrParam.param.EndPressure;
			break;
		}
	}

	return true;
}

bool CTopCon3::SetTopProgram(int m_nTopID, WORD Channel, LPLONG Param)
{
	int i;
	if(!m_Inter.DoGetProgram(m_nTopID, Channel, &m_CurrParam.param)) 
		return false;

	m_CurrParam.param.mode = 0;

	for( i=0;i<_MAX_TOP_PARAM;i++)
	{
		switch(i)
		{
		case _TOP_SEAL_AG:
			if(Param[i]) m_CurrParam.param.mode |= MODE_PULSEORCONT;
			break;
		case _TOP_REMAINING_CHECK:
			if(Param[i]) m_CurrParam.param.mode |= MODE_REMAININGCHECK;
			break;
		case _TOP_VACUUM_CONTROL:			
			if(1 == Param[i]) m_CurrParam.param.mode |= MODE_VACUUMCONTROL;
			else if(0 == Param[i]) m_CurrParam.param.mode |= (MODE_VACUUMCONTROL | MODE_EXHORVACUUM);
			else if(2 == Param[i]) m_CurrParam.param.mode |= MODE_EXHORVACUUM;			
			break;
		case _TOP_SBC_REMAINING:
			if(Param[i]) m_CurrParam.param.mode |= MODE_SBCREMAINING;
			break;
		case _TOP_CONTROL_RISING:
			if(Param[i]) m_CurrParam.param.mode |= MODE_CONTROLRISING;
			break;
		case _TOP_CONTROL_FALLING:
			if(Param[i]) m_CurrParam.param.mode |= MODE_CONTROLFALLING;
			break;
		case _TOP_ENABLE_DISPENSER:
			if(Param[i]) m_CurrParam.param.mode |= MODE_EXHORVACUUM;
			break;
		case _TOP_STATIC_PRESSURE:
			m_CurrParam.param.staticpressure = (LONG)Param[i];
			break;
		case _TOP_DISPENSING_TIME:
			m_CurrParam.param.dispensingtime = (DWORD)Param[i];
			break;
		case _TOP_FULL_VACUUM:
			m_CurrParam.param.empty_vacuum = (LONG)Param[i];
			break;
		case _TOP_FLUID_ALARM:
			m_CurrParam.param.fluid_alarm = (WORD)(Param[i]*100);
			break;
		case _TOP_FULL_SB_TIME:
			m_CurrParam.param.full_sbtime  = (WORD)Param[i];
			m_CurrParam.param.empty_sbtime = 50;
			break;
		case _TOP_EXH_BEFORE_SB:
			m_CurrParam.param.exh_beforesb = (WORD)Param[i];
			break;
		case _TOP_EXH_AFTER_SB:
			m_CurrParam.param.exh_aftersb = (WORD)Param[i];
			break;
		case _TOP_VACUUM_DEADZONE:
			m_CurrParam.param.vacuum_deadzone = (WORD)Param[i];
			break;
		case _TOP_VACUUM_CTRL_TIME:
			m_CurrParam.param.Vac_Ctrl_Time = (WORD)Param[i];
			break;
		case _TOP_VACUUM_SET_TIME:
			m_CurrParam.param.Vac_Set_Time = (WORD)Param[i];
			break;
		case _TOP_VACUUM_ERR_TIME:
			m_CurrParam.param.Vac_Err_Time = (WORD)Param[i];
			break;
		case _TOP_EXH_ERR_TIME:
			m_CurrParam.param.Exh_Err_Time = (WORD)Param[i];
			break;
		case _TOP_PRESSURE_DIV:
			m_CurrParam.param.Pressure_Div = (WORD)Param[i];
			break;
		case _TOP_TIME_MUL:
			m_CurrParam.param.Time_Mul = (WORD)Param[i];
			break;
		case _TOP_ERR_MASK:
			m_CurrParam.param.Err_Mask = (WORD)Param[i];
			break;
		case _TOP_FLUID_CHECK_PRESSURE:
			m_CurrParam.param.Fluid_Checklength = (WORD)Param[i];
			break;
		case _TOP_RISINGTIME_AFTER_CHECK:
			m_CurrParam.param.Time_Aftercheck = (WORD)Param[i];
			break;
		case _TOP_FALLING_TIME:
			m_CurrParam.param.Time_Falling = (WORD)Param[i];
			break;
		case _TOP_END_PRESSURE:
			m_CurrParam.param.EndPressure = (WORD)Param[i];
			break;
		case _TOP_GRAD:
			m_CurrParam.param.PressureGradient = Param[i];
			break;
		case _TOP_VV_TIME_FULL:
			m_CurrParam.param.VVTime_Full = (WORD)Param[i];
			break;
		case _TOP_VV_TIME_EMPTY:
			m_CurrParam.param.VVTime_Emtpy = (WORD)Param[i];
			break;
		case _TOP_CORNER_PRESS:
			m_CurrParam.param.ChangePressure = (LONG)Param[i];
			break;
		case _TOP_CORNER_FALLING_TIME:
			m_CurrParam.param.CtrlTime_To_ChangePressure = (USHORT)Param[i];
			break;
		case _TOP_CORNER_RISING_TIME:
			m_CurrParam.param.CtrlTime_To_StaticPressure = (USHORT)Param[i];
			break;
		case _TOP_CORNER_HOLDING_TIME:
			m_CurrParam.param.CtrlTime_At_ChangePressure = (USHORT)Param[i];
			break;
		case _TOP_TEMP_EEE:
			m_CurrParam.param.valueEEE = (USHORT)Param[i];
			break;
		case _TOP_STARTPRESSURE_TIME:
			m_CurrParam.param.CtrlTime_At_StartPressure = (USHORT)Param[i];
			break;
		case _TOP_SB_BEFORE_DISP:
			m_CurrParam.param.SB_Before_Disp = (USHORT)Param[i];
			break;
		case _TOP_TEMP_HHH:
			m_CurrParam.param.valueHHH = (USHORT)Param[i];
			break;
		case _TOP_TEMP_III:
			m_CurrParam.param.valueIII = (USHORT)Param[i];
			break;
		case _TOP_VAC_PRESSURE:
			m_CurrParam.param.VacPressure = (LONG)Param[i];
			break;
		case _TOP_SB_START_PRESSURE:
			m_CurrParam.param.SB_StartPressure = (short)Param[i];
			break;
		case _TOP_LOW_VAC_PRESSURE:
			m_CurrParam.param.LowVacPressure = (short)Param[i];
			break;
		case _TOP_OPEN_DELAY_TIME:
			m_CurrParam.param.OpenDelayTime = (BYTE)Param[i];
			break;

		case _TOP_CORNER_PRESS2:
			m_CurrParam.param.ChangePressure2 = (LONG)Param[i];
			break;
		case _TOP_CORNER_FALLING_TIME2:
			m_CurrParam.param.CtrlTime_To_ChangePressure2 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_RISING_TIME2:
			m_CurrParam.param.CtrlTime_To_StaticPressure2 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_HOLDING_TIME2:
			m_CurrParam.param.CtrlTime_At_ChangePressure2 = (USHORT)Param[i];
			break;
		case _TOP_SCREWSOL_VAC_PRESSURE:
			m_CurrParam.param.ScrewSolVacPressure = (short)Param[i];
			break;
		case _TOP_SCREW_VAC_TIME:
			m_CurrParam.param.ScrewVacTime = (USHORT)Param[i];
			break;
		case _TOP_DRAW_TYPE:
			m_CurrParam.param.DrawType = (BYTE)Param[i];
			break;
		case _TOP_SCREWSOL_FIRST_VAC_PRESSURE:		//ehji 170516
			m_CurrParam.param.ScrewFirstVacPressure = (short)Param[i];
			break;
		case _TOP_SCREW_FIRST_VAC_TIME:				//ehji 170516
			m_CurrParam.param.ScrewFirstVacTime = (BYTE)Param[i];
			break;
		case _TOP_DROP_BLOCK1_PRESSPERCENT:
			m_CurrParam.param.DropBlock1PressPercent = (BYTE)Param[i];
			break;
		case _TOP_DROP_BLOCK2_PRESSPERCENT:
			m_CurrParam.param.DropBlock2PressPercent = (BYTE)Param[i];
			break;
		case _TOP_DROP_BLOCK3_PRESSPERCENT:
			m_CurrParam.param.DropBlock3PressPercent = (BYTE)Param[i];
			break;
		case _TOP_USE_DROP_BLOCK:
			m_CurrParam.param.UseDropBlock = (BYTE)Param[i];
			break;
		case _TOP_RISE_BLOCK1_PRESSPERCENT:
			m_CurrParam.param.RiseBlock1PressPercent = (BYTE)Param[i];
			break;
		case _TOP_RISE_BLOCK2_PRESSPERCENT:
			m_CurrParam.param.RiseBlock2PressPercent = (BYTE)Param[i];
			break;
		case _TOP_RISE_BLOCK3_PRESSPERCENT:
			m_CurrParam.param.RiseBlock3PressPercent = (BYTE)Param[i];
			break;
		case _TOP_USE_RISE_BLOCK:
			m_CurrParam.param.UseRiseBlock = (BYTE)Param[i];
			break;
		case _TOP_START_BLOCK1_PRESSPERCENT:
			m_CurrParam.param.StartBlock1PressPercent = (BYTE)Param[i];
			break;
		case _TOP_START_BLOCK2_PRESSPERCENT:
			m_CurrParam.param.StartBlock2PressPercent = (BYTE)Param[i];
			break;
		case _TOP_START_BLOCK3_PRESSPERCENT:
			m_CurrParam.param.StartBlock3PressPercent = (BYTE)Param[i];
			break;

		case _TOP_CORNER_PRESS3:
			m_CurrParam.param.ChangePressure3 = (LONG)Param[i];
			break;
		case _TOP_CORNER_FALLING_TIME3:
			m_CurrParam.param.CtrlTime_To_ChangePressure3 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_RISING_TIME3:
			m_CurrParam.param.CtrlTime_To_StaticPressure3 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_HOLDING_TIME3:
			m_CurrParam.param.CtrlTime_At_ChangePressure3 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_PRESS4:
			m_CurrParam.param.ChangePressure4 = (LONG)Param[i];
			break;
		case _TOP_CORNER_FALLING_TIME4:
			m_CurrParam.param.CtrlTime_To_ChangePressure4 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_RISING_TIME4:
			m_CurrParam.param.CtrlTime_To_StaticPressure4 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_HOLDING_TIME4:
			m_CurrParam.param.CtrlTime_At_ChangePressure4 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_PRESS5:
			m_CurrParam.param.ChangePressure5 = (LONG)Param[i];
			break;
		case _TOP_CORNER_FALLING_TIME5:
			m_CurrParam.param.CtrlTime_To_ChangePressure5 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_RISING_TIME5:
			m_CurrParam.param.CtrlTime_To_StaticPressure5 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_HOLDING_TIME5:
			m_CurrParam.param.CtrlTime_At_ChangePressure5 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_PRESS6:
			m_CurrParam.param.ChangePressure6 = (LONG)Param[i];
			break;
		case _TOP_CORNER_FALLING_TIME6:
			m_CurrParam.param.CtrlTime_To_ChangePressure6 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_RISING_TIME6:
			m_CurrParam.param.CtrlTime_To_StaticPressure6 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_HOLDING_TIME6:
			m_CurrParam.param.CtrlTime_At_ChangePressure6 = (USHORT)Param[i];
			break;
		}
	}
	
	if(!m_Inter.DoSetParameter(m_nTopID, m_CurrParam.param))	// Update Parameter	
		return false;

	return true;
}

bool CTopCon3::SetTopParameter(int m_nTopID, WORD Channel, LPINT Param)
{
	int i;
	if(!m_Inter.DoGetProgram(m_nTopID, Channel, &m_CurrParam.param))
		return false;

	m_CurrParam.param.mode = 0;

	for( i=0;i<_MAX_TOP_PARAM;i++)
	{
		switch(i)
		{
		case _TOP_SEAL_AG:
			if(Param[i]) m_CurrParam.param.mode |= MODE_PULSEORCONT;
			break;
		case _TOP_REMAINING_CHECK:
			if(Param[i]) m_CurrParam.param.mode |= MODE_REMAININGCHECK;
			break;
		case _TOP_VACUUM_CONTROL:
			if(1 == Param[i]) m_CurrParam.param.mode |= MODE_VACUUMCONTROL;
			else if(0 == Param[i]) m_CurrParam.param.mode |= (MODE_VACUUMCONTROL | MODE_EXHORVACUUM);
			else if(2 == Param[i]) m_CurrParam.param.mode |= MODE_EXHORVACUUM;			
			break;
		case _TOP_SBC_REMAINING:
			if(Param[i]) m_CurrParam.param.mode |= MODE_SBCREMAINING;
			break;
		case _TOP_CONTROL_RISING:
			if(Param[i]) m_CurrParam.param.mode |= MODE_CONTROLRISING;
			break;
		case _TOP_CONTROL_FALLING:
			if(Param[i]) m_CurrParam.param.mode |= MODE_CONTROLFALLING;
			break;
		case _TOP_ENABLE_DISPENSER:
			if(Param[i]) m_CurrParam.param.mode |= MODE_EXHORVACUUM;
			break;
		case _TOP_STATIC_PRESSURE:
			m_CurrParam.param.staticpressure = (LONG)Param[i];
			break;
		case _TOP_DISPENSING_TIME:
			m_CurrParam.param.dispensingtime = (DWORD)Param[i];
			break;
		case _TOP_FULL_VACUUM:
			m_CurrParam.param.empty_vacuum = (LONG)Param[i];
			break;
		case _TOP_FLUID_ALARM:
			m_CurrParam.param.fluid_alarm = (WORD)(Param[i]*100);
			break;
		case _TOP_FULL_SB_TIME:
			m_CurrParam.param.full_sbtime = (WORD)Param[i];
			break;
		case _TOP_EXH_BEFORE_SB:
			m_CurrParam.param.exh_beforesb = (WORD)Param[i];
			break;
		case _TOP_EXH_AFTER_SB:
			m_CurrParam.param.exh_aftersb = (WORD)Param[i];
			break;
		case _TOP_VACUUM_DEADZONE:
			m_CurrParam.param.vacuum_deadzone = (WORD)Param[i];
			break;
		case _TOP_VACUUM_CTRL_TIME:
			m_CurrParam.param.Vac_Ctrl_Time = (WORD)Param[i];
			break;
		case _TOP_VACUUM_SET_TIME:
			m_CurrParam.param.Vac_Set_Time = (WORD)Param[i];
			break;
		case _TOP_VACUUM_ERR_TIME:
			m_CurrParam.param.Vac_Err_Time = (WORD)Param[i];
			break;
		case _TOP_EXH_ERR_TIME:
			m_CurrParam.param.Exh_Err_Time = (WORD)Param[i];
			break;
		case _TOP_PRESSURE_DIV:
			m_CurrParam.param.Pressure_Div = (WORD)Param[i];
			break;
		case _TOP_TIME_MUL:
			m_CurrParam.param.Time_Mul = (WORD)Param[i];
			break;
		case _TOP_ERR_MASK:
			m_CurrParam.param.Err_Mask = (WORD)Param[i];
			break;
			//2005.12.14 by tskim
		case _TOP_FLUID_CHECK_PRESSURE:
			m_CurrParam.param.Fluid_Checklength = (WORD)Param[i];
			break;
		case _TOP_RISINGTIME_AFTER_CHECK:
			m_CurrParam.param.Time_Aftercheck = (WORD)Param[i];
			break;
		case _TOP_FALLING_TIME:
			m_CurrParam.param.Time_Falling = (WORD)Param[i];
			break;
		case _TOP_END_PRESSURE:
			m_CurrParam.param.EndPressure = (WORD)Param[i];
			break;
		case _TOP_GRAD:
			m_CurrParam.param.PressureGradient = Param[i];
			break;
		case _TOP_VV_TIME_FULL:
			m_CurrParam.param.VVTime_Full = (WORD)Param[i];
			break;
		case _TOP_VV_TIME_EMPTY:
			m_CurrParam.param.VVTime_Emtpy = (WORD)Param[i];
			break;
		case _TOP_CORNER_PRESS:
			m_CurrParam.param.ChangePressure = (WORD)Param[i];
			break;
		case _TOP_CORNER_FALLING_TIME:
			m_CurrParam.param.CtrlTime_To_ChangePressure = (WORD)Param[i];
			break;
		case _TOP_CORNER_RISING_TIME:
			m_CurrParam.param.CtrlTime_To_StaticPressure = (WORD)Param[i];
			break;
		case _TOP_CORNER_HOLDING_TIME:
			m_CurrParam.param.CtrlTime_At_ChangePressure = (WORD)Param[i];
			break;
		case _TOP_TEMP_EEE:
			m_CurrParam.param.valueEEE = (WORD)Param[i];
			break;
		case _TOP_STARTPRESSURE_TIME:
			m_CurrParam.param.CtrlTime_At_StartPressure = (WORD)Param[i];
			break;
		case _TOP_SB_BEFORE_DISP:
			m_CurrParam.param.SB_Before_Disp = (WORD)Param[i];
			break;
		case _TOP_TEMP_HHH:
			m_CurrParam.param.valueHHH = (WORD)Param[i];
			break;
		case _TOP_TEMP_III:
			m_CurrParam.param.valueIII = (WORD)Param[i];
			break;
		case _TOP_VAC_PRESSURE:
			m_CurrParam.param.VacPressure = (LONG)Param[i];
			break;
		case _TOP_SB_START_PRESSURE:
			m_CurrParam.param.SB_StartPressure = (short)Param[i];
			break;
		case _TOP_LOW_VAC_PRESSURE:
			m_CurrParam.param.LowVacPressure = (short)Param[i];
			break;
		case _TOP_OPEN_DELAY_TIME:
			m_CurrParam.param.OpenDelayTime = (BYTE)Param[i];
			break;

		case _TOP_CORNER_PRESS2:
			m_CurrParam.param.ChangePressure2 = (LONG)Param[i];
			break;
		case _TOP_CORNER_FALLING_TIME2:
			m_CurrParam.param.CtrlTime_To_ChangePressure2 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_RISING_TIME2:
			m_CurrParam.param.CtrlTime_To_StaticPressure2 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_HOLDING_TIME2:
			m_CurrParam.param.CtrlTime_At_ChangePressure2 = (USHORT)Param[i];
			break;

		case _TOP_SCREWSOL_VAC_PRESSURE:	//ehji 171012
			m_CurrParam.param.ScrewSolVacPressure = (short)Param[i];
			break;
		case _TOP_SCREW_VAC_TIME:
			m_CurrParam.param.ScrewVacTime = (USHORT)Param[i];
			break;
		case _TOP_DRAW_TYPE:
			m_CurrParam.param.DrawType = (BYTE)Param[i];
			break;
		case _TOP_SCREWSOL_FIRST_VAC_PRESSURE:		//ehji 170516
			m_CurrParam.param.ScrewFirstVacPressure = (short)Param[i];
			break;
		case _TOP_SCREW_FIRST_VAC_TIME:				//ehji 170516
			m_CurrParam.param.ScrewFirstVacTime = (BYTE)Param[i];
			break;
		case _TOP_DROP_BLOCK1_PRESSPERCENT:
			m_CurrParam.param.DropBlock1PressPercent = (BYTE)Param[i];
			break;
		case _TOP_DROP_BLOCK2_PRESSPERCENT:
			m_CurrParam.param.DropBlock2PressPercent = (BYTE)Param[i];
			break;
		case _TOP_DROP_BLOCK3_PRESSPERCENT:
			m_CurrParam.param.DropBlock3PressPercent = (BYTE)Param[i];
			break;
		case _TOP_USE_DROP_BLOCK:
			m_CurrParam.param.UseDropBlock = (BYTE)Param[i];
			break;
		case _TOP_RISE_BLOCK1_PRESSPERCENT:
			m_CurrParam.param.RiseBlock1PressPercent = (BYTE)Param[i];
			break;
		case _TOP_RISE_BLOCK2_PRESSPERCENT:
			m_CurrParam.param.RiseBlock2PressPercent = (BYTE)Param[i];
			break;
		case _TOP_RISE_BLOCK3_PRESSPERCENT:
			m_CurrParam.param.RiseBlock3PressPercent = (BYTE)Param[i];
			break;
		case _TOP_USE_RISE_BLOCK:
			m_CurrParam.param.UseRiseBlock = (BYTE)Param[i];
			break;
		case _TOP_START_BLOCK1_PRESSPERCENT:
			m_CurrParam.param.StartBlock1PressPercent = (BYTE)Param[i];
			break;
		case _TOP_START_BLOCK2_PRESSPERCENT:
			m_CurrParam.param.StartBlock2PressPercent = (BYTE)Param[i];
			break;
		case _TOP_START_BLOCK3_PRESSPERCENT:
			m_CurrParam.param.StartBlock3PressPercent = (BYTE)Param[i];
			break;
		case _TOP_CORNER_PRESS3:
			m_CurrParam.param.ChangePressure3 = (LONG)Param[i];
			break;
		case _TOP_CORNER_FALLING_TIME3:
			m_CurrParam.param.CtrlTime_To_ChangePressure3 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_RISING_TIME3:
			m_CurrParam.param.CtrlTime_To_StaticPressure3 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_HOLDING_TIME3:
			m_CurrParam.param.CtrlTime_At_ChangePressure3 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_PRESS4:
			m_CurrParam.param.ChangePressure4 = (LONG)Param[i];
			break;
		case _TOP_CORNER_FALLING_TIME4:
			m_CurrParam.param.CtrlTime_To_ChangePressure4 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_RISING_TIME4:
			m_CurrParam.param.CtrlTime_To_StaticPressure4 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_HOLDING_TIME4:
			m_CurrParam.param.CtrlTime_At_ChangePressure4 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_PRESS5:
			m_CurrParam.param.ChangePressure5 = (LONG)Param[i];
			break;
		case _TOP_CORNER_FALLING_TIME5:
			m_CurrParam.param.CtrlTime_To_ChangePressure5 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_RISING_TIME5:
			m_CurrParam.param.CtrlTime_To_StaticPressure5 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_HOLDING_TIME5:
			m_CurrParam.param.CtrlTime_At_ChangePressure5 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_PRESS6:
			m_CurrParam.param.ChangePressure6 = (LONG)Param[i];
			break;
		case _TOP_CORNER_FALLING_TIME6:
			m_CurrParam.param.CtrlTime_To_ChangePressure6 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_RISING_TIME6:
			m_CurrParam.param.CtrlTime_To_StaticPressure6 = (USHORT)Param[i];
			break;
		case _TOP_CORNER_HOLDING_TIME6:
			m_CurrParam.param.CtrlTime_At_ChangePressure6 = (USHORT)Param[i];
			break;

		}
	}

	m_CurrParam.param.empty_sbtime = 0;

	// Update Parameter
	int m_dOffsetPressure = 0;
	for(i=0; i<10; i++)
	{
		m_CurrParam.program_no = Channel+i;	// Channel 설정(0 - 999)

		switch(i)
		{
		case 0:
			m_dOffsetPressure = 0;		break;
		case 1:
			m_dOffsetPressure = -5;		break;
		case 2:
			m_dOffsetPressure = -10;	break;
		case 3:
			m_dOffsetPressure = -15;	break;
		case 4:
			m_dOffsetPressure = -20;	break;
		case 5:
			m_dOffsetPressure = 0;		break;
		case 6:
			m_dOffsetPressure = 5;		break;
		case 7:
			m_dOffsetPressure = 10;		break;
		case 8:
			m_dOffsetPressure = 15;		break;
		case 9:
			m_dOffsetPressure = 20;		break;
		}
		m_CurrParam.param.staticpressure = Param[4];

		if(!m_Inter.DoSetParameter(m_nTopID, m_CurrParam.param))
			return false;
	}

	return true;
}

bool CTopCon3::SaveTopProgram(int m_nTopID, WORD Channel)
{
	int timeover = 0;
	while(!GetTopParameter(m_nTopID))
	{
		timeover++;
		if(timeover>TOPCON3_TOP_RETRY) return false;
	}

	if(!m_Inter.DoSaveProgram(m_nTopID, Channel, m_CurrParam.param))
	{
		return false;
	}

	return true;
}

bool CTopCon3::UpdateOverlapCornerInfo(int m_nTopID, WORD Channel, int m_nMode)
{
	//CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	if(!m_Inter.DoGetProgram((BYTE)m_nTopID, Channel, &m_CurrParam.param))
	{
		return false;
	}
/*
	m_CurrParam.program_no = Channel;
	int Param;

	if(m_nTopID < TOPCON3_HALF_HEAD)
	{
		OverlapInfo[m_nTopID].fallingtime = 50;   // 5000 - 300,//ehji (기존 50)    800 - 70
		OverlapInfo[m_nTopID].HighSBMain = -40000;//-5000; // 5000 - 20000, 800 - 27000
		OverlapInfo[m_nTopID].FullVacuum = -800;   // 0.25 : -800, 0.15 : -1000
		m_CurrParam.param.exh_beforesb = 100;
		m_CurrParam.param.ScrewSolVacPressure = 0;    
		m_CurrParam.param.ScrewVacTime = 10;
		m_CurrParam.param.ScrewFirstVacPressure = 0;
		m_CurrParam.param.ScrewFirstVacTime = 0;


		m_CurrParam.param.DrawType = 2; // THST DISP mode
		m_CurrParam.param.UseDropBlock	= CornerInfo[m_nTopID].DropBlockUse;
		m_CurrParam.param.UseRiseBlock	= CornerInfo[m_nTopID].RiseBlockUse;	
	}
	else // HEAD1 = FCL SCREW
	{
		OverlapInfo[m_nTopID].fallingtime = 50;   // 5000 - 300,//ehji (기존 50)    800 - 70
		OverlapInfo[m_nTopID].HighSBMain = -40000; // 5000 - 20000, 800 - 27000
		OverlapInfo[m_nTopID].FullVacuum = -800;   // 0.25 : -800, 0.15 : -1000
		OverlapInfo[m_nTopID].StartBlock1PP = 100;   // 5000 - 2,    800 - 100
		m_CurrParam.param.UseDropBlock	= 0;
		m_CurrParam.param.UseRiseBlock	= 0;		//ehji 180730

		m_CurrParam.param.exh_beforesb = 100;

		m_CurrParam.param.ScrewSolVacPressure = -600;    
		m_CurrParam.param.ScrewVacTime = 300;
		m_CurrParam.param.ScrewFirstVacPressure = -1000;
		m_CurrParam.param.ScrewFirstVacTime = 3;

		m_CurrParam.param.DrawType = 1; // Screw mode		

	}
*/

//	if(g_bScrewMode == 1)		//  Screw Type	
	{
		m_CurrParam.param.Time_Falling = 50; 
		m_CurrParam.param.VacPressure = -10000; //-20000;
		m_CurrParam.param.empty_vacuum = 0; //-1500; 
		m_CurrParam.param.StartBlock1PressPercent = 100;
		m_CurrParam.param.UseDropBlock	= 0;
		m_CurrParam.param.UseRiseBlock	= 0;		//ehji 180730

		m_CurrParam.param.exh_beforesb = 100;

		m_CurrParam.param.ScrewSolVacPressure = -100; //-600;    
		m_CurrParam.param.ScrewVacTime = 0;
		m_CurrParam.param.ScrewFirstVacPressure = -100; //-1000;
		m_CurrParam.param.ScrewFirstVacTime = 0;

		m_CurrParam.param.DrawType = 1; // Screw mode		
	}

/*

	switch(m_nMode)
	{
	case 0: // Overlap & Corner
		m_CurrParam.param.empty_vacuum						= OverlapInfo[m_nTopID].FullVacuum;
		m_CurrParam.param.full_sbtime						= OverlapInfo[m_nTopID].SBTimeMain+100;
		m_CurrParam.param.empty_sbtime						= OverlapInfo[m_nTopID].SBTimeMain;
		m_CurrParam.param.SB_Before_Disp					= OverlapInfo[m_nTopID].SBTimeA;

		m_CurrParam.param.Fluid_Checklength					= (LONG)OverlapInfo[m_nTopID].m_nStartPress;

		m_CurrParam.param.mode	&= ~MODE_CONTROLRISING;		//ehji 180730

		m_CurrParam.param.mode	|= ~MODE_CONTROLFALLING;//ssh 100115

		m_CurrParam.param.CtrlTime_At_StartPressure			= (LONG)OverlapInfo[m_nTopID].m_StartPressDelay;
		m_CurrParam.param.Time_Aftercheck	= OverlapInfo[m_nTopID].m_nRisingTimeMain;
		m_CurrParam.param.Time_Falling      = OverlapInfo[m_nTopID].fallingtime;

		m_CurrParam.param.StartBlock1PressPercent	= OverlapInfo[m_nTopID].StartBlock1PP;
		m_CurrParam.param.StartBlock2PressPercent	= OverlapInfo[m_nTopID].StartBlock2PP;
		m_CurrParam.param.StartBlock3PressPercent	= OverlapInfo[m_nTopID].StartBlock3PP;


		m_CurrParam.param.ChangePressure					= CornerInfo[m_nTopID].CornerPressureMain[CORNER_DEPRESS_1];
		m_CurrParam.param.CtrlTime_To_ChangePressure		= CornerInfo[m_nTopID].DeaccTimeMain[CORNER_DEPRESS_1];
		m_CurrParam.param.CtrlTime_To_StaticPressure		= CornerInfo[m_nTopID].AccTimeMain[CORNER_DEPRESS_1];
		m_CurrParam.param.CtrlTime_At_ChangePressure		= CornerInfo[m_nTopID].ConstTimeMain[CORNER_DEPRESS_1];
		m_CurrParam.param.valueHHH							= (USHORT)0x0000;
		m_CurrParam.param.valueIII							= (USHORT)0x0000;


		//------------------------------------------------------------------------------------------------
		//lbg 감압2로 사용하자. 유지시간만..
		m_CurrParam.param.ChangePressure2					= CornerInfo[m_nTopID].CornerPressureMain[CORNER_DEPRESS_2]*1.0;
		m_CurrParam.param.CtrlTime_To_ChangePressure2		= CornerInfo[m_nTopID].DeaccTimeMain[CORNER_DEPRESS_2];
		m_CurrParam.param.CtrlTime_To_StaticPressure2		= CornerInfo[m_nTopID].AccTimeMain[CORNER_DEPRESS_2];
		m_CurrParam.param.CtrlTime_At_ChangePressure2		= CornerInfo[m_nTopID].ConstTimeMain[CORNER_DEPRESS_2];
		m_CurrParam.param.ChangePressure3					= CornerInfo[m_nTopID].CornerPressureMain[CORNER_DEPRESS_3]*1.0;
		m_CurrParam.param.CtrlTime_To_ChangePressure3		= CornerInfo[m_nTopID].DeaccTimeMain[CORNER_DEPRESS_3];
		m_CurrParam.param.CtrlTime_To_StaticPressure3		= CornerInfo[m_nTopID].AccTimeMain[CORNER_DEPRESS_3];
		m_CurrParam.param.CtrlTime_At_ChangePressure3		= CornerInfo[m_nTopID].ConstTimeMain[CORNER_DEPRESS_3];
		m_CurrParam.param.ChangePressure4					= CornerInfo[m_nTopID].CornerPressureMain[CORNER_DEPRESS_4]*1.0;
		m_CurrParam.param.CtrlTime_To_ChangePressure4		= CornerInfo[m_nTopID].DeaccTimeMain[CORNER_DEPRESS_4];
		m_CurrParam.param.CtrlTime_To_StaticPressure4		= CornerInfo[m_nTopID].AccTimeMain[CORNER_DEPRESS_4];
		m_CurrParam.param.CtrlTime_At_ChangePressure4		= CornerInfo[m_nTopID].ConstTimeMain[CORNER_DEPRESS_4];
		m_CurrParam.param.ChangePressure5					= CornerInfo[m_nTopID].CornerPressureMain[CORNER_DEPRESS_5]*1.0;
		m_CurrParam.param.CtrlTime_To_ChangePressure5		= CornerInfo[m_nTopID].DeaccTimeMain[CORNER_DEPRESS_5];
		m_CurrParam.param.CtrlTime_To_StaticPressure5		= CornerInfo[m_nTopID].AccTimeMain[CORNER_DEPRESS_5];
		m_CurrParam.param.CtrlTime_At_ChangePressure5		= CornerInfo[m_nTopID].ConstTimeMain[CORNER_DEPRESS_5];
		m_CurrParam.param.ChangePressure6					= CornerInfo[m_nTopID].CornerPressureMain[CORNER_DEPRESS_6]*1.0;
		m_CurrParam.param.CtrlTime_To_ChangePressure6		= CornerInfo[m_nTopID].DeaccTimeMain[CORNER_DEPRESS_6];
		m_CurrParam.param.CtrlTime_To_StaticPressure6		= CornerInfo[m_nTopID].AccTimeMain[CORNER_DEPRESS_6];
		m_CurrParam.param.CtrlTime_At_ChangePressure6		= CornerInfo[m_nTopID].ConstTimeMain[CORNER_DEPRESS_6];
		//------------------------------------------------------------------------------------------------

		m_CurrParam.param.DropBlock1PressPercent						= CornerInfo[m_nTopID].DropBlock1PP;
		m_CurrParam.param.DropBlock2PressPercent						= CornerInfo[m_nTopID].DropBlock2PP;
		m_CurrParam.param.DropBlock3PressPercent						= CornerInfo[m_nTopID].DropBlock3PP;
		m_CurrParam.param.RiseBlock1PressPercent						= CornerInfo[m_nTopID].RiseBlock1PP;
		m_CurrParam.param.RiseBlock2PressPercent						= CornerInfo[m_nTopID].RiseBlock2PP;
		m_CurrParam.param.RiseBlock3PressPercent						= CornerInfo[m_nTopID].RiseBlock3PP;


		m_CurrParam.param.VacPressure = OverlapInfo[m_nTopID].HighSBMain;
		break;

	case 1: // Overlap
		m_CurrParam.param.empty_vacuum						= OverlapInfo[m_nTopID].FullVacuum;
		m_CurrParam.param.full_sbtime						= OverlapInfo[m_nTopID].SBTimeMain;
		m_CurrParam.param.empty_sbtime						= OverlapInfo[m_nTopID].SBTimeMain;
		m_CurrParam.param.SB_Before_Disp					= OverlapInfo[m_nTopID].SBTimeA;

		m_CurrParam.param.mode	&= ~MODE_CONTROLRISING;		//ehji 180730

		m_CurrParam.param.mode	|= ~MODE_CONTROLFALLING;//ssh 100115


		m_CurrParam.param.CtrlTime_At_StartPressure			= (USHORT)OverlapInfo[m_nTopID].m_StartPressDelay;
		m_CurrParam.param.Time_Aftercheck	= OverlapInfo[m_nTopID].m_nRisingTimeMain;
		m_CurrParam.param.Time_Falling		= OverlapInfo[m_nTopID].fallingtime;	//ssh 100115


		m_CurrParam.param.valueHHH							= (USHORT)0x0000;
		m_CurrParam.param.valueIII							= (USHORT)0x0000;

		m_CurrParam.param.VacPressure = OverlapInfo[m_nTopID].HighSBMain;

		m_CurrParam.param.StartBlock1PressPercent	= OverlapInfo[m_nTopID].StartBlock1PP;
		m_CurrParam.param.StartBlock2PressPercent	= OverlapInfo[m_nTopID].StartBlock2PP;
		m_CurrParam.param.StartBlock3PressPercent	= OverlapInfo[m_nTopID].StartBlock3PP;

		break;

	case 2: // Corner
		m_CurrParam.param.ChangePressure					= CornerInfo[m_nTopID].CornerPressureMain[0];
		m_CurrParam.param.CtrlTime_To_ChangePressure		= CornerInfo[m_nTopID].DeaccTimeMain[0];
		m_CurrParam.param.CtrlTime_To_StaticPressure		= CornerInfo[m_nTopID].AccTimeMain[0];
		m_CurrParam.param.CtrlTime_At_ChangePressure		= CornerInfo[m_nTopID].ConstTimeMain[0];
		m_CurrParam.param.valueHHH							= (USHORT)0x0000;
		m_CurrParam.param.valueIII							= (USHORT)0x0000;

		//------------------------------------------------------------------------------------------------
		//lbg 130603 감압2로 사용하자. 유지시간만.
		m_CurrParam.param.ChangePressure2					= CornerInfo[m_nTopID].CornerPressureMain[CORNER_DEPRESS_2]*1.0;
		m_CurrParam.param.CtrlTime_To_ChangePressure2		= CornerInfo[m_nTopID].DeaccTimeMain[CORNER_DEPRESS_2];
		m_CurrParam.param.CtrlTime_To_StaticPressure2		= CornerInfo[m_nTopID].AccTimeMain[CORNER_DEPRESS_2];
		m_CurrParam.param.CtrlTime_At_ChangePressure2		= CornerInfo[m_nTopID].ConstTimeMain[CORNER_DEPRESS_2];
		m_CurrParam.param.ChangePressure3					= CornerInfo[m_nTopID].CornerPressureMain[CORNER_DEPRESS_3]*1.0;
		m_CurrParam.param.CtrlTime_To_ChangePressure3		= CornerInfo[m_nTopID].DeaccTimeMain[CORNER_DEPRESS_3];
		m_CurrParam.param.CtrlTime_To_StaticPressure3		= CornerInfo[m_nTopID].AccTimeMain[CORNER_DEPRESS_3];
		m_CurrParam.param.CtrlTime_At_ChangePressure3		= CornerInfo[m_nTopID].ConstTimeMain[CORNER_DEPRESS_3];
		m_CurrParam.param.ChangePressure4					= CornerInfo[m_nTopID].CornerPressureMain[CORNER_DEPRESS_4]*1.0;
		m_CurrParam.param.CtrlTime_To_ChangePressure4		= CornerInfo[m_nTopID].DeaccTimeMain[CORNER_DEPRESS_4];
		m_CurrParam.param.CtrlTime_To_StaticPressure4		= CornerInfo[m_nTopID].AccTimeMain[CORNER_DEPRESS_4];
		m_CurrParam.param.CtrlTime_At_ChangePressure4		= CornerInfo[m_nTopID].ConstTimeMain[CORNER_DEPRESS_4];
		m_CurrParam.param.ChangePressure5					= CornerInfo[m_nTopID].CornerPressureMain[CORNER_DEPRESS_5]*1.0;
		m_CurrParam.param.CtrlTime_To_ChangePressure5		= CornerInfo[m_nTopID].DeaccTimeMain[CORNER_DEPRESS_5];
		m_CurrParam.param.CtrlTime_To_StaticPressure5		= CornerInfo[m_nTopID].AccTimeMain[CORNER_DEPRESS_5];
		m_CurrParam.param.CtrlTime_At_ChangePressure5		= CornerInfo[m_nTopID].ConstTimeMain[CORNER_DEPRESS_5];
		m_CurrParam.param.ChangePressure6					= CornerInfo[m_nTopID].CornerPressureMain[CORNER_DEPRESS_6]*1.0;
		m_CurrParam.param.CtrlTime_To_ChangePressure6		= CornerInfo[m_nTopID].DeaccTimeMain[CORNER_DEPRESS_6];
		m_CurrParam.param.CtrlTime_To_StaticPressure6		= CornerInfo[m_nTopID].AccTimeMain[CORNER_DEPRESS_6];
		m_CurrParam.param.CtrlTime_At_ChangePressure6		= CornerInfo[m_nTopID].ConstTimeMain[CORNER_DEPRESS_6];
		//------------------------------------------------------------------------------------------------
		m_CurrParam.param.DropBlock1PressPercent						= CornerInfo[m_nTopID].DropBlock1PP;
		m_CurrParam.param.DropBlock2PressPercent						= CornerInfo[m_nTopID].DropBlock2PP;
		m_CurrParam.param.DropBlock3PressPercent						= CornerInfo[m_nTopID].DropBlock3PP;
		m_CurrParam.param.RiseBlock1PressPercent						= CornerInfo[m_nTopID].RiseBlock1PP;
		m_CurrParam.param.RiseBlock2PressPercent						= CornerInfo[m_nTopID].RiseBlock2PP;
		m_CurrParam.param.RiseBlock3PressPercent						= CornerInfo[m_nTopID].RiseBlock3PP;

		break;
	case 3:	// Recipe별 Parameter 관리용 
		m_CurrParam.param.empty_vacuum		= OverlapInfo[m_nTopID].FullVacuum;
		m_CurrParam.param.full_sbtime		= OverlapInfo[m_nTopID].SBTimeMain;
		m_CurrParam.param.empty_sbtime		= OverlapInfo[m_nTopID].SBTimeMain;

		m_CurrParam.param.VacPressure = OverlapInfo[m_nTopID].HighSBMain;

		m_CurrParam.param.SB_Before_Disp    = OverlapInfo[m_nTopID].SBTimeA;
		m_CurrParam.param.CtrlTime_At_StartPressure = OverlapInfo[m_nTopID].m_StartPressDelay;
		m_CurrParam.param.Fluid_Checklength = OverlapInfo[m_nTopID].m_nStartPress;
		break;
	case 4: //ssh 090209, Low Vacuum
		m_CurrParam.param.empty_vacuum		= -400;
		break;
	}
*/
	if(!m_Inter.DoSaveProgram(m_nTopID, Channel, m_CurrParam.param))
	{
		return false;
	}
	LoadChannel(m_nTopID,Channel);

	return true;
}

bool CTopCon3::UpdateTopProgram(int m_nTopID, WORD Channel)
{
/*	BOOL bExist;
	int cnt;

	if(!m_Inter.DoGetProgram(m_nTopID, Channel, &m_CurrParam.param))
		return false;


	m_CurrParam.program_no = Channel;

	m_CurrParam.param.empty_vacuum = OverlapInfo[m_nTopID].FullVacuum; //ThreadHead[m_nTopID].LowVacuumPressure*1000.0;
	m_CurrParam.param.full_sbtime = OverlapInfo[m_nTopID].SBTimeMain; //ThreadHead[m_nTopID].HighSBTime;

	if(!m_Inter.DoSaveProgram(m_nTopID, Channel, m_CurrParam.param))
	{
		return false;
	}
*/
	return true;
}

bool CTopCon3::LoadTopProgram(int m_nTopID, WORD Channel)
{
	if(!m_Inter.DoGetProgram(m_nTopID, Channel, &m_CurrParam.param))
		return false;

	return true;
}

bool CTopCon3::SetSampling(int m_nTopID)
{
	bool m_bIsSampling = false;

	m_Inter.DoSampling(m_nTopID);

	Sleep(1000);

	while(1)
	{
		if(!m_Inter.GetCurrentState(m_nTopID, &m_CurrState))
			return false;

		if(m_CurrState.state!=STATE_SAMPLING)
		{
			if(m_bIsSampling)
				return true;
			else
				return false;
		}
		else
		{
			m_bIsSampling = true;
		}
	}

	return true;
}

int CTopCon3::LoadChannel(int m_nTopID, WORD Channel)
{

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	//BOOL bExist;
	//int cnt;

//	if(!g_bTOPConnect) 
	{
		MakeTCPSocket(0);
	}


	// Channel 호출
	if(!m_Inter.DoGetProgram((BYTE)m_nTopID, Channel, &m_CurrParam.param))
		return TOP_DISCONNECT;
	Sleep(20);

	// 호출 Channel과 현재 설정 Channel을 비교하여 다르면 FALSE
	if(!m_Inter.DoGetParameter(m_nTopID, &m_CurrParam))
		return TOP_DISCONNECT;
	Sleep(20);


	if(m_CurrParam.program_no != Channel)
		return TOP_DISCONNECT;

	if(0==Channel%10)
	{		
		if(m_CurrParam.param.staticpressure != Channel*1000)
			if(0 == Channel)
			{
			}
			else
				return TOP_SET_PRES_WRONG;	// 채널 설정압력값 이상 
	}

	Sleep(20);
	//smkang TOPCON PARA. 변수 변경
	if(0 != Channel)
	{

		m_CurrParam.param.empty_vacuum = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDispLowVac[m_nTopID]*1000;
		m_CurrParam.param.VacPressure = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDispSuckBack[m_nTopID]*1000;
		m_CurrParam.param.LowVacPressure = -4000;

		if(!m_Inter.DoSaveProgram(m_nTopID, Channel, m_CurrParam.param))
		{
			return TOP_SET_PRES_WRONG;
		}
	}
	else
	{
		m_CurrParam.param.mode = 0;
		m_CurrParam.param.mode |= (MODE_EXHORVACUUM);

		if(!m_Inter.DoSaveProgram(m_nTopID, Channel, m_CurrParam.param))
		{

			return TOP_SET_PRES_WRONG;
		}
	}

	Sleep(20);

	
// Top Controller 상태 저장
	if(FALSE == GetTopState(m_nTopID))	return TOP_DISCONNECT;
	Sleep(20);

	m_CurrParam.program_no = Channel;

	// Channel 호출
	if(!m_Inter.DoGetProgram((BYTE)m_nTopID, Channel, &m_CurrParam.param))
		return TOP_DISCONNECT;
	Sleep(20);

	// 호출 Channel과 현재 설정 Channel을 비교하여 다르면 FALSE
	if(!m_Inter.DoGetParameter(m_nTopID, &m_CurrParam))
		return TOP_DISCONNECT;
	Sleep(20);

	return TOP_OK;
}

int CTopCon3::GetTopState(int m_nTopID)
{
	m_CurrParam.param.Err_Mask = 0x0000;
	if(!m_Inter.DoGetCurrentState(m_nTopID, &m_CurrState))
	{
		return false;
	}
	
	if(m_CurrParam.param.Err_Mask & ERROR_CHANNELERR) return false;
	
	if(m_CurrState.state != 0)
		return m_CurrState.state;
	else
		return false;
}

bool CTopCon3::ResetCounter(int m_nTopID)
{
	m_Inter.DoResetDispenserCounter(m_nTopID);
	GetTopState(m_nTopID);

	return true;
}

bool CTopCon3::GetTopParameter(int m_nTopID)
{
	if(!m_Inter.DoGetParameter(m_nTopID, &m_CurrParam))
		return false;

	return true;
}

int CTopCon3::GetTopChannel(int m_nTopID)
{
	if(!GetTopParameter(m_nTopID)) return -1;

	return m_CurrParam.program_no;

	return -1;
}

bool CTopCon3::TopZeroSet(int m_nTopID)
{
	WORD wErrorMask = ERROR_VACUUM | ERROR_EXHAUST | ERROR_FLUIDVALUE | ERROR_REMOTE | ERROR_PRESSURELOW | ERROR_SBLOW | ERROR_CHANNELERR;

	if(!m_Inter.DoSetZeroPressure(m_nTopID)) return false;
	if(!m_Inter.DoResetError(m_nTopID, wErrorMask)) return false;

	return true;
}

bool CTopCon3::OnSetCondition(int m_nTopID)
{
	int timeover = 0;

	while(1)
	{
		if(UpdateOverlapCornerInfo(m_nTopID, GetTopChannel(m_nTopID), 0))
		{
			break;
		}
		else
		{
			ReconnectTCPBrokenSocket(m_nTopID);
		}

		if(timeover>TOPCON3_TOP_RETRY )
		{
			AfxMessageBox("TopCon3 retry over error!");
			return false;
		}
		timeover++;
	}
	return true;

}

int CTopCon3::GetTopPressure(int m_nTopID) // smkang 공압Display
{
	if(!m_Inter.DoGetCurrentState(m_nTopID, &m_CurrState))
	{
		return false;
	}
	
	if(m_CurrState.state != 0)
		return m_CurrState.pressure;
	else
		return false;
}
