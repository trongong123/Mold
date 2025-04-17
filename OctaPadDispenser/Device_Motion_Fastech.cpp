#include "StdAfx.h"
#include "OctaPadDispenser.h"
#include "OctaPadDispenserView.h"
#include "Device_Motion_Fastech.h"

#include "DefGlobal.h"
#include "MainFrm.h"

//FASTECH_PLUSE_E
//#include "Device_Motion/FASTECH/Include/FAS_EziMOTIONPlusE.h"
//#include "Device_Motion/FASTECH/Include/MOTION_DEFINE.h"
//#include "Device_Motion/FASTECH/Include/RETURNCODES_DEFINE.h"
//#include "Device_Motion/FASTECH/Include/MOTION_EziSERVO2_DEFINE.h"
//#include "Device_Motion/FASTECH/Include/MOTION_EziSERVO_DEFINE.h"
//
//#pragma comment(lib, "Device_Motion/FASTECH/Lib/EziMOTIONPlusE.lib")

IMPLEMENT_DYNAMIC(CDevice_Motion_Fastech, CWnd)


CDevice_Motion_Fastech::CDevice_Motion_Fastech()
{
	m_iEZICount = 0;
	memset(m_bMotionEnable, 0, sizeof(bool)*MAX_EZI_COUNT);
}

CDevice_Motion_Fastech::~CDevice_Motion_Fastech()
{
}

BEGIN_MESSAGE_MAP(CDevice_Motion_Fastech, CWnd)
END_MESSAGE_MAP()

int CDevice_Motion_Fastech::_initialize_motion_device()
{
	int nRet = PE::FMM_OK; 
	
	m_iEZICount = 0;

	for(int i=0; i<MAX_EZI_NUM; i++) //GAP_AD 추가...//
	{
		nRet = _initialize_motion_device_EZI(CONY_C1_AD + i);

		if(nRet != PE::FMM_OK) 
		{
			break;
		}
	}

	return nRet;
}


int CDevice_Motion_Fastech::_initialize_motion_device_EZI(UINT8 axis)
{
	int nRet = PE::FMM_OK; 

	BYTE channel;
	AD_RANGE range;
	range = ADRANGE_10_to_10; //ad range : -10v ~ 10v

	PE::FAS_Close(axis);

	if(PE::FAS_IsSlaveExist(axis) == false)
	{
		if(PE::FAS_Connect(192, 168, 1, axis, axis)==false) //YJCHO
		{
			nRet = PE::FMM_NOT_OPEN;
		}
		else
		{
			
				m_bMotionEnable[axis] = true;

				_reset_servo_alarm_EZI(axis);
				_enable_servo_EZI(axis, true);
				_set_io_mask_EZI(axis, 0xFF, false);

				

				/*if(axis == 10 || axis == 11)
				{
					nRet = PE::FAS_GapControlGetADCValue(axis, range);

					if(nRet != PE::FMM_OK) 
					{						
						return nRet;
					}
					

				}*/
			/*
				for(channel = 0; channel < 2; channel++)
				{
					nRet = PE::FAS_SetADRange(axis,  channel, range);

					if(nRet != PE::FMM_OK) 
					{
						break;
					}
				}*/
			
		}
	}	

	m_iEZICount++;

	return nRet;
}

int CDevice_Motion_Fastech::_reset_servo_alarm(UINT8 axis)
{
	int nRet = PE::FMM_OK;

	_reset_servo_alarm_EZI(axis);

	return nRet;
}

int CDevice_Motion_Fastech::_reset_servo_alarm_EZI(UINT8 axis)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_ServoAlarmReset(axis);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_enable_servo(UINT8 axis)
{
	int nRet = PE::FMM_OK;

	_enable_servo_EZI(axis, true);

	return nRet;
}

