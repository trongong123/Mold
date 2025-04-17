// TcpSocket.cpp: implementation of the CTcpSocket class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "TcpSocket.h"

#include <stdio.h>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#define SOCKET_WAITTIME 4000
#define ID_TIMER_SHOWWAIT 0x111

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CTcpSocket::CTcpSocket()
{
	m_iBdID = 0;

	m_flagSocketState = SOCKET_BEFORECONN;
	m_hThreadRecv = NULL;
	m_hThreadState = NULL;
	
	m_nLastErr = 0;

	m_hRecvEvent = WSACreateEvent();
	m_hWaitEvent = CreateEvent(NULL, FALSE, FALSE, NULL);

	m_hCloseEvent = CreateEvent(NULL, FALSE, FALSE, NULL);

	m_hStateExist = CreateEvent(NULL, FALSE, FALSE, NULL);

	InitializeCriticalSection(&m_Critical);

	m_flagRecvExit = FALSE;
	m_hThreadRecv = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)threadRecv, this, 0, &m_dwThreadRecvID);
}

CTcpSocket::~CTcpSocket()
{
	// State Thread Terminating~..
	CloseStateThread();

	if (m_flagSocketState < SOCKET_CLOSE)
		Close();

	// Receive Thread Terminating~..
	CloseRecvThread();

	m_flagSocketState = SOCKET_EXIT;
	m_Queue.ClearBuffer();

	WSACloseEvent(m_hRecvEvent);
	CloseHandle(m_hWaitEvent);
	CloseHandle(m_hCloseEvent);

	CloseHandle(m_hStateExist);

	DeleteCriticalSection(&m_Critical);
}

BOOL CTcpSocket::Connect(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4, WORD wPort, BYTE iBdID)
{
	struct in_addr addr;
	
	addr.s_net	= sb1;
	addr.s_host = sb2;
	addr.s_lh	= sb3;
	addr.s_impno = sb4;

	return Connect(addr, wPort, iBdID);
}

BOOL CTcpSocket::Connect(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4, WORD wPort)
{
	struct in_addr addr;
	
	addr.s_net	= sb1;
	addr.s_host = sb2;
	addr.s_lh	= sb3;
	addr.s_impno = sb4;
	
	return Connect(addr, wPort);
}

BOOL CTcpSocket::Connect(LPCTSTR lpIPAddr, WORD wPort)
{
	struct in_addr addr;
	addr.s_addr = inet_addr(lpIPAddr);
	
	return Connect(addr, wPort);
}

BOOL CTcpSocket::Connect(LPCTSTR lpIPAddr, WORD wPort, BYTE iBdID)
{
	struct in_addr addr;
	addr.s_addr = inet_addr(lpIPAddr);

	return Connect(addr, wPort, iBdID);
}

BOOL CTcpSocket::Connect(struct in_addr addr, WORD wPort)
{
	if (m_flagSocketState < SOCKET_DISCONN)
		return FALSE;
	
	Close();
	ResetEvent(m_hCloseEvent);
	
	m_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (m_socket == INVALID_SOCKET)
	{
		m_nLastErr = WSAGetLastError();
		return FALSE;
	}
	
	m_server.sin_family = AF_INET;
	m_server.sin_addr = addr;
	m_server.sin_port = htons(wPort);
	sprintf(
		m_chIpAddr,
		"%d.%d.%d.%d",
		m_server.sin_addr.s_net,
		m_server.sin_addr.s_host,
		m_server.sin_addr.s_lh,
		m_server.sin_addr.s_impno
		);
	
	WSAEventSelect(m_socket, m_hRecvEvent, FD_ACCEPT | FD_OOB | FD_CONNECT | FD_READ | FD_WRITE | FD_CLOSE);
	
	ULONG nBlock = FALSE;
	ioctlsocket(m_socket, FIONBIO, &nBlock);
	
	int nTimeout = 1000;
	setsockopt(m_socket, SOL_SOCKET, SO_SNDTIMEO, (char *)&nTimeout, sizeof(nTimeout));
	setsockopt(m_socket, SOL_SOCKET, SO_RCVTIMEO, (char *)&nTimeout, sizeof(nTimeout));
	
	WSASetLastError(0);
	m_flagSocketState = SOCKET_TRYCONN;
	if (connect(m_socket, (struct sockaddr*)&m_server, sizeof(m_server)) == SOCKET_ERROR)
	{
		m_nLastErr = WSAGetLastError();
		if (m_nLastErr == WSAEWOULDBLOCK)
		{
			if (!Select(FALSE, 0, 100 * 1000))
			{
				DebugMsg("No Answer.");
				return FALSE;
			}
		}
		else
		{
			DebugMsg("SOCKET Error.");
			m_flagSocketState = SOCKET_DISCONN;
			
			Close();
			return FALSE;
		}
	}
	return TRUE;
}

