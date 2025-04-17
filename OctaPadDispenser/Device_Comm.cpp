// Device_Comm.cpp: implementation of the CDevice_Comm class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Device_Comm.h"

#include "MainFrm.h"
#include "OctaPadDispenserView.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDevice_Comm::CDevice_Comm()
{
	m_iPortNo = 0;
	m_bConnected = FALSE;

	m_hComm					=0;

	m_nLength = 0;
	memset(m_sInBuf, 0, MAXBUF*2);


	//////////////////////////////////////////////////////////////////////////
// 	fConnected				= FALSE;
// 	fLocalEcho				= FALSE;
// 	fAutoWrap				= TRUE;
// 	fXonXoff				= FALSE;
// 	fUseCNReceive			= TRUE;
// 	fDisplayErrors			= TRUE;
	m_osWrite.Offset		= 0;
	m_osWrite.OffsetHigh	= 0;
	m_osRead.Offset			= 0;
	m_osRead.OffsetHigh		= 0;

	//////////////////////////////////////////////////////////////////////////
	m_bUseThreadWatch = FALSE;
}

CDevice_Comm::~CDevice_Comm()
{
	if(m_bConnected == TRUE)	
	{	
		if(m_bUseThreadWatch)
		{	ClosePort();	}
		else
		{	ClosePort_Event();	delete m_pEvent;	}
	}
}

// Event Watch용 Thread 함수
// DWORD CommWatchProc(LPSTR lpData);

// Event Watch 쓰레드
// DWORD CommWatchProc(LPSTR lpData)
// {
// 	DWORD			dwEvtMask ;
// 	CDevice_Comm	*pp=(CDevice_Comm *)lpData;
// 	OVERLAPPED		os ;
// 	long			nLength ;
// 	BYTE		abIn[ MAXBLOCK + 1] ;
// 
// 	memset( &os, 0, sizeof( OVERLAPPED ) ) ;
// 
// 	// Event 객체 생성
// 	os.hEvent = CreateEvent(
// 		NULL,    
// 		TRUE,    
// 		FALSE,   
// 		NULL ) ; 
// 
// 	if (os.hEvent == NULL)
// 		return FALSE;
// 
// 	if (!SetCommMask( pp->m_hComm, EV_RXCHAR ))
// 	{
// 		CloseHandle(os.hEvent);
// 		return FALSE;
// 	}
// 
// 	while ( pp->m_bConnected )
// 	{
// 		CString strData = _T("");
// 		dwEvtMask = 0 ;
// 		pp->m_bWaitEvent = TRUE;
// 
// 		// Event가 발생할 때 까지 블럭
// 		WaitCommEvent( pp->m_hComm, &dwEvtMask, NULL );
// 		pp->m_bWaitEvent = FALSE;
// 
// 		// MSDN 상의 설명과는 달리 WaitCommEvent의 마지막 매개 변수가 NULL이다
// 		// 설명에 의하면 FILE_FLAG_OVERLAPPED로 생성된 경우 반드시 NULL이 아닌 Overlapped
// 		// 구조체를 사용해야 한다고 되어있으나 몇몇 샘플을 검토한 결과 오히려 Code 87 에러가
// 		// 발생한다
// 		// 이런 이유로 os의 Event 객체는 별 의미가 없다
// 		// 또한 이런 이유로 멀티 쓰레드가 아닌 단일 쓰레드에서는 Overlapped I/O를 사용하는
// 		// 의미가 없을 것 같다 ( Polling 시 블럭되기 때문)
// 
// 		//-------------------------------------------------------------
// 		if ((dwEvtMask & EV_RXCHAR) == EV_RXCHAR)
// 		{
// 			do
// 			{
// 				if (nLength = pp->ReadCommBlock((LPSTR) abIn, MAXBLOCK ))
// 				{
// 					CString preText;
// 					// 					CEdit *pEdit;
// 					char *temp=new char[nLength+1];
// 					strncpy(temp,(LPSTR)abIn,nLength);
// 					temp[nLength]='\0';
// 
// 					// 					pEdit=(CEdit*)AfxGetMainWnd()->GetDlgItem(IDC_ED_INPUT);
// 
// 					// 					pEdit->GetWindowText(preText);
// 					preText = strData;
// 
// 					// 					if(pEdit->GetLineCount()>300)
// 					// 					{	preText=preText.Right(strlen(preText)-(preText.FindOneOf("\n\r")+2));	}
// 
// 					preText = preText+temp;
// 					preText.Replace("\n\r","\r\n");
// 					strData = preText;
// 					// 					pEdit->SetWindowText(preText);
// 					// 					pEdit->SetSel(0,-1);
// 					// 					pEdit->SetSel(-1,-1);
// 					//					pEdit->SetFocus();
// 
// 					delete temp;
// 				}
// 			}
// 			while ( nLength > 0 );
// 		}
// 		//-------------------------------------------------------------
// 
// 		if(strData != _T(""))
// 		{
// 			pp->m_strReadData += strData;
// 			if(strData.GetLength() > 2)
// 			{	pp->m_bRecvStatus = TRUE;	}
// 
// 		}
// 
// 		strData = _T("");
// 	}
// 
// 	CloseHandle( os.hEvent ) ;
// 
// 	pp->dwThreadID = 0;
// 	pp->m_hThreadWatchComm = NULL;
// 
// 	return TRUE;
// }

