#pragma once


// CDlg_TenKey 대화 상자입니다.

class CDlg_TenKey : public CDialog
{
	DECLARE_DYNAMIC(CDlg_TenKey)

public:
	CDlg_TenKey(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_TenKey();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

// 대화 상자 데이터입니다.
	enum { IDD = IDD_TENKEY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnButton();
	afx_msg void OnClear();
//	afx_msg void OnEnt();
	afx_msg void OnCancel();
	afx_msg void OnBs();
	afx_msg void OnButtonPm();



public:
	CString m_strNewData;
	CString m_strOldData;
	void AddText(CString str);

	CString	m_strEditOldData;
	CString	m_strEdit;
	DECLARE_EVENTSINK_MAP()
	void ClickBtnKeyOk();
};
