#pragma once

#include "Control_ETC/3DBtnEnh/BtnEnh.h"


// CDlg_Auto_CountReset_Time 대화 상자입니다.

class CDlg_Auto_CountReset_Time : public CDialog
{
	DECLARE_DYNAMIC(CDlg_Auto_CountReset_Time)

public:
	CDlg_Auto_CountReset_Time(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_Auto_CountReset_Time();

	void UpdateResetTime();

	CComboBox m_ctrlCmb_ResetTime[2];
	CBtnEnh m_ctrl_ResetTimeDisplay;

	int m_iResetTime_Hour;
	int m_iResetTime_Minute;
	CString m_strReturn;



	// 대화 상자 데이터입니다.
	enum { IDD = IDD_AUTO_COUNT_RESET_TIME };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnCbnSelchangeComboAutoCountResetTimeHour();
	afx_msg void OnCbnSelchangeComboAutoCountResetTimeMinute();
};