// DWORD WINAPI ThreadWatchComm(CDevice_Comm* pComm)
// {
// 	DWORD           dwEvent;
// 	OVERLAPPED      os;
// 	BYTE            buff[2048];      // 읽기 버퍼
// 	DWORD           dwRead;  // 읽은 바이트수.
// 
// 	printf("ThreadWatchComm .... \n");
// 
// 	// Event, OS 설정.
// 	memset(&os, 0, sizeof(OVERLAPPED));
// 
// 	//--> 이벤트 설정..
// 	if(!(os.hEvent = CreateEvent( NULL, TRUE, FALSE, NULL)) )
// 	{
// 		printf("CreateEvent Fail ..... \n");
// 		return FALSE;
// 	}
// 
// 	//--> 이벤트 마스크..
// 	if(!SetCommMask(pComm->m_hComm, EV_RXCHAR))
// 	{
// 		printf("Error while creating ThreadWatchComm : %s\n" , pComm->m_sPortName);
// 		return FALSE;
// 	}
// 
// 	if(pComm ->m_bConnected) {
// 		printf("m_bConnected is True\n");
// 	}
// 	else {
// 		printf("m_bConnected is false\n");
// 	}
// 
// 	getchar();
// 
// 	printf("LOOP ........................\n");
// 	//do
// 	while (pComm ->m_bConnected)//포트가 연결되면 무한 루프에 들어감
// 	{
// 		dwEvent = 0;
// 
// 		// 포트에 읽을 거리가 올때까지 기다린다.
// 		WaitCommEvent( pComm->m_hComm, &dwEvent, NULL);
// 
// 		//--> 데이터가 수신되었다는 메세지가 발생하면..
// 		if ((dwEvent & EV_RXCHAR) == EV_RXCHAR)
// 		{
// 			// 포트에서 읽을 수 있는 만큼 읽는다.
// 			//--> buff 에 받아놓고..
// 			do
// 			{
// 				dwRead = pComm->ReadComm( buff, 2048); //들어온 데이터 읽어 오기 
// 				if(BUFF_SIZE - pComm->m_QueueRead.GetSize() > (int)dwRead)
// 				{
// 					for( WORD i = 0; i < dwRead; i++ )
// 					{
// 						pComm->m_QueueRead.PutByte(buff[i]);//큐 버퍼에  들어온 데이터 넣기 
// 					}
// 				}
// 				else
// 					printf("buff full"); //큐버퍼의 크기를 초과하면 경고 메시지 보냄
// 			}while(dwRead);
// 			//::PostMessage(hCommWnd, WM_COMM_READ, 0, 0 );//CSerialComDlg로 데이터가 들어왔다는 메시지를 보냄
// 		}
// 
// 		Sleep(0); // 받은 데이터를 화면에 보여줄 시간을 벌기 위해.
// 		// 데이터를 연속으로 받으면 cpu점유율이 100%가 되어 화면에 뿌려주는 작업이 잘 안되고. 결과적으로 
// 		// 큐 버퍼에 데이터가 쌓이게 됨
// 	}
// 
// 	CloseHandle(os.hEvent);
// 
// 	pComm->m_hThreadWatchComm = NULL;
// 
// 	return TRUE;
// }

