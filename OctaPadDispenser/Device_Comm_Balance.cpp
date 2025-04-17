#include "StdAfx.h"
#include "Device_Comm_Balance.h"

CDevice_Comm_Balance::CDevice_Comm_Balance()
{
	m_bConnected = FALSE;
	m_Comm.m_bConnected = FALSE;
}

CDevice_Comm_Balance::~CDevice_Comm_Balance()
{
}

BOOL CDevice_Comm_Balance::OpenPort(int nPortNo)
{
	CString str = _T("");

	// Serial Comm 檬扁拳 
	if(m_Comm.m_bConnected == TRUE)
	{	m_Comm.ClosePort();		}

	str.Format("COM%d", nPortNo);
	if(!m_Comm.OpenPort(str, CBR_9600, DATABITS_8, ONESTOPBIT, NOPARITY))
	{
		// 		str.Format(_T("[COMPORT: %d] open Error !"), nPortNo);
		// 		AfxMessageBox(str);
		m_bConnected = FALSE;
		return FALSE;
	}

	m_bConnected = TRUE;

	return TRUE;
}

BOOL CDevice_Comm_Balance::ClosePort()
{
	if(m_Comm.m_bConnected == TRUE)
	{	m_Comm.ClosePort();	}

	m_bConnected = FALSE;

	return TRUE;
}

BOOL CDevice_Comm_Balance::WriteData( BYTE *pBuff, DWORD nToWrite, int nRetryCnt )
{
	CString strLog = _T("");
	BOOL bSendOK = FALSE;

	for(int i = 0; (i < nRetryCnt+1) && (!bSendOK); i++)
	{
		if(m_Comm.WriteComm(pBuff, nToWrite) == nToWrite)
		{
			strLog.Format(_T("Send Write Comm Signal Ok!"));
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);
			bSendOK = TRUE;
		}
		else
		{
			strLog.Format(_T("Send Write Comm Signal Fail. Retry: %d / %d"), i, nRetryCnt);
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);

			if(nRetryCnt > 0)
			{	Sleep(80);	}			
		}
	}

	return bSendOK;
}

CString CDevice_Comm_Balance::ReadData( DWORD nReadSizeMax )
{
	CString strLog = _T("");
	BYTE pBufRead[2048] = {0,};
	CString strBuff = _T("");
	DWORD dwRst;

	if(nReadSizeMax > 2048)
	{	nReadSizeMax = 2048;	}

	dwRst = m_Comm.ReadComm(pBufRead, nReadSizeMax);
	if(	(dwRst > 0) && (dwRst <= nReadSizeMax)	)
	{
		strBuff = pBufRead;
		strLog.Format(_T("Receive Ok - Data:%s"), strBuff);
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);
	}
	else
	{
		strLog.Format(_T("Receive Fail !!!"));
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);
	}

	return strBuff;
}

BOOL CDevice_Comm_Balance::SetZeroData()
{
	if(!m_Comm.m_bConnected) return FALSE;

	//---------------------------------------------------------------------------
	// Write (ASCII Format) : "Z" (Command Format)
	CString strData = _T("");
	int nDataSize = 0;	int nWriteSize = 0;

	strData.Format(_T("Z"));

	nDataSize = strData.GetLength();
	nWriteSize = nDataSize + 2;	//CR LF

	BYTE * pBufWrite = new BYTE[nWriteSize];
	memset(pBufWrite, 0, sizeof(BYTE)*nWriteSize);

	for(int i = 0; i < nDataSize; i++)
	{
		CString str = _T("");
		str.Format(_T("%2.2x"), strData[i]);

		pBufWrite[i] = g_pDevice_UserData->HexToByte(str);
	}

	pBufWrite[nDataSize] = 0x0D;	//CR
	pBufWrite[nDataSize+1] = 0x0A;	//LF

	//---------------------------------------------------------------------------
	//Send
	BOOL bSendOK = FALSE;
	bSendOK = WriteData(pBufWrite, nWriteSize, 2);
	delete [] pBufWrite;

	if(bSendOK != TRUE)
	{	return FALSE;	}

	//---------------------------------------------------------------------------
	// Response (ASCII Format)  OK老锭 - "Z_A"
	CString strLog = _T("");
	DWORD nReadSize = 3;
	nReadSize = nReadSize + 2;	//CR LF

	CString strReadData = _T("");
	strReadData = ReadData(nReadSize);

	if(strReadData == _T(""))
	{	return FALSE;	}

	strReadData.TrimRight();

	strLog.Format(_T("%s"), strReadData);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);
	//---------------------------------------------------------------------------
	//Read Data 贸府 : OK老锭 - "Z_A"
	CString strVal[2] = {_T(""), };

	AfxExtractSubString(strVal[0], strReadData, 0, ' ');
	AfxExtractSubString(strVal[1], strReadData, 1, ' ');

	strLog.Format(_T("0:%s 1:%s"), strVal[0], strVal[1]);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);

	if(strVal[1] == _T("A"))
	{		return TRUE;		}

	return FALSE;
}

