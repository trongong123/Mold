#pragma once


// CDlg_DataJogVel 대화 상자입니다.

class CDlg_DataJogVel : public CDialog
{
	DECLARE_DYNAMIC(CDlg_DataJogVel)

public:
	CDlg_DataJogVel(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_DataJogVel();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DATA_JOG_VELOCITY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	DECLARE_EVENTSINK_MAP()
	void ClickEbtnJogVelClose();

	void ClickElblDataJogVel();
	void ClickElblDataJogAcc();
	void ClickEbtnJogVelSave();
	void ClickElblDataJogVel_Axis();
};
