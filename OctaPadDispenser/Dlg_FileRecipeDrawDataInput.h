#pragma once


// CDlg_FileRecipeDrawDataInput 대화 상자입니다.

class CDlg_FileRecipeDrawDataInput : public CDialog
{
	DECLARE_DYNAMIC(CDlg_FileRecipeDrawDataInput)

public:
	CDlg_FileRecipeDrawDataInput(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_FileRecipeDrawDataInput();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENU_FILE_RECIPE_DRAW_DATA_INPUT };


public:
	BOOL m_bKeyInDataFlag;
	CString	m_strNewTeachingData;
	CString	m_strOldTeachingData;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();

	afx_msg void OnEnChangeEditKeyData();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnEnChangeEditKeyData2();
};