BOOL CTcpSocket::Connect(struct in_addr addr, WORD wPort, BYTE iBdID)
{
	if (m_flagSocketState < SOCKET_DISCONN)
		return FALSE;

	/*
	if (m_flagSocketState == SOCKET_DISCONN)
	{
		EnterCriticalSection(&m_Critical);

		closesocket(m_socket);
		m_flagSocketState = SOCKET_CLOSE;
		
		LeaveCriticalSection(&m_Critical);
	}

	m_Queue.ClearBuffer();
	ResetEvent(m_hCloseEvent);
	*/

	Close();
	ResetEvent(m_hCloseEvent);

	m_iBdID = iBdID;

	m_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (m_socket == INVALID_SOCKET)
	{
		m_nLastErr = WSAGetLastError();
		return FALSE;
	}

	m_server.sin_family = AF_INET;
	m_server.sin_addr = addr;
	m_server.sin_port = htons(wPort);
	sprintf(
		m_chIpAddr,
		"%d.%d.%d.%d",
		m_server.sin_addr.s_net,
		m_server.sin_addr.s_host,
		m_server.sin_addr.s_lh,
		m_server.sin_addr.s_impno
		);

	WSAEventSelect(m_socket, m_hRecvEvent, FD_ACCEPT | FD_OOB | FD_CONNECT | FD_READ | FD_WRITE | FD_CLOSE);

	ULONG nBlock = FALSE;
	ioctlsocket(m_socket, FIONBIO, &nBlock);

	int nTimeout = 1000;
	setsockopt(m_socket, SOL_SOCKET, SO_SNDTIMEO, (char *)&nTimeout, sizeof(nTimeout));
	setsockopt(m_socket, SOL_SOCKET, SO_RCVTIMEO, (char *)&nTimeout, sizeof(nTimeout));

	WSASetLastError(0);
	m_flagSocketState = SOCKET_TRYCONN;
	if (connect(m_socket, (struct sockaddr*)&m_server, sizeof(m_server)) == SOCKET_ERROR)
	{
		m_nLastErr = WSAGetLastError();
		if (m_nLastErr == WSAEWOULDBLOCK)
		{
			if (!Select(FALSE, 0, 100 * 1000))
			{
				DebugMsg("No Answer.");
//				m_flagSocketState = SOCKET_DISCONN;
				//Close();
 				return FALSE;
			}
		}
		else
		{
			DebugMsg("SOCKET Error.");
			m_flagSocketState = SOCKET_DISCONN;

			Close();
			return FALSE;
		}
	}
	return TRUE;
}

void CTcpSocket::Close()
{
	int i;

	DebugMsg("Enter Close()");

	EnterCriticalSection(&m_Critical);

	CloseStateThread();

	switch (m_flagSocketState)
	{
	case SOCKET_CONNECTED:
		closesocket(m_socket);
		for (i=0; i<10; i++)
		{
			if (WaitForSingleObject(m_hCloseEvent, 100) == WAIT_OBJECT_0)
				break;
		}
		shutdown(m_socket, SD_BOTH);
		m_flagSocketState = SOCKET_CLOSE;
		break;
	case SOCKET_TRYCONN:		
	case SOCKET_UNPLUGED:
		shutdown(m_socket, SD_BOTH);
		closesocket(m_socket);
		m_flagSocketState = SOCKET_CLOSE;
		break;
	case SOCKET_DISCONN:
	case SOCKET_BEFORECONN:	
		m_flagSocketState = SOCKET_CLOSE;
		break;
	}

	m_flagSocketState = SOCKET_EXIT;
	m_Queue.ClearBuffer();

	LeaveCriticalSection(&m_Critical);
}

