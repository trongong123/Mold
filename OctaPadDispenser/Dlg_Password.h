#pragma once
#include "afxwin.h"
#include "CLabelControl.h"
#include "Control_ETC/3DBtnEnh/BtnEnh.h"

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

	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnPassword0();
	afx_msg void OnBnClickedBtnPassword1();
	afx_msg void OnBnClickedBtnPassword2();
	afx_msg void OnBnClickedBtnPassword3();
	afx_msg void OnBnClickedBtnPassword4();
	afx_msg void OnBnClickedBtnPassword5();
	afx_msg void OnBnClickedBtnPassword6();
	afx_msg void OnBnClickedBtnPassword7();
	afx_msg void OnBnClickedBtnPassword8();
	afx_msg void OnBnClickedBtnPassword9();
	afx_msg void OnBnClickedBtnPasswordClear();
	afx_msg void OnBnClickedBtnPasswordOk();

	void Func_Init_BtnStyle();

	//CLabelControl m_ctrlInputData1;

	CFont m_cFontStyle[2];

	BOOL m_bPasswordOkFlag;	// 패스워드 Check Pass 여부 저장 변수

	afx_msg void OnBnClickedBtnPasswordChange();
	CBtnEnh m_ctrlTitle;
	//	CBtnEnh m_ctrlTitlePassword;


	virtual BOOL DestroyWindow();
};
