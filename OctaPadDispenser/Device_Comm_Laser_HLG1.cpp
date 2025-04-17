// Device_Comm_Laser.cpp : 구현 파일입니다.
//

#include "stdafx.h"
//#include "CMTester.h"
#include "Device_Comm_Laser_HLG1.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

// CDevice_Comm_Laser

CDevice_Comm_Laser::CDevice_Comm_Laser()
{
	m_hHandle = NULL;		// Handle for API
	m_lSensorNo = 0;		// Sensor No. for API(0-15)
	m_bConnected = FALSE;

	HLG1_DllInitialize();
}

CDevice_Comm_Laser::~CDevice_Comm_Laser()
{
	HLG1_DllTerminate();
}



// CDevice_Comm_Laser 메시지 처리기입니다.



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
BOOL CDevice_Comm_Laser::Laser_OpenPort(int nPortNo)
{
	HLG1_STATUS	dwResult = 0;


	// Create handle
	//		Already called HLG1_DllInitialize() at CHLG1API_test_sampleApp::InitInstance()
	m_hHandle = HLG1_CreateHandle();


	// Open
	HLG1_OPEN_PARAM	tOpenParam;
	memset(&tOpenParam, 0x00, sizeof(tOpenParam));
	tOpenParam.m_lComPort = nPortNo;			// COM no
	tOpenParam.m_dwReadTimeout = 10000;			// 10sec
	tOpenParam.m_dwWriteTimeout = 10000;		// 10sec
	tOpenParam.m_dwDelayAfterWrite = 10;		// 10msec
	tOpenParam.m_dwBaudRate = CBR_38400;		// 38400bpa
	tOpenParam.m_dwByteSize = 8;				// 8bit
	tOpenParam.m_dwParity = NOPARITY;			// No parity
	tOpenParam.m_dwStopBits = ONESTOPBIT;		// 1 stop bit
	tOpenParam.m_lBccOnFlag = TRUE;				// BCC on
	//dwResult = HLG1_Open(m_hHandle, &tOpenParam);
	dwResult = HLG1_OpenC(m_hHandle, &tOpenParam);		// 2012.03.12 T.Aoyama
	
	if(dwResult != HLG1_OK) return FALSE;

	m_bConnected = TRUE;

	return TRUE;
}

// Close
//		pHandle:	Handle
BOOL CDevice_Comm_Laser::Laser_ClosePort()
{
	HLG1_STATUS	dwResult = 0;

	// Close
	dwResult = HLG1_Close(m_hHandle);

	if(dwResult != HLG1_OK) return FALSE;
	
	// Delete handle
	HLG1_DeleteHandle(m_hHandle);
	m_hHandle = NULL;

	m_bConnected = FALSE;

	return TRUE;
}


//---------------------------------------------------------------------------
// Functions

// Buffer for HLG1_ReadOutputAll()
//struct	HLG1_OUTPUTALL_DATA
//{
//	LONG	m_lMeasurementValue;		// Measurement value
//	LONG	m_lReceivedLightIntensity;	// Received light intensity
//	LONG	m_lOout1;					// Out1
//	LONG	m_lOout2;					// Out2
//	LONG	m_lOout3;					// Out3
//	LONG	m_lAlarm;					// Alarm
//};


//BOOL CDevice_Comm_Laser::Laser_GetMeasurementValue(LONG &lValue)
BOOL CDevice_Comm_Laser::Laser_GetMeasurementValue(double &dValue)
{
	HLG1_STATUS	dwResult = 0;
	LONG	lData = 0;

	// Read All Output(Measurement value, Received light intensity, Out1, Out2, Out3, Alarm)
	HLG1_OUTPUTALL_DATA	tData;
	dwResult = HLG1_ReadOutputAll(m_hHandle, m_lSensorNo, &tData);

	if(dwResult != HLG1_OK) return FALSE;

	//수신된값을 mm단위로 변경 (/10000)
	//lValue = tData.m_lMeasurementValue;
	if(tData.m_lMeasurementValue != 0)
	{
		// 레이져 값이 센서 헤드에서 멀면 + 이므로, 헤드 고정이고 CM 높이가 변할 경우, 부호 반대여야 함.
		// 레이져 Head로 부터의 거리이고 아렛방향으로 장착되어 있으므로, '-' 곱해줌.
		dValue = -tData.m_lMeasurementValue *0.0001;
	}
	else
	{
		return FALSE;
	}

	return TRUE;
}

BOOL CDevice_Comm_Laser::Laser_SetZero(BOOL bSet)
{
	HLG1_STATUS	dwResult = 0;
	LONG	lData = bSet;

	dwResult = HLG1_DataZeroset(m_hHandle, m_lSensorNo, TRUE, &lData);

	if(dwResult != HLG1_OK) return FALSE;

	return TRUE;
}

BOOL CDevice_Comm_Laser::Laser_On(BOOL bOn)
{
	HLG1_STATUS	dwResult = 0;
	LONG	lData = bOn;

	dwResult = HLG1_SysLaserControl(m_hHandle, m_lSensorNo, TRUE, &lData);

	if(dwResult != HLG1_OK) return FALSE;

	return TRUE;
}
