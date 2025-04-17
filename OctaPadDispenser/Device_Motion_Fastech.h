#pragma once


#include "afxwin.h"


//FASTECH_PLUSE_E
#include "Device_Motion/FASTECH/Include/FAS_EziMOTIONPlusE.h"
#include "Device_Motion/FASTECH/Include/MOTION_DEFINE.h"
#include "Device_Motion/FASTECH/Include/RETURNCODES_DEFINE.h"
#include "Device_Motion/FASTECH/Include/MOTION_EziSERVO2_DEFINE.h"
#include "Device_Motion/FASTECH/Include/MOTION_EziSERVO_DEFINE.h"

#pragma comment(lib, "Device_Motion/FASTECH/Lib/EziMOTIONPlusE.lib") 


class CDevice_Motion_Fastech : public CWnd
{
	DECLARE_DYNAMIC(CDevice_Motion_Fastech)

public:
	CDevice_Motion_Fastech();
	virtual ~CDevice_Motion_Fastech();

	int m_iEZICount;
	bool m_bMotionEnable[MAX_EZI_COUNT];
	PE::EZISERVO_AXISSTATUS m_AxisStatus;


	int _initialize_motion_device();
	int _initialize_motion_device_EZI(UINT8 axis);
	int _reset_servo_alarm_EZI(UINT8 axis);
	int _enable_servo_EZI(UINT8 axis, bool on);
	int _set_io_mask_EZI(UINT8 axis, UINT16 io_mask, UINT8 on);
	void _close_motion_device_EZI(UINT8 axis);
	void _close_motion_device();
	int _clear_io(UINT8 axis);
	int _disable_servo(UINT8 axis);
	int _move_abs(UINT8 axis, long pos, long velocity);
	int _move_inc(UINT8 axis, long pos, long velocity);
	int _move_abs_EZI(UINT8 axis, long pos, long velocity);
	int _move_inc_EZI(UINT8 axis, long pos, long velocity);
	int _move_velocity(UINT8 axis, long velocity, UINT8 direction);
	int _move_velocity_EZI(UINT8 axis, long velocity, UINT8 direction);
	int _move_velocity_Override(UINT8 axis, long velocity);
	int _move_velocity_Override_EZI(UINT8 axis, long velocity);
	int _move_org(UINT8 axis, long velocity);
	int _move_org_EZI(UINT8 axis, long velocity);
	int _move_stop(UINT8 axis);
	int _move_stop_EZI(UINT8 axis);
	int _is_motioning(UINT8 axis);
	int _is_motioning_EZI(UINT8 axis, UINT8* flag);
	int _check_motion_status(UINT8 axis);
	int _check_motion_status_EZI(UINT8 axis, DWORD* status);
	int _set_position(UINT8 axis, long pos);
	int _set_position_EZI(UINT8 axis, long pos);
	int _get_position(UINT8 axis);
	int _get_position_EZI(UINT8 axis, long* pos);
	int _get_velocity(UINT8 axis);	
	int _get_velocity_EZI(UINT8 axis, long* velocity);
	int _set_io(UINT8 axis, UINT8 io, bool on);
	int _set_io_EZI(UINT8 axis, UINT8 io, UINT8 on);
	int _get_io_all(UINT8 axis);	
	int _get_io_all_EZI(UINT8 axis, DWORD* io);	
	int _get_io_all_Out_EZI(UINT8 axis, DWORD* io);	
	int _get_io_all_Output_EZI(UINT8 axis, DWORD* io);	
	int _get_io(UINT8 axis, UINT8 io, bool on);
	int _get_io_Output(UINT8 axis, UINT8 io, bool on);
	int _get_io_EZI(UINT8 axis, UINT8 io, bool* on);
	int _get_io_Output_EZI(UINT8 axis, UINT8 io, bool* on);
	int _check_servo_alarm(UINT8 axis);
	int _check_servo_alarm_EZI(UINT8 axis, bool* flag);
	int _reset_servo_alarm(UINT8 axis);
	int _enable_servo(UINT8 axis);
	int _set_io_mask(UINT8 axis, DWORD dwValue, bool bOn);
	int _get_AD_Result(UINT8 axis, int HeadNo);

	protected:
 	DECLARE_MESSAGE_MAP()
};
