#pragma once


#include "DefGraphic.h"
#include "Control_ETC/3DBtnEnh/BtnEnh.h"

class CDlg_HandlerSPDDIOControl : public CDialog
{
	DECLARE_DYNAMIC(CDlg_HandlerSPDDIOControl)

public:
	CDlg_HandlerSPDDIOControl(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_HandlerSPDDIOControl();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_IO_CONTROL_FAS };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	DECLARE_EVENTSINK_MAP()
	

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Variable --------------------------//
	

	CBtnEnh m_LedSigInput_P[9];
	CBtnEnh m_LedSigOutput_P[9];
	CBtnEnh m_SigNameInput_P[9];
	CBtnEnh m_SigNameOutput_P[9];



	CBtnEnh m_LedSigInput_G[7];
	CBtnEnh m_LedSigOutput_G;
	CBtnEnh m_SigNameInput_G[7];
	CBtnEnh m_SigNameOutput_G;


	CBtnEnh m_TitleName[2];	//0: P, 1: G
	int m_iSelGroupNum[2];	//0: P, 1: G



	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////

public:
	//////////////////////////////////////////////////////////////////////////
	//---------------------------- Basic Function --------------------------//	
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();


	void ClickEbtnSPDDioDlgClose();
	void EBtnClickedChangePage_P();
	void EBtnClickedChangePage_G();

	void Display_IO_List(int nType, int iGruopNo);
	void UpdateDisplay(int nType, int iGruopNo); 


	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedBttnOut_P();
	afx_msg void OnBnClickedBttnOut_G();

	//--------------------------------- END --------------------------------//
	//////////////////////////////////////////////////////////////////////////
};