// 포트 sPortName을 dwBaud 속도로 연다.
// iStopBits // 0,1,2 = 1, 1.5, 2
// iParity // 0-4=None,Odd,Even,Mark,Space
BOOL CDevice_Comm::OpenPort(CString sPortName, DWORD dwBaud, int iByteSize, int iStopBit, int iParity)
{
	// Local 변수.
	COMMTIMEOUTS	timeouts;
	DCB				dcb;
//	DWORD			dwThreadID;

	// 변수 초기화
	m_bConnected = FALSE;

	// overlapped structure 변수 초기화.
	m_osRead.Offset = 0;
	m_osRead.OffsetHigh = 0;
	if (! (m_osRead.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL)))	
		return FALSE;
	m_osWrite.Offset = 0;
	m_osWrite.OffsetHigh = 0;
	if (! (m_osWrite.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL)))
		return FALSE;
	
	// 포트 열기
	m_sPortName = sPortName;
	m_hComm = CreateFile( m_sPortName, 
		GENERIC_READ | GENERIC_WRITE, 0, NULL,
		OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, 
		NULL);
	if (m_hComm == (HANDLE) -1) 
	{
		CloseHandle(m_osRead.hEvent);
		CloseHandle(m_osWrite.hEvent);
		return FALSE;
	}

	// 포트 상태 설정.

	// EV_RXCHAR event 설정
	SetCommMask( m_hComm, EV_RXCHAR);	

	// InQueue, OutQueue 크기 설정.
	SetupComm( m_hComm, 4096, 4096);	

	// 포트 비우기.
	PurgeComm( m_hComm,					
		PURGE_TXABORT | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_RXCLEAR);

	// timeout 설정.
	timeouts.ReadIntervalTimeout = 0xFFFFFFFF;
	timeouts.ReadTotalTimeoutMultiplier = 0;
	timeouts.ReadTotalTimeoutConstant = 0;
	timeouts.WriteTotalTimeoutMultiplier = ((2 * CBR_9600) / dwBaud);
	timeouts.WriteTotalTimeoutConstant = 0;
	SetCommTimeouts( m_hComm, &timeouts);

	// dcb 설정
	dcb.DCBlength = sizeof(DCB);
	GetCommState( m_hComm, &dcb);	// 예전 값을 읽음.
	dcb.BaudRate = dwBaud;
	dcb.ByteSize = BYTE(iByteSize);
	dcb.Parity = iParity;			// 0-4=None,Odd,Even,Mark,Space
	dcb.StopBits = iStopBit;		// 0,1,2 = 1, 1.5, 2
	dcb.fInX = dcb.fOutX = 1;		// Xon, Xoff 사용.
	dcb.XonChar = ASCII_XON;
	dcb.XoffChar = ASCII_XOFF;
	dcb.XonLim = 100;
	dcb.XoffLim = 100;
	if (! SetCommState( m_hComm, &dcb))	return FALSE;

 	m_bConnected = TRUE;
	m_bUseThreadWatch = FALSE;

//// 포트 감시 쓰레드 생성.
//m_hThreadWatchComm = CreateThread( NULL, 0, 
//	(LPTHREAD_START_ROUTINE)ThreadWatchComm, this, 0, &dwThreadID);
//if (! m_hThreadWatchComm)
//{
//	ClosePort();
//	return FALSE;
//}

	return TRUE;
}

