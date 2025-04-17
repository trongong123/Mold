// Device_Comm.h: interface for the CDevice_Comm class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_JMJ_COMM_H__1C176DA4_823F_4DB5_9CA6_ED54CE9C5101__INCLUDED_)
#define AFX_JMJ_COMM_H__1C176DA4_823F_4DB5_9CA6_ED54CE9C5101__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "Device_Com/Queue.h"

//---------------------------- 상수 정의 --------------------------//
#define MAXBLOCK        80
#define MAXBUF			50000
#define INBUFSIZE		50000
#define OUTBUFSIZE		50000
#define WM_COMMRECEIVE	(WM_USER+31)	//데이터 수신 메세지
#define WM_COMMCLOSE	(WM_USER+32) //종료 메세지



// Flow Control Flag
#define FC_DTRDSR	0x01	//데이터 단말기(DTR)대기, 데이터 세트(DSR)대기를 위한 신호
#define FC_RTSCTS	0x02
#define FC_XONXOFF	0x04

// Ascii Definition
#define ASCII_BEL		0x07
#define ASCII_BS		0x08
#define ASCII_LF		0x0A
#define ASCII_CR		0x0D


#define	ASCII_XON		0x11
#define	ASCII_XOFF		0x13

class CDevice_Comm  
{
public:
	CDevice_Comm();
	virtual ~CDevice_Comm();

	//--------- 환경 변수 -----------------------------------------//
public:
	HANDLE		m_hComm;				// 통신 포트 파일 핸들

public:
	CString		m_sPortName;			// 포트 이름 (COM1 ..)
	BOOL		m_bConnected;			// 포트가 열렸는지 유무를 나타냄.
	OVERLAPPED	m_osRead, m_osWrite;	// 포트 파일 Overlapped structure


	//추가
	HWND		m_hWnd;
	int m_nLength;
	CEvent* m_pEvent;
	char		m_sInBuf[MAXBUF * 2];
	BOOL		m_bFlowChk;
// 	HANDLE		m_hThreadWatchComm;		// Watch함수 Thread 핸들.
// 	DWORD dwThreadID ; // 쓰레드 ID 
// 	BOOL fConnected, fXonXoff, fLocalEcho, fNewLine, fAutoWrap, fUseCNReceive, fDisplayErrors; 
// 	BYTE bFlowCtrl;

	BOOL m_bUseThreadWatch;

	//--------- 통신 버퍼 -----------------------------------------//
	CQueue	m_QueueRead;

	//--------- 외부 사용 함수 ------------------------------------//
	BOOL	OpenPort(CString sPortName, DWORD dwBaud, int iByteSize=8, int iStopBit=0, int iParity=0);
	void	ClosePort();
	DWORD	WriteComm(BYTE *pBuff, DWORD nToWrite);

	//--------- 내부 사용 함수 ------------------------------------//
	DWORD	ReadComm(BYTE *pBuff, DWORD nToRead);

public:
	void	Clear();
	int Receive(LPSTR inbuf, int nLen);
	BOOL Send(LPCTSTR outbuf, int nLen);
	BOOL Create(CString strPort, DWORD dwBaud, HWND hwnd);
	void HandleClose();
	void Close();
	
	
	
	
	BOOL	OpenPort_Event(CString sPortName, DWORD dwBaud, int iByteSize=8, int iStopBit=0, int iParity=0);
	void	ResetSerial(DWORD dwBaud);
	void	ClosePort_Event();

	int		m_iPortNo;


	//---------------------------------------------------------------
	//추가
	BOOL SetupConnection(DWORD dwBaud, int iByteSize, int iStopBit, int iParity); 
	DWORD ReadCommBlock(LPSTR lpszBlock, long nMaxLength );
	BOOL WriteCommBlock(LPSTR lpByte , DWORD dwBytesToWrite);


	
	
};

#endif // !defined(AFX_JMJ_COMM_H__1C176DA4_823F_4DB5_9CA6_ED54CE9C5101__INCLUDED_)
