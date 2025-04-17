#pragma once

#include "Device_Comm.h"

class CDevice_Comm_Barcode
{
public:
	CDevice_Comm_Barcode();
	virtual ~CDevice_Comm_Barcode();


public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Variable --------------------------//
	BOOL	m_bConnected;


	CDevice_Comm m_Comm;

	int m_iHeadNo;

	BOOL m_bCom_State;

	CString m_strBarcodeData;


	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Function --------------------------//
	// Open
	BOOL OpenPort(int nPortNo, DWORD dwBaud);		
	BOOL ClosePort();				

	
	BOOL WriteData(BYTE *pBuff, DWORD nToWrite, int nRetryCnt=0);
	CString ReadData(DWORD nReadSizeMax);

	//기능 함수
	void SetStartData();		
	CString GetBarcodeData();


	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////
};
