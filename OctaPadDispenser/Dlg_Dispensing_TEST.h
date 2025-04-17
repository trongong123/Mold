#pragma once

#include "Dlg_Jog.h"
#include "Dlg_Jog2.h"

#include "Dlg_MessageBox.h"

// CDlg_Dispensing_TEST 대화 상자입니다.

class CDlg_Dispensing_TEST : public CDialog
{
	DECLARE_DYNAMIC(CDlg_Dispensing_TEST)

public:
	CDlg_Dispensing_TEST(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_Dispensing_TEST();

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_TEACH_DISPENSING_TEST };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	DECLARE_EVENTSINK_MAP()
//	void ClickEbtnMeasureClose();
	void ClickEbtnViewBalanceZero();
	CEdit m_ctrlEdtBalCurrentWeight;
	void ClickEbtnViewBalanceMeasure();
	void ClickEbtnViewBalanceMeasure2();
	void ClickEbtnViewBalanceZero2();
	CEdit m_ctrlEdtBalCurrentWeight1;

	///////////////////////////////////

	Dlg_Jog m_dlgJog; 
	CDlg_Jog2 m_dlgJog2; 
};