// 포트를 닫는다.
void CDevice_Comm::ClosePort()
{
	m_bConnected = FALSE;
	m_bUseThreadWatch = FALSE;
	SetCommMask( m_hComm, 0);
	PurgeComm( m_hComm,					
		PURGE_TXABORT | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_RXCLEAR);
	CloseHandle( m_osWrite.hEvent);
	CloseHandle( m_osRead.hEvent);
	CloseHandle( m_hComm);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
UINT CommThread(LPVOID lpData)
{
	extern short g_nRemoteStatus;
	DWORD ErrorFlags;
	COMSTAT ComStat;
	DWORD EvtMask;
	char buf[MAXBUF];
	DWORD Length;
	int size;
	int insize = 0;

	CDevice_Comm* Comm = (CDevice_Comm*)lpData;

	while(Comm->m_bConnected)
	{
		EvtMask = 0;
		Length = 0;
		insize = 0;
		memset(buf, '\0', MAXBUF);
		WaitCommEvent(Comm->m_hComm, &EvtMask, NULL);
		ClearCommError(Comm->m_hComm, &ErrorFlags, &ComStat);
		if((EvtMask & EV_RXCHAR) && ComStat.cbInQue)
		{
			if(ComStat.cbInQue > MAXBUF)
			{	size = MAXBUF;	}
			else
			{	size = ComStat.cbInQue;	}

			do 
			{
				ClearCommError(Comm->m_hComm, &ErrorFlags, &ComStat);
				if(!ReadFile(Comm->m_hComm, buf + insize, size, &Length, &(Comm->m_osRead)))
				{
					TRACE("Error in ReadFile\n");
					if(GetLastError() == ERROR_IO_PENDING)
					{
						if(WaitForSingleObject(Comm->m_osRead.hEvent, 1000) != WAIT_OBJECT_0)
						{
							Length = 0;
						}
						else
						{
							GetOverlappedResult(Comm->m_hComm, &(Comm->m_osRead), &Length, FALSE);
						}
					}
					else
					{
						Length = 0;
					}
				}

				insize += Length;

			} while ((Length != 0) && (insize < size));
			ClearCommError(Comm->m_hComm, &ErrorFlags, &ComStat);

			if(Comm->m_nLength + insize > MAXBUF * 2)
			{
				insize = (Comm->m_nLength + insize) - MAXBUF * 2;
			}

			Comm->m_pEvent->ResetEvent();
			memcpy(Comm->m_sInBuf + Comm->m_nLength, buf, insize);
			Comm->m_nLength += insize;
			Comm->m_pEvent->SetEvent();
			LPARAM temp = (LPARAM)Comm;
			::SendMessage(Comm->m_hWnd, WM_COMMRECEIVE, Comm->m_nLength, temp);
		}
	}

	PurgeComm(Comm->m_hComm, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR);
	LPARAM temp = (LPARAM)Comm;
	SendMessage(Comm->m_hWnd, WM_COMMCLOSE, 0, temp);
	return 0;
}

	
BOOL CDevice_Comm::OpenPort_Event( CString sPortName, DWORD dwBaud, int iByteSize/*=8*/, int iStopBit/*=0*/, int iParity/*=0*/ )
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());

	// 변수 초기화
	m_bConnected = FALSE;
	m_bFlowChk = TRUE;
	m_nLength = 0;
	memset(m_sInBuf, 0, MAXBUF *2);
	m_pEvent = new CEvent(FALSE, TRUE);

	Create(sPortName, dwBaud, pView->GetSafeHwnd());

	// 포트 상태 관련 변수들을 초기화
// 	m_hComm					=0;

// 
// 	m_osWrite.Offset		= 0;
// 	m_osWrite.OffsetHigh	= 0;
// 	m_osRead.Offset			= 0;
// 	m_osRead.OffsetHigh		= 0;
// 
// 	// Overlapped I/O에 쓰이는 Event 객체들을 생성
// 
// 	// overlapped structure 변수 초기화.
// 	m_osRead.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
// 	if(m_osRead.hEvent == NULL)
// 	{	return FALSE;	}
// 
// 	m_osWrite.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
// 	if(m_osWrite.hEvent == NULL)
// 	{	CloseHandle(m_osRead.hEvent);	return FALSE;	}
// 
// 
// 	// 포트 열기
// 	m_sPortName = sPortName;
// 	m_hComm = CreateFile( m_sPortName, 
// 		GENERIC_READ | GENERIC_WRITE, 0, NULL,
// 		OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, 
// 		NULL);
// 	if(m_hComm == INVALID_HANDLE_VALUE)
// 	{	
// 		CloseHandle(m_osRead.hEvent);
// 		CloseHandle(m_osWrite.hEvent);
// 		return FALSE;
// 	}
// 
// 	// 포트 상태 설정.
// 	// EV_RXCHAR event 설정
// 	SetCommMask(m_hComm, EV_RXCHAR);	
// 
// 	// InQueue, OutQueue 크기 설정.
// 	SetupComm(m_hComm, 4096, 4096);	
// 
// 	// 포트 비우기.
// 	PurgeComm( m_hComm,					
// 		PURGE_TXABORT | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_RXCLEAR);
// 
// 	// Overlapped I/O를 위한 Time Out 설정
// 	COMMTIMEOUTS	timeouts;
// 
// 	timeouts.ReadIntervalTimeout = 0xFFFFFFFF;
// 	timeouts.ReadTotalTimeoutMultiplier = 0;
// 	timeouts.ReadTotalTimeoutConstant = 1000;
// 	timeouts.WriteTotalTimeoutMultiplier = ((2 * CBR_9600) / dwBaud);
// 	timeouts.WriteTotalTimeoutConstant = 0;
// 	SetCommTimeouts( m_hComm, &timeouts);
// 
// 	// 포트를 사용가능 상태로 만들고 Event를 감시할 쓰레드를 생성한다
// 	if(!SetupConnection(dwBaud, iByteSize, iStopBit, iParity))
// 	{
// 		m_bConnected = FALSE;
// 
// 		CloseHandle(m_osRead.hEvent);
// 		CloseHandle(m_osWrite.hEvent);
// 		CloseHandle( m_hComm ) ;
// 		return FALSE;
// 	}
// 
// 	m_bConnected = TRUE;
// 	m_bUseThreadWatch = TRUE;
// 
// 	//// 포트 감시 쓰레드 생성.
// 	m_hThreadWatchComm = CreateThread(
// 		(LPSECURITY_ATTRIBUTES) NULL, 
// 		0, 
// 		(LPTHREAD_START_ROUTINE)CommWatchProc, 
// 		(LPVOID)this, 
// 		0, 
// 		&dwThreadID);
// 
// 	if(m_hThreadWatchComm == NULL)
// 	{
// 		m_bConnected = FALSE;
// 		CloseHandle(m_osRead.hEvent);
// 		CloseHandle(m_osWrite.hEvent);
// 		CloseHandle( m_hComm );
// 		return FALSE;
// 	}
// 
// 	// 장치에 DTR(Data-Terminal-Ready)을 알린다
// 	EscapeCommFunction( m_hComm, SETDTR ) ;

	return TRUE;
}

