#include "StdAfx.h"
#include "Device_Comm_Barcode.h"

#include "OctaPadDispenserView.h"

CDevice_Comm_Barcode::CDevice_Comm_Barcode()
{
	m_bConnected = FALSE;
	m_Comm.m_bConnected = FALSE;

	m_strBarcodeData = _T("");
}

CDevice_Comm_Barcode::~CDevice_Comm_Barcode()
{

}

// IMPLEMENT_DYNAMIC(CDevice_Comm_Barcode, CWnd)
// 
// BEGIN_MESSAGE_MAP(CDevice_Comm_Barcode, CWnd)
// 	ON_MESSAGE(WM_COMMCLOSE, &CDevice_Comm_Barcode::OnThreadClosed)
// 	ON_MESSAGE(WM_COMMRECEIVE, &CDevice_Comm_Barcode::OnReceive)
// 
// END_MESSAGE_MAP

BOOL CDevice_Comm_Barcode::OpenPort( int nPortNo, DWORD dwBaud )
{
	CString str = _T("");
	m_Comm.m_iPortNo = m_iHeadNo;

	// Serial Comm 초기화 
	if(m_Comm.m_bConnected == TRUE)
	{	m_Comm.ClosePort_Event();		}

	str.Format("COM%d", nPortNo);
	if(!m_Comm.OpenPort_Event(str, dwBaud, DATABITS_8, ONESTOPBIT, NOPARITY))
	{
		m_bConnected = FALSE;
		return FALSE;
	}

	m_bConnected = TRUE;

	return TRUE;
}

BOOL CDevice_Comm_Barcode::ClosePort()
{
	if(m_Comm.m_bConnected == TRUE)
	{	m_Comm.ClosePort_Event();	}

	m_bConnected = FALSE;

	return TRUE;
}

BOOL CDevice_Comm_Barcode::WriteData( BYTE *pBuff, DWORD nToWrite, int nRetryCnt/*=0*/ )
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

CString CDevice_Comm_Barcode::ReadData( DWORD nReadSizeMax )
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

void CDevice_Comm_Barcode::SetStartData()
{
	CString strData = _T("");
	int nDataSize = 0;	int nWriteSize = 0;

	//이전 Data Clear
	m_strBarcodeData = _T("");

	strData.Format(_T("PORT%d_START"), m_iHeadNo+1);
	strData += _T("\r\n");
	
	CString strLog = _T("");
	strLog.Format(_T("SendMessage: %s"), strData);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);

	m_Comm.Send(strData, strData.GetLength());

// 	nDataSize = strData.GetLength();
// 	nWriteSize = nDataSize + 2;	//CR LF
// 
// 	BYTE * pBufWrite = new BYTE[nWriteSize];
// 	memset(pBufWrite, 0, sizeof(BYTE)*nWriteSize);
// 
// 	for(int i = 0; i < nDataSize; i++)
// 	{
// 		CString str = _T("");
// 		str.Format(_T("%2.2x"), strData[i]);
// 
// 		pBufWrite[i] = g_pDevice_UserData->HexToByte(str);
// 	}
// 
// 	pBufWrite[nDataSize] = 0x0D;	//CR
// 	pBufWrite[nDataSize+1] = 0x0A;	//LF
// 
// 	//---------------------------------------------------------------------------
// 	//Send
// 	BOOL bSendOK = FALSE;
// 	bSendOK = WriteData(pBufWrite, nWriteSize, 2);
// 	delete [] pBufWrite;
// 
// 	if(bSendOK != TRUE)
// 	{	return FALSE;	}

}

CString CDevice_Comm_Barcode::GetBarcodeData()
{
	CString strTemp = _T("");
	CString strResult = _T("");

	strTemp = m_strBarcodeData;
	m_strBarcodeData = _T("");

	//Return => PORT1_XXXXXXXXXXXX
	CString strPort = _T(""), strBarCode = _T(""); 
	CString strData[2] = {_T(""), _T("")};

	AfxExtractSubString(strData[0], strTemp, 0, '_');
	AfxExtractSubString(strData[1], strTemp, 1, '_');

	strPort = strData[0].Right(1);
	strBarCode = strData[1].TrimRight();

	CString strLog = _T("");
	strLog.Format(_T("PortNo: %s // BarcodeData: %s"), strPort, strBarCode);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);

	//////////////////////////////////////////////////////////////////////////
	if(m_iHeadNo+1 != atoi(strPort))
	{
		strLog.Format(_T("Head Index Matching Error [HeadNo:%d / ReceivePort:%s]"), m_iHeadNo+1, strPort);
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);

		strResult = _T("N/A");
	}
	else
	{
		//자릿수 제한 걸기
		int nLength = strBarCode.GetLength();
		if(nLength != 11)
		{
			strLog.Format(_T("Head_%d Barcode Length Error [Data:%s]"), m_iHeadNo+1, strBarCode);
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);

			strResult = _T("N/A");
		}
		else
		{
			strResult = strBarCode;
		}
	}
	//////////////////////////////////////////////////////////////////////////

	return strResult;
}

// LRESULT CDevice_Comm_Barcode::OnThreadClosed(WPARAM length, LPARAM lpara)
// {
// 	((CDevice_Comm *)lpara)->HandleClose();
// 	delete ((CDevice_Comm*)lpara);
// 
// 	return 0;
// }

// LRESULT CDevice_Comm_Barcode::OnReceive(WPARAM length, LPARAM lpara)
// {
// 	CString str;
// 	char data[20000];
// 
// 	if(m_Comm)
// 	{
// 		m_Comm->Receive(data, length);
// 		data[length] = _T('\0');
// 		str += _T("\r\n");
// 		for(int i = 0; i < length; i++)
// 		{
// 			str += data[i];
// 		}
// 
// 		AfxMessageBox(str);
// 		str = _T("");
// 	}
// 
// 	return 0;
// }