int CDevice_Motion_Fastech::_enable_servo_EZI(UINT8 axis, bool on)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_ServoEnable(axis, on);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_set_io_mask(UINT8 axis, DWORD dwValue, bool bOn)
{
	int nRet = PE::FMM_OK;

	_set_io_mask_EZI(axis, (UINT16)dwValue, bOn);

	return nRet;
}

int CDevice_Motion_Fastech::_set_io_mask_EZI(UINT8 axis, UINT16 io_mask, UINT8 on)
{
	int nRet = PE::FMM_OK;
	DWORD set_mask, clear_mask;

	set_mask = clear_mask = 0;

	if(on==true)
	{
		for(int i=0; i<16; i++)
		{
			if((io_mask>>i) & 0x01)
			{
				set_mask |= (SERVO2_OUT_BITMASK_USEROUT0)<<i;
			}
		}
	}
	else
	{
		for(int i=0; i<16; i++)
		{
			if((io_mask>>i) & 0x01)
			{
				clear_mask |= (SERVO2_OUT_BITMASK_USEROUT0)<<i;
			}
		}		
	}

	if(m_bMotionEnable[axis]==true)
	{		
		nRet = PE::FAS_SetIOOutput(axis, set_mask, clear_mask);	
	}

	return nRet;
}

void CDevice_Motion_Fastech::_close_motion_device()
{
	bool bFasMotion = false;

	for(int i=0; i<MAX_EZI_NUM; i++)  //GAP_AD 추가...//
	{	
		if(i != 3) //GAP_AD는 Device Close만 함.
		{
			_clear_io(i + CONY_C1_AD);
			_disable_servo(i + CONY_C1_AD);
		}

		_close_motion_device_EZI(i + CONY_C1_AD);
	}
}

void CDevice_Motion_Fastech::_close_motion_device_EZI(UINT8 axis)
{
	PE::FAS_Close(axis);
}

int CDevice_Motion_Fastech::_clear_io(UINT8 axis)
{
	int nRet = PE::FMM_OK;

	_set_io_mask_EZI(axis, 0xFF, false);

	return nRet;
}

int CDevice_Motion_Fastech::_disable_servo(UINT8 axis)
{
	int nRet = PE::FMM_OK;

	_enable_servo_EZI(axis, false);

	return nRet;
}

int CDevice_Motion_Fastech::_move_abs(UINT8 axis, long pos, long velocity)
{
	int nRet = PE::FMM_OK;
	
	_move_abs_EZI(axis, pos, velocity);

	return nRet;
}

int CDevice_Motion_Fastech::_move_inc(UINT8 axis, long pos, long velocity)
{
	int nRet = PE::FMM_OK;

	_move_inc_EZI(axis, pos, velocity);

	return nRet;
}

int CDevice_Motion_Fastech::_move_abs_EZI(UINT8 axis, long pos, long velocity)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_MoveSingleAxisAbsPos(axis, pos, velocity);
	}

	return nRet;
}
int CDevice_Motion_Fastech::_move_inc_EZI(UINT8 axis, long pos, long velocity)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_MoveSingleAxisIncPos(axis, pos, velocity);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_move_velocity(UINT8 axis, long velocity, UINT8 direction)
{
	int nRet = PE::FMM_OK;

	_move_velocity_EZI(axis,velocity, direction);

	return nRet;
}

int CDevice_Motion_Fastech::_move_velocity_EZI(UINT8 axis, long velocity, UINT8 direction)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_MoveVelocity(axis, velocity, direction);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_move_velocity_Override(UINT8 axis, long velocity)
{
	int nRet = PE::FMM_OK;

	_move_velocity_Override_EZI(axis,velocity);

	return nRet;
}

int CDevice_Motion_Fastech::_move_velocity_Override_EZI(UINT8 axis, long velocity)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_VelocityOverride(axis, velocity);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_move_org(UINT8 axis, long velocity)
{
	int nRet =  PE::FMM_OK;

	_move_org_EZI(axis, velocity);
	
	return nRet;
}

