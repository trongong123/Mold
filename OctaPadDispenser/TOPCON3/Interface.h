// Interface.h: interface for the CInterface class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_INTERFACE_H__37564BD6_C559_4ACB_A232_D4FCDBA6DDC8__INCLUDED_)
#define AFX_INTERFACE_H__37564BD6_C559_4ACB_A232_D4FCDBA6DDC8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "TCP_DEFINE.h"
#include "COMDispenser.h"

class CInterface  
{
public:
	CInterface();
	virtual ~CInterface();

private:
	ITcpManager*	m_pIManager;

	void	ShowErrorMsg(LPCTSTR lpTitle, DWORD dwErrCode);
	void	TraceErrorMsg(LPCTSTR lpTitle, DWORD dwErrCode);

public:
	BOOL	Ping(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4);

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
};

#endif // !defined(AFX_INTERFACE_H__37564BD6_C559_4ACB_A232_D4FCDBA6DDC8__INCLUDED_)