void CDevice_Comm::ResetSerial(DWORD dwBaud)
{
	DCB	dcb;
	DWORD DErr;
	COMMTIMEOUTS	CommTimeOuts;

	if(!m_bConnected)
	{	return;	}

	ClearCommError(m_hComm, &DErr, NULL);
	SetupComm(m_hComm, INBUFSIZE, OUTBUFSIZE);
	PurgeComm(m_hComm, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR);

	CommTimeOuts.ReadIntervalTimeout = MAXDWORD;
	CommTimeOuts.ReadTotalTimeoutMultiplier = 0;
	CommTimeOuts.ReadTotalTimeoutConstant = 0;
	CommTimeOuts.WriteTotalTimeoutMultiplier = 0;
	CommTimeOuts.WriteTotalTimeoutConstant = 1000;
	SetCommTimeouts(m_hComm, &CommTimeOuts);

	memset(&dcb, 0, sizeof(DCB));
	dcb.DCBlength = sizeof(DCB);

	GetCommState(m_hComm, &dcb);

	dcb.fBinary = TRUE;
	dcb.fParity = TRUE;

	dcb.BaudRate = dwBaud;
	dcb.Parity = NOPARITY;
	dcb.ByteSize = 8;
	dcb.StopBits = ONESTOPBIT;

	dcb.fRtsControl = RTS_CONTROL_ENABLE;
	dcb.fDtrControl = DTR_CONTROL_ENABLE;
	dcb.fOutxDsrFlow = FALSE;

	if(m_bFlowChk)
	{
		dcb.fOutX = FALSE;
		dcb.fInX = FALSE;
		dcb.XonLim = 2048;
		dcb.XoffLim = 1024;
	}
	else
	{
		dcb.fOutxCtsFlow = TRUE;
		dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;
	}

	SetCommState(m_hComm, &dcb);
	SetCommMask(m_hComm, EV_RXCHAR);
}

int CDevice_Comm::Receive( LPSTR inbuf, int nLen )
{
	CSingleLock lockObj((CSyncObject*)m_pEvent, FALSE);

	if(nLen == 0)
	{
		return -1;
	}
	else if(nLen > MAXBUF)
	{
		return -1;
	}

	if(m_nLength == 0)
	{
		inbuf[0] = '\0';
		return 0;
	}
	else if(m_nLength <= nLen)
	{
		lockObj.Lock();
		memcpy(inbuf, m_sInBuf, m_nLength);
		memset(m_sInBuf, 0, MAXBUF * 2);
		int tmp = m_nLength;
		m_nLength = 0;
		lockObj.Unlock();
		return tmp;
	}
	else
	{
		lockObj.Lock();
		memcpy(inbuf, m_sInBuf, nLen);
		memmove(m_sInBuf, m_sInBuf + nLen, MAXBUF * 2-nLen);
		m_nLength -= nLen;
		lockObj.Unlock();
		return nLen;
	}
}

