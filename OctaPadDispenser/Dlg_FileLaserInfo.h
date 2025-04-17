#pragma once


// CDlg_FileLaserInfo 대화 상자입니다.

class CDlg_FileLaserInfo : public CDialog
{
	DECLARE_DYNAMIC(CDlg_FileLaserInfo)

public:
	CDlg_FileLaserInfo(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_FileLaserInfo();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENU_FILE_LASER_INFO };

public:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	int	m_iHeadNo;		// 현재 설정 중인 Head 번호
	BOOL m_bTeachChanged;

protected:
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedOk();
};