BOOL CDevice_Comm_Balance::GetStableWeightValue( double* dRstValue )
{
	if(!m_Comm.m_bConnected) return FALSE;

	//---------------------------------------------------------------------------
	// Write (ASCII Format) : "S" (Command Format)
	CString strData = _T("");
	int nDataSize = 0;	int nWriteSize = 0;

	strData.Format(_T("S"));

	nDataSize = strData.GetLength();
	nWriteSize = nDataSize + 2;	//CR LF

	BYTE * pBufWrite = new BYTE[nWriteSize];
	memset(pBufWrite, 0, sizeof(BYTE)*nWriteSize);

	for(int i = 0; i < nDataSize; i++)
	{
		CString str = _T("");
		str.Format(_T("%2.2x"), strData[i]);

		pBufWrite[i] = g_pDevice_UserData->HexToByte(str);
	}

	pBufWrite[nDataSize] = 0x0D;	//CR
	pBufWrite[nDataSize+1] = 0x0A;	//LF

	//---------------------------------------------------------------------------
	//Send
	BOOL bSendOK = FALSE;
	bSendOK = WriteData(pBufWrite, nWriteSize, 2);
	delete [] pBufWrite;

	if(bSendOK != TRUE)
	{	return FALSE;	}

	//---------------------------------------------------------------------------
	// Response (ASCII Format)  OK老锭 - "S_S_____100.00_g"
	CString strLog = _T("");
	DWORD nReadSize = 16;
	nReadSize = nReadSize + 2;	//CR LF

	CString strReadData = _T("");
	strReadData = ReadData(nReadSize);

	if(strReadData == _T(""))
	{	return FALSE;	}

	strReadData.TrimRight();	//CRLF 力芭

	strLog.Format(_T("%s"), strReadData);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);
	//---------------------------------------------------------------------------
	//Read Data 贸府 : OK老锭 - "S_S_____100.00_g"
	CString strVal[4] = {_T(""), };

	AfxExtractSubString(strVal[0], strReadData, 0, ' ');
	AfxExtractSubString(strVal[1], strReadData, 1, ' ');

	if(strVal[1] != _T("S"))
	{		return FALSE;		}
	else
	{
		strVal[2] = strReadData.Mid(4, 10);
		strVal[2].TrimLeft();
		//AfxExtractSubString(strVal[2], strReadData, 6, ' ');
	}

	strLog.Format(_T("0:%s 1:%s 2:%s"), strVal[0], strVal[1], strVal[2]);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);


	*dRstValue = atof(strVal[2]);

	return TRUE;

}