BOOL CDevice_Comm::Send( LPCTSTR outbuf, int nLen )
{
	BOOL bRet = TRUE;
	DWORD ErrorFlags;
	COMSTAT ComStat;

	DWORD BytesWritten;
	DWORD BytesSent = 0;

	ClearCommError(m_hComm, &ErrorFlags, &ComStat);
	if(!WriteFile(m_hComm, outbuf, nLen, &BytesWritten, &m_osWrite))
	{
		if(GetLastError() == ERROR_IO_PENDING)
		{
			if(WaitForSingleObject(&m_osWrite, 1000) != WAIT_OBJECT_0)
			{
				bRet = FALSE;
			}
			else
			{
				GetOverlappedResult(m_hComm, &m_osWrite, &BytesWritten, FALSE);
			}
		}
		else
		{
			bRet = FALSE;
		}
	}

	ClearCommError(m_hComm, &ErrorFlags, &ComStat);

	return bRet;
}

BOOL CDevice_Comm::Create(CString strPort, DWORD dwBaud, HWND hwnd )
{
	m_hWnd = hwnd;
	CString str = _T("");

	str.Format(_T("\\\\.\\%s"), strPort);

	m_hComm = CreateFile(str, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, NULL);

	if(m_hComm != INVALID_HANDLE_VALUE)
	{
		m_bConnected = TRUE;
	}
	else
	{
		return FALSE;
	}

	ResetSerial(dwBaud);

	m_osWrite.Offset = 0;
	m_osWrite.OffsetHigh = 0;
	m_osRead.Offset = 0;
	m_osRead.OffsetHigh = 0;

	m_osRead.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if(m_osRead.hEvent == NULL)
	{
		CloseHandle(m_osRead.hEvent);
		return FALSE;
	}

	m_osWrite.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if(m_osWrite.hEvent == NULL)
	{
		CloseHandle(m_osWrite.hEvent);
		return FALSE;
	}

	AfxBeginThread(CommThread, (LPVOID)this);
	EscapeCommFunction(m_hComm, SETDTR);
	return TRUE;
}

void CDevice_Comm::HandleClose()
{
	CloseHandle(m_hComm);
	CloseHandle(m_osRead.hEvent);
	CloseHandle(m_osWrite.hEvent);
}

void CDevice_Comm::Close()
{
	if(!m_bConnected)
	{
		return;
	}

	m_bConnected = FALSE;
	SetCommMask(m_hComm, 0);
	EscapeCommFunction(m_hComm, CLRDTR);
	PurgeComm(m_hComm, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR);
	Sleep(500);
}





void CDevice_Comm::ClosePort_Event()
{
	m_bConnected = FALSE;
	m_bUseThreadWatch = FALSE;

	Close();
	HandleClose();

	// 이벤트 발생을 중지한다
// 	SetCommMask( m_hComm, 0);
// 
// 	// Event Watch 쓰레드가 중지되기를 기다린다
// // 	while(dwThreadID != 0);
// 
// 	// DTR(Data-Terminal-Ready) 시그널을 Clear 한다
// 	EscapeCommFunction( m_hComm, CLRDTR ) ;
// 
// 	PurgeComm( m_hComm,					
// 		PURGE_TXABORT | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_RXCLEAR);
// 
// 	CloseHandle(m_osRead.hEvent);
// 	CloseHandle(m_osWrite.hEvent);
// 	CloseHandle( m_hComm);
}