BOOL CTcpSocket::Reconnect()
{
	BOOL bCheck;
	int i;

	EnterCriticalSection(&m_Critical);

	switch (m_flagSocketState)
	{
	case SOCKET_CONNECTED:
		closesocket(m_socket);
		for (i=0; i<10; i++)
		{
			if (WaitForSingleObject(m_hCloseEvent, 100) == WAIT_OBJECT_0)
				break;
		}
		break;
	case SOCKET_TRYCONN:		
	case SOCKET_UNPLUGED:
	case SOCKET_DISCONN:
		closesocket(m_socket);
		break;
	case SOCKET_BEFORECONN:	
		LeaveCriticalSection(&m_Critical);
		return FALSE;
		break;
	}

	m_flagSocketState = SOCKET_CLOSE;
	LeaveCriticalSection(&m_Critical);

	bCheck = Connect(
				m_server.sin_addr.s_net,
				m_server.sin_addr.s_host,
				m_server.sin_addr.s_lh,
				m_server.sin_addr.s_impno,
				m_server.sin_port,
				m_iBdID
				);

#ifdef _DEBUG
	if (bCheck)
		DebugMsg("Reconnect() : Connected Successfully.");
	else
		DebugMsg("Reconnect() : Connection Failed.");
#endif

	return bCheck;
}

BOOL CTcpSocket::Recommunicate()
{
	CURRSTATE State;

	m_Queue.ClearBuffer();

	m_flagSocketState = SOCKET_CONNECTED;
	return Command(FRAME_CURRENTSTATE, NULL, 0, &State, sizeof(CURRSTATE), SOCKET_WAITTIME);
}

void CTcpSocket::DebugMsg(LPCTSTR lpMsg, ...)
{
#ifdef _DEBUG
	va_list va;
	char chMsg[255];

	va_start(va, lpMsg);
	
	vsprintf(chMsg, lpMsg, va);
	/*
	MinTrace("[%d.%d.%d.%d] %s\n",
			m_server.sin_addr.s_net,
			m_server.sin_addr.s_host,
			m_server.sin_addr.s_lh,
			m_server.sin_addr.s_impno,
			chMsg
			);
	*/
#endif
}

u_long CTcpSocket::GetIPAddress()
{
	return m_server.sin_addr.s_addr;
}

BYTE CTcpSocket::GetIPAddress(int index)
{
	BYTE chVal = 0;

	switch (index)
	{
	case 0:	chVal = m_server.sin_addr.s_net;	break;
	case 1:	chVal = m_server.sin_addr.s_host;	break;
	case 2:	chVal = m_server.sin_addr.s_lh;		break;
	case 3:	chVal = m_server.sin_addr.s_impno;	break;
	}

	return chVal;
}

LPCTSTR CTcpSocket::GetSocketStateString()
{
	switch (m_flagSocketState)
	{
	case SOCKET_CONNECTED:	return _T("Connected");		break;
	case SOCKET_UNPLUGED:	return _T("Unpluged...");	break;
	case SOCKET_TRYCONN:	return _T("Searching...");	break;
	case SOCKET_DISCONN:	return _T("Disconnected");	break;
	case SOCKET_CLOSE:		return _T("Closed");		break;
	case SOCKET_BEFORECONN:	return _T("");				break;
	case SOCKET_EXIT:		return _T("");				break;
	default:				return _T("");				break;
	}
}

BOOL CTcpSocket::SendPacket(BYTE FrameType, LPBYTE lpData, DWORD dwLen)
{
	BYTE	byLen, byChecksum = 0x0;
	int		i;

	WSASetLastError(0);

	byLen = (BYTE)(dwLen + 3);

	// Make Packet -----------------------------------------------------
	m_BuffSend[0] = byLen;
	m_BuffSend[1] = FrameType;
	if (dwLen != 0)
		memcpy(&(m_BuffSend[2]), lpData, dwLen);

	for (i=0; i<byLen-1; i++)
		byChecksum += m_BuffSend[i];
	m_BuffSend[byLen - 1] = ~byChecksum;

	// Send Packet ----------------------------------------------------

	if (m_flagSocketState >= SOCKET_UNPLUGED)
			return FALSE;

	if (!Select(FALSE, 1, 0))
		return FALSE;
	
	if (m_flagSocketState != SOCKET_CONNECTED)
	{
		if (WaitForSingleObject(m_hWaitEvent, 200) == WAIT_OBJECT_0)
		{
			if (m_flagSocketState != SOCKET_CONNECTED)
				return FALSE;
		}
		else
			return FALSE;
	}
	
	if (send(m_socket, (LPCSTR)m_BuffSend, byLen, 0) == SOCKET_ERROR)
	{
		m_nLastErr = WSAGetLastError();
		switch (m_nLastErr)
		{
		case WSAECONNRESET:
		case WSAECONNABORTED:
			DebugMsg(" send () Disconnected");
			while(WaitForSingleObject(m_hWaitEvent, 200) == WAIT_OBJECT_0)
			{
				if (m_flagSocketState == SOCKET_CONNECTED)
				{
					if (send(m_socket, (LPCSTR)m_BuffSend, byLen, 0) > 0)
						return TRUE;
					else
					{
						m_nLastErr = WSAGetLastError();
						return FALSE;
					}
				}
			}
		}
		return FALSE;
	}

	return TRUE;
}

