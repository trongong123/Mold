// HLG1Comm.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "HLG1Comm.h"

const BYTE CR = 0x0D;
const BYTE NO_BCC[2] = { 0x2A, 0x2A };
const BYTE EXC = 0x21;
const BYTE SHARP = 0x23;
const BYTE DOLLER = 0x24;
const BYTE PERCENT = 0x25;
const BYTE RMD[3] = { 0x52, 0x4D, 0x44 };  // R M D (측정값 읽기) : -950.0000~+950.0000[mm]
const BYTE ROA[3] = { 0x52, 0x4F, 0x41 };  // R O A (알람 읽기) : +00000(알람 미출력 상태, OFF), +00001(측정 알람 출력 상태, ON)

// CHLG1Comm
CHLG1Comm::CHLG1Comm()
{
	m_Comm.m_bConnected = FALSE;
	m_bConnected = false;
}

CHLG1Comm::~CHLG1Comm()
{
}


// CHLG1Comm 메시지 처리기입니다.

//---------------------------------------------------------------------------
// Open & Close
BOOL CHLG1Comm::Open(int nPortNo)
{
	CString str = _T("");

	if(m_Comm.m_bConnected == TRUE)
	{
		m_Comm.ClosePort();
	}

	str.Format(_T("\\\\.\\COM%d"), nPortNo);
	if(!m_Comm.OpenPort(str, CBR_38400, DATABITS_8, ONESTOPBIT, NOPARITY))
	{
		return FALSE;
	}

	m_Comm.m_bConnected = TRUE;
	m_bConnected = true;

	return TRUE;
}

BOOL CHLG1Comm::Close()
{
	if(m_Comm.m_bConnected == TRUE)
	{	m_Comm.ClosePort();	}

	m_Comm.m_bConnected = FALSE;
	m_bConnected = false;

	return TRUE;
}


//---------------------------------------------------------------------------
// Functions
BOOL CHLG1Comm::Read_MeasData(int nSlaveID, double* pData)
{
	if(m_Comm.m_bConnected != TRUE) return FALSE;

	byte buffer[256];
	int bufferLength = 0;
	CString retValue = _T("");
	char cSlaveID[10];
	sprintf_s(cSlaveID, "%02d", nSlaveID);

	memset(buffer, 0, sizeof(BYTE)*256);

	buffer[bufferLength++] = PERCENT;
	buffer[bufferLength++] = cSlaveID[0];
	buffer[bufferLength++] = cSlaveID[1];
	buffer[bufferLength++] = SHARP;
	buffer[bufferLength++] = RMD[0];
	buffer[bufferLength++] = RMD[1];
	buffer[bufferLength++] = RMD[2];
	buffer[bufferLength++] = NO_BCC[0];
	buffer[bufferLength++] = NO_BCC[1];
	buffer[bufferLength++] = CR;

	bool bSend = false;
	for(int i=0; i<3; i++)
	{	
		if(m_Comm.WriteComm(buffer, bufferLength) == bufferLength)
		{
			bSend = true;
			break;
		}
		else
		{			
			bSend = false;
			break;
			//m_Comm.Reconnect();
		}
		Sleep(100);
	}
	if(bSend == false) return FALSE;

	memset(buffer, 0, sizeof(BYTE)*256);

	int readBytes = m_Comm.ReadComm(buffer, 18);
	if(readBytes >= 9)
	{
		if(buffer[0] == PERCENT && buffer[3] == DOLLER && buffer[readBytes - 1] == CR)
		{				
			if(buffer[4] == RMD[0] && buffer[5] == RMD[1] && buffer[6] == RMD[2])
			{
				for (int i = 0; i < 8; i++)  // 부호(1) + 데이터(7 자릿수)
				{
					retValue += buffer[i + 7];
				}
				retValue.Insert(4, '.');         // 측정값 : -950.0000~+950.0000[mm]
				*pData =  atof(retValue);

				return TRUE;
			}
			else
			{
				return FALSE;
			}
		}
		else if (buffer[0] == PERCENT && buffer[3] == EXC && buffer[readBytes -1] == CR)
		{
			retValue += buffer[4];
			retValue += buffer[5];

			*pData =  atof(retValue);

			/***** Error Code*****
		     ※ 메뉴얼 p.113 참고

				01 :  커맨드 오류
				02 : 주소 오류
				03 : 데이터 부 오류
				04 : BCC 오류
				11 : 통신 오류
				21 : 제어 흐름 오류
				22 : 실행 오류
				31 : 버퍼링 조건 오류1
				32 : 버퍼링 조건 오류2
				33 : 버퍼링 조건 오류3

			***********************/

			return FALSE;
		}
		else
		{
			return FALSE;
		}
	}

	return FALSE;
}

bool CHLG1Comm::Read_Alarm(int nSlaveID)
{
	if(m_Comm.m_bConnected != TRUE) return false;

	byte buffer[256];
	int bufferLength = 0;
	CString retValue = _T("");
	char cSlaveID[10];
	sprintf_s(cSlaveID, "%02d", nSlaveID);

	memset(buffer, 0, sizeof(BYTE)*256);

	buffer[0] = 0x31;


	buffer[bufferLength++] = PERCENT;
	buffer[bufferLength++] = cSlaveID[0];
	buffer[bufferLength++] = cSlaveID[1];
	buffer[bufferLength++] = SHARP;
	buffer[bufferLength++] = ROA[0];
	buffer[bufferLength++] = ROA[1];
	buffer[bufferLength++] = ROA[2];
	buffer[bufferLength++] = NO_BCC[0];
	buffer[bufferLength++] = NO_BCC[1];
	buffer[bufferLength++] = CR;

	bool bSend = false;
	for(int i=0; i<3; i++)
	{	
		if(m_Comm.WriteComm(buffer, bufferLength) == bufferLength)
		{
			bSend = true;
			break;
		}
		else
		{			
			bSend = false;
			break;
			//m_Comm.Reconnect();
		}
		Sleep(100);
	}
	if(bSend == false) return false;

	memset(buffer, 0, sizeof(BYTE)*256);

	int readBytes = m_Comm.ReadComm(buffer, 16);
	if(readBytes >= 9)
	{
		if(buffer[0] == PERCENT && buffer[3] == DOLLER && buffer[readBytes - 1] == CR)
		{				
			if(buffer[4] == ROA[0] && buffer[5] == ROA[1] && buffer[6] == ROA[2])
			{
				//for (int i = 0; i < 6; i++)  // 부호(1) + 데이터(5 자릿수)
				//{
				//	retValue += buffer[i + 7];
				//}
				if (buffer[12] == 0x30)
					return false;
				else
					return true;
			}
			else
			{
				return false;
			}
		}
		else if (buffer[0] == PERCENT && buffer[3] == EXC && buffer[readBytes -1] == CR)
		{
			retValue += buffer[4];
			retValue += buffer[5];

			/***** Error Code*****
		     ※ 메뉴얼 p.113 참고

				01 :  커맨드 오류
				02 : 주소 오류
				03 : 데이터 부 오류
				04 : BCC 오류
				11 : 통신 오류
				21 : 제어 흐름 오류
				22 : 실행 오류
				31 : 버퍼링 조건 오류1
				32 : 버퍼링 조건 오류2
				33 : 버퍼링 조건 오류3

			***********************/

			return false;
		}
		else
		{
			return false;
		}
	}

	return false;
}