// 포트에 pBuff의 내용을 nToWrite만큼 쓴다.
// 실제로 쓰여진 Byte수를 리턴한다.
DWORD CDevice_Comm::WriteComm(BYTE *pBuff, DWORD nToWrite)
{
	DWORD	dwWritten, dwError, dwErrorFlags;
	DWORD	dwByteSent = 0;
	COMSTAT	comstat;

	if (WriteFile( m_hComm, pBuff, nToWrite, &dwWritten, &m_osWrite) != TRUE)
	{
		if (GetLastError() == ERROR_IO_PENDING)
		{
			// 읽을 문자가 남아 있거나 전송할 문자가 남아 있을 경우 Overapped IO의
			// 특성에 따라 ERROR_IO_PENDING 에러 메시지가 전달된다.
			//timeouts에 정해준 시간만큼 기다려준다.
			while (! GetOverlappedResult( m_hComm, &m_osWrite, &dwWritten, TRUE))
			{
				dwError = GetLastError();
				if (dwError != ERROR_IO_INCOMPLETE)
				{
					ClearCommError( m_hComm, &dwErrorFlags, &comstat);
					break;
				}
			}
		}
		else
		{
			dwWritten = 0;
			ClearCommError( m_hComm, &dwErrorFlags, &comstat);
		}
	}

	return dwWritten;
}

// 실제로 읽혀진 Byte수를 리턴한다.
DWORD CDevice_Comm::ReadComm(BYTE *pBuff, DWORD nToRead)
{
	DWORD	dwLength, dwError, dwErrorFlags;
	COMSTAT	comstat;
	CString tBuff;

	Sleep(100);

	//----------------- system queue에 도착한 byte수만 미리 읽는다.
	ClearCommError( m_hComm, &dwErrorFlags, &comstat);
	dwLength = max(nToRead, comstat.cbInQue);
// 	dwRead = comstat.cbInQue;
	
	if (dwLength > 0)
	{
		if (! ReadFile( m_hComm, pBuff, dwLength, &dwLength, &m_osRead))
		{
			if (GetLastError() == ERROR_IO_PENDING)
			{
				//--------- timeouts에 정해준 시간만큼 기다려준다.
				while (! GetOverlappedResult( m_hComm, &m_osRead, &dwLength, TRUE))
				{
					dwError = GetLastError();
					if (dwError != ERROR_IO_INCOMPLETE)
					{
						ClearCommError( m_hComm, &dwErrorFlags, &comstat);
						break;
					}
				}
			}
			else
			{
				dwLength = 0;
				ClearCommError( m_hComm, &dwErrorFlags, &comstat);
			}
		}
	}

 	return dwLength;
}

void CDevice_Comm::Clear()
{
	PurgeComm(m_hComm, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR);

	memset(m_sInBuf, 0, MAXBUF * 2);
	m_nLength = 0;
}

// BOOL CDevice_Comm::SetupConnection( DWORD dwBaud, int iByteSize, int iStopBit, int iParity )
// {
// 	// DCB 구조체를 이용하여 포트를 셋팅한다
// 	BYTE       bSet;
// 	DCB			dcb;
// 
// 	// dcb 설정
// 	dcb.DCBlength = sizeof(DCB);
// 	GetCommState( m_hComm, &dcb);	// 예전 값을 읽음.
// 
// 	bSet = (BYTE)((bFlowCtrl & FC_DTRDSR) != 0);
// 	dcb.fOutxDsrFlow = bSet ;
// 	if(bSet)
// 	{	dcb.fDtrControl = DTR_CONTROL_HANDSHAKE;	}
// 	else
// 	{	dcb.fDtrControl = DTR_CONTROL_ENABLE;		}
// 
// 	bSet = (BYTE)((bFlowCtrl & FC_RTSCTS) != 0);
// 	dcb.fOutxCtsFlow = bSet;
// 	if(bSet)
// 	{	dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;	}
// 	else
// 	{	dcb.fRtsControl = RTS_CONTROL_ENABLE;		}
// 
// 	bSet = (BYTE) ((bFlowCtrl & FC_XONXOFF) != 0);
// 
// 	dcb.fInX = dcb.fOutX = bSet;		// Xon, Xoff 사용.
// 	dcb.XonChar = ASCII_XON;
// 	dcb.XoffChar = ASCII_XOFF;
// 	dcb.XonLim = 100;
// 	dcb.XoffLim = 100;
// 
// 	// other various settings
// 	dcb.fBinary = TRUE;
// 	dcb.fParity = TRUE;
// 
// 	return SetCommState( m_hComm, &dcb );
// }

