// Interface.cpp: implementation of the CInterface class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Interface.h"

#include "COMDispenser_i.c"
//#include <winerror.h>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CInterface::CInterface()
{
	HRESULT	hr;

	hr = ::CoInitialize(NULL);
	if (FAILED(hr))
	{
		ShowErrorMsg("Constructor", hr);
		return;
	}

	m_pIManager = NULL;
	
	hr = ::CoCreateInstance(CLSID_TcpManager, NULL, CLSCTX_LOCAL_SERVER, IID_ITcpManager, (void**)&m_pIManager);
	if (FAILED(hr))
	{
		ShowErrorMsg("Constructor", hr);
		m_pIManager = NULL;
		CoUninitialize();
		return;
	}

	hr = m_pIManager->QueryInterface(IID_ITcpManager, (void**)&m_pIManager);
	if (FAILED(hr))
	{
		ShowErrorMsg("Constructor", hr);
		m_pIManager = NULL;
		CoUninitialize();
		return;
	}
}

CInterface::~CInterface()
{
	if (m_pIManager != NULL)
	{
		m_pIManager->Release();
		CoUninitialize();
	}
}

void CInterface::ShowErrorMsg(LPCTSTR lpTitle, DWORD dwErrCode)
{
	LPVOID lpBuff = NULL;
	CString sMsg;
	DWORD dwRtn;
	
	dwRtn = FormatMessage(
		FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
		NULL,
		dwErrCode,
		MAKELANGID(LANG_KOREAN, SUBLANG_DEFAULT),
		(LPTSTR)&lpBuff,
		0,
		NULL
		);
	
	if (dwRtn > 0)
	{
		sMsg.Format("%s%s", lpTitle, lpBuff);
		MessageBox(NULL, sMsg, "Error Message", MB_OK|MB_ICONEXCLAMATION);
		LocalFree(lpBuff);
	}
	else
	{
		sMsg.Format("Unknown error message.\nError Code : 0x%08X", dwErrCode);
		MessageBox(NULL, sMsg, "Error Message", MB_OK|MB_ICONEXCLAMATION);
	}
}

void CInterface::TraceErrorMsg(LPCTSTR lpTitle, DWORD dwErrCode)
{
#ifdef _DEBUG

	LPVOID lpBuff = NULL;
	DWORD dwRtn;
	
	dwRtn = FormatMessage(
		FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
		NULL,
		dwErrCode,
		MAKELANGID(LANG_KOREAN, SUBLANG_DEFAULT),
		(LPTSTR)&lpBuff,
		0,
		NULL
		);
	
	if (dwRtn > 0)
	{
		TRACE("ErrMsg : %s%s", lpTitle, lpBuff);
		LocalFree(lpBuff);
	}
	else
	{
		TRACE("Unknown error message.\nError Code : 0x%08X", dwErrCode);
	}

#endif
}

BOOL CInterface::Ping(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4)
{
	HRESULT hr;
	BOOL bCheck;

	hr = m_pIManager->Ping(sb1, sb2, sb3, sb4, &bCheck);
	if (FAILED(hr))
		TraceErrorMsg("Ping", hr);

	return ((hr == S_OK) && bCheck);
}

BOOL CInterface::MakeNewSocket(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4, WORD wPort, BYTE iBDID)
{
	HRESULT hr;

	hr = m_pIManager->MakeNewSocket(sb1, sb2, sb3, sb4, wPort, iBDID);
	if (FAILED(hr))
		TraceErrorMsg("MakeNewSocket", hr);

	return (hr == S_OK);
}

void CInterface::RemoveAllSocket()
{
	HRESULT hr;

	hr = m_pIManager->RemoveAllSocket();
	if (FAILED(hr))
		TraceErrorMsg("RemoveAllSocket", hr);
}

void CInterface::RemoveBrokenSocket()
{
	HRESULT hr;

	hr = m_pIManager->RemoveBrokenSocket();
	if (FAILED(hr))
		TraceErrorMsg("RemoveBrokenSocket", hr);
}

int CInterface::GetSocketCount()
{
	int nCnt;

	HRESULT hr = m_pIManager->GetSocketCount(&nCnt);
	if (FAILED(hr))
		TraceErrorMsg("GetSocketCount", hr);

	return nCnt;
}

