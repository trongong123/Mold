#pragma once


// CDlg_FileRecipePathGragh 대화 상자입니다.

class CDlg_FileRecipePathGragh : public CDialog
{
	DECLARE_DYNAMIC(CDlg_FileRecipePathGragh)

public:
	CDlg_FileRecipePathGragh(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_FileRecipePathGragh();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENU_FILE_RECIPE_PATH_GRAGH };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	public:
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();

	float m_CResize;
	float m_CShift_X;
	float m_CShift_Y;
};