BOOL CTcpSocket::Select(BOOL flagRead, long nsec, long nusec)
{
	timeval tv;
	fd_set readfd, writefd;
	int nErr;

	tv.tv_sec = nsec;
	tv.tv_usec = nusec;

	if (flagRead)
	{		
		FD_ZERO(&readfd);
		FD_SET(m_socket, &readfd);
		
		nErr = select(m_socket+1, &readfd, NULL, NULL, &tv);
		switch (nErr)
		{
		case SOCKET_ERROR:
		case 0:
			break;
		default:
			if (FD_ISSET(m_socket, &readfd))
				return TRUE;
			break;
		}
	}
	else
	{
		FD_ZERO(&writefd);
		FD_SET(m_socket, &writefd);
		
		nErr = select(m_socket+1, NULL, &writefd, NULL, &tv);
		switch (nErr)
		{
		case SOCKET_ERROR:
		case 0:
			break;
		default:
			if (FD_ISSET(m_socket, &writefd))
				return TRUE;
			break;
		}
	}

	return FALSE;
}

DWORD CTcpSocket::threadRecv(LPVOID lpVoid)
{
	CTcpSocket* pMain = (CTcpSocket*)lpVoid;

	pMain->funcRecv();

	return 0;
}

void CTcpSocket::funcRecv()
{
	WSANETWORKEVENTS events;
	DWORD dwRtn;
	
	char chValue[20];
	int nRecv, i;

	do
	{
		events.lNetworkEvents = 0;

		dwRtn = WSAWaitForMultipleEvents(1, &m_hRecvEvent, FALSE, 50, TRUE);
		
		if (m_flagRecvExit)
			break;

		switch (dwRtn)
		{
		case WSA_WAIT_EVENT_0:
			if (WSAEnumNetworkEvents(m_socket, m_hRecvEvent, &events) != SOCKET_ERROR)
			{
				if (events.lNetworkEvents & FD_ACCEPT)
				{
					DebugMsg("FD_ACCEPT");
				}

				if (events.lNetworkEvents & FD_OOB)
				{
					DebugMsg("FD_OOB??");
				}

				if (events.lNetworkEvents & FD_CONNECT)	// 저쪽에서 연결해줬다.
				{
					DebugMsg("FD_CONNECT Code [0x%08X].", events.iErrorCode[FD_CONNECT_BIT]);
					if (events.iErrorCode[FD_CONNECT_BIT] == 0)
					{
						DebugMsg("Connected.", m_chIpAddr);

						if (m_hThreadState == NULL)
						{
//							m_flagStateExit = FALSE;
							m_hThreadState = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)threadState, this, 0, &m_dwThreadStateID);
						}
						m_flagSocketState = SOCKET_CONNECTED;
					}
					else
					{
						m_flagSocketState = SOCKET_DISCONN;
						SetEvent(m_hCloseEvent);
					}
				}

				if (events.lNetworkEvents & FD_READ)
				{
					if (events.iErrorCode[FD_READ_BIT] == 0)
					{
						while((nRecv = recv(m_socket, chValue, 20, 0)) > 0)
						{
							for (i=0; i<nRecv; i++)
								m_Queue.PutByte(chValue[i]);
						}
						
						if (m_Queue.GetBufferSize() >= 3)
							SetEvent(m_hWaitEvent);
						//DebugMsg("Data Received");
					}
					else
					{
						DebugMsg("Read Code [0x%08X].", events.iErrorCode[FD_READ_BIT]);
					}
				}
				
				if (events.lNetworkEvents & FD_CLOSE)	// 내가 끊은게 아니라 저쪽에서 끊었다.
				{
					DebugMsg("FD_CLOSE Code [0x%08X].", events.iErrorCode[FD_CLOSE_BIT]);
					DebugMsg("Connect Closed. Try to Reconnection.", m_chIpAddr);

					m_flagSocketState = SOCKET_DISCONN;
					SetEvent(m_hCloseEvent);
				}
			}
			break;
		}
	}
	while(!m_flagRecvExit);

	//Close();
	shutdown(m_socket, SD_BOTH);
	closesocket(m_socket);
	m_flagSocketState = SOCKET_CLOSE;

	DebugMsg("Recv Thread Exit");
}

