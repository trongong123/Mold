#pragma once


// CDlg_DataMotorVel 대화 상자입니다.

class CDlg_DataMotorVel : public CDialog
{
	DECLARE_DYNAMIC(CDlg_DataMotorVel)

public:
	CDlg_DataMotorVel(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_DataMotorVel();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DATA_MOTOR_VELOCITY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	DECLARE_EVENTSINK_MAP()
	void ClickElblGeneralVel();
	void ClickElblGeneralAcc();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	void ClickEbtnMotorVelClose();
	virtual BOOL OnInitDialog();
	void ClickEbtnMotorVelSave();
};
