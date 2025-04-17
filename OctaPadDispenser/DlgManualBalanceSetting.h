#pragma once


#include "Control_ETC/3DBtnEnh/BtnEnh.h"

class CDlgManualBalanceSetting : public CDialog
{
	DECLARE_DYNAMIC(CDlgManualBalanceSetting)

public:
	CDlgManualBalanceSetting(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlgManualBalanceSetting();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DLG_MANUAL_BALANCE_SETTING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	DECLARE_EVENTSINK_MAP()

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Variable --------------------------//
	int m_iHeadNo;
	double m_dCurrentMeausredata;

	BOOL m_bSpecIn;

	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Function --------------------------//	
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();


	void UpdateDisplayData();
	void CalculatorBalanceData(double dCurData);


	void ClickEbtnSave();
	void ClickEbtnClose();



	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////
};