int CDevice_Motion_Fastech::_move_org_EZI(UINT8 axis, long velocity)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_SetParameter(axis, SERVO2_ORGSPEED, velocity);
		nRet = PE::FAS_MoveOriginSingleAxis(axis);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_move_stop(UINT8 axis)
{
	int nRet = PE::FMM_OK;

	_move_stop_EZI(axis);

	return nRet;
}

int CDevice_Motion_Fastech::_move_stop_EZI(UINT8 axis)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_MoveStop(axis);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_is_motioning(UINT8 axis)
{
	int nRet = PE::FMM_OK;

	UINT8 flag = 0;

	_is_motioning_EZI(axis, &flag);
	
	return flag;
}

int CDevice_Motion_Fastech::_is_motioning_EZI(UINT8 axis, UINT8* flag)
{
	int nRet = PE::FMM_OK;
	
	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_GetAxisStatus(axis, &m_AxisStatus.dwValue);		

		if(nRet == PE::FMM_OK && (m_AxisStatus.EZI_FFLAG_MOTIONING | m_AxisStatus.EZI_FFLAG_MOTIONACCEL | m_AxisStatus.EZI_FFLAG_MOTIONDECEL))		
  		{
  			*flag = true;
  		}
	}

	return nRet;
}

int CDevice_Motion_Fastech::_check_motion_status(UINT8 axis)
{
	int nRet = PE::FMM_OK;

	DWORD dwStatus = 0;

	_check_motion_status_EZI(axis, &dwStatus);

	return nRet;
}

int CDevice_Motion_Fastech::_check_motion_status_EZI(UINT8 axis, DWORD* status)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_GetAxisStatus(axis, status);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_set_position(UINT8 axis, long pos)
{
	int nRet = PE::FMM_OK;

	_set_position_EZI(axis, pos);

	return nRet;
}

int CDevice_Motion_Fastech::_set_position_EZI(UINT8 axis, long pos)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_SetCommandPos(axis, pos);
		nRet = PE::FAS_SetActualPos(axis, pos);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_get_position(UINT8 axis)
{
	int nRet = PE::FMM_OK;

	long pos = 0;

	nRet = _get_position_EZI(axis, &pos);

	return nRet;
}

int CDevice_Motion_Fastech::_get_position_EZI(UINT8 axis, long* pos)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_GetActualPos(axis, pos);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_get_velocity(UINT8 axis)
{
	int nRet = PE::FMM_OK;

	long velocity = 0;

	nRet = _get_velocity_EZI(axis, &velocity);

	return nRet;
}

int CDevice_Motion_Fastech::_get_velocity_EZI(UINT8 axis, long* velocity)
{
	int nRet = PE::FMM_OK;
	
	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_GetActualVel(axis, velocity);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_set_io(UINT8 axis, UINT8 io, bool on)
{
	int nRet = PE::FMM_OK;

	_set_io_EZI(axis, io, on);

	return nRet;
}

int CDevice_Motion_Fastech::_set_io_EZI(UINT8 axis, UINT8 io, UINT8 on)
{
	int nRet = PE::FMM_OK;

	DWORD set_mask, clear_mask;
	unsigned long set_output = 0;
	unsigned long reset_output = 0;

	set_mask = clear_mask = 0;


	if(on==true)
	{
		set_mask = (SERVO2_OUT_BITMASK_USEROUT0)<<io;
	}
	else
	{
		clear_mask = (SERVO2_OUT_BITMASK_USEROUT0)<<io;
	}

	if(m_bMotionEnable[axis]==true)
	{		
		nRet = PE::FAS_SetIOOutput(axis, set_mask, clear_mask);	
	}

	return nRet;
}

int CDevice_Motion_Fastech::_get_io_all(UINT8 axis)
{
	int nRet = PE::FMM_OK;

	DWORD dwValue = 0;

	_get_io_all_EZI(axis, &dwValue);

	return nRet;
}

int CDevice_Motion_Fastech::_get_io_all_EZI(UINT8 axis, DWORD* io)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_GetIOInput(axis, io);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_get_io_all_Out_EZI(UINT8 axis, DWORD* io)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_GetIOOutput(axis, io);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_get_io_all_Output_EZI(UINT8 axis, DWORD* io)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_GetIOOutput(axis, io);
	}

	return nRet;
}