void CTcpSocket::CloseRecvThread()
{
	DWORD dwExitCode;
	int i;

	m_flagRecvExit = TRUE;

	if (m_hThreadRecv != NULL)
	{
		for (i=0; i<5; i++)
		{
			if (WaitForSingleObject(m_hThreadRecv, 100) == WAIT_OBJECT_0)
			{
				m_hThreadRecv = NULL;
				return;
			}
		}

		if (GetExitCodeThread(m_hThreadRecv, &dwExitCode) && (dwExitCode == STILL_ACTIVE))
			TerminateThread(m_hThreadRecv, dwExitCode);
	}

	m_hThreadRecv = NULL;	
}

DWORD CTcpSocket::threadState(LPVOID lpVoid)
{
	CTcpSocket* pMain = (CTcpSocket*)lpVoid;

	pMain->funcState();

	return 0;
}

void CTcpSocket::funcState()
{
//	HANDLE hEvent = CreateEvent(FALSE, NULL, NULL, FALSE);
	CURRSTATE	State;
	
	do
	{
		if (m_flagSocketState == SOCKET_CONNECTED)
		{
			// 현재 상태를 업데이트 한다.
			DoGetCurrentState(&State);

			m_CurrStates.state = State.state;
			m_CurrStates.error = State.error;
			m_CurrStates.pressure = State.pressure;
			m_CurrStates.fluidvalue = State.fluidvalue;
			m_CurrStates.dispcount = State.dispcount;
		}
	}
	while(WaitForSingleObject(m_hStateExist, 100) == WAIT_TIMEOUT);
	//while(!m_flagStateExit);

//	CloseHandle(hEvent);
	DebugMsg("State Thread Exit");
}

void CTcpSocket::CloseStateThread()
{
	DWORD dwExitCode;
	int i;

	if (m_hThreadState != NULL)
	{
		for (i=0; i<5; i++)
		{
			SetEvent(m_hStateExist);
			if (WaitForSingleObject(m_hThreadState, 100) == WAIT_OBJECT_0)
			{
				m_hThreadState = NULL;
				return;
			}
		}

		if (GetExitCodeThread(m_hThreadState, &dwExitCode) && (dwExitCode == STILL_ACTIVE))
			TerminateThread(m_hThreadState, dwExitCode);
	}

	m_hThreadState = NULL;
}

BOOL CTcpSocket::Checksum(char FrameType, LPVOID lpPacket)
{
	BYTE* byBuff;
	BYTE cnt, checksum = 0x00;
	int i;

	byBuff = (BYTE*)lpPacket;
	cnt = (BYTE)*byBuff;

	for (i=0; i<cnt-1; i++)
		checksum += *(byBuff + i);

	if (*(byBuff + cnt - 1) != (BYTE)(~checksum))
	{
		DebugMsg("Checksum Error. Clear Buffer.");
		m_Queue.ClearBuffer();
//		DebugMsg("PACKET : ");
//		for (i=0; i<cnt; i++)
//			DebugMsg("(%d)%02X", i, (BYTE)*(byBuff + i));

//		DebugMsg("%02X", (char)(~checksum));
		return FALSE;
	}

	if (*(byBuff + 1) != (BYTE)FrameType)
	{
		DebugMsg("Wrong command type. Clear Buffer.");
		m_Queue.ClearBuffer();
//		DebugMsg("PACKET : ");
//		DebugMsg("(%d)%02X", 1, (BYTE)*(byBuff + 1));

//		DebugMsg("Request %02X", (BYTE)(FrameType));
		return FALSE;
	}

	return TRUE;
}

