// CHLG1Comm
#pragma once

#include "Device_Comm.h"

class CHLG1Comm
{

public:
	CHLG1Comm();
	virtual ~CHLG1Comm();

public:

	CDevice_Comm m_Comm;

	bool m_bConnected;

	//---------------------------------------------------------------------------
	// Open & Close
	BOOL Open(int nPortNo);
	BOOL Close();

	//---------------------------------------------------------------------------
	// Function
	BOOL Read_MeasData(int nSlaveID, double* pData);
	bool Read_Alarm(int nSlaveID);
};
