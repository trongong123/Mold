// Device_Comm_Laser.cpp : 구현 파일입니다.
//

#include "stdafx.h"
//#include "CMTester.h"
#include "MainFrm.h"
#include "Device_Comm_Laser_IL.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

// CDevice_Comm_Laser

CDevice_Comm_Laser::CDevice_Comm_Laser()
{
	m_Comm.m_bConnected = FALSE;
}

CDevice_Comm_Laser::~CDevice_Comm_Laser()
{
}



// CDevice_Comm_Laser 메시지 처리기입니다.

//---------------------------------------------------------------------------
// Open
BOOL CDevice_Comm_Laser::Laser_OpenPort(int nPortNo)
{
	CString str = _T("");

	// Serial Comm 초기화 
	if(m_Comm.m_bConnected == TRUE)
	{
		m_Comm.ClosePort();
	}

	str.Format("COM%d", nPortNo);
	if(!m_Comm.OpenPort(str, CBR_9600, DATABITS_8, ONESTOPBIT, NOPARITY)) //ONE5STOPBITS //ONESTOPBIT
	{
		str.Format(_T("[COMPORT_LASER : %d] open Error !"), nPortNo);
		AfxMessageBox(str);
		return FALSE;
	}

	m_Comm.m_bConnected = TRUE;

	return TRUE;
}

//---------------------------------------------------------------------------
// Close
BOOL CDevice_Comm_Laser::Laser_ClosePort()
{
	if(m_Comm.m_bConnected == TRUE)
	{	m_Comm.ClosePort();	}

	m_Comm.m_bConnected = FALSE;

	return TRUE;
}


//---------------------------------------------------------------------------
// Functions
BOOL CDevice_Comm_Laser::Laser_GetMeasurementValue(double &dValue)
{
	//수신된값을 mm단위로 변경 필요
	// 레이져 값이 센서 헤드에서 멀면 + 이므로, 헤드 고정이고 CM 높이가 변할 경우, 부호 반대여야 함.
	// 레이져 Head로 부터의 거리이고 아렛방향으로 장착되어 있으므로, '-' 곱해줌.

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	//(CCMTesterView *)(g_pDevice_UserData->) pFrame->GetActiveView();

	if(!m_Comm.m_bConnected) return FALSE;

	////////////////////////////////////////
	// 	현재 표시값 읽어오기
	// 	Data Number : 037
	// 	Data Name : Judgment Value
	// 
	// 	// 송신
	// 	ASCII..
	// 	SR,00,037CRLF
	// 
	// 	HEX..
	// 	53 52 2C 30 30 2C 30 33 37 0D 0A
	// 
	// 	// 수신
	// 	SR,00,037,+07.233CRLF	

	int nWrite = 11;
	BYTE * pBufWrite = new BYTE[nWrite];
	memset(pBufWrite, 0, sizeof(BYTE)*nWrite);

	pBufWrite[0] = 0x53;		
	pBufWrite[1] = 0x52;
	pBufWrite[2] = 0x2C;

	pBufWrite[3] = 0x30;
	pBufWrite[4] = 0x30;		
	pBufWrite[5] = 0x2C;

	pBufWrite[6] = 0x30;		
	pBufWrite[7] = 0x33;
	pBufWrite[8] = 0x37;	

	pBufWrite[9] = 0x0D;		
	pBufWrite[10] = 0x0A;

	if(m_Comm.WriteComm(pBufWrite, nWrite) == nWrite)	// 1st
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Send Getting laser signal Ok !!!"));
		delete [] pBufWrite;
	}
	else
	{
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Send Getting laser signal Fail !, Start retry."));
		pFrame->XSleep(200);
		if(m_Comm.WriteComm(pBufWrite, nWrite) == nWrite)	// 2nd retry
		{	
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Send Getting laser signal retry Ok !"));
			delete [] pBufWrite;
		}
		else
		{
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Send Align LED signal Retry Fail !"));

			// 통신 재연결후 송신 /////////////////////////////////////////////////////////////////////////////////////
			pFrame->XSleep(200);
			if(Laser_OpenPort(atoi(m_Comm.m_sPortName.Mid(3,1))) == FALSE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser port open Fail !"));
				delete [] pBufWrite;
				return FALSE;
			}
			else
			{
				pFrame->XSleep(200);
				if(m_Comm.WriteComm(pBufWrite, nWrite) == nWrite)	// 3rd retry
				{	
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Send Getting laser signal 3rd retry Ok !"));
					delete [] pBufWrite;
				}
				else
				{
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Send Getting laser signal 3rd Retry Fail !"));
					delete [] pBufWrite;
					return FALSE;
				}
			}
		}
	}

	DWORD nRead = 20;
	BYTE pBufRead[1024] = {0,};
	CString tBuff = _T("");
	CString StrTmp = _T("");

	if(m_Comm.ReadComm(pBufRead, nRead) >= (nRead - 1))
	{
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Receive Ok !!!"));

		tBuff = pBufRead;
		//		g_pDevice_LogCtrl->SaveLog(nPortNo, LOG_TEST, STEP_TEMP, _T(tBuff));

		// 에러 리턴일 때 // 'ER'
		if(pBufRead[0] == 0x45 && pBufRead[1] == 0x52)
		{
			tBuff = tBuff.Mid(4,2);
			StrTmp.Format("Laser Error : %s", tBuff);
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, StrTmp);
			dValue = -999.0f; // 에러값 입력
			return  FALSE; // 에러값 입력
		}    

		tBuff = tBuff.Mid(10,7);
		//		g_pDevice_LogCtrl->SaveLog(nPortNo, LOG_TEST, STEP_TEMP, _T(tBuff));

		dValue = atof(tBuff);

		//5mm이상의 Laser 값은 0으로 강제 변경....  [8/26/2016 Administrator]
		if (fabs(dValue) > _LASER_INTERLOCK) 
		{
			dValue =0.0;
			StrTmp.Format("Laser Result : %.3f => 0.0 (%d mm이상으로 강제변경)", atof(tBuff), _LASER_INTERLOCK);
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, StrTmp);

		}
		else
		{
			StrTmp.Format("Laser Result : %.3f", dValue);
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, StrTmp);
		}
	}
	else 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Receive Fail !!!"));
		dValue = -999.0f; // 에러값 입력

		return  FALSE; // 에러값 입력
	}	

	return  TRUE; // 에러값 입력
}

BOOL CDevice_Comm_Laser::Laser_SetZero(BOOL bSet)
{
	return TRUE;
}

BOOL CDevice_Comm_Laser::Laser_On(BOOL bOn)
{
	return TRUE;
}
