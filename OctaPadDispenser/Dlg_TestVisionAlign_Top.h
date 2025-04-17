#pragma once


// CDlg_TestVisionAlign_Top 대화 상자입니다.

class CDlg_TestVisionAlign_Top : public CDialog
{
	DECLARE_DYNAMIC(CDlg_TestVisionAlign_Top)

public:
	CDlg_TestVisionAlign_Top(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_TestVisionAlign_Top();

	int	m_iHeadNo;		// 현재 설정 중인 Head 번호

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENU_TEST_VISION_ALIGN_TOP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonCamLiveOff();
	afx_msg void OnBnClickedButtonLiveon();
	afx_msg void OnBnClickedButtonMarkSetting();
	afx_msg void OnBnClickedButtonMarkFind();
	afx_msg void OnBnClickedButtonLoadImg();
	afx_msg void OnBnClickedButtonSaveImg();
	afx_msg void OnBnClickedButtonManCamOpen();
	afx_msg void OnBnClickedButtonGetModelList();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedButtonPause();
	afx_msg void OnBnClickedButtonRestart();
	afx_msg void OnPaint();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};
