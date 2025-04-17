#pragma once

#include "Dlg_MessageBox.h"

// CDlg_HandlerManualMotion 대화 상자입니다.

class CDlg_HandlerManualMotion : public CDialog
{
	DECLARE_DYNAMIC(CDlg_HandlerManualMotion)

public:
	CDlg_HandlerManualMotion(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_HandlerManualMotion();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_MANUAL_MOTION };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	DECLARE_EVENTSINK_MAP()
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL DestroyWindow();

	afx_msg void OnTimer(UINT_PTR nIDEvent);


	void ClickEbtnHandlerManualClose();
	void ClickEbtnViewManualMaint();
	void ClickEbtnViewManualNozzleChange();
	void ClickEbtnViewManualDipping();
	void ButtonActivation(BOOL bActvation);

	void Display_DispDoneData(int iHeadNo);

	BOOL ResetDisplayData();

	BOOL m_bTimeStart[2];
	DWORD m_dwStartTime;
	double m_dCurrentTime;

	int	m_iHeadNo;		// 현재 설정 중인 Head 번호
	BOOL m_bPurgeStopBtnClicked;

	CBtnEnh m_ctrlBTN_Manual_Ready;
	CBtnEnh m_ctrlBTN_Manual_Change;
	CBtnEnh m_ctrlBTN_Manual_Dipping;
	CBtnEnh m_ctrlBTN_Manual_Purge;

	CBtnEnh m_ctrlELblHeadSelect[4];

	CBtnEnh m_ctrlElblView_SimLaserResult[NOZZLE_MAX];
	CBtnEnh m_ctrlElblView_SimLaserRangeMin;
	CBtnEnh m_ctrlElblView_SimLaserRangeMax;
	CBtnEnh m_ctrlBTN_Sim_Laser_Prev;
	CBtnEnh m_ctrlBTN_Sim_Laser_Next;
	CBtnEnh m_ctrlBTN_Sim_Laser_Measure;
	CBtnEnh m_ctrlBTN_Sim_Disp_Point_Prev;
	CBtnEnh m_ctrlBTN_Sim_Disp_Point_Next;
	CBtnEnh m_ctrlBTN_Sim_Disp_Point_Move;
	CBtnEnh m_ctrlBTN_Sim_Disp_Step_Prev;
	CBtnEnh m_ctrlBTN_Sim_Disp_Step_Next;
	CBtnEnh m_ctrlBTN_Sim_Disp_Step_Move;

	CBtnEnh m_ctrlElblView_Purge_Time;

	CBtnEnh m_ctrlElbl_DispDone[16];

	int m_nLast_SeqNo;
	BOOL m_bMonitorMoveLock;

	int m_nPoint_Last_SeqNo;
	BOOL m_bDispPoint_MonitorMoveLock;

	int m_nStep_Last_SeqNo;
	BOOL m_bDispStep_MonitorMoveLock;

	void ClickEbtnViewManualPurge();

	void SimGapPointMove(int nDirection);
	void SimDispPointMove(int nDirection);
	void SimDispStepMove(int nDirection);

	void UpdateHeadSelectData();
	BOOL Timer_Area_Check();
	void ClickEbtnViewManualPurgeStop();
	void ClickEbtnViewSimLaserMeasurement();
	void ClickEbtnViewSimLaserPrevious();
	void ClickEbtnViewSimLaserNext();
	void ClickEbtnViewSimDispPointMove();
	void ClickEbtnViewSimDispPointNext();
	void ClickEbtnViewSimDispPointPrevious();
	void ClickEbtnViewSimDispStepNext();
	void ClickEbtnViewSimDispStepPrevious();
	void ClickEbtnViewSimDispStepMove();
	void ClickElblSimLaserCurrentPoint();
	void ClickElblViewPurgeTimeSet();
	void ClickEbtnManualPurge();
	void ClickEbtnManualLaserZero();
	void ClickEbtnManualNozzleTouch();
	void ClickEbtnManualJigZAlign();
	void ClickEbtnManualNozzleCenter();
	void ClickElblManualHeadSelect();
	void ClickEbtnHeadNumUp();
	void ClickEbtnHeadNumDown();
	void ClickEbtnDispDonePoint();
	void ClickElblSimDispCurrentPoint();
	void ClickElblViewDispensingDoneReset();

	void ClickEbtnViewManualDispensingControl();
	void ClickEbtnViewManualJigClampControl();

	void ClickEbtnManualBalance_H1H3();
	void ClickEbtnManualBalance_H2H4();
};
