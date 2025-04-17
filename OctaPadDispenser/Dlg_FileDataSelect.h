#pragma once


// CDlg_FileDataSelect 대화 상자입니다.

class CDlg_FileDataSelect : public CDialog
{
	DECLARE_DYNAMIC(CDlg_FileDataSelect)

public:
	CDlg_FileDataSelect(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_FileDataSelect();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_DATA_SELECT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	DECLARE_EVENTSINK_MAP()
	void ClickEbtnMenuDataSelectModel();
	void ClickEbtnMenuDataSelectModeldata();
	virtual BOOL OnInitDialog();
	void ClickEbtnMenuModelSelectClose();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	void ClickEbtnMenuDataSelectSystemManager();
	void ClickEbtnMenuDataSelectMotorVel();
	void ClickEbtnMenuDataSelectJogVel();
};