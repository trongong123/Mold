#include "StdAfx.h"
#include "CMDispenserView.h"

#include "Device_Cam_LED_Yuth.h"

CDevice_Cam_LED::CDevice_Cam_LED(void)
{
	m_Comm.m_bConnected = FALSE;

	m_LastSendTick = GetTickCount64();		// 마지막 명령을 날린 시간 저장 변수		// GetTickCount64() 는 49.71일 마다 초기화 되지 않는다.
	m_CurrentTick = GetTickCount64();		// 지금 명령을 날리는 시점의 시간 저장 변수	// GetTickCount64() 는 49.71일 마다 초기화 되지 않는다.
}

CDevice_Cam_LED::~CDevice_Cam_LED(void)
{
}

//---------------------------------------------------------------------------
// Open
BOOL CDevice_Cam_LED::Lamp_OpenPort(int nPortNo)
{
	CString str = _T("");

	// Serial Comm 초기화 
	if(m_Comm.m_bConnected == TRUE)
	{
		m_Comm.ClosePort();
	}

	str.Format("COM%d", nPortNo);
	if(!m_Comm.OpenPort(str, CBR_19200, DATABITS_8, ONESTOPBIT, NOPARITY))
	{
		str.Format(_T("[COMPORT_LAMP : %d] open Error !"), nPortNo);
		AfxMessageBox(str);
		return FALSE;
	}

	m_Comm.m_bConnected = TRUE;

	return TRUE;
}

//---------------------------------------------------------------------------
// Close
BOOL CDevice_Cam_LED::Lamp_ClosePort()
{
	if(m_Comm.m_bConnected == TRUE)
	{	m_Comm.ClosePort();	}

	m_Comm.m_bConnected = FALSE;

	return TRUE;
}


//---------------------------------------------------------------------------
// Functions
BOOL CDevice_Cam_LED::AlignLampOn(int nChannel, BOOL bOn)
{
	//if (g_pDevice_UserData->m_TesterRecipe.Inspection_Setting.m_bRunOption_TestNotePC == TRUE) return TRUE;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	CCMDispenserView *pView = (CCMDispenserView*)g_ptrView; 
	//(CCMTesterView *)(g_pDevice_UserData->) pFrame->GetActiveView();

	if(m_Comm.m_bConnected == FALSE) return FALSE;

	if( nChannel == 0)	return FALSE;

	// 짧은 시간에 명령이 연속될 경우, Down 발생할 수 있으므로, 지연시간 추가함. /////////////
	m_CurrentTick = GetTickCount64();
	//if (m_LastSendTick < m_CurrentTick)	// GetTickCount64() 는 49.71일 마다 초기화 되지 않는다.
	//{
		if((m_CurrentTick - m_LastSendTick) < 50)	// msec
		{	Sleep(50);	}
	//} 
	m_LastSendTick = m_CurrentTick;
	///////////////////////////////////////////////////////////////////////////////////////////

	////////////////////////////////////////
	// Yuth Tech LED조명장치 Communication Protocol

	//1. 통신방식	RS-232C
	//2. Baudrate	19,200 bps
	//3. Data bit	8 bit
	//4. Stop bit	1 bit
	//5. Parity	none

	// Packet 구조						
	//	STX		Add-0	Add-1	Command			Status			ETX		BCC
	//	0x02	0x1b	0x80	아래 (8항)참조	아래 (8항)참조	0x03	아래 (9항)참조

	int nWrite = 7;
	BYTE * pBufWrite = new BYTE[nWrite];
	memset(pBufWrite, 0, sizeof(BYTE)*nWrite);

	pBufWrite[0] = 0x02;		// STX	
	pBufWrite[1] = 0x1b;
	pBufWrite[2] = 0x80;
	pBufWrite[3] = 0x37;		// Command // 0x37 : On/Off Control

	if(bOn == FALSE)
		pBufWrite[4] = 0x10 * nChannel;			// 채널 Off
	else
		pBufWrite[4] = 0x10 * nChannel + 0x01;	// 채널 On

	pBufWrite[5] = 0x03;		// ETX

	// BCC // Add-0 ~ Status 모든값의 XOR임. 
	pBufWrite[6] = pBufWrite[1]^pBufWrite[2]^pBufWrite[3]^pBufWrite[4];

	if(m_Comm.WriteComm(pBufWrite, nWrite) == nWrite)	// 1st
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Send Align LED signal Ok !"));
		delete [] pBufWrite;
	}
	else
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Send Align LED signal Fail !, Start retry."));
		pFrame->XSleep(200);
		if(m_Comm.WriteComm(pBufWrite, nWrite) == nWrite)	// 2nd retry
		{	
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Send Align LED signal retry Ok !"));
			delete [] pBufWrite;
			return TRUE;
		}
		else
		{
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Send Align LED signal Retry Fail !"));

			// 통신 재연결후 송신 /////////////////////////////////////////////////////////////////////////////////////
			pFrame->XSleep(200);
			CString str = _T("");

			// Serial Comm 단절 
			if(m_Comm.m_bConnected == TRUE)	
			{	m_Comm.ClosePort();	}

			// Serial Comm 재연결 
			pFrame->XSleep(50);
			str.Format("COM%d",g_pDevice_UserData->m_TesterTeach.Device_Setting.COMPORT_ALIGN_LED);
			if(!m_Comm.OpenPort(str, CBR_19200, DATABITS_8, ONESTOPBIT, NOPARITY))
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Align LED port open Fail !"));
				AfxMessageBox("[COMPORT ALIGN LED] open Error !");
				delete [] pBufWrite;
				return FALSE;
			}
			else
			{
				pFrame->XSleep(200);
				if(m_Comm.WriteComm(pBufWrite, nWrite) == nWrite)	// 3rd retry
				{	
					pFrame->XSleep(50);
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Send Align LED signal 3rd retry Ok !"));

					AlignLampLightAdjust(nChannel, g_pDevice_UserData->m_TesterRecipe.nLightAdjustValue[nChannel-1]);
					delete [] pBufWrite;
					return TRUE;
				}
				else
				{
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Send Align LED signal 3rd Retry Fail !"));
					delete [] pBufWrite;
					return FALSE;
				}
			}
			////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		}
	}
	return TRUE;
}

