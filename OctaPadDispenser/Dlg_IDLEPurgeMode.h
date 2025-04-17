#pragma once


#include "Control_ETC/3DBtnEnh/BtnEnh.h"

class CDlg_IDLEPurgeMode : public CDialog
{
	DECLARE_DYNAMIC(CDlg_IDLEPurgeMode)

public:
	CDlg_IDLEPurgeMode(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_IDLEPurgeMode();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DLG_IDLE_PURGE_MODE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	DECLARE_EVENTSINK_MAP()

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Variable --------------------------//

	BOOL m_bShowDlg;
	CBtnEnh m_ctrlElblTilte;

	CBtnEnh m_ctrlElblHeadSelect[NOZZLE_MAX];
	CBtnEnh m_ctrlElblTime;
	CBtnEnh m_ctrlElblCount;

	CBtnEnh m_ctrlElblRemovalAmount[NOZZLE_MAX];



	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Function --------------------------//	
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

	void DisplayTimeCount();

	void DisplayTotalUsedAmount(int iHeadNo, double dUsedAmount);
	void SetInitDlg();
	void SetCloseDlg();
	
	void ClickEbtnStopClose();

	

	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

};
