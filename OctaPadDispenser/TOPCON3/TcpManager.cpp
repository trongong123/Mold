// TcpManager.cpp: implementation of the CTcpManager class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "TcpManager.h"
/*
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif
*/
#include <vector>
typedef std::vector<CTcpSocket*> SOCKET_LIST;

static SOCKET_LIST	m_lstSocket;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CTcpManager::CTcpManager()
{
}

CTcpManager::~CTcpManager()
{
}

void CTcpManager::TCP_Start()
{
	CTcpSocket*	pSocket;

	WORD	wVersion = MAKEWORD(2, 2);
	WSADATA wsaData;
	int i;

	WSAStartup(wVersion, &wsaData);

	if (m_lstSocket.size() > 0)
	{
		for (i=0; i<m_lstSocket.size(); i++)
		{
			pSocket = m_lstSocket.back();
			m_lstSocket.pop_back();

			pSocket->Close();
			delete pSocket;
		}

		m_lstSocket.clear();
	}
}

void CTcpManager::TCP_Stop()
{
	RemoveAllSocket();
	WSACleanup();
}

CTcpManager* CTcpManager::GetInstance()
{
	static CTcpManager _OneInstance;
	return &_OneInstance;
}

CTcpSocket* CTcpManager::GetSocket(BYTE iBdID)
{
	SOCKET_LIST::iterator iter;
	
	for (iter = m_lstSocket.begin(); iter != m_lstSocket.end(); iter++)
	{
		if ((*iter)->GetBdID() == iBdID)
			return *iter;
	}
	
	return NULL;
}

BOOL CTcpManager::Ping(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4)
{
	SOCKET hsocket;
	sockaddr_in ip;
	PINGPACKET pingpacket;
	
	IPHEADER *pipheader;
	ICMPHEADER *picmp;
	
	WORD wCurrID;
	int nPacketLen;
	UINT nTimeout = 50;
	
	WORD wChecksum, *ptr;
	int i, nRtn;
	
	// 먼저 List에서 검색해서.. 있으면.. State에 따라 리턴을 한다..
	
	hsocket = WSASocket(AF_INET, SOCK_RAW, IPPROTO_ICMP, NULL, 0, WSA_FLAG_OVERLAPPED);
	
	nRtn = setsockopt(hsocket, SOL_SOCKET, SO_RCVTIMEO, (char*)&nTimeout, sizeof(nTimeout));
	nRtn = setsockopt(hsocket, SOL_SOCKET, SO_SNDTIMEO, (char*)&nTimeout, sizeof(nTimeout));
	
	ip.sin_addr.s_net = sb1;
	ip.sin_addr.s_host = sb2;
	ip.sin_addr.s_lh = sb3;
	ip.sin_addr.s_impno = sb4;
	ip.sin_family = AF_INET;
	
	wCurrID = (WORD)GetCurrentProcessId();
	nPacketLen = sizeof(ICMPHEADER) + DEF_PACKET_SIZE;
	
	memset(&pingpacket.dataPart, 'E', DEF_PACKET_SIZE);
	
	pingpacket.ipHeader.i_type = ICMP_ECHO;
	pingpacket.ipHeader.i_code = 0;
	pingpacket.ipHeader.i_id = wCurrID;
	pingpacket.ipHeader.i_cksum = 0;
	pingpacket.ipHeader.i_seq = 0;
	
	wChecksum = 0;
	ptr = (WORD*)&pingpacket;
	for (i=0; i<nPacketLen/2; i++)
		wChecksum += (WORD)*(ptr+i);
	pingpacket.ipHeader.i_cksum = ~(wChecksum);
	
	nRtn = sendto(hsocket, (const char*)&pingpacket, nPacketLen, 0, (sockaddr*)&ip, sizeof(sockaddr_in));
	if (nRtn == SOCKET_ERROR)
		return FALSE;
	
	nRtn = recvfrom(hsocket, (char*)&pingpacket, MAX_PACKET_SIZE, 0, NULL, NULL);
	if (nRtn == SOCKET_ERROR)
		return FALSE;
	
	pipheader = (IPHEADER*)&pingpacket;
	if (nRtn < (pipheader->h_len * 4 + ICMP_MIN))
		return FALSE;
	
	picmp = (ICMPHEADER*)((char*)&pingpacket + pipheader->h_len * 4);
	if (picmp->i_type != ICMP_ECHOREPLY)
		return FALSE;
	if (picmp->i_id != (WORD)GetCurrentProcessId())
		return FALSE;
	
	closesocket(hsocket);
	
	return TRUE;
}

