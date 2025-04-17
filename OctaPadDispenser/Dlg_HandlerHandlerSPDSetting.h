#pragma once

#include "Control_ETC/3DBtnEnh/BtnEnh.h"
#include "Dlg_MessageBox_Normal.h"

// CDlg_HandlerHandlerSPDSetting 대화 상자입니다.

class CDlg_HandlerHandlerSPDSetting : public CDialog
{
	DECLARE_DYNAMIC(CDlg_HandlerHandlerSPDSetting)

public:
	CDlg_HandlerHandlerSPDSetting(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_HandlerHandlerSPDSetting();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_TEACH_SPD_SETTING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	DECLARE_EVENTSINK_MAP()

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Variable --------------------------//
	int m_nPageNo;

	int m_nSPDStep;
	
	BOOL m_bWorkStart;
	BOOL m_bWorkStop;
	BOOL m_bWorkEnd;

	CString m_strWorkStatus;

	CDlg_MessageBox_Normal* Dlg_MessageBox;

	CBtnEnh m_ctrlProgressWorking;
	int m_nProgressVal;




	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Function --------------------------//
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

	void UpdateDisplayTitle(int iHeadNo);
	void SPDSequeance_PumpAssemble(int iHeadNo, BOOL bAssembleEnable);
	void SPDSequeance_DummyDrop(int iHeadNo);
	void SPDSequeance_BubbleRemoval(int iHeadNo);

	void EBtnClickedChangePage();
	void EBtnClickedParamSetting();

	void EBtnClickedMove();
// 	void EBtnClickedSave();

	void EBtnClickedJogMove();
	void EBtnClickedServoOn();
	void EBtnClickedHome();
	void EBtnClickedAlarm();
	void EBtnClickedCYLControl();
	void EBtnClickedSelectDist();

	void EBtnClickedPumpAssemble();
// 	void EBtnClickedDummyDrop();

	void EBtnClickedWorkStatusStop();
	
	void DisplayWorkStatus();

	afx_msg void OnTimer(UINT_PTR nIDEvent);




	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////
};