// DWORD CDevice_Comm::ReadCommBlock( LPSTR lpszBlock, long nMaxLength )
// {
// 	BOOL       fReadStat ;
// 	COMSTAT    ComStat ;
// 	DWORD      dwErrorFlags;
// 	DWORD      dwLength;
// 	DWORD      dwError;
// 	char       szError[ 10 ] ;
// 
// 	// 큐에서 읽어야 할 데이타 크기를 가져온다
// 	ClearCommError( m_hComm, &dwErrorFlags, &ComStat ) ;
// 	dwLength = min( (DWORD) nMaxLength, ComStat.cbInQue ) ;
// 
// 	if(dwLength > 0)	// 읽어야 할 데이타가 있는 경우
// 	{
// 		// 데이타를 읽는다. Overlapped I/O임을 주의.
// 		fReadStat = ReadFile( m_hComm, lpszBlock,
// 			dwLength, &dwLength, &m_osRead) ;
// 		if (!fReadStat)	// 읽어야 할 바이트를 다 읽지 못했다
// 		{
// 			if (GetLastError() == ERROR_IO_PENDING)	// I/O Pending에 의해 다 읽지 못한 경우
// 			{
// 				// I/O가 완료되기를 기다린다.
// 				while(!GetOverlappedResult( m_hComm,
// 					&m_osRead, &dwLength, TRUE ))
// 				{
// 					dwError = GetLastError();
// 					if(dwError == ERROR_IO_INCOMPLETE)	// I/O가 아직 끝나지 않았다
// 						continue;
// 					else	// 에러 발생
// 					{
// 						wsprintf( szError, "<CE-%u>\n\r", dwError ) ;
// 						printf(szError);
// 						// 에러를 클리어 하고 다른 I/O가 가능하도록 한다
// 						ClearCommError(m_hComm, &dwErrorFlags, &ComStat ) ;
// 						break;
// 					}
// 				}
// 			}
// 			else // I/O Pending이 아닌 다른 에러가 발생한 경우
// 			{
// 				dwLength = 0 ;
// 				// 에러를 클리어 하고 다른 I/O가 가능하도록 한다
// 				ClearCommError( m_hComm, &dwErrorFlags, &ComStat ) ;
// 			}
// 		}
// 	}
// 
// 	return (dwLength);
// }
// 
// BOOL CDevice_Comm::WriteCommBlock( LPSTR lpByte , DWORD dwBytesToWrite )
// {
// 	BOOL        fWriteStat ;
// 	DWORD       dwBytesWritten ;
// 	DWORD       dwErrorFlags;
// 	DWORD   	dwError;
// 	DWORD       dwBytesSent=0;
// 	COMSTAT     ComStat;
// 	char        szError[ 128 ] ;
// 
// 	fWriteStat = WriteFile( m_hComm, lpByte, dwBytesToWrite,
// 		&dwBytesWritten, &m_osWrite) ;
// 
// 	if (!fWriteStat)	// 써야할 바이트를 다 쓰지 못했다
// 	{
// 		if(GetLastError() == ERROR_IO_PENDING)	// I/O Pending에 의한 경우
// 		{
// 			// I/O가 완료되기를 기다린다
// 			while(!GetOverlappedResult( m_hComm,
// 				&m_osWrite, &dwBytesWritten, TRUE ))
// 			{
// 				dwError = GetLastError();
// 				if(dwError == ERROR_IO_INCOMPLETE)
// 				{
// 					// 보낸 전체 바이트 수를 체크
// 					dwBytesSent += dwBytesWritten;
// 					continue;
// 				}
// 				else
// 				{
// 					// 에러 발생
// 					wsprintf( szError, "<CE-%u>", dwError ) ;
// 					printf("%s\r\n",szError);
// 					//WriteTTYBlock( hWnd, szError, lstrlen( szError ) ) ;
// 					ClearCommError( m_hComm, &dwErrorFlags, &ComStat ) ;
// 					break;
// 				}
// 			}
// 
// 			dwBytesSent += dwBytesWritten;
// 
// 			if( dwBytesSent != dwBytesToWrite )	// 보내야 할 바이트와 보낸 바이트가 일치하지 않는 경우
// 				wsprintf(szError,"\nProbable Write Timeout: Total of %ld bytes sent", dwBytesSent);
// 			else	// 성공적으로 모두 보낸 경우
// 				wsprintf(szError,"\n%ld bytes written", dwBytesSent);
// 
// 			OutputDebugString(szError);
// 		}
// 		else // I/O Pending 외의 다른 에러
// 		{
// 			ClearCommError(m_hComm, &dwErrorFlags, &ComStat ) ;
// 			return FALSE;
// 		}
// 	}
// 
// 	return TRUE;
// }
