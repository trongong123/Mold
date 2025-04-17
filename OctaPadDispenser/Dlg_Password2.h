#pragma once


// CDlg_Password 대화 상자입니다.

class CDlg_Password : public CDialog
{
	DECLARE_DYNAMIC(CDlg_Password)

public:
	CDlg_Password(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_Password();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_PASSWORD };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:

	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Variable --------------------------//
	CFont m_cFontStyle[2];
// 	CBrush	m_BackBrush;
// 
// 	CEdit		m_ctrlID;
// 	CString		m_strID;
// 	CEdit		m_ctrlPassword;
	CString     m_strPassword;
	CString		m_strPath;

	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////




public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Function --------------------------//
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

	void Func_Init_BtnStyle();

// 	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
// 	afx_msg void OnBnClickedBtnLogin();
// 	afx_msg void OnBnClickedBtnLogout();
// 	afx_msg void OnBnClickedBtnNewPassword();
// 	afx_msg void OnBnClickedCancel();
// 
// 	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
// 	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

//	afx_msg void OnBnClickedBtnPasswordChange();
//	afx_msg void OnBnClickedBtnInputPassword();
	afx_msg void OnBnClickedBtnPasswordOk();
	afx_msg void OnBnClickedBtnPassword6();
};