int CTcpSocket::DoGetSWInfo(char* chBuff, DWORD dwMaxlen)
{
	DWORD dwRecv;
	DWORD dwTime = SOCKET_WAITTIME;
	BOOL nRtn = FALSE;
	DWORD i;

	if (m_flagSocketState != SOCKET_CONNECTED)
		return FALSE;

	EnterCriticalSection(&m_Critical);
	if (!SendPacket(FRAME_GETSWINFO, NULL, 0))
	{
		LeaveCriticalSection(&m_Critical);
		return FALSE;
	}

	if (m_flagSocketState != SOCKET_CONNECTED)
	{
		LeaveCriticalSection(&m_Critical);
		return FALSE;
	}

	if (WaitForSingleObject(m_hWaitEvent, dwTime) == WAIT_OBJECT_0)
	{
		dwRecv = m_Queue.GetByte();
		do
		{
			if (m_Queue.GetBufferSize() >= (dwRecv - 1))
			{
				m_BuffRecv[0] = (BYTE)dwRecv;
				for (i=1; i<dwRecv; i++)
					m_BuffRecv[i] = m_Queue.GetByte();

				if (Checksum(FRAME_GETSWINFO, m_BuffRecv))
				{
					memcpy(chBuff, &(m_BuffRecv[2]), min(dwRecv - 2, dwMaxlen));
					nRtn = TRUE;
				}
				break;
			}
		}
		while (WaitForSingleObject(m_hWaitEvent, dwTime) == WAIT_OBJECT_0);
	}

	LeaveCriticalSection(&m_Critical);
	return nRtn;
}

BOOL CTcpSocket::Command(BYTE byCmd, LPVOID lpIN, DWORD dwINlen, LPVOID lpOUT, DWORD dwOUTlen, DWORD dwWaitTime)
{
	DWORD dwRecv, dwWait;
	BOOL bRtn = FALSE;
	DWORD i;

	if (m_flagSocketState != SOCKET_CONNECTED)
		return FALSE;

	dwRecv = dwOUTlen + PACKET_SIZE;

	EnterCriticalSection(&m_Critical);
	if (!SendPacket(byCmd, (BYTE*)lpIN, dwINlen))
	{
		LeaveCriticalSection(&m_Critical);

		DebugMsg("Socket Send Error");
		return FALSE;
	}

	if (m_flagSocketState != SOCKET_CONNECTED)
	{
		LeaveCriticalSection(&m_Critical);
		return FALSE;
	}

	dwWait = WaitForSingleObject(m_hWaitEvent, dwWaitTime);
	if (dwWait == WAIT_OBJECT_0)
	{
		do
		{
			if (m_Queue.GetBufferSize() >= dwRecv)
			{
				for (i=0; i<dwRecv; i++)
					m_BuffRecv[i] = m_Queue.GetByte();
				
				if (Checksum(byCmd, m_BuffRecv))
				{
					if (dwOUTlen != 0)
						memcpy(lpOUT, &(m_BuffRecv[2]), dwOUTlen);
					bRtn = TRUE;

					m_flagSocketState = SOCKET_CONNECTED;
				}
				break;
			}
		}
		while ((dwWait = WaitForSingleObject(m_hWaitEvent, dwWaitTime)) == WAIT_OBJECT_0);
	}
	
	if (dwWait == WAIT_TIMEOUT)
	{
		DebugMsg("Receive Timeout");
		m_flagSocketState = SOCKET_UNPLUGED;
	}
	LeaveCriticalSection(&m_Critical);
	
	return bRtn;
}

int	CTcpSocket::DoGetProgram(WORD wProgram, LPPARAM lpParam)
{
	return Command(FRAME_GETPROGRAM, &wProgram, sizeof(WORD), lpParam, sizeof(PARAM), SOCKET_WAITTIME);
}

int	CTcpSocket::DoSaveProgram(PARAM_EX ParamEx)
{
	return Command(FRAME_SAVEPROGRAM, &ParamEx, sizeof(PARAM_EX), NULL, 0, SOCKET_WAITTIME);
}

