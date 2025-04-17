#pragma once


// CDlg_Keyboard 대화 상자입니다.

class CDlg_Keyboard : public CDialog
{
	DECLARE_DYNAMIC(CDlg_Keyboard)

public:
	CDlg_Keyboard(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_Keyboard();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_KEYBOARD };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()


public:
	afx_msg void OnButton();
	afx_msg void OnClear();
	afx_msg void OnEnt();
	afx_msg void OnCancel();
	afx_msg void OnBs();

public:
	//	void ChangeLanguage();	
	//	void SetCapture(int iControlID);

	CString m_strNewData;
	CString m_strOldData;
	void AddText(CString str);

	CString	m_strEditOldData;
	CString	m_strEdit;
};
