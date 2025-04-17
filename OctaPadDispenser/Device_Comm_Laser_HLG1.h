#pragma once

// Panasonic 레이져 콘트롤러 추가

#ifdef  _M_X64
#include "Device_Laser/PANA_HL_G1/64Bit/HLG1API.h"
#pragma comment(lib, "Device_Laser/PANA_HL_G1/64Bit/HL-G1API.lib")

#else
#include "Device_Laser/PANA_HL_G1/32Bit/HLG1API.h"
#pragma comment(lib, "Device_Laser/PANA_HL_G1/32Bit/HL-G1API.lib")
#endif

// CDevice_Comm_Laser

class CDevice_Comm_Laser
{

public:
	CDevice_Comm_Laser();
	virtual ~CDevice_Comm_Laser();

private:
	HLG1_HANDLE	m_hHandle;		// Handle for API
	LONG	m_lSensorNo;		// Sensor No. for API(0-15)

public:

	BOOL	m_bConnected;

	// Parameter for HLG1_Open()
	//struct	HLG1_OPEN_PARAM
	//{
	//	LONG	m_lComPort;				// COM port number(1-255)
	//	DWORD	m_dwReadTimeout;		// Read(receive) timeout[msec], greater than zero
	//	DWORD	m_dwWriteTimeout;		// Write(send) timeout[msec], greater than zero
	//	DWORD	m_dwDelayAfterWrite;	// Delay time from receive to next send[msec], 0=no wait
	//	DWORD	m_dwBaudRate;			// Baudrate        (same value as DCB)
	//	DWORD	m_dwByteSize;			// (BYTE)Byte size (same value as DCB)
	//	DWORD	m_dwParity;				// (BYTE)Parity    (same value as DCB)
	//	DWORD	m_dwStopBits;			// (BYTE)Stop bits (same value as DCB)
	//	LONG	m_lBccOnFlag;			// BCC on flag(0=off, others=on)
	//};


	// Open
	//		pHandle:	Handle
	//		pData:		Pointer to the open parameter
	BOOL Laser_OpenPort(int nPortNo);

	// Close
	//		pHandle:	Handle
	BOOL Laser_ClosePort();



	//---------------------------------------------------------------------------
	// Functions

	BOOL Laser_On(BOOL bOn);

	BOOL Laser_GetMeasurementValue(double &dValue);
	BOOL Laser_SetZero(BOOL bSet);

};