int	CTcpSocket::DoSaveProgram(WORD wProgram, PARAM Param)
{
	PARAM_EX paramex = {
		wProgram,
		Param.mode,
		Param.staticpressure,
		Param.dispensingtime,
		Param.full_ref,
		Param.empty_ref,
		Param.empty_vacuum,
		Param.fluid_alarm,
		Param.full_sbtime,
		Param.empty_sbtime,
		Param.exh_beforesb,
		Param.exh_aftersb,
		Param.vacuum_deadzone,
		
		Param.Vac_Ctrl_Time,
		Param.Vac_Set_Time,
		Param.Vac_Err_Time,
		Param.Exh_Err_Time,
		Param.Pressure_Div,
		Param.Time_Mul,
		Param.Err_Mask,

		Param.Fluid_Checklength,
		Param.Time_Aftercheck,
		Param.Time_Falling,
		Param.EndPressure,
		Param.VVTime_Full,
		Param.VVTime_Emtpy,

		Param.PressureGradient,

		Param.ChangePressure,
		Param.CtrlTime_To_ChangePressure,
		Param.CtrlTime_To_StaticPressure,
		Param.CtrlTime_At_ChangePressure,
		Param.valueEEE,

		Param.CtrlTime_At_StartPressure,
		Param.SB_Before_Disp,

		Param.valueHHH,
		Param.valueIII,
		Param.VacPressure,
		Param.SB_StartPressure,
		Param.LowVacPressure,
		Param.OpenDelayTime,
		Param.ChangePressure2,
		Param.CtrlTime_To_ChangePressure2,
		Param.CtrlTime_To_StaticPressure2,
		Param.CtrlTime_At_ChangePressure2,

		Param.ScrewSolVacPressure,
		Param.ScrewVacTime,
		Param.DrawType,

		Param.ScrewFirstVacPressure,
		Param.ScrewFirstVacTime,

		Param.DropBlock1PressPercent,
		Param.DropBlock2PressPercent,
		Param.DropBlock3PressPercent,
		Param.UseDropBlock,
		Param.RiseBlock1PressPercent,
		Param.RiseBlock2PressPercent,
		Param.RiseBlock3PressPercent,
		Param.UseRiseBlock,
		Param.StartBlock1PressPercent,
		Param.StartBlock2PressPercent,
		Param.StartBlock3PressPercent,

		Param.ChangePressure3,
		Param.CtrlTime_To_ChangePressure3,
		Param.CtrlTime_To_StaticPressure3,
		Param.CtrlTime_At_ChangePressure3,

		Param.ChangePressure4,
		Param.CtrlTime_To_ChangePressure4,
		Param.CtrlTime_To_StaticPressure4, 
		Param.CtrlTime_At_ChangePressure4,

		Param.ChangePressure5,
		Param.CtrlTime_To_ChangePressure5,
		Param.CtrlTime_To_StaticPressure5,
		Param.CtrlTime_At_ChangePressure5,

		Param.ChangePressure6,
		Param.CtrlTime_To_ChangePressure6,
		Param.CtrlTime_To_StaticPressure6, 
		Param.CtrlTime_At_ChangePressure6
	};

	return Command(FRAME_SAVEPROGRAM, &paramex, sizeof(PARAM_EX), NULL, 0, SOCKET_WAITTIME);
}

int	CTcpSocket::DoGetParameter(LPPARAM_EX lpParam)
{
	return Command(FRAME_GETPARAMETER, NULL, 0, lpParam, sizeof(PARAM_EX), SOCKET_WAITTIME);
}

int	CTcpSocket::DoSetParameter(PARAM Param)
{
	return Command(FRAME_SETPARAMETER, &Param, sizeof(PARAM), NULL, 0, SOCKET_WAITTIME);
}

int	CTcpSocket::DoSetZeroPressure()
{
	return Command(FRAME_SETZEROPRESSURE, NULL, 0, NULL, 0, SOCKET_WAITTIME);
}

int	CTcpSocket::DoStartSetVacuum()
{
	return Command(FRAME_STARTSETVACUUM, NULL, 0, NULL, 0, SOCKET_WAITTIME);
}

int	CTcpSocket::DoStopSetVacuum()
{
	return Command(FRAME_STOPSETVACUUM, NULL, 0, NULL, 0, SOCKET_WAITTIME);
}

int	CTcpSocket::DoSampling()
{
	return Command(FRAME_SAMPLING, NULL, 0, NULL, 0, SOCKET_WAITTIME);
}

int	CTcpSocket::DoStartDispensing()
{
	return Command(FRAME_DISPENSINGSTART, NULL, 0, NULL, 0, SOCKET_WAITTIME);
}

int	CTcpSocket::DoStopDispensing()
{
	return Command(FRAME_DISPENSINGSTOP, NULL, 0, NULL, 0, SOCKET_WAITTIME);
}

int	CTcpSocket::DoResetDispenserCounter()
{
	return Command(FRAME_RESETCOUNTER, NULL, 0, NULL, 0, SOCKET_WAITTIME);
}