BOOL CDevice_Cam_LED::AlignLampLightAdjust(int nChannel, int nLightAdjustValue)
{
	//if (g_pDevice_UserData->m_TesterRecipe.Inspection_Setting.m_bRunOption_TestNotePC == TRUE) return TRUE;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	CCMDispenserView *pView = (CCMDispenserView*)g_ptrView; 
	//(CCMTesterView *)(g_pDevice_UserData->) pFrame->GetActiveView();

	if(m_Comm.m_bConnected == FALSE) return FALSE;

	if( nChannel == 0)	return FALSE;

	// 짧은 시간에 명령이 연속될 경우, Down 발생할 수 있으므로, 지연시간 추가함. /////////////
	m_CurrentTick = GetTickCount64();
	//if (m_LastSendTick < m_CurrentTick)	// GetTickCount64() 는 49.71일 마다 초기화 되지 않는다.
	//{
	if((m_CurrentTick - m_LastSendTick) < 50)	// msec
	{	Sleep(50);	}
	//} 
	m_LastSendTick = m_CurrentTick;
	///////////////////////////////////////////////////////////////////////////////////////////

	////////////////////////////////////////
	// Yuth Tech LED조명장치 Communication Protocol

	//1. 통신방식	RS-232C
	//2. Baudrate	19,200 bps
	//3. Data bit	8 bit
	//4. Stop bit	1 bit
	//5. Parity	none

	// Packet 구조						
	//	STX		Add-0	Add-1	Command			Status			ETX		BCC
	//	0x02	0x1b	0x80	아래 (8항)참조	아래 (8항)참조	0x03	아래 (9항)참조

	int nWrite;

	// STX와 ETX사이의 값이 STX나 ETX와 같거나 0x00인경우 0x1b, ( 값 + 0x80)의 형태로 확장된다.
	if(nLightAdjustValue==0x00 || nLightAdjustValue==0x02 || nLightAdjustValue==0x03)
	{
		nWrite = 8;
	}
	else
	{
		nWrite = 7;
	}
	BYTE * pBufWrite = new BYTE[nWrite];
	memset(pBufWrite, 0, sizeof(BYTE)*nWrite);

	pBufWrite[0] = 0x02;		// STX	
	pBufWrite[1] = 0x1b;
	pBufWrite[2] = 0x80;

	pBufWrite[3] = 0x30 + nChannel;

	// STX와 ETX사이의 값이 STX나 ETX와 같거나 0x00인경우 0x1b, ( 값 + 0x80)의 형태로 확장된다.
	if(nLightAdjustValue==0x00 || nLightAdjustValue==0x02 || nLightAdjustValue==0x03)
	{
		pBufWrite[4] = 0x1b;
		pBufWrite[5] = 0x01 * nLightAdjustValue + 0x80;
		pBufWrite[6] = 0x03;		// ETX

		// BCC // Add-0 ~ Status 모든값의 XOR임. 
		pBufWrite[7] = pBufWrite[1]^pBufWrite[2]^pBufWrite[3]^pBufWrite[4]^pBufWrite[5];		
	}
	else
	{
		pBufWrite[4] = 0x01 * nLightAdjustValue;
		pBufWrite[5] = 0x03;		// ETX

		// BCC // Add-0 ~ Status 모든값의 XOR임. 
		pBufWrite[6] = pBufWrite[1]^pBufWrite[2]^pBufWrite[3]^pBufWrite[4];		
	}

	if(m_Comm.WriteComm(pBufWrite, nWrite) == nWrite)	// 1st
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Send Align LED signal Ok !"));
		delete [] pBufWrite;
	}
	else
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Send Align LED signal Fail !, Start retry."));
		pFrame->XSleep(200);
		if(m_Comm.WriteComm(pBufWrite, nWrite) == nWrite)	// 2nd retry
		{	
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Send Align LED signal retry Ok !"));
			delete [] pBufWrite;
			return TRUE;
		}
		else
		{
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Send Align LED signal Retry Fail !"));

			// 통신 재연결후 송신 /////////////////////////////////////////////////////////////////////////////////////
			pFrame->XSleep(200);
			CString str = _T("");

			// Serial Comm 단절 
			if(m_Comm.m_bConnected == TRUE)	
			{	m_Comm.ClosePort();	}

			// Serial Comm 재연결 
			pFrame->XSleep(50);
			str.Format("COM%d",g_pDevice_UserData->m_TesterTeach.Device_Setting.COMPORT_ALIGN_LED);
			if(!m_Comm.OpenPort(str, CBR_19200, DATABITS_8, ONESTOPBIT, NOPARITY))
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Align LED port open Fail !"));
				AfxMessageBox("[COMPORT ALIGN LED] open Error !");
				delete [] pBufWrite;
				return FALSE;
			}
			else
			{
				pFrame->XSleep(200);
				if(m_Comm.WriteComm(pBufWrite, nWrite) == nWrite)	// 3rd retry
				{	
					pFrame->XSleep(50);
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Send Align LED signal 3rd retry Ok !"));
					delete [] pBufWrite;
					return TRUE;
				}
				else
				{
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Send Align LED signal 3rd Retry Fail !"));
					delete [] pBufWrite;
					return FALSE;
				}
			}
			////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		}
	}
	return TRUE;
}