BOOL CDevice_Comm_Balance::GetImmediatelyWeightValue( double* dRstValue )
{
	if(!m_Comm.m_bConnected) return FALSE;

	//---------------------------------------------------------------------------
	// Write (ASCII Format) : "SI" (Command Format)
	CString strData = _T("");
	int nDataSize = 0;	int nWriteSize = 0;

	strData.Format(_T("SI"));

	nDataSize = strData.GetLength();
	nWriteSize = nDataSize + 2;	//CR LF

	BYTE * pBufWrite = new BYTE[nWriteSize];
	memset(pBufWrite, 0, sizeof(BYTE)*nWriteSize);

	for(int i = 0; i < nDataSize; i++)
	{
		CString str = _T("");
		str.Format(_T("%2.2x"), strData[i]);

		pBufWrite[i] = g_pDevice_UserData->HexToByte(str);
	}

	pBufWrite[nDataSize] = 0x0D;	//CR
	pBufWrite[nDataSize+1] = 0x0A;	//LF

	//---------------------------------------------------------------------------
	//Send
	BOOL bSendOK = FALSE;
	bSendOK = WriteData(pBufWrite, nWriteSize, 2);
	delete [] pBufWrite;

	if(bSendOK != TRUE)
	{	return FALSE;	}

	//---------------------------------------------------------------------------
	// Response (ASCII Format)  OK老锭 - "S_S_____100.00_g" / "S_D_____100.00_g"
	CString strLog = _T("");
	DWORD nReadSize = 30;
	nReadSize = nReadSize + 2;	//CR LF

	CString strReadData = _T("");
	strReadData = ReadData(nReadSize);

	if(strReadData == _T(""))
	{	return FALSE;	}

	strReadData.TrimRight();	//CRLF 力芭

	strLog.Format(_T("%s"), strReadData);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);
	//---------------------------------------------------------------------------
	//Read Data 贸府 : OK老锭 - "S_S____100.00_g" / "S_D_____100.00_g"
	CString strVal[4] = {_T(""), };

	AfxExtractSubString(strVal[0], strReadData, 0, ' ');
	AfxExtractSubString(strVal[1], strReadData, 1, ' ');

	if(strVal[1] != _T("S") && strVal[1] != _T("D"))
	{		return FALSE;		}
	else
	{
		strVal[2] = strReadData.Mid(4, 10);
		strVal[2].TrimLeft();
		//AfxExtractSubString(strVal[2], strReadData, 5, ' ');
	}

	strLog.Format(_T("0:%s 1:%s 2:%s"), strVal[0], strVal[1], strVal[2]);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);


	*dRstValue = atof(strVal[2]);

	return TRUE;
}

BOOL CDevice_Comm_Balance::SetZeroReset()
{
	if(!m_Comm.m_bConnected) return FALSE;

	//---------------------------------------------------------------------------
	// Write (ASCII Format) : "@" (Command Format)
	CString strData = _T("");
	int nDataSize = 0;	int nWriteSize = 0;

	strData.Format(_T("@"));

	nDataSize = strData.GetLength();
	nWriteSize = nDataSize + 2;	//CR LF

	BYTE * pBufWrite = new BYTE[nWriteSize];
	memset(pBufWrite, 0, sizeof(BYTE)*nWriteSize);

	for(int i = 0; i < nDataSize; i++)
	{
		CString str = _T("");
		str.Format(_T("%2.2x"), strData[i]);

		pBufWrite[i] = g_pDevice_UserData->HexToByte(str);
	}

	pBufWrite[nDataSize] = 0x0D;	//CR
	pBufWrite[nDataSize+1] = 0x0A;	//LF

	//---------------------------------------------------------------------------
	//Send
	BOOL bSendOK = FALSE;
	bSendOK = WriteData(pBufWrite, nWriteSize, 2);
	delete [] pBufWrite;

	if(bSendOK != TRUE)
	{	return FALSE;	}

	//---------------------------------------------------------------------------
	// Response (ASCII Format)  OK老锭 - "@_A"
	CString strLog = _T("");
	DWORD nReadSize = 20;
	nReadSize = nReadSize + 2;	//CR LF

	CString strReadData = _T("");
	strReadData = ReadData(nReadSize);

	if(strReadData == _T(""))
	{	return FALSE;	}

	strReadData.TrimRight();

	strLog.Format(_T("%s"), strReadData);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);
	//---------------------------------------------------------------------------
	//Read Data 贸府 : OK老锭 - "@_A"
	CString strVal[2] = {_T(""), };

	AfxExtractSubString(strVal[0], strReadData, 0, ' ');
	AfxExtractSubString(strVal[1], strReadData, 1, ' ');

	strLog.Format(_T("0:%s 1:%s"), strVal[0], strVal[1]);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);

	if(strVal[1] == _T("A"))
	{		return TRUE;		}

	return FALSE;
}
