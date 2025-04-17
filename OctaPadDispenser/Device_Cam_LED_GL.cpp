#include "StdAfx.h"
#include "OctaPadDispenserView.h"

#include "Device_Cam_LED_GL.h"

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
	return TRUE;

	CString str = _T("");

	// Serial Comm 초기화 
	if(m_Comm.m_bConnected == TRUE)
	{
		m_Comm.ClosePort();
	}

	str.Format("COM%d", nPortNo);
	if(!m_Comm.OpenPort(str, CBR_57600, DATABITS_8, ONESTOPBIT, NOPARITY))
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
	return TRUE;	
	if(m_Comm.m_bConnected == TRUE)
	{	m_Comm.ClosePort();	}

	m_Comm.m_bConnected = FALSE;

	return TRUE;
}


//---------------------------------------------------------------------------
// Functions
BOOL CDevice_Cam_LED::AlignLampOn(int iHeadNo, BOOL bOn)
{
	return TRUE;

	int nChannel = iHeadNo + 1;
	//if (g_pDevice_UserData->m_TesterRecipe.Inspection_Setting.m_bRunOption_TestNotePC == TRUE) return TRUE;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)g_ptrView; 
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

	// GL LED조명장치 Communication Protocol
	//1. 통신방식	RS-232C
	//2. Baudrate	57600 bps
	//3. Data bit	8 bit
	//4. Stop bit	1 bit
	//5. Parity	none


	int nWrite = 6;
	BYTE * pBufWrite = new BYTE[nWrite];
	memset(pBufWrite, 0, sizeof(BYTE)*nWrite);

	if(bOn == FALSE)
		pBufWrite[0] = 0x46;		// Off // F
	else
		pBufWrite[0] = 0x4f;		// On // O

	pBufWrite[1] = 0x30 + nChannel;	// 채널

	// 광량 000 ~ 255 세자리 숫자 -> ASCII	// 020
	pBufWrite[2] = 0x30;
	pBufWrite[3] = 0x32;
	pBufWrite[4] = 0x30;		

	pBufWrite[5] = 0x0d;		// CR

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
			// Serial Comm 단절 후 재연결 
			pFrame->XSleep(200);
			if(Lamp_OpenPort(atoi(m_Comm.m_sPortName.Mid(3,1))) == FALSE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Align LED port open Fail !"));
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

					AlignLampLightAdjust(iHeadNo, g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nLightAdjustValue);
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

BOOL CDevice_Cam_LED::AlignLampLightAdjust(int iHeadNo, int nLightAdjustValue, BOOL bSave)
{
	return TRUE;

	int nChannel = iHeadNo + 1;

	//if (g_pDevice_UserData->m_TesterRecipe.Inspection_Setting.m_bRunOption_TestNotePC == TRUE) return TRUE;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)g_ptrView; 
	//(CCMTesterView *)(g_pDevice_UserData->) pFrame->GetActiveView();

	if(m_Comm.m_bConnected == FALSE) return FALSE;

	if( nChannel == 0)	return FALSE;

	if(nLightAdjustValue < 0)	nLightAdjustValue = 0;
	if(255 < nLightAdjustValue)	nLightAdjustValue = 255;

	// 짧은 시간에 명령이 연속될 경우, Down 발생할 수 있으므로, 지연시간 추가함. /////////////
	m_CurrentTick = GetTickCount64();
	//if (m_LastSendTick < m_CurrentTick)	// GetTickCount64() 는 49.71일 마다 초기화 되지 않는다.
	//{
	if((m_CurrentTick - m_LastSendTick) < 50)	// msec
	{	Sleep(50);	}
	//} 
	m_LastSendTick = m_CurrentTick;
	///////////////////////////////////////////////////////////////////////////////////////////

	// GL LED조명장치 Communication Protocol
	//1. 통신방식	RS-232C
	//2. Baudrate	57600 bps
	//3. Data bit	8 bit
	//4. Stop bit	1 bit
	//5. Parity	none


	int nWrite = 6;
	BYTE * pBufWrite = new BYTE[nWrite];
	memset(pBufWrite, 0, sizeof(BYTE)*nWrite);

	if(bSave == TRUE)
	{	pBufWrite[0] = 0x53;	}			// 광량저장 'S'
	else
	{	pBufWrite[0] = 0x42;	}			// 광량조절 'B'

	pBufWrite[1] = 0x30 + nChannel;	// 채널

	// 광량 000 ~ 255 세자리 숫자 -> ASCII
	pBufWrite[2] = 0x30 + (nLightAdjustValue/100);
	pBufWrite[3] = 0x30 + ((nLightAdjustValue%100)/10);
	pBufWrite[4] = 0x30 + (nLightAdjustValue%10);		

	pBufWrite[5] = 0x0d;			// CR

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
			// Serial Comm 단절 후 재연결 
			pFrame->XSleep(200);
			if(Lamp_OpenPort(atoi(m_Comm.m_sPortName.Mid(3,1))) == FALSE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Align LED port open Fail !"));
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

BOOL CDevice_Cam_LED::ReviewLampLightAdjust(int iHeadNo, int nLightAdjustValue, BOOL bSave)
{
	return TRUE;

	int nChannel = iHeadNo + 3;

	//if (g_pDevice_UserData->m_TesterRecipe.Inspection_Setting.m_bRunOption_TestNotePC == TRUE) return TRUE;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)g_ptrView; 
	//(CCMTesterView *)(g_pDevice_UserData->) pFrame->GetActiveView();

	if(m_Comm.m_bConnected == FALSE) return FALSE;

	if( nChannel == 0)	return FALSE;

	if(nLightAdjustValue < 0)	nLightAdjustValue = 0;
	if(255 < nLightAdjustValue)	nLightAdjustValue = 255;

	// 짧은 시간에 명령이 연속될 경우, Down 발생할 수 있으므로, 지연시간 추가함. /////////////
	m_CurrentTick = GetTickCount64();
	//if (m_LastSendTick < m_CurrentTick)	// GetTickCount64() 는 49.71일 마다 초기화 되지 않는다.
	//{
	if((m_CurrentTick - m_LastSendTick) < 50)	// msec
	{	Sleep(50);	}
	//} 
	m_LastSendTick = m_CurrentTick;
	///////////////////////////////////////////////////////////////////////////////////////////

	// GL LED조명장치 Communication Protocol
	//1. 통신방식	RS-232C
	//2. Baudrate	57600 bps
	//3. Data bit	8 bit
	//4. Stop bit	1 bit
	//5. Parity	none


	int nWrite = 6;
	BYTE * pBufWrite = new BYTE[nWrite];
	memset(pBufWrite, 0, sizeof(BYTE)*nWrite);

	if(bSave == TRUE)
	{	pBufWrite[0] = 0x53;	}			// 광량저장 'S'
	else
	{	pBufWrite[0] = 0x42;	}			// 광량조절 'B'

	pBufWrite[1] = 0x30 + nChannel;	// 채널

	// 광량 000 ~ 255 세자리 숫자 -> ASCII
	pBufWrite[2] = 0x30 + (nLightAdjustValue/100);
	pBufWrite[3] = 0x30 + ((nLightAdjustValue%100)/10);
	pBufWrite[4] = 0x30 + (nLightAdjustValue%10);		

	pBufWrite[5] = 0x0d;			// CR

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
			// Serial Comm 단절 후 재연결 
			pFrame->XSleep(200);
			if(Lamp_OpenPort(atoi(m_Comm.m_sPortName.Mid(3,1))) == FALSE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Align LED port open Fail !"));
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