int	CTcpSocket::DoTest()
{
	return Command(FRAME_TEST, NULL, 0, NULL, 0, SOCKET_WAITTIME);
}

int CTcpSocket::DoGetCurrentState(LPCURRSTATE lpState)
{
	return Command(FRAME_CURRENTSTATE, NULL, 0, lpState, sizeof(CURRSTATE), SOCKET_WAITTIME);
}

int	CTcpSocket::DoGetSysParameter(BYTE byArray[128])
{
	return Command(FRAME_GETSYSPARAMETER, NULL, 0, byArray, 128, SOCKET_WAITTIME);
}

int	CTcpSocket::DoSetSysParameter(BYTE byArray[128])
{
	return Command(FRAME_SETSYSPARAMETER, byArray, 128, NULL, 0, SOCKET_WAITTIME * 2);
}

int	CTcpSocket::DoResetError(WORD wErrorMask)
{
	return Command(FRAME_RESETERRORS, &wErrorMask, sizeof(wErrorMask), NULL, 0, SOCKET_WAITTIME);
}

int	CTcpSocket::GetCurrentState(LPCURRSTATE lpState)
{
	EnterCriticalSection(&m_Critical);

	//memcpy(lpState, &m_CurrStates, sizeof(CURRSTATE));
	lpState->state = m_CurrStates.state;
	lpState->error = m_CurrStates.error;
	lpState->pressure = m_CurrStates.pressure;
	lpState->fluidvalue = m_CurrStates.fluidvalue;
	lpState->dispcount = m_CurrStates.dispcount;
	lpState->a_reg_value =m_CurrStates.a_reg_value;
	lpState->presscont_count = m_CurrStates.presscont_count;
	
	LeaveCriticalSection(&m_Critical);

	return (m_flagSocketState == SOCKET_CONNECTED);
}

int CTcpSocket::DoSetCornerControl(CORNER_PARAM CornerParam)
{
	return Command(FRAME_CORNERMETHOD, &CornerParam, sizeof(CORNER_PARAM), NULL, 0, SOCKET_WAITTIME);
}

int CTcpSocket::DoSetCornerProfile(CORNER_PROFILE CornerProfile, BYTE iCornerNo)
{
	return Command(FRAME_CORNERPROFILE1+iCornerNo, &CornerProfile, sizeof(CORNER_PROFILE), NULL, 0, SOCKET_WAITTIME);
}

int CTcpSocket::DoSetDispEnable(BYTE bEnable)
{
	return Command(FRAME_DISPENABLE, &bEnable, sizeof(BYTE), NULL, 0, SOCKET_WAITTIME);
}

int	CTcpSocket::DoGetTemperature(double* dTemperature)
{
	const double CALC_D1 = -40.00;
	const double CALC_D2 = 0.01;
	
	BYTE byData = SENSER_MESURETEMPER;
	BYTE byRecv[3];
	WORD wRecv;
	double dTemp;
	
	int nRtn;
	
	nRtn = Command(FRAME_SENSERCOMMAND2, &byData, 1, byRecv, 3, SOCKET_WAITTIME);
	if (nRtn != FALSE)
	{
		wRecv = byRecv[0];
		wRecv <<= 8;
		wRecv |= byRecv[1];
		
		dTemp = wRecv;
		*dTemperature = CALC_D1 + CALC_D2 * dTemp;
	}
	
	return nRtn;
}

int	CTcpSocket::DoGetHumidity(double dCurrTemp, double* dHumidity)
{
	const double CALC_C1 = -4;
	const double CALC_C2 = 0.0405;
	const double CALC_C3 = -0.0000028;
	
	BYTE byData = SENSER_MESUREHUMID;
	BYTE byRecv[3];
	WORD wRecv;
	double dValue, dHumi;
	
	int nRtn;
	
	nRtn = Command(FRAME_SENSERCOMMAND2, &byData, 1, byRecv, 3, SOCKET_WAITTIME);
	if (nRtn != FALSE)
	{
		wRecv = byRecv[0];
		wRecv <<= 8;
		wRecv |= byRecv[1];
		dValue = wRecv;
		
		dHumi = (dCurrTemp - 25.0) * (0.01 + 0.00008 * dValue)
			+ (CALC_C1 + CALC_C2 * dValue + CALC_C3 * dValue * dValue);
		
		*dHumidity = dHumi;
	}
	
	return nRtn;
}