BOOL CInterface::GetBdIDList(BYTE* pBdList, int* nBdCount)
{
	HRESULT hr;
	BYTE iBdID;
	int nCnt, i;

	hr = m_pIManager->GetSocketCount(&nCnt);
	if (FAILED(hr))
	{
		*nBdCount = 0;
		TraceErrorMsg("GetBdIDList", hr);
		return FALSE;
	}

	*nBdCount = nCnt;

	if (m_pIManager->GetFirstBdID(&iBdID) == S_OK)
	{
		*pBdList = iBdID;
		for (i=1; i<nCnt; i++)
		{
			m_pIManager->GetNextBdID(iBdID, &iBdID);
			*(pBdList + i) = iBdID;
		}
	}

	return TRUE;
}

BOOL CInterface::IsSocketExist(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4)
{
	HRESULT hr;
	BOOL bExist;

	hr = m_pIManager->IsSocketExist(sb1, sb2, sb3, sb4, &bExist);
	if (FAILED(hr))
		TraceErrorMsg("IsSocketExist", hr);

	return bExist;
}

BOOL CInterface::IsBdIDExist(BYTE iBdID)
{
	HRESULT hr;
	BOOL bExist;

	hr = m_pIManager->IsBdIDExist(iBdID, &bExist);
	if (FAILED(hr))
		TraceErrorMsg("IsBdIDExist", hr);

	return bExist;
}

BYTE CInterface::GetFirstBdID()
{
	HRESULT hr;
	BYTE iBdID = 0;

	hr = m_pIManager->GetFirstBdID(&iBdID);
	if (FAILED(hr))
		TraceErrorMsg("GetFirstBdID", hr);

	return iBdID;
}

BYTE CInterface::GetLastBdID()
{
	HRESULT hr;
	BYTE iBdID = 0;

	hr = m_pIManager->GetLastBdID(&iBdID);
	if (FAILED(hr))
		TraceErrorMsg("GetLastBdID", hr);

	return iBdID;
}

BYTE CInterface::GetPrevBdID(BYTE iBdID)
{
	HRESULT hr;
	BYTE iPrev = iBdID;

	hr = m_pIManager->GetPrevBdID(iBdID, &iPrev);
	if (FAILED(hr))
		TraceErrorMsg("GetPrevBdID", hr);

	return iPrev;
}

BYTE CInterface::GetNextBdID(BYTE iBdID)
{
	HRESULT hr;
	BYTE iNext = iBdID;

	hr = m_pIManager->GetNextBdID(iBdID, &iNext);
	if (FAILED(hr))
		TraceErrorMsg("GetNextBdID", hr);

	return iNext;
}

void CInterface::Reconnect(BYTE iBdID)
{
	HRESULT hr;

	hr = m_pIManager->Reconnect(iBdID);
	if (FAILED(hr))
		TraceErrorMsg("Reconnect", hr);
}

void CInterface::Recommunicate(BYTE iBdID)
{
	HRESULT hr;

	hr = m_pIManager->Recommunicate(iBdID);
	if (FAILED(hr))
		TraceErrorMsg("Recommunicate", hr);
}

BYTE CInterface::GetIPAddress(BYTE iBdID, int index)
{
	HRESULT hr;
	BYTE sb = 0;

	hr = m_pIManager->GetIPAddress(iBdID, index, &sb);
	if (FAILED(hr))
		TraceErrorMsg("GetIPAddress", hr);

	return sb;
}

int CInterface::GetIPAddress(BYTE iBdID, LPTSTR lpBuff)
{
	HRESULT hr;
	BOOL bExist;
	BYTE sb[4];

	hr = m_pIManager->IsBdIDExist(iBdID, &bExist);
	if (FAILED(hr))
	{
		TraceErrorMsg("GetIPAddress", hr);
		return FALSE;
	}

	if (!bExist)
		return FALSE;

	m_pIManager->GetIPAddress(iBdID, 0, &(sb[0]));
	m_pIManager->GetIPAddress(iBdID, 1, &(sb[1]));
	m_pIManager->GetIPAddress(iBdID, 2, &(sb[2]));
	m_pIManager->GetIPAddress(iBdID, 3, &(sb[3]));
	sprintf(lpBuff, "%d.%d.%d.%d", sb[0], sb[1], sb[2], sb[3]); 

	return TRUE;
}

