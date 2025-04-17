#pragma once

//#include "Dlg_Jog.h"
#include "afxwin.h"

#include "Graphic_Cam_Overlay.h"

#include "Dlg_MessageBox.h"

#include "Control_ETC/3DBtnEnh/BtnEnh.h"

// CDlg_HandlerHandlerDispSetting 대화 상자입니다.

#define First_Dot_Point					1
#define Second_Dot_Point				2
#define Third_Dot_Point					3
#define Fourth_Dot_Point				4
#define Fifth_Dot_Point					5

class CDlg_HandlerHandlerDispSetting : public CDialog
{
	DECLARE_DYNAMIC(CDlg_HandlerHandlerDispSetting)

public:
	CDlg_HandlerHandlerDispSetting(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_HandlerHandlerDispSetting();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_TEACH_DISP_SETTING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL DestroyWindow();

	BOOL m_bTimeStart[3];
	DWORD m_dwStartTime;
	double m_dCurrentTime;

	int	m_iHeadNo;		// 현재 설정 중인 Head 번호
	//  [7/7/2016 TOP_CM]
	int m_iCameraHeadNo;
	BOOL m_bCalibMode;
	//  [8/17/2016 Administrator]
	int m_nPoint;//Align Dotting Point
	double m_dPoint_X[Fifth_Dot_Point];
	double m_dPoint_Y[Fifth_Dot_Point];
	double m_dPoint_X_Compare[Fifth_Dot_Point];
	double m_dPoint_Y_Compare[Fifth_Dot_Point];
	CPoint GetIntersection2Point(CPoint XY1, CPoint XY2);
	CPoint GetIntersection3Point(CPoint XY1, CPoint XY2, CPoint XY3);
	CPoint GetIntersection4Point(CPoint XY1, CPoint XY2, CPoint XY3, CPoint XY4);
	// Tab Control 관련 ///////////////
	//CTabCtrl m_TabHead;
	//CBitmap BmpTabImg2, BmpTabImg3;
	//CImageList ImgList2, ImgList3;
	///////////////////////////////////

	//CButton m_btnLaserZeroAutoCal;
	CBtnEnh	m_LedSigInput_Touch[4];
// 	CBtnEnh	m_LedSigInput_Touch2;
// 	CBtnEnh	m_LedSigInput_Touch3;
// 	CBtnEnh	m_LedSigInput_Touch4;

	CBtnEnh	m_LedSigInput_PumpAssy[4];

 	CBtnEnh	m_LedSigInput_Cal_Step1;
	CBtnEnh	m_LedSigInput_Cal_Step2;
 	CBtnEnh	m_LedSigInput_Cal_Step3;
	CBtnEnh	m_LedSigInput_Cal_Step4;
	CBtnEnh	m_LedSigInput_Cal_Step5;


	int m_nLast_SeqNo;
	BOOL m_bMonitorMoveLock;

	BOOL m_bNozzleCenterStep1;
	BOOL m_bNozzleCenterStep2;
	BOOL m_bNozzleCenterStep3;

//	Dlg_Jog m_dlgJog; 
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	BOOL ResetDisplayData(int iHeadNo);
	void Timer_Sensor_Display();
	void Timer_Cal_Step_Display();

	double dResaultOfLaserPointPosi[2];

	void UpdateHeadSelectData();

	BOOL Timer_Area_Check();

	void GapPointMove(int nDirection);
	void ButtonActivation(BOOL bActvation);



	CBtnEnh m_ctrlELblHeadSelect[4];

	CBtnEnh m_ctrlElblView_LaserResult[NOZZLE_MAX];

	CBtnEnh m_ctrlElblView_LaserRangeMin;
	CBtnEnh m_ctrlElblView_LaserRangeMax;

	CBtnEnh m_ctrlBTN_LaserZero;
	CBtnEnh m_ctrlBTN_TouchZero;
	CBtnEnh m_ctrlBTN_MasterJigZzero;
	CBtnEnh m_ctrlBTN_MaintMove;
	CBtnEnh m_ctrlBTN_Z_Align;
	CBtnEnh m_ctrlBTN_Cal_Auto;
	CBtnEnh m_ctrlBTN_Nzl_Center_XY;
	CBtnEnh m_ctrlBTN_Nzl_Center_Z;
	CBtnEnh m_ctrlBTN_Nzl_CenterInsert_Z;
	CBtnEnh m_ctrlBTN_Nzl_Z_INC_UP;
	CBtnEnh m_ctrlBTN_Nzl_Center_Save;

	CBtnEnh m_ctrlBTN_Balance_Z;

	

	CBtnEnh m_ctrlBTN_Laser_Prev;
	CBtnEnh m_ctrlBTN_Laser_Next;
	CBtnEnh m_ctrlBTN_Laser_Measure;
	CBtnEnh m_ctrlBTN_Laser_Measure_Auto;

	afx_msg void OnMove(int x, int y);

	afx_msg void OnTimer(UINT_PTR nIDEvent);
	//afx_msg void OnTcnSelchangeTabHeadDispnSetting(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);

//	afx_msg void OnBnClickedOk();


	//afx_msg void OnBnClickedBtnHHandlerEasyDispCalMoveXY();
	//afx_msg void OnBnClickedBtnHHandlerEasyDispCalDispDot();
//	afx_msg void OnBnClickedBtnHHandlerEasyDispSaveDispDot();
	//afx_msg void OnBnClickedBtnHHandlerEasyNzlTouchMove();
	//afx_msg void OnBnClickedBtnHHandlerEasyTouchDown();
	//afx_msg void OnBnClickedBtnHHandlerEasyTouchSaveXY();
	//afx_msg void OnBnClickedBtnHHandlerEasyTouchSaveZ();
	//afx_msg void OnBnClickedBtnHHandlerEasyLaserTouchMove();
	//afx_msg void OnBnClickedBtnHHandlerEasyLaserTouchSaveXY();
	//afx_msg void OnBnClickedBtnHHandlerEasyLaserTouchSaveZ();
	//afx_msg void OnBnClickedBtnHHandlerEasyDispCalMoveXyzLaser();
	//afx_msg void OnBnClickedBtnHHandlerEasyDispCalMoveZDown();
//	afx_msg void OnBnClickedBtnHHandlerEasyDisp();
	//afx_msg void OnBnClickedBtnHHandlerEasyDispCalMoveXyzAuto();
	//afx_msg void OnBnClickedBtnHHandlerEasyLaserTest();
	//afx_msg void OnBnClickedBtnHHandlerEasyTouchAutoCal();
	//afx_msg void OnBnClickedBtnHHandlerEasyLaserAutoCal();
	afx_msg void OnBnClickedBtnAlignCalCameraAlign();
	afx_msg void OnBnClickedBtnAlignCalMoveXyCameraCenter();
	afx_msg void OnBnClickedBtnAlignCalCameraAlignAndScaling();

	afx_msg void OnBnClickedBtnHHandlerEasyAlignCalMoveXyOffset();
	afx_msg void OnBnClickedBtnHHandlerEasyAlignCalMoveXyAuto();
	afx_msg void OnBnClickedBtnHHandlerEasySaveAlignFov();
//	afx_msg void OnBnClickedBtnPointConfirm();
	//afx_msg void OnBnClickedBtnHHandlerEasyNozzleCenterMove();
	afx_msg void OnBnClickedBtnHHandlerEasyNozzleCenterSaveXy();
	//afx_msg void OnBnClickedBtnHHandlerEasyLaserBaseSaveXyz();
	//afx_msg void OnBnClickedBtnHHandlerEasyLaserAlignMove();
	//afx_msg void OnBnClickedBtnHHandlerEasyLaserBaseTest();
	//afx_msg void OnBnClickedBtnHHandlerEasyLaserAlignAutoCal();
	//afx_msg void OnBnClickedBtnHHandlerEasyTouchUp2();
	//afx_msg void OnBnClickedBtnHHandlerEasyPointNext();
	//afx_msg void OnBnClickedBtnHHandlerEasyPointPrevious();
	//afx_msg void OnBnClickedBtnHHandlerEasyLaserMeasure();
	//afx_msg void OnBnClickedBtnHHandlerEasyNzlCenterMoveZ();
	//afx_msg void OnBnClickedBtnHHandlerEasyLaserAutoMeasure();
	DECLARE_EVENTSINK_MAP()
	void ClickEbtnViewCalLaserZero();
	void ClickEbtnViewCalNozzleTouch();
	void ClickEbtnViewCalMaintMove();
	void ClickEbtnViewCalMasterJigZzero();
	void ClickEbtnViewCalJigZAlign();
	void ClickEbtnViewCalAuto();

	void ClickEbtnViewCalNiddleClean();
	void ClickEbtnViewCalJIGClamp();
	void ClickEbtnViewCalNozzleCenterXy();
	void ClickEbtnViewCalNozzleCenterZ1();
	void ClickEbtnViewCalNozzleCenterZ2();
	void ClickEbtnViewCalNozzleCenterZ_Inc();
	void ClickEbtnViewCalNozzleCenterSave();
	void ClickEbtnViewLaserPrevious();
	void ClickEbtnViewLaserNext();
	void ClickEbtnViewLaserMeasurement();
	void ClickEbtnViewLaserMeasurementAuto();
//	void ClickEbtnHandlerDispSettingClose();
	void ClickElblGapPoint();
	void ClickElblGapAutoCycle();
	void ClickElblViewLaserMin();
	void ClickElblViewLaserMax();
	void ClickElblDispHeadSelect();
	void DblClickEbtnSkipDispCal();
	void DblClickEbtnSkipBubbleRemoval();
	void DblClickEbtnSkipMasterJigZZeroCal();

	void ClickEbtnCalPurgeMove();

	void ClickEbtnCalBalanceMove();
	void ClickEbtnCalBalanceControl();

	BOOL m_bBalanceManualModeOn;
	void ClickEbtnCalBalanceModeChange();
	void ClickEbtnCalBalanceMeasureEdit();

	int m_nBalanceMeasureCount;
	int m_nSeqStep;
	BOOL m_bSeqStart;
	void BubbleRemovalSeq();
	void AutoBalanceSeq();

};