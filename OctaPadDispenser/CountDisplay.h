#pragma once

#include "Control_ETC\\Control_ReportCtrl\\ReportCtrl.h"
#include "afxcmn.h"

// CCountDisplay 대화 상자입니다.

class CCountDisplay : public CDialog
{
	DECLARE_DYNAMIC(CCountDisplay)

public:
	CCountDisplay(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CCountDisplay();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_COUNT_DISPLAY };

protected:
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnTvnSelchangedTree1(NMHDR *pNMHDR, LRESULT *pResult);

	CReportCtrl m_ctrlListCount;
	CTreeCtrl m_ctrlDateTree;
	CReportCtrl m_ctrlListTeach;

	CString SelItem;
	void DisplayList();
};
