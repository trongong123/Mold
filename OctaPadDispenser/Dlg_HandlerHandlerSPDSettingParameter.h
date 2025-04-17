#pragma once


#include "Control_ETC/3DBtnEnh/BtnEnh.h"

class CDlg_HandlerHandlerSPDSettingParameter : public CDialog
{
	DECLARE_DYNAMIC(CDlg_HandlerHandlerSPDSettingParameter)

public:
	CDlg_HandlerHandlerSPDSettingParameter(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_HandlerHandlerSPDSettingParameter();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_TEACH_SPD_SETTING_PARAMETER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	DECLARE_EVENTSINK_MAP()

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Variable --------------------------//

	int m_iHeadNo;

	CBtnEnh m_ctrlChkHead[3];






	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Function --------------------------//
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();


	void CEBtnClickedDropCondition();
	void CEBtnClickedPumpCondition();
	void CEBtnClickedBubbleRemovalCondition();
	void CEBtnClickedDummyDropCondition();

	void CEbtnClickedClose();

	void UpdateDisplayData();

	void CEBtnClickedCopyParam();




	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////
};
