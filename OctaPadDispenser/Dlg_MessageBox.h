#pragma once


// CDlg_MessageBox 대화 상자입니다.

class CDlg_MessageBox : public CDialog
{
	DECLARE_DYNAMIC(CDlg_MessageBox)

public:
	CDlg_MessageBox(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_MessageBox();


	virtual BOOL OnInitDialog();

	CString	strMessage;		// message string
	BOOL bMessageOK;  // OK or Cancel

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MESSAGE_BOX };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonOk();
	afx_msg void OnBnClickedButtonCancel();
};
