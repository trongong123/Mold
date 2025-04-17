#pragma once

class CProcessMain
{
public:
	CProcessMain();
	virtual ~CProcessMain();

public:
	UINT m_nThreadIndex;

	CTime StartTime;
	CTime CurrentTime;

	DWORD	m_dwIdleTimeStart;
	double	m_dIdleTimeCur;
	int		m_nIdleCount;

	BOOL m_bTrayReadyPosi;				// Tray Ready 저장 변수

	BOOL m_bDualStartBtnClicked;			// Start 버튼 저장 변수
	BOOL m_bTrayChangeBtnClicked;		// TrayChange 버튼 저장 변수
	//BOOL m_bHomeBtnClicked;			// Home 버튼 저장 변수
	BOOL m_bStartBtnClicked;			// Start 버튼 저장 변수
	BOOL m_bStopBtnClicked;				// Stop 버튼 저장 변수
	BOOL m_bMeasureBtnClicked;		// Measurebtn 버튼 저장 변수
	BOOL m_bNozzleCleanBtnClicked;		// NozzleCleanbtn 버튼 저장 변수
	BOOL m_bDummyDispBtnClicked;		// Dummy Dispensing btn 버튼 저장 변수
	BOOL m_bTrayChangeManual;


	BOOL bDispDone[NOZZLE_MAX][100];	// 도포 리페어를 위한, 도포 작업 완료 정보 저장 변수

	BOOL m_bDispensingComplete;

	BOOL m_bTransWait;
	int	 m_nUsedHead;
	int	 m_nDispensingHeadNo;    
	int  m_nPatNo;
	BOOL m_bAutoAlarm[NOZZLE_MAX];

	BOOL m_bLoadWaitingStop;

	BOOL m_bAutoDlg;

	BOOL m_bHeadError[NOZZLE_MAX];
	BOOL m_bUseHeadSelect[NOZZLE_MAX];
	BOOL m_bDisp_On_Off[NOZZLE_MAX];
	BOOL m_bBalanceSpecOK[NOZZLE_MAX];

	int m_nNiddleCleanCount;
	int m_nNiddleShiftCount;

	BOOL m_bEQ_Running;

	DWORD m_dwWorkStartTactTime;

	int	 m_nGapMeasurePoint;

	BOOL m_bFirstStart;

	int m_nRunMode;


	//Balance 변수
	int		 m_nMeasureHead;
	int		 nBalanceStableCnt;
	double	 m_dFirstData;
	double	 m_dSecondData;
	double   m_dRecentData;
	BOOL     m_bBalanceStableFirstflag;
	BOOL     m_bBalanceStableSecondflag;
	BOOL     TimerOver;
	int      nTimerCount;
	BOOL	 bBalRuning;
	BOOL	 bAdjust;
	//BOOL     ExitFlag;
	BOOL	 bAdjustComplete[NOZZLE_MAX];

	BOOL	m_bMesuredDataDisplayEnable;	//	측정data를 표시하기를 원하면 true
	BOOL	m_bMesuredDataSaveCompleted;	// 측정 data 저장이 완료된 다음에 Display 할 필요가 있으므로...

	int		nLoopCount;
	int		nDataSpecInCount;	
	double	m_dCurrentData[2];
	double  m_dPreviousData[2];
//	double	m_dCurrentData;
//	double  m_dPreviousData;

	BOOL    bGridView;

	BOOL	bTactTimeApply;

	BOOL    bStepMode;
	BOOL	bMeasureAll;
	BOOL	bMeasureComplete[NOZZLE_MAX];
	BOOL	bInitDispensing[NOZZLE_MAX];

	BOOL	bExchangeMode;

	BOOL	bCalibrationComplete[NOZZLE_MAX][5];
	BOOL	bManualClean;
	BOOL    bLaserAlarmDisplay;
	int		bPreviousCleanJob; //0 : Laser, 1: Loading, 2: Exchange 3: DISP_CONVEYOR_LOAD_CONDITION_CHECK_START, 4: Auto Start Button

	BOOL    bDummyDisp_AutoStart;  //0 : Manual + idle  ,  1 : Auto
	BOOL	bDummyDisp_Manual;	// 메뉴얼 더미 토출일 경우 지그 감지 안함.
	BOOL    bDummyDisp_Idle;

	BOOL	bAutoMeasure; //1 : Auto, 0: Manual

	int     nJigStatus[NOZZLE_MAX]; //0 : Disable, 1 : Ready, 2 : PASS, 3 : Mark Fail, 4 : Edge Fail, 5 : Height Fail, 6 : Vac Fail, 7 : Dispensing Fail

	BOOL    m_bUse_or_Not[NOZZLE_MAX];
	BOOL    m_bStatusInit[NOZZLE_MAX];

	BOOL    bBuzzerInit;

private:
	HWND m_hThread;
	CWinThread *m_pThread;

public:

	BOOL Func_MC_DualStartBtnClicked();
	void Func_MC_StopBtnClicked();
    // void Func_MC_Change_Dummy_BtnClicked();
	BOOL Func_MC_TrayChangeBtnClicked();
	BOOL Func_MC_MeasureBtnClicked();
	BOOL Func_MC_HomeBtnClicked();
	BOOL UpdateTrayStatus();
	BOOL Func_MC_NozzleCleanBtnClicked();
	BOOL Func_MC_Dummy_Disp_BtnClicked();

	void run_thread();
	void kill_thread();
	void Processing(void *pParentWnd);
	BOOL Processing_Start(void *pParentWnd);
};