BOOL CTcpManager::MakeNewSocket(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4, WORD wPort, BYTE iBdID)
{
	CTcpSocket* pSocket;
	SOCKET_LIST::iterator iter;
	struct in_addr addr;
	
	if (m_lstSocket.size() > 0)
	{
		addr.s_net = sb1;
		addr.s_host = sb2;
		addr.s_lh = sb3;
		addr.s_impno = sb4;
		
		// 같은 BdID의 Socket이 있다면 체크해서 FALSE 리턴..
		pSocket = GetSocket(iBdID);
		if (pSocket != NULL)
		{
			if (pSocket->GetIPAddress() == addr.s_addr)
			{
				switch (pSocket->GetSocketState())
				{
				case SOCKET_CONNECTED:
					break;
				case SOCKET_UNPLUGED:
				case SOCKET_TRYCONN:
				case SOCKET_DISCONN:
				case SOCKET_CLOSE:
				case SOCKET_BEFORECONN:
				case SOCKET_EXIT:
					pSocket->Reconnect();
					break;
				}
				return TRUE;
			}
			else
				return FALSE;
		}
		else
		{
			for (iter = m_lstSocket.begin(); iter != m_lstSocket.end(); iter++)
			{
				pSocket = *iter;
				if (pSocket->GetIPAddress() == addr.s_addr)
				{
					pSocket->SetBdID(iBdID);
					switch (pSocket->GetSocketState())
					{
					case SOCKET_CONNECTED:
						break;
					case SOCKET_UNPLUGED:
					case SOCKET_TRYCONN:
					case SOCKET_DISCONN:
					case SOCKET_CLOSE:
					case SOCKET_BEFORECONN:
					case SOCKET_EXIT:
						pSocket->Reconnect();
						break;
					}
					return TRUE;
				}
			}
		}
	}
	
	pSocket = new CTcpSocket();
	
	pSocket->Connect(sb1, sb2, sb3, sb4, wPort, iBdID);
	m_lstSocket.push_back(pSocket);
	
	//MinTrace("MakeNewSocket(%d.%d.%d.%d:%d ID %d)\n", sb1, sb2, sb3, sb4, wPort, iBdID);
	
	return TRUE;
}

void CTcpManager::RemoveAllSocket()
{
	CTcpSocket*	pSocket;
	
	while(!m_lstSocket.empty())
	{
		pSocket = m_lstSocket.back();
		pSocket->Close();
		delete pSocket;
		
		m_lstSocket.pop_back();
	}
	
	m_lstSocket.clear();
}

void CTcpManager::RemoveBrokenSocket()
{
	SOCKET_LIST lst;
	CTcpSocket*	pSocket;
	int i;
	
	if (m_lstSocket.empty())
		return;
	
	for (i=0; i<m_lstSocket.size(); i++)
	{
		switch (m_lstSocket[i]->GetSocketState())
		{
		case SOCKET_CONNECTED:
			lst.push_back(m_lstSocket[i]);
			break;
		case SOCKET_UNPLUGED:
		case SOCKET_TRYCONN:
		case SOCKET_DISCONN:
		case SOCKET_CLOSE:
		case SOCKET_BEFORECONN:
		case SOCKET_EXIT:
			pSocket = m_lstSocket[i];
			pSocket->Close();
			delete pSocket;
			break;
		}
	}
	m_lstSocket.clear();
	for (i=0; i<lst.size(); i++)
		m_lstSocket.push_back(lst[i]);
	
	lst.clear();
	
	return;
}

int CTcpManager::GetSocketCount()
{
	return m_lstSocket.size();
}

