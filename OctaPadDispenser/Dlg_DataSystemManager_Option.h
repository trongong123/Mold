#pragma once


// CDlg_DataSystemManager_Option 대화 상자입니다.

class CDlg_DataSystemManager_Option : public CDialog
{
	DECLARE_DYNAMIC(CDlg_DataSystemManager_Option)

public:
	CDlg_DataSystemManager_Option(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_DataSystemManager_Option();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DATA_SYSTEM_MANAGER_OPTION };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	DECLARE_EVENTSINK_MAP()

	void ClickOption();
//	void ClickEbtnTextLaser();
//	void ClickOptionComPort();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDestroy();
};
