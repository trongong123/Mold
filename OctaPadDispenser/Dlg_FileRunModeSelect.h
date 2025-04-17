#pragma once


// CDlg_FileRunModeSelect 대화 상자입니다.

class CDlg_FileRunModeSelect : public CDialog
{
	DECLARE_DYNAMIC(CDlg_FileRunModeSelect)

public:
	CDlg_FileRunModeSelect(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_FileRunModeSelect();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENU_RUN_MODE_SELECT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	DECLARE_EVENTSINK_MAP()
	void ClickEbtnMenuRunModeSelectClose();
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	void ClickEbtnMenuRunMode();
};
