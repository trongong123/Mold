#pragma once

#define LOG_DISPLAY_ERROR		0
#define LOG_DISPLAY_ERROR_COUNT	1
#define LOG_DISPLAY_LASER		2

#include "Control_ETC/3DBtnEnh/BtnEnh.h"

typedef struct _LOG_ERROR_COUNT_LIST {
	int			iLineCount;
	CString		strLog[200];
	int			iCount[200];
} LOG_ERROR_COUNT_LIST;

// CDlg_Log 대화 상자입니다.

class CDlg_Log : public CDialog
{
	DECLARE_DYNAMIC(CDlg_Log)

public:
	CDlg_Log(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_Log();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_LOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();

	CComboBox m_comboLog_Year;
	CComboBox m_comboLog_Month;
	CComboBox m_comboLog_Day;

	CTime m_CurrentTime;
	CFont m_cFontStyle;

	int m_iLogDisplayType;	// LOG_DISPLAY_ERROR, LOG_DISPLAY_LASER

	LOG_ERROR_COUNT_LIST m_ErrorCountList;

	BOOL DisplayLogFile_Error(int nYear, int nMonth, int nDay);
	BOOL DisplayLogFile_Error_Count(int nYear, int nMonth, int nDay);
	BOOL DisplayLogFile_Laser(int nYear, int nMonth, int nDay);

	CListBox m_List_Log_Error;
	CListBox m_List_Log_Count;

	DECLARE_EVENTSINK_MAP()
	void ClickEbtnLogClose();
	void ClickEbtnLogSelectError();
	void ClickEbtnLogSelectLaser();
//	void ClickEbtnLogTest();
	void ClickEbtnLogDayUp();
	void ClickEbtnLogDayDown();
	void ClickEbtnLogSelectErrorCount();
};
