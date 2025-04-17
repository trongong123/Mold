// TcpManager.h: interface for the CTcpManager class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TCPMANAGER_H__7F0431AF_683F_45BC_A061_90782B7F1277__INCLUDED_)
#define AFX_TCPMANAGER_H__7F0431AF_683F_45BC_A061_90782B7F1277__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "TcpSocket.h"

class CTcpManager  
{
public:
	CTcpManager();
	virtual ~CTcpManager();

	static	CTcpManager* GetInstance(); // 130613 Ãß°¡..

// Inner Operations
public:
	void	TCP_Start();
	void	TCP_Stop();

protected:
	CTcpSocket*		GetSocket(BYTE iBdID);

public:
	static BOOL	Ping(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4);
	static BOOL	Ping(LPCTSTR lpIPAddr);

	BOOL	MakeNewSocket(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4, WORD wPort, BYTE iBDID);

	void	RemoveAllSocket();
	void	RemoveBrokenSocket();

	int		GetSocketCount();
	BOOL	GetBdIDList(BYTE* pBdList, int* nBdCount);

	BOOL	IsSocketExist(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4);
	BOOL	IsBdIDExist(BYTE iBdID);

	BYTE	GetFirstBdID();
	BYTE	GetLastBdID();
	BYTE	GetPrevBdID(BYTE iBdID);
	BYTE	GetNextBdID(BYTE iBdID);

	void	Reconnect(BYTE iBdID);
	void	Recommunicate(BYTE iBdID);

	BYTE	GetIPAddress(BYTE iBdID, int index);
	int		GetIPAddress(BYTE iBdID, LPTSTR lpBuff);

	DWORD	GetSocketState(BYTE iBdID);
	LPCTSTR	GetSocketStateMsg(BYTE iBdID);

	int		DoGetSWInfo(BYTE iBdID, DWORD dwBuffLen, char* chBuff);
	
	int		DoGetProgram(BYTE iBdID, WORD wProgram, LPPARAM lpParam);
	int		DoSaveProgram(BYTE iBdID, PARAM_EX Param);
	int		DoSaveProgram(BYTE iBdID, WORD wProgram, PARAM Param);

	int		DoGetParameter(BYTE iBdID, LPPARAM_EX lpParam);
	int		DoSetParameter(BYTE iBdID, PARAM Param);

	int		DoSetZeroPressure(BYTE iBdID);
	
	int		DoStartSetVacuum(BYTE iBdID);
	int		DoStopSetVacuum(BYTE iBdID);
	
	int		DoSampling(BYTE iBdID);

	int		DoStartDispensing(BYTE iBdID);
	int		DoStopDispensing(BYTE iBdID);
	
	int		DoResetDispenserCounter(BYTE iBdID);
	int		DoTest(BYTE iBdID);
	
	int		DoGetCurrentState(BYTE iBdID, LPCURRSTATE lpState);
	int		GetCurrentState(BYTE iBdID, LPCURRSTATE lpState);

	int		DoGetSysParameter(BYTE iBdID, BYTE byArray[]);
	int		DoSetSysParameter(BYTE iBdID, BYTE byArray[]);

	int		DoResetError(BYTE iBdID, WORD wErrorMask);

	int		DoSetCornerControl(BYTE iBdID, CORNER_PARAM CornerParam);
	int		DoSetCornerProfile(BYTE iBdID, CORNER_PROFILE CornerProfile, BYTE iCornerNo);

	int		DoSetDispEnable(BYTE iBdID, BYTE bEnable);

	// Temp, Humi
	BOOL	MakeNewSocket(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4, WORD wPort);
	BOOL	MakeNewSocket(LPCTSTR lpIPAddr, WORD wPort);
	
	CTcpSocket*	GetSocketbyIndex(int index);
	CTcpSocket*	GetSocketbyIP(BYTE bIP);
	
// 	CTcpSocket*	GetPrevSocket(BYTE bIP, BOOL bConnectOnly);
// 	CTcpSocket*	GetNextSocket(BYTE bIP, BOOL bConnectOnly);
// 	
// 	BOOL	IsExistPrevBd(BYTE bIP, BOOL bConnectOnly);
// 	BOOL	IsExistNextBd(BYTE bIP, BOOL bConnectOnly);
};

#endif // !defined(AFX_TCPMANAGER_H__7F0431AF_683F_45BC_A061_90782B7F1277__INCLUDED_)