BOOL CTcpManager::IsSocketExist(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4)
{
	struct in_addr addr;
	int i;
	
	addr.s_net = sb1;
	addr.s_host = sb2;
	addr.s_lh = sb3;
	addr.s_impno = sb4;
	
	for (i=0; i<m_lstSocket.size(); i++)
	{
		if (m_lstSocket[i]->GetIPAddress() == addr.s_addr)
		{
			return TRUE;
		}
	}
	
	return FALSE;
}

BOOL CTcpManager::GetBdIDList(BYTE* pBdList, int* nBdCount)
{
	BYTE iBdID;
	int nCnt, i;

	nCnt = GetSocketCount();

	*nBdCount = nCnt;

	if (nCnt <= 0)
	{
		return FALSE;
	}

	*pBdList = iBdID = GetFirstBdID();
	for (i=1; i<nCnt; i++)
	{
		iBdID = GetNextBdID(iBdID);
		*(pBdList + i) = iBdID;
	}

	return TRUE;
}

BOOL CTcpManager::IsBdIDExist(BYTE iBdID)
{
	int i;
	
	for (i=0; i<m_lstSocket.size(); i++)
	{
		if (m_lstSocket[i]->GetBdID() == iBdID)
		{
			return TRUE;
		}
	}
	
	return FALSE;
}

void CTcpManager::Reconnect(BYTE iBdID)
{
	CTcpSocket* pSocket = GetSocket(iBdID);
	
	if (pSocket == NULL)
		return;
	
	pSocket->Reconnect();
}

void CTcpManager::Recommunicate(BYTE iBdID)
{
	CTcpSocket* pSocket = GetSocket(iBdID);
	
	if (pSocket == NULL)
		return;
	
	pSocket->Recommunicate();
}

BYTE CTcpManager::GetIPAddress(BYTE iBdID, int index)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if (pSocket == NULL)
		return 0;
	
	return pSocket->GetIPAddress(index);
}

int CTcpManager::GetIPAddress(BYTE iBdID, LPTSTR lpBuff)
{
	BYTE sb[4];

	if (!IsBdIDExist(iBdID))
	{
		return FALSE;
	}

	sb[0] = GetIPAddress(iBdID, 0);
	sb[1] = GetIPAddress(iBdID, 1);
	sb[2] = GetIPAddress(iBdID, 2);
	sb[3] = GetIPAddress(iBdID, 3);
	sprintf(lpBuff, "%d.%d.%d.%d", sb[0], sb[1], sb[2], sb[3]); 

	return TRUE;
}

DWORD CTcpManager::GetSocketState(BYTE iBdID)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if (pSocket == NULL)
		return SOCKET_EXIT;
	
	return pSocket->GetSocketState();
}

LPCTSTR CTcpManager::GetSocketStateMsg(BYTE iBdID)
{
	DWORD dwState;

	dwState = GetSocketState(iBdID);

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

int CTcpManager::DoGetSWInfo(BYTE iBdID, DWORD dwBuffLen, char* chBuff)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if (pSocket == NULL)
		return FALSE;

	return pSocket->DoGetSWInfo((char*)chBuff, dwBuffLen);
}

int CTcpManager::DoGetProgram(BYTE iBdID, WORD wProgram, LPPARAM lpParam)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if (pSocket == NULL)
		return FALSE;

	return pSocket->DoGetProgram(wProgram, lpParam);
}

int CTcpManager::DoSaveProgram(BYTE iBdID, PARAM_EX ParamEx)
{
	CTcpSocket* pSocket = GetSocket(iBdID);
	
	if (pSocket == NULL)
		return FALSE;

	return pSocket->DoSaveProgram(ParamEx);
}

int CTcpManager::DoSaveProgram(BYTE iBdID, WORD wProgram, PARAM Param)
{
	CTcpSocket* pSocket = GetSocket(iBdID);
	
	if (pSocket == NULL)
		return FALSE;

	return pSocket->DoSaveProgram(wProgram, Param);
}

int CTcpManager::DoGetParameter(BYTE iBdID, LPPARAM_EX lpParam)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if (pSocket == NULL)
		return FALSE;

	return pSocket->DoGetParameter(lpParam);
}

