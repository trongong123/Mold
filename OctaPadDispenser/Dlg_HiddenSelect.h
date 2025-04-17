#pragma once


// CDlg_HiddenSelect 대화 상자입니다.

class CDlg_HiddenSelect : public CDialog
{
	DECLARE_DYNAMIC(CDlg_HiddenSelect)

public:
	CDlg_HiddenSelect(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_HiddenSelect();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_HIDDEN_SELECT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	DECLARE_EVENTSINK_MAP()

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Variable --------------------------//

	int m_iHiddenSelectNo;




	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Function --------------------------//
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();


	void ClickedModeSelect();


	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////
};
