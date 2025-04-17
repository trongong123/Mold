// TcpSocket.h: interface for the CTcpSocket class.
//
//////////////////////////////////////////////////////////////////////
	
#if !defined(AFX_TCPSOCKET_H__D24B911F_6B28_4E54_9E3B_364980BFAE34__INCLUDED_)
#define AFX_TCPSOCKET_H__D24B911F_6B28_4E54_9E3B_364980BFAE34__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")

#include "Buffer.h"
#include "TCP_DEFINE.h"

class CTcpSocket  
{
public:
	CTcpSocket();
	virtual ~CTcpSocket();

// Attributes
protected:
	SOCKET		m_socket;
	SOCKADDR_IN	m_server;
	
	char		m_chIpAddr[18];

	BYTE		m_iBdID;

	WORD		m_wCurrProgram;
	DWORD		m_flagSocketState;

	CBuffer		m_Queue;

	BYTE		m_BuffSend[256];
	BYTE		m_BuffRecv[256];

	HANDLE		m_hThreadRecv;
	DWORD		m_dwThreadRecvID;
	BOOL		m_flagRecvExit;
	WSAEVENT	m_hRecvEvent;
	HANDLE		m_hWaitEvent;

	HANDLE		m_hCloseEvent;

	CURRSTATE	m_CurrStates;
	HANDLE		m_hThreadState;
	DWORD		m_dwThreadStateID;
	//BOOL		m_flagStateExit;
	HANDLE		m_hStateExist;

	CRITICAL_SECTION	m_Critical;

	int			m_nLastErr;
public:

// Operations
protected:
	void	DebugMsg(LPCTSTR lpMsg, ... );

	static DWORD threadRecv(LPVOID lpVoid);
	void	funcRecv();
	void	CloseRecvThread();

	static DWORD threadState(LPVOID lpVoid);
	void	funcState();
	void	CloseStateThread();

	BOOL	Command(BYTE byCmd, LPVOID lpIN, DWORD dwINlen, LPVOID lpOUT, DWORD dwOUTlen, DWORD dwWaitTime);

	BOOL	SendPacket(BYTE FrameType, LPBYTE lpData, DWORD dwLen);
	BOOL	Select(BOOL flagRead, long nsec, long nusec);

	BOOL	Checksum(char FrameType, LPVOID lpPacket);

public:
// About Connection.
	BOOL	Connect(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4, WORD wPort, BYTE iBdID);
	BOOL	Connect(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4, WORD wPort);	
	BOOL	Connect(LPCTSTR lpIPAddr, WORD wPort, BYTE iBdID);
	BOOL	Connect(LPCTSTR lpIPAddr, WORD wPort);
	BOOL	Connect(struct in_addr addr, WORD wPort, BYTE iBdID);
	BOOL	Connect(struct in_addr addr, WORD wPort);
	
	BOOL	Reconnect();
	BOOL	Recommunicate();

	void	Close();

	u_long	GetIPAddress();
	BYTE	GetIPAddress(int index);

	void	SetBdID(BYTE iBdID)	{m_iBdID = iBdID;}
	BYTE	GetBdID()			{return m_iBdID;}

	DWORD	GetSocketState()	{return m_flagSocketState;}
	LPCTSTR GetSocketStateString();

// Commands
	int		DoGetSWInfo(char* chBuff, DWORD dwMaxlen);

	int		DoGetProgram(WORD wProgram, LPPARAM lpParam);
	int		DoSaveProgram(PARAM_EX ParamEx);
	int		DoSaveProgram(WORD wProgram, PARAM Param);

	int		DoGetParameter(LPPARAM_EX lpParam);
	int		DoSetParameter(PARAM Param);

	int		DoSetZeroPressure();
	
	int		DoStartSetVacuum();
	int		DoStopSetVacuum();
	
	int		DoSampling();

	int		DoStartDispensing();
	int		DoStopDispensing();
	
	int		DoResetDispenserCounter();
	int		DoTest();
	
	int		DoGetCurrentState(LPCURRSTATE lpState);
	int		GetCurrentState(LPCURRSTATE lpState);

	int		DoGetSysParameter(BYTE byArray[128]);
	int		DoSetSysParameter(BYTE byArray[128]);

	int		DoResetError(WORD wErrorMask);

	int		DoSetCornerControl(CORNER_PARAM CornerParam);
	int		DoSetCornerProfile(CORNER_PROFILE CornerProfile, BYTE iCornerNo);

	int		DoSetDispEnable(BYTE bEnable);

	int		DoGetTemperature(double* dTemperature);
	int		DoGetHumidity(double dCurrTemperature, double* dHumidity);
};

#endif // !defined(AFX_TCPSOCKET_H__D24B911F_6B28_4E54_9E3B_364980BFAE34__INCLUDED_)
