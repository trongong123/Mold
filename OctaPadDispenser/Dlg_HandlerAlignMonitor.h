#pragma once

// CDlg_HandlerAlignMonitor 대화 상자입니다.
#include "Dlg_MessageBox.h"

class CDlg_HandlerAlignMonitor : public CDialog
{
	DECLARE_DYNAMIC(CDlg_HandlerAlignMonitor)

public:
	CDlg_HandlerAlignMonitor(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_HandlerAlignMonitor();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENU_HANDLER_MONITOR };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:

	int	m_iHeadNo;		// 현재 설정 중인 Head 번호
	CEdit m_ctrlEdtLightAdjustValue;

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

	int m_nLast_TrayNo;
	int m_nLast_SeqNo;
	BOOL m_bMonitorMoveLock;

	void AlignMonitorMove(int nDirection);

	BOOL ResetDisplayData(int iHeadNo);

	void SetMonitorDrawText();

	afx_msg void OnBnClickedBtnHMonitorReviewMove();
	afx_msg void OnBnClickedBtnHMonitorLiveOn();
	afx_msg void OnBnClickedBtnHMonitorLivePause();
	afx_msg void OnBnClickedBtnHMonitorImageSave();
	afx_msg void OnBnClickedBtnHMonitorMarkFind();
	afx_msg void OnBnClickedBtnHMonitorSetDrawCenterLine();
	afx_msg void OnBnClickedBtnHMonitorSetDrawCircle();
	afx_msg void OnBnClickedBtnHMonitorSetDrawRectangle();
	afx_msg void OnBnClickedBtnHMonitorSetAlignLightAdjustValue();
	afx_msg void OnBnClickedBtnHMonitorAlignLampOn();
	afx_msg void OnBnClickedBtnHMonitorAlignLampOff();
	afx_msg void OnBnClickedBtnHMonitorDispManualShot();
	afx_msg void OnBnClickedBtnHMonitorXLeft();
	afx_msg void OnBnClickedBtnHMonitorXRight();
	afx_msg void OnBnClickedBtnHMonitorYFront();
	afx_msg void OnBnClickedBtnHMonitorYRear();
};