int CTcpManager::DoSetParameter(BYTE iBdID, PARAM Param)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if (pSocket == NULL)
		return FALSE;

	return pSocket->DoSetParameter(Param);
}

int CTcpManager::DoSetZeroPressure(BYTE iBdID)
{
	CTcpSocket* pSocket = GetSocket(iBdID);
	
	if (pSocket == NULL)
		return FALSE;
	
	return pSocket->DoSetZeroPressure();
}

int CTcpManager::DoStartSetVacuum(BYTE iBdID)
{
	CTcpSocket* pSocket = GetSocket(iBdID);
	
	if (pSocket == NULL)
		return FALSE;
	
	return pSocket->DoStartSetVacuum();
}

int CTcpManager::DoStopSetVacuum(BYTE iBdID)
{
	CTcpSocket* pSocket = GetSocket(iBdID);
	
	if (pSocket == NULL)
		return FALSE;
	
	return pSocket->DoStopSetVacuum();
}

int CTcpManager::DoSampling(BYTE iBdID)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if (pSocket == NULL)
		return FALSE;
	
	return pSocket->DoSampling();
}

int CTcpManager::DoStartDispensing(BYTE iBdID)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if (pSocket == NULL)
		return FALSE;
	
	return pSocket->DoStartDispensing();
}

int CTcpManager::DoStopDispensing(BYTE iBdID)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if (pSocket == NULL)
		return FALSE;
	
	return pSocket->DoStopDispensing();
}

int CTcpManager::DoResetDispenserCounter(BYTE iBdID)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if (pSocket == NULL)
		return FALSE;
	
	return pSocket->DoResetDispenserCounter();
}

int CTcpManager::DoTest(BYTE iBdID)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if (pSocket == NULL)
		return FALSE;
	
	return pSocket->DoTest();
}

int CTcpManager::DoGetCurrentState(BYTE iBdID, LPCURRSTATE lpState)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if (pSocket == NULL)
		return FALSE;
	
	return pSocket->DoGetCurrentState(lpState);
}

int CTcpManager::GetCurrentState(BYTE iBdID, LPCURRSTATE lpState)
{
	CTcpSocket* pSocket = GetSocket(iBdID);
	
	if (pSocket == NULL)
		return FALSE;
	
	return pSocket->GetCurrentState(lpState);
}

int CTcpManager::DoGetSysParameter(BYTE iBdID, BYTE byArray[])
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if (pSocket == NULL)
		return FALSE;

	return pSocket->DoGetSysParameter(byArray);
}

int CTcpManager::DoSetSysParameter(BYTE iBdID, BYTE byArray[])
{
	CTcpSocket* pSocket = GetSocket(iBdID);
	
	if (pSocket == NULL)
		return FALSE;

	return pSocket->DoSetSysParameter(byArray);
}

int CTcpManager::DoResetError(BYTE iBdID, WORD wErrorMask)
{
	CTcpSocket* pSocket = GetSocket(iBdID);
	int nRtn;

	if (pSocket == NULL)
		return FALSE;
	
	nRtn = pSocket->DoResetError(wErrorMask);
	
	return (nRtn == TRUE) ? S_OK : S_FALSE;
}

BYTE CTcpManager::GetFirstBdID()
{
	SOCKET_LIST::iterator iter;
	CTcpSocket* pSocket;
	BYTE nBdID;
	BOOL bGet = FALSE;
	
	if (m_lstSocket.size() <= 0)
		return 0;
	
	for (iter = m_lstSocket.begin(); iter != m_lstSocket.end(); iter++)
	{
		pSocket = (*iter);
		if (!bGet)
		{
			nBdID = pSocket->GetBdID();
			bGet = TRUE;
		}
		else
			nBdID = min(nBdID, pSocket->GetBdID());
	}
	
	return nBdID;
}

