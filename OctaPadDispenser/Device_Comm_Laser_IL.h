// CDevice_Comm_Laser
#pragma once

#include "Device_Comm.h"

class CDevice_Comm_Laser
{

public:
	CDevice_Comm_Laser();
	virtual ~CDevice_Comm_Laser();

public:

	CDevice_Comm m_Comm;

	//---------------------------------------------------------------------------
	// Open
	BOOL Laser_OpenPort(int nPortNo);

	//---------------------------------------------------------------------------
	// Close
	BOOL Laser_ClosePort();

	//---------------------------------------------------------------------------
	// Functions
 	BOOL Laser_On(BOOL bOn);
 	BOOL Laser_GetMeasurementValue(double &dValue);
 	BOOL Laser_SetZero(BOOL bSet);
};
