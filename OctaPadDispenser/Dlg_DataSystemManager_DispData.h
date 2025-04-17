#pragma once


// CDlg_DataSystemManager_DispData 대화 상자입니다.

class CDlg_DataSystemManager_DispData : public CDialog
{
	DECLARE_DYNAMIC(CDlg_DataSystemManager_DispData)

public:
	CDlg_DataSystemManager_DispData(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_DataSystemManager_DispData();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DATA_SYSTEM_MANAGER_DISP_DATA };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	DECLARE_EVENTSINK_MAP()

	void ClickHeadUse();
	void ClickDispPress();
	void ClickDispInfo();
	void ClickSyringeAmount();
	void ClickElblDispDataManualPurgeTime();
	void ClickElblDispDataAutoStartPurgeEnable();
	void ClickElblDispDataAutoStartPurgeTime();

	void ClickElblDispDataAutoStartNiddleCleanEnable();
	void ClickElblDispDataAutoStartNiddleCleanCycle();
	void ClickElblDispDataAutoStartNiddleCleanShiftDist();
	void ClickElblDispDataAutoStartNiddleCleanShiftCnt();

	void ClickElblDispDataEnableIdlePurge();
	void ClickElblDispDataIdlePurgeCount();
	void ClickElblDispDataIdlePurgeCycleTime();

	void ClickElblDispDataEnableVacAirCheck();

// 	void ClickElblDispDataIdlePurgeEnable();
// 	void ClickElblDispDataIdlePurgeIdleTime();
// 	void ClickElblDispDataIdlePurgeTime();
	void ClickElblDispDataAutoStartPurgeCycle();
	void ClickElblDispDataDippingOffsetCol();
	void ClickElblDispDataDippingOffsetInterval();
	void ClickElblDispDataLowVac1();
	void ClickElblDispDataLowVac2();
	void ClickElblDispDataLowVac3();
	void ClickElblDispDataLowVac4();
	void ClickElblDispDataSuckBack1();
	void ClickElblDispDataSuckBack2();
	void ClickElblDispDataSuckBack3();
	void ClickElblDispDataSuckBack4();
	void ClickElblDispDataDispensingVacEnable();
	void ClickElblDispWarningAmountEnable();
	void ClickElblDispDataMoldSpec();

	
public:
	void ButtonActivation();
	
	void ClickElblDispDataNiddlePitch();
	void ClickElblDispDataLaserMeasureDirection();
};
