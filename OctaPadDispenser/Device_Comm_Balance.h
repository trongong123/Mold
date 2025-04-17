#pragma once

#include "Device_Comm.h"

class CDevice_Comm_Balance
{
public:
	CDevice_Comm_Balance();
	virtual ~CDevice_Comm_Balance();

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Variable --------------------------//
	// 	BOOL	m_bConnected;
	BOOL	m_bConnected;


	CDevice_Comm m_Comm;



	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Function --------------------------//
	// Open
	BOOL OpenPort(int nPortNo);		//	pHandle: Handle // pData: Pointer to the open parameter
	BOOL ClosePort();				//	pHandle:	Handle

	BOOL WriteData(BYTE *pBuff, DWORD nToWrite, int nRetryCnt=0);
	CString ReadData(DWORD nReadSizeMax);

	//기능 함수
	BOOL SetZeroData();			//제로값 설정
	BOOL SetZeroReset();		//제로셋 리셋

	BOOL GetStableWeightValue(double* dRstValue);		//안정화된 무게값 데이터 수신
	BOOL GetImmediatelyWeightValue(double* dRstValue);	//즉각적인 무게값 데이터 수신


	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////
};
