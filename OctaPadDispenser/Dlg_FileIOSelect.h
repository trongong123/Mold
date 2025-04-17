#pragma once


// CDlg_FileIOSelect 대화 상자입니다.

class CDlg_FileIOSelect : public CDialog
{
	DECLARE_DYNAMIC(CDlg_FileIOSelect)

public:
	CDlg_FileIOSelect(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_FileIOSelect();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_IO_SELECT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	DECLARE_EVENTSINK_MAP()

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Variable --------------------------//






	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Function --------------------------//	
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();


	void ClickEbtnIOSelectClose();
	void ClickEbtnSelectMenu();


	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////
	
};
