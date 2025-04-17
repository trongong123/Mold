#pragma once


/////////////////////////////////////////////////////////////////////////////////////////
#define TIMER_LOG				1000
#define TIMER_LOG_DELETE		1001
/////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////
// iMode = 0 : [EVT] // 1 : [ERR] // 2 : [TCT]
#define LOG_EVENT		0x0100
#define LOG_ERROR		0x0101
#define LOG_TACT		0x0102
#define LOG_TEST		0x0104
#define LOG_USER		0x0105
//#define LOG_DISPL		0x0106
#define LOG_TEACH		0x0107

// Log Save Mode 
#define DLG_OPEN		0x0110
#define DLG_CLOSE		0x0111
#define BTN_PUSH		0x0112
#define BTN_START		0x0113
#define BTN_FAIL		0x0114
#define BTN_END			0x0115
/////////////////////////////////////////////////////////////////////////////////////////


#include <direct.h>

class AFX_EXT_CLASS CControl_Log : public CWnd
{
public:
	CControl_Log(void);
	~CControl_Log(void);

	void DoEvents();
	void XSleep(int nDelay);

	void RealTimeLog(CString strLog);

	BOOL IsExistFolder(LPCTSTR lpszSrc);
	BOOL IsExistFile(LPCTSTR lpszSrc);
	BOOL OnCreateFolder(CString strFolderPathName);

	BOOL OnStartLogEngine(CString strRootFolderName, BOOL bStart);
	BOOL SaveLog(int iMode, int iStep, CString strContent );	// iMode = 0 = LOG_INFO : [INFO] // iMode = 1 = LOG_ERROR : [ERROR]
	BOOL SaveLog(int iPositionNo, int iMode, int iStep, CString strContent );	// iMode = 0 = LOG_INFO : [INFO] // iMode = 1 = LOG_ERROR : [ERROR]
	BOOL SaveLog(int iPositionNo, int iMode, int iStep, CString strDialog, CString strButton);
	BOOL SaveLogFile(int iMode);
	BOOL DeleteLogFile(int iMode, int nDayLimit);
	BOOL DeleteExistFolder( CString strFileRoot );

	void SaveError(int iPositionNo, int nCode, CString strContent, int iHeavy); // iHeavy = 0 light alarm // 1 heavy alarm

	CRITICAL_SECTION critical_ListLog;
	CStringList m_ListLog_Event;
	CStringList m_ListLog_Teach;
	CString m_strLogAdd;

	BOOL m_bLogEngineStart;
	BOOL m_bWriteLogStart;
	BOOL m_bDeleteLogStart;

	int m_nDayLimit_Log;
	int m_iPositionNo_Default;	// iPositionNo 입력이 없을 시, 기본값 저장.

	CString m_strRootFolderName;
	CString m_strPositionName[10];

	DECLARE_MESSAGE_MAP()
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};