BYTE CTcpManager::GetLastBdID()
{
	SOCKET_LIST::iterator iter;
	CTcpSocket* pSocket;
	BYTE nBdID;
	BOOL bGet = FALSE;
	
	if (m_lstSocket.size() <= 0)
		return FALSE;
	
	for (iter = m_lstSocket.begin(); iter != m_lstSocket.end(); iter++)
	{
		pSocket = (*iter);
		
		if (!bGet)
		{
			nBdID = pSocket->GetBdID();
			bGet = TRUE;
		}
		else
			nBdID = max(nBdID, pSocket->GetBdID());
	}

	return nBdID;
}

BYTE CTcpManager::GetPrevBdID(BYTE iBDID)
{
	SOCKET_LIST::iterator iter;
	CTcpSocket* pSocket;
	BYTE nBdID = iBDID;
	BOOL bGet = FALSE;
	
	if (m_lstSocket.size() <= 0)
		return FALSE;
	
	for (iter = m_lstSocket.begin(); iter != m_lstSocket.end(); iter++)
	{
		pSocket = (*iter);
		
		if (pSocket->GetBdID() < iBDID)
		{
			if (!bGet)
			{
				nBdID = pSocket->GetBdID();
				bGet = TRUE;
			}
			else
				nBdID = max(nBdID, pSocket->GetBdID());
		}
	}
	
	return nBdID;
}

BYTE CTcpManager::GetNextBdID(BYTE iBDID)
{
	SOCKET_LIST::iterator iter;
	CTcpSocket* pSocket;
	BYTE nBdID = iBDID;
	BOOL bGet = FALSE;
	
	if (m_lstSocket.size() <= 0)
		return FALSE;
	
	for (iter = m_lstSocket.begin(); iter != m_lstSocket.end(); iter++)
	{
		pSocket = (*iter);
		
		if (pSocket->GetBdID() > iBDID)
		{
			if (!bGet)
			{
				nBdID = pSocket->GetBdID();
				bGet = TRUE;
			}
			else
				nBdID = min(nBdID, pSocket->GetBdID());
		}
	}
	
	return nBdID;
}

int CTcpManager::DoSetCornerControl(BYTE iBdID, CORNER_PARAM CornerParam)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if(pSocket == NULL)
		return FALSE;

	return pSocket->DoSetCornerControl(CornerParam);
}

int CTcpManager::DoSetCornerProfile(BYTE iBdID, CORNER_PROFILE CornerProfile, BYTE iCornerNo)
{
	CTcpSocket* pSocket = GetSocket(iBdID);

	if(pSocket == NULL)
		return FALSE;

	return pSocket->DoSetCornerProfile(CornerProfile, iCornerNo);
}

int CTcpManager::DoSetDispEnable(BYTE iBdID, BYTE bEnable)
{
	CTcpSocket* pSocket = GetSocket(iBdID);
	int nRtn;

	if (pSocket == NULL)
		return FALSE;
	
	nRtn = pSocket->DoSetDispEnable(bEnable);
	
	return (nRtn == TRUE) ? S_OK : S_FALSE;
}

// Temp, Humi
BOOL CTcpManager::MakeNewSocket(BYTE sb1, BYTE sb2, BYTE sb3, BYTE sb4, WORD wPort)
{
	CTcpSocket* pSocket = new CTcpSocket();
	
	pSocket->Connect(sb1, sb2, sb3, sb4, wPort);
	m_lstSocket.push_back(pSocket);
	return TRUE;
}

BOOL CTcpManager::MakeNewSocket(LPCTSTR lpIPAddr, WORD wPort)
{
	CTcpSocket* pSocket = new CTcpSocket();
	
	pSocket->Connect(lpIPAddr, wPort);
	m_lstSocket.push_back(pSocket);
	return TRUE;
}

CTcpSocket* CTcpManager::GetSocketbyIndex(int index)
{
	if ((m_lstSocket.size() > index) && (index >= 0))
		return m_lstSocket[index];
	else
		return NULL;
}

CTcpSocket* CTcpManager::GetSocketbyIP(BYTE bIP)
{
	int i;
	for (i=0; i<m_lstSocket.size(); i++)
	{
		if (m_lstSocket[i]->GetIPAddress(3) == bIP)
			return m_lstSocket[i];
	}
	
	return NULL;
}