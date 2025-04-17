#pragma once


// CDlg_DataSystemManager_SysData 대화 상자입니다.

class CDlg_DataSystemManager_SysData : public CDialog
{
	DECLARE_DYNAMIC(CDlg_DataSystemManager_SysData)

public:
	CDlg_DataSystemManager_SysData(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_DataSystemManager_SysData();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DATA_SYSTEM_MANAGER_SYS_DATA };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	DECLARE_EVENTSINK_MAP()

public:
	CFont m_Font;
	int m_nComportNum[4];
	CComboBox m_ctrlCmbComport[4];
	BOOL	m_bComportSetEnable;

	void Func_Init_CMB_Box();
	void UpdateDisplay();
	void ClickElblSysDataComportEnable();
	afx_msg void OnCbnSelchangeComboComport();


	void ClickAutoResetTime();
	void ClickAutoReset();
	void ClickLaserSpec();
	void ClickNdlSpec();
	void ClickFlowRate();
	void ClickElblSysDataFlowRateCycle();

	void UpdateResetTime();
	void ClickElblSysDataJigSensorUse();
	void ClickElblSysDataJigSensorUseOnly13();
	void ClickElblSysDataEpoxySensorUse();
	void ClickElblSysDataAreaSensorType();
	void ClickElblSysDataAreaSensorCheckcount();

	void ClickElblSysDataBarcodeInfo();
	void ClickElblSysDataSeqDoneBuzzer();

	
};