DWORD CInterface::GetSocketState(BYTE iBdID)
{
	HRESULT hr;
	DWORD dwState = 0;

	hr = m_pIManager->GetSocketState(iBdID, &dwState);
	if (FAILED(hr))
		TraceErrorMsg("GetSocketState", hr);

	return dwState;
}

LPCTSTR CInterface::GetSocketStateMsg(BYTE iBdID)
{
	HRESULT hr;
	DWORD dwState;

	hr = m_pIManager->GetSocketState(iBdID, &dwState);
	if (FAILED(hr))
	{
		TraceErrorMsg("GetSocketStateMsg", hr);
		return _T("");
	}

	switch (dwState)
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

int CInterface::DoGetSWInfo(BYTE iBdID, DWORD dwBuffLen, char* chBuff)
{
	VARIANT var;
	SAFEARRAYBOUND bound = {dwBuffLen, 0};
	HRESULT hr;
	void* pSrc;
	
	var.vt = (VT_ARRAY|VT_UI1);
	var.parray = SafeArrayCreate(VT_UI1, 1, &bound);

	hr = m_pIManager->DoGetSWInfo(iBdID, dwBuffLen, &var);
	if (FAILED(hr))
	{
		TraceErrorMsg("DoGetSWInfo", hr);
	}
	else
	{
		SafeArrayAccessData(var.parray, (LPVOID*)&pSrc);
		strcpy(chBuff, (LPCTSTR)pSrc);
		SafeArrayUnaccessData(var.parray);
	}
	SafeArrayDestroy(var.parray);

	return (hr == S_OK);
}

int CInterface::DoGetProgram(BYTE iBdID, WORD wProgram, LPPARAM lpParam)
{
	HRESULT hr;
	VARIANT var;
	SAFEARRAYBOUND bound = {sizeof(PARAM), 0};

	void* pSrc;

	if (wProgram >= 1000)
		return FALSE;
	
	var.vt = (VT_ARRAY|VT_UI1);
	var.parray = SafeArrayCreate(VT_UI1, 1, &bound);

	hr = m_pIManager->DoGetProgram(iBdID, wProgram, &var);
	if (FAILED(hr))
	{
		TraceErrorMsg("DoGetProgram", hr);
	}
	else
	{
		SafeArrayAccessData(var.parray, &pSrc);
		memcpy((LPVOID)lpParam, pSrc, sizeof(PARAM));
		SafeArrayUnaccessData(var.parray);
	}
	SafeArrayDestroy(var.parray);

	return (hr == S_OK);
}

int CInterface::DoSaveProgram(BYTE iBdID, PARAM_EX Param)
{
	HRESULT hr;
	VARIANT var;
	SAFEARRAYBOUND bound = {sizeof(PARAM), 0};

	void* pSrc;

	if (Param.program_no >= 1000)
		return FALSE;
	
	var.vt = (VT_ARRAY|VT_UI1);
	var.parray = SafeArrayCreate(VT_UI1, 1, &bound);

	SafeArrayAccessData(var.parray, &pSrc);
	memcpy(pSrc, &(Param.param), sizeof(PARAM));
	SafeArrayUnaccessData(var.parray);

	hr = m_pIManager->DoSaveProgram(iBdID, Param.program_no, var);
	if (FAILED(hr))
		TraceErrorMsg("DoSaveProgram", hr);

	SafeArrayDestroy(var.parray);

	return (hr == S_OK);
}

int CInterface::DoSaveProgram(BYTE iBdID, WORD wProgram, PARAM Param)
{
	HRESULT hr;
	VARIANT var;
	SAFEARRAYBOUND bound = {sizeof(PARAM), 0};

	void* pSrc;

	if (wProgram >= 1000)
		return FALSE;
	
	var.vt = (VT_ARRAY|VT_UI1);
	var.parray = SafeArrayCreate(VT_UI1, 1, &bound);

	SafeArrayAccessData(var.parray, &pSrc);
	memcpy(pSrc, &(Param), sizeof(PARAM));
	SafeArrayUnaccessData(var.parray);

	hr = m_pIManager->DoSaveProgram(iBdID, wProgram, var);
	if (FAILED(hr))
		TraceErrorMsg("DoSaveProgram", hr);

	SafeArrayDestroy(var.parray);

	return (hr == S_OK);
}

int CInterface::DoGetParameter(BYTE iBdID, LPPARAM_EX lpParam)
{
	HRESULT hr;
	VARIANT var;
	SAFEARRAYBOUND bound = {sizeof(PARAM_EX), 0};

	void* pSrc;
	
	var.vt = (VT_ARRAY|VT_UI1);
	var.parray = SafeArrayCreate(VT_UI1, 1, &bound);

	hr = m_pIManager->DoGetParameter(iBdID, &var);
	if (FAILED(hr))
	{
		TraceErrorMsg("DoGetParameter", hr);
	}
	else
	{
		SafeArrayAccessData(var.parray, &pSrc);
		memcpy((LPVOID)lpParam, pSrc, sizeof(PARAM_EX));
		SafeArrayUnaccessData(var.parray);
	}
	SafeArrayDestroy(var.parray);

	return (hr == S_OK);
}

int CInterface::DoSetParameter(BYTE iBdID, PARAM Param)
{
	HRESULT hr;
	VARIANT var;
	SAFEARRAYBOUND bound = {sizeof(PARAM), 0};

	void* pSrc;
	
	var.vt = (VT_ARRAY|VT_UI1);
	var.parray = SafeArrayCreate(VT_UI1, 1, &bound);

	SafeArrayAccessData(var.parray, &pSrc);
	memcpy(pSrc, &(Param), sizeof(PARAM));
	SafeArrayUnaccessData(var.parray);

	hr = m_pIManager->DoSetParameter(iBdID, var);
	if (FAILED(hr))
		TraceErrorMsg("DoSetParameter", hr);

	SafeArrayDestroy(var.parray);

	return (hr == S_OK);
}

int CInterface::DoSetZeroPressure(BYTE iBdID)
{
	HRESULT hr;

	hr = m_pIManager->DoSetZeroPressure(iBdID);
	if (FAILED(hr))
		TraceErrorMsg("DoSetZeroPressure", hr);

	return (hr == S_OK);
}

int CInterface::DoStartSetVacuum(BYTE iBdID)
{
	HRESULT hr;

	hr = m_pIManager->DoStartSetVacuum(iBdID);
	if (FAILED(hr))
		TraceErrorMsg("DoStartSetVacuum", hr);

	return (hr == S_OK);
}

int CInterface::DoStopSetVacuum(BYTE iBdID)
{
	HRESULT hr;

	hr = m_pIManager->DoStopSetVacuum(iBdID);
	if (FAILED(hr))
		TraceErrorMsg("DoStopSetVacuum", hr);

	return (hr == S_OK);
}

int CInterface::DoSampling(BYTE iBdID)
{
	HRESULT hr;

	hr = m_pIManager->DoSampling(iBdID);
	if (FAILED(hr))
		TraceErrorMsg("DoSampling", hr);

	return (hr == S_OK);
}

int CInterface::DoStartDispensing(BYTE iBdID)
{
	HRESULT hr;

	hr = m_pIManager->DoStartDispensing(iBdID);
	if (FAILED(hr))
		TraceErrorMsg("DoStartDispensing", hr);

	return (hr == S_OK);
}

int CInterface::DoStopDispensing(BYTE iBdID)
{
	HRESULT hr;

	hr = m_pIManager->DoStopDispensing(iBdID);
	if (FAILED(hr))
		TraceErrorMsg("DoStopDispensing", hr);

	return (hr == S_OK);
}

int CInterface::DoResetDispenserCounter(BYTE iBdID)
{
	HRESULT hr;

	hr = m_pIManager->DoResetDispenserCounter(iBdID);
	if (FAILED(hr))
		TraceErrorMsg("DoResetDispensingCount", hr);

	return (hr == S_OK);
}

int CInterface::DoTest(BYTE iBdID)
{
	HRESULT hr;

	hr = m_pIManager->DoTest(iBdID);
	if (FAILED(hr))
		TraceErrorMsg("DoTest", hr);

	return (hr == S_OK);
}

int CInterface::DoGetCurrentState(BYTE iBdID, LPCURRSTATE lpState)
{
	HRESULT hr;

	hr = m_pIManager->DoGetCurrentState(
						iBdID,
						&(lpState->state),
						&(lpState->error),
						&(lpState->pressure),
						&(lpState->fluidvalue),
						&(lpState->dispcount),
						&(lpState->a_reg_value),
						&(lpState->v_reg_value),
						&(lpState->presscont_count)
						);
	if (FAILED(hr))
		TraceErrorMsg("DoGetCurrentState", hr);

	return (hr == S_OK);
}

int CInterface::GetCurrentState(BYTE iBdID, LPCURRSTATE lpState)
{
	HRESULT hr;

	hr = m_pIManager->GetCurrentState(
						iBdID,
						&(lpState->state),
						&(lpState->error),
						&(lpState->pressure),
						&(lpState->fluidvalue),
						&(lpState->dispcount)						
						);
	if (FAILED(hr))
		TraceErrorMsg("GetCurrentState", hr);

	return (hr == S_OK);
}

int CInterface::DoGetSysParameter(BYTE iBdID, BYTE byArray[])
{
	HRESULT hr;
	VARIANT var;
	SAFEARRAYBOUND bound = {128, 0};

	void* pSrc;
	
	var.vt = (VT_ARRAY|VT_UI1);
	var.parray = SafeArrayCreate(VT_UI1, 1, &bound);

	hr = m_pIManager->DoGetSysParameter(iBdID, &var);
	if (FAILED(hr))
	{
		TraceErrorMsg("DoGetSysParameter", hr);
	}
	else
	{
		SafeArrayAccessData(var.parray, &pSrc);
		memcpy((LPVOID)byArray, pSrc, 128);
		SafeArrayUnaccessData(var.parray);
	}
	SafeArrayDestroy(var.parray);

	return (hr == S_OK);
}

int CInterface::DoSetSysParameter(BYTE iBdID, BYTE byArray[])
{
	HRESULT hr;
	VARIANT var;
	SAFEARRAYBOUND bound = {128, 0};

	void* pSrc;
	
	var.vt = (VT_ARRAY|VT_UI1);
	var.parray = SafeArrayCreate(VT_UI1, 1, &bound);
	SafeArrayAccessData(var.parray, &pSrc);

	memcpy(pSrc, byArray, 128);
	
	SafeArrayUnaccessData(var.parray);

	hr = m_pIManager->DoSetSysParameter(iBdID, var);
	if (FAILED(hr))
		TraceErrorMsg("DoSetSysParameter", hr);

	SafeArrayDestroy(var.parray);

	return (hr == S_OK);
}

int CInterface::DoResetError(BYTE iBdID, WORD wErrorMask)
{
	HRESULT hr;

	hr = m_pIManager->DoResetError(iBdID, wErrorMask);
	if (FAILED(hr))
		TraceErrorMsg("DoResetError", hr);

	return (hr == S_OK);
}

int CInterface::DoSetCornerControl(BYTE iBdID, CORNER_PARAM CornerParam)
{
	HRESULT hr;

	VARIANT var;
	SAFEARRAYBOUND bound = {sizeof(CORNER_PARAM), 0};

	void* pSrc;

	var.vt = (VT_ARRAY|VT_UI1);
	var.parray = SafeArrayCreate(VT_UI1, 1, &bound);

	SafeArrayAccessData(var.parray, &pSrc);
	memcpy(pSrc, &(CornerParam), sizeof(CORNER_PARAM));
	SafeArrayUnaccessData(var.parray);

	hr = m_pIManager->SetCornerControl(iBdID, var);
	if (FAILED(hr))
		TraceErrorMsg("DoSetCornerControl", hr);

	SafeArrayDestroy(var.parray);

	return (hr == S_OK);
}

int CInterface::DoSetCornerProfile(BYTE iBdID, CORNER_PROFILE CornerProfile, BYTE iCornerNo)
{
	HRESULT hr;

	VARIANT var;
	SAFEARRAYBOUND bound = {sizeof(CORNER_PROFILE), 0};

	void* pSrc;

	var.vt = (VT_ARRAY|VT_UI1);
	var.parray = SafeArrayCreate(VT_UI1, 1, &bound);

	SafeArrayAccessData(var.parray, &pSrc);
	memcpy(pSrc, &(CornerProfile), sizeof(CORNER_PROFILE));
	SafeArrayUnaccessData(var.parray);

	hr = m_pIManager->SetCornerProfile(iBdID, iCornerNo, var);
	if (FAILED(hr))
		TraceErrorMsg("DoSetCornerProfile", hr);

	SafeArrayDestroy(var.parray);

	return (hr == S_OK);
}