int CDevice_Motion_Fastech::_get_io(UINT8 axis, UINT8 io, bool on)
{
	int nRet = PE::FMM_OK;

	_get_io_EZI(axis, io, &on);


	return nRet;
}

int CDevice_Motion_Fastech::_get_io_Output(UINT8 axis, UINT8 io, bool on)
{
	int nRet = PE::FMM_OK;

	_get_io_Output_EZI(axis, io, &on);

	return nRet;
}

int CDevice_Motion_Fastech::_get_io_EZI(UINT8 axis, UINT8 io, bool* on)
{
	int nRet = PE::FMM_OK;
	DWORD io_all;

	nRet = _get_io_all_EZI(axis, &io_all);

	if(nRet==PE::FMM_OK)
	{
		if((io_all>>io) & 0x01)
			*on = true;
		else
			*on = false;
	}

	return nRet;
}

int CDevice_Motion_Fastech::_get_io_Output_EZI(UINT8 axis, UINT8 io, bool* on)
{
	int nRet = PE::FMM_OK;
	DWORD io_all;

	nRet = _get_io_all_Output_EZI(axis, &io_all);

	if(nRet==PE::FMM_OK)
	{
		if((io_all>>io) & 0x01)
			*on = true;
		else
			*on = false;
	}

	return nRet;
}

int CDevice_Motion_Fastech::_check_servo_alarm(UINT8 axis)
{
	int nRet = PE::FMM_OK;

	bool flag = 0;

	_check_servo_alarm_EZI(axis, &flag);

	return flag;
}

int CDevice_Motion_Fastech::_check_servo_alarm_EZI(UINT8 axis, bool* flag)
{
	int nRet = PE::FMM_OK;

	if(m_bMotionEnable[axis]==true)
	{
		nRet = PE::FAS_GetAxisStatus(axis, &m_AxisStatus.dwValue);

		if(nRet == PE::FMM_OK && (m_AxisStatus.EZI_FFLAG_ERROVERHEAT | m_AxisStatus.EZI_FFLAG_ERROVERCURRENT | m_AxisStatus.EZI_FFLAG_ERRINPOSITION | m_AxisStatus.EZI_FFLAG_ERRBACKEMF | m_AxisStatus.EZI_FFLAG_ERROVERLOAD))
		{
			*flag = true;
		}
		else
		{
			*flag = false;
		}
	}

	return nRet;
}

int CDevice_Motion_Fastech::_get_AD_Result(UINT8 axis, int HeadNo)
{
	int nRet = PE::FMM_OK;
	
	BYTE channel;
	long ladresult;

	//if(HeadNo == HEAD_A) //Channel 0
	//{
	//	axis = CONY_C1_AD; // 11 Axis
	//}
	//else
	//{
	//	axis = CONY_C2_AD;// 12 Axis
	//}


	nRet = PE::FAS_GapControlGetADCValue(axis, &ladresult); //설비에서는 주석해제 해야함

	if(nRet == PE::FMM_OK)
	{
		//±0.5mm
//		g_pDevice_UserData->m_LaserJudgementResult[HeadNo].result = (double)(ladresult)/65536.0;//131072.0; //-500um ~ 500um (-10V ~ 10V)
		//±1.0mm
		g_pDevice_UserData->m_LaserJudgementResult[HeadNo].result = (double)(ladresult)/32768;//131072.0; //-1000um ~ 1000um (-10V ~ 10V)
	}

	return nRet;
}


