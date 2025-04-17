#pragma once


#include "Control_ETC/3DBtnEnh/BtnEnh.h"

class CDlg_Keyboard_New : public CDialog
{
	DECLARE_DYNAMIC(CDlg_Keyboard_New)

public:
	CDlg_Keyboard_New(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_Keyboard_New();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_KEYBOARD_NEW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	DECLARE_EVENTSINK_MAP()

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Variable --------------------------//

	CString m_strNewData;
	CString m_strOldData;

	CBtnEnh m_ctrlElblOldData;
	CBtnEnh m_ctrlElblNewData;



	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Function --------------------------//	
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

	void AddText(CString str);

// 	afx_msg void OnButton();
// 	afx_msg void OnClear();
// 	afx_msg void OnEnt();
// 	afx_msg void OnCancel();
// 	afx_msg void OnBs();
	

	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////
};
