#pragma once

class CProcessDisp
{
public:
	CProcessDisp();
	virtual ~CProcessDisp();

public:
	UINT	m_nThreadIndex;
//	int		m_iHeadNo;						// 현재 설정 중인 Head 번호
	int		m_iTrayNo[HEAD_MAX];
	int		m_iTraySequenceNo[HEAD_MAX];

	CTime	StartTime[HEAD_MAX];
	CTime	CurrentTime[HEAD_MAX];

	CTime	StartSuctionTimeCheck;
	CTime	CurrentSuctionTimeCheck;

	DWORD	m_dwTotalTimeStart;
	DWORD	m_dwTactTimeStart;
	double	m_dTactTimeCur[10];
	double  m_dWorkTime[2]; //tray work time 추가
	DWORD   m_dwTrayWorkTimeStart;
	double	m_dCurrentTactTime;

	DWORD	m_dwAirPurgeStartTime;
	double	m_dAirPurgeTime;

	double	m_dUPH;

	CTime	StartTime_NozzleCamLampIdle;	// Nozzle camera 용 Lamp 미사용 시작 시점 확인용

	int		m_iRepairCount;					// 검증 작업 후 재작업 한 횟수
	BOOL	m_bRepairPoint[DOTTING_MAX];	// 검증 작업 후 재작업 해야 할 지점

	int		m_NZL_Clean_Interval_Count[HEAD_MAX];

	DWORD	m_dwMeasurementTimeStart;
	double	m_dMeasurementTimeCur;

	int		m_nDummyDispCurCycleCnt_BeforeStart;

	int		m_nDispDropCount[NOZZLE_MAX];
	int		m_nDispErrorCount[NOZZLE_MAX];


	int			m_nBarcodeRst[NOZZLE_MAX];
	int			m_iRetryCnt;
	CString		m_strBarcodeData[NOZZLE_MAX];

private:
	HWND m_hThread;
	CWinThread *m_pThread;
//	pSharedMemory_t	m_pSharedData;	// SharedMemory 구조체 포인터
 
public:

	void run_thread();
	void kill_thread();
	void Processing(void *pParentWnd);
	void Processing_Align(void *pParentWnd);
	void Processing_EdgeInspection(void *pParentWnd);
	void Processing_WidthInspection(void *pParentWnd);
	void Processing_Laser(void *pParentWnd);
	void Processing_AllPathLaser(void *pParentWnd);
	void Processing_Disp_Drop(void *pParentWnd);
	void Processing_Disp_Line(void *pParentWnd);
	void Processing_Insp_Drop(void *pParentWnd);
	void Processing_Nzl_Clean(void *pParentWnd);
	void Processing_Tray_Change(void *pParentWnd);
	void Processing_Dipping(void *pParentWnd);
	void Processing_Conveyor_Load(void *pParentWnd);
	void Processing_Balance_Measure(void *pParentWnd);
	void Processing_Dummy_Disp(void *pParentWnd);
	void Processing_DryRun(void *pParentWnd);

	void CommFunc_BarcodeResultData(CTime nCurrentTime, int* nResult);
};