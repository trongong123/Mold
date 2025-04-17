#pragma once


// CDlg_HandlerAlarmSetting 대화 상자입니다.

class CDlg_HandlerAlarmSetting : public CDialog
{
	DECLARE_DYNAMIC(CDlg_HandlerAlarmSetting)

public:
	CDlg_HandlerAlarmSetting(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_HandlerAlarmSetting();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENU_OPTION_ALARM_SETTING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

	afx_msg void OnBnClickedOk();

	BOOL m_bTeachChanged;

	CButton m_ctrlBtnTowerLampInitialize;
	CButton m_ctrlBtnTowerLampRun;
	CButton m_ctrlBtnTowerLampFinish;
	CButton m_ctrlBtnTowerLampStop;
	CButton m_ctrlBtnTowerLampEmergency;
	CButton m_ctrlBtnTowerLampHome;
	CButton m_ctrlBtnTowerLampError;

	afx_msg void OnBnClickedBtnHAlarmSettingInitialize();
	afx_msg void OnBnClickedBtnHAlarmSettingRun();
	afx_msg void OnBnClickedBtnHAlarmSettingFinish();
	afx_msg void OnBnClickedBtnHAlarmSettingStop();
	afx_msg void OnBnClickedBtnHAlarmSettingEmergency();
	afx_msg void OnBnClickedBtnHAlarmSettingHome();
	afx_msg void OnBnClickedBtnHAlarmSettingError();


	CComboBox m_ctrlCmbTowerLampInitializeRed;
	CComboBox m_ctrlCmbTowerLampInitializeYellow;
	CComboBox m_ctrlCmbTowerLampInitializeGreen;
	CComboBox m_ctrlCmbTowerLampInitializeBuzzer;

	CComboBox m_ctrlCmbTowerLampRunRed;
	CComboBox m_ctrlCmbTowerLampRunYellow;
	CComboBox m_ctrlCmbTowerLampRunGreen;
	CComboBox m_ctrlCmbTowerLampRunBuzzer;

	CComboBox m_ctrlCmbTowerLampFinishRed;
	CComboBox m_ctrlCmbTowerLampFinishYellow;
	CComboBox m_ctrlCmbTowerLampFinishGreen;
	CComboBox m_ctrlCmbTowerLampFinishBuzzer;

	CComboBox m_ctrlCmbTowerLampStopRed;
	CComboBox m_ctrlCmbTowerLampStopYellow;
	CComboBox m_ctrlCmbTowerLampStopGreen;
	CComboBox m_ctrlCmbTowerLampStopBuzzer;

	CComboBox m_ctrlCmbTowerLampEmergencyRed;
	CComboBox m_ctrlCmbTowerLampEmergencyYellow;
	CComboBox m_ctrlCmbTowerLampEmergencyGreen;
	CComboBox m_ctrlCmbTowerLampEmergencyBuzzer;

	CComboBox m_ctrlCmbTowerLampHomeRed;
	CComboBox m_ctrlCmbTowerLampHomeYellow;
	CComboBox m_ctrlCmbTowerLampHomeGreen;
	CComboBox m_ctrlCmbTowerLampHomeBuzzer;

	CComboBox m_ctrlCmbTowerLampErrorRed;
	CComboBox m_ctrlCmbTowerLampErrorYellow;
	CComboBox m_ctrlCmbTowerLampErrorGreen;
	CComboBox m_ctrlCmbTowerLampErrorBuzzer;

	// 수정일자 201602017 // 수정자 : 유건길S // 수정내용 : TowerLamp 작동 Time 추가
	CString m_strBuzzerTime;

	afx_msg void OnCbnSelchangeCmbHAlarmSettingInitializeRed();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingInitializeYellow();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingInitializeGreen();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingInitializeBuzzer();

	afx_msg void OnCbnSelchangeCmbHAlarmSettingRunRed();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingRunYellow();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingRunGreen();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingRunBuzzer();

	afx_msg void OnCbnSelchangeCmbHAlarmSettingFinishRed();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingFinishYellow();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingFinishGreen();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingFinishBuzzer();

	afx_msg void OnCbnSelchangeCmbHAlarmSettingStopRed();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingStopYellow();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingStopGreen();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingStopBuzzer();

	afx_msg void OnCbnSelchangeCmbHAlarmSettingEmergencyRed();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingEmergencyYellow();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingEmergencyGreen();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingEmergencyBuzzer();

	afx_msg void OnCbnSelchangeCmbHAlarmSettingHomeRed();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingHomeYellow();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingHomeGreen();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingHomeBuzzer();

	afx_msg void OnCbnSelchangeCmbHAlarmSettingErrorRed();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingErrorYellow();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingErrorGreen();
	afx_msg void OnCbnSelchangeCmbHAlarmSettingErrorBuzzer();

	// 수정일자 201602017 // 수정자 : 유건길S // 수정내용 : TowerLamp 작동 Time 추가
	afx_msg void OnEnUpdateEditHOperatorCallTime();
};
