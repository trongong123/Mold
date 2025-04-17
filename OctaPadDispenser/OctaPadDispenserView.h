
// OctaPadDispenserView.h : COctaPadDispenserView 클래스의 인터페이스

#pragma once

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"

#include "DefCommon.h"
#include "DefCommon_Motion.h"

#include "DefGraphic.h"
#include "DefGlobal.h"
#include "DefStep.h"
#include "DefIO.h"
#include "DefStruct.h"
#include "afxwin.h"
#include "Control_ETC/3DBtnEnh/BtnEnh.h"
#include "Serial.h"

#include "Dlg_Screw_Graph_Display.h"
#include "Timer.h"

//#include "Dlg_FileTeach_Select.h"
#include "Dlg_Teach.h"
#include "Dlg_HandlerManualMotion.h"

// TOP Vision 추가
//#include "Dlg_TestVisionAlign_Top.h"
#include "afxcmn.h"
#include "grid_result.h"
#include "Dlg_HiddenSelect.h"
#include "Dlg_IDLEPurgeMode.h"

#define SW_VERSION "2023.07.05 Version 3.0.1.14"


class COctaPadDispenserView : public CFormView
{
protected: // serialization에서만 만들어집니다.
	COctaPadDispenserView();
	DECLARE_DYNCREATE(COctaPadDispenserView)

public:
	HWND hwnd_Init;

public:
	enum{ IDD = IDD_OctaPadDispenser_FORM };
	CSerial	m_CommCtrl1;
	CSerial	m_CommCtrl2;
	CSerial	m_CommCtrl3;

// 특성입니다.
public:
	CControl_INI m_INIManager;

	COctaPadDispenserDoc* GetDocument() const;

// 작업입니다.
public:
	int		m_nErrorCode;

	void	Func_Init_Thread();

	void	ShortMsgDisplay(CString strMsg);

	DWORD	m_dwLastTick;
	BOOL	Timeout(DWORD dwStartTime, int nTimeOutSec);
	int		Processing_Home();

	void	Func_Init_Folder();
	void	Func_Init_LogControl();

	BOOL	Func_MC_DoInitSystem(BOOL bBdInit);	// bBdInit : 모션, IO 보드 초기화
	void	Func_MC_ResultDisplay(long lTxtAlign, unsigned long color, CString str);

	void	Func_MC_Error();
	void	Func_MC_ErrorClear();

	void	Func_Init_System_Device_Motion();
	void	Func_Init_System_Device_IO();
	void	Func_Init_System_Device_SPD();
	void	Func_Init_System_Device_CommPort();

	void	Func_Init_System_OptionFileRead();
	void	Func_Init_System_LastDataRead();
	void	Func_Init_System_TeachDataRead();

	void	Func_Exit_System_Device_Motion_Servo();
	void	Func_Exit_System_Device_DIO();
	void	Func_Exit_System_Device_SPD();
	void	Func_Exit_System_Device_CommPort();


	void	Display_Jig_Status();
		
			// 메인화면 UI Text 갱신
	void	Update_TextOf_UseHead_and_Presure();

	BOOL	Timer_Area_Check();

	void	Display_RecipeTitle_Change(int iHeadNo, CString strTitle);

	BOOL	SaveCountData(BOOL bHead, int nCount, int nTotalCount);

	void	SaveWorkInfoDataFile();
	void	SaveWorkInfoDataLog();

	void    TrayReset(int iHeadNo);

	//void	ResetDispDoneStatus();
	void	Display_DispDoneStatus();
	void	Display_DispensingTime(int iHeadNo, int iPatternNo, int nResult, CString strTime);
	void	Display_DropData(int iMode, int iHeadNo, double dData);

	void	Init_WorkTotalInfoDataGridView();
	void	Init_WorkNozzleInfoDataGridView();

	void	ButtonActivation(BOOL bActvation);

	void	Save_Gap_Result_Log(CString strName);

	void	UpdateResetTime();
//	void	PopupMsgBoxAlarm(CString strMsg, BOOL bOK, BOOL bCancel, BOOL bReset, BOOL bClose, double dTime_Buzzer_sec, double dTime_Flicker_sec);
	LRESULT	PopupMsgBoxAlarm(WPARAM wParam, LPARAM lParam);
	LRESULT	PopupMsgBoxNormal(WPARAM wParam, LPARAM lParam);


	LRESULT Func_StartHome(WPARAM wParam, LPARAM lParam);

	LRESULT OnThreadClosed(WPARAM length, LPARAM lpara);
	LRESULT OnReceive(WPARAM length, LPARAM lpara);




// 재정의입니다.
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual void OnInitialUpdate(); // 생성 후 처음 호출되었습니다.

// 구현입니다.
public:
	CString m_strRxDataBuf1;
	CString m_strRxDataBuf2;
	CString m_strRxDataBuf3;


	virtual ~COctaPadDispenserView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
//	pSharedMemory_t m_pSharedData;

// 생성된 메시지 맵 함수
protected:
	DECLARE_MESSAGE_MAP()

public:

	CDlg_Screw_Graph_Display Screw_Graph_A;	//dsjung, Screw Graph
	CDlg_Screw_Graph_Display Screw_Graph_B;

	CProgressCtrl m_ctrlProgressSealantAmount[NOZZLE_MAX];
	CBtnEnh m_ctrlProgressSealantAmount2[NOZZLE_MAX];

	CButton m_ctrlChkUseLaserTest;
	CButton m_ctrlChkUseDispensing;
	CButton m_ctrlChkUseCure;

	CBtnEnh m_ctrlELblViewResultDisplay;
	CBtnEnh m_ctrlElblView_JigStatus[NOZZLE_MAX];
	CBtnEnh m_ctrlElblView_DispDone[NOZZLE_MAX][16];
	CBtnEnh m_ctrlElblView_Use_or_Not[NOZZLE_MAX];
// 	CBtnEnh m_ctrlElblView_Air_Pressure[NOZZLE_MAX];
	//CBtnEnh m_ctrlElblView_Air_Press_Live[NOZZLE_MAX];
	CBtnEnh m_ctrlElblView_SealantAmount[NOZZLE_MAX];

	CBtnEnh m_ctrlElblView_CurrentDrop[NOZZLE_MAX];
	CBtnEnh m_ctrlElblView_TargetDrop[NOZZLE_MAX];

	CBtnEnh m_ctrlDispensingTime[NOZZLE_MAX][4];	//[HeadNo][PattenNo]

	CBtnEnh m_ctrlLaserPoint1[NOZZLE_MAX];
	CBtnEnh m_ctrlLaserPoint2[NOZZLE_MAX];
	CBtnEnh m_ctrlLaserPoint3[NOZZLE_MAX];
	CBtnEnh m_ctrlLaserPoint4[NOZZLE_MAX];

	CListBox m_ctrlLstMsgLog;

	CString m_strCountDirName[7300];//20년치...
	CString m_strCountDisplay[HEAD_MAX][24];
	CString m_strCountTotalDisplay[HEAD_MAX][24];


	CBtnEnh m_ctrlTitleRecipe[HEAD_MAX];
	CBtnEnh m_ctrlSwVersion;

	CBtnEnh m_ctrlAutoCountReset;

	CBtnEnh m_ctrlElblSyringeTime[NOZZLE_MAX];

	CString m_strDataIn;

	BOOL	m_bCountResetDone;
	BOOL	m_bCountSaveLogDone;

	int m_nDispStatus[4][10];	// -1: Fail, 0: 진행중, 1: 완료, 2: 초기화	//[HeadNo][PatternNo]
	int m_nDispPattenNo[4];		//해드별 진행하는 패턴 넘버
	DWORD m_dwDispStartTime[4];


	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnAppExit();

	DECLARE_EVENTSINK_MAP()
	
	void ClickDipping();
//	void ClickStart();
//	void ClickStop();
	void ClickHome();

	void ClickEbtnRecipeChange();

	void ClickEbtnPosiSettingA();
	void ClickEbtnTrayResetA();

	void ClickEbtnIoDlg();
	void ClickEbtnTeach();

	void UpdateTrayStatus(int iHeadNo);

	afx_msg LONG OnGetData(WPARAM wParam,LPARAM lParam);
	afx_msg LONG OnMeasuredDataSave(WPARAM wParam,LPARAM lParam);

	afx_msg void OnCommMscomm1();
	afx_msg void OnCommMscomm2();
	afx_msg void OnCommMscomm3();
	void ClickEbtnViewExit();
	void ClickEbtnDummyDisp();

	CGrid_result m_WorkTotalInfoData;

	void WorkTotalInfoResultData();
	void WorkNozzleInfoResultData();

	CBtnEnh m_ctrlBTN_AutoMode;
	CBtnEnh m_ctrlBTN_IOControl;
	CBtnEnh m_ctrlBTNTeach;
	CBtnEnh m_ctrlBTNRecipe;
	CBtnEnh m_ctrlBTN_StatusReset;
	CBtnEnh m_ctrlBTN_Ready;
	CBtnEnh m_ctrlBTN_Start;
	CBtnEnh m_ctrlBTN_DummyDispensing;
	CBtnEnh m_ctrlBTN_NDL_Change;
	CBtnEnh m_ctrlBTN_Home;
	CBtnEnh m_ctrlBTN_Exit;
	CBtnEnh m_ctrlBTNModeChange;
	CBtnEnh m_ctrlBTNLogView;
	CBtnEnh m_ctrlElblBarcodeResult[4];

	CBtnEnh m_ctrlElbl_View_Jig_Pic[4];
	BOOL    m_bView_Jig_Pic_isShowed[4];

	CTime m_StartTime_MouseDown_WorkInfo;

	void ClickElblViewAirPressure1();
	void ClickElblViewAirPressure2();
	void ClickElblViewAirPressure3();
	void ClickElblViewAirPressure4();
	void ClickElblViewSealantAmount1();
	void ClickElblViewSealantAmount2();
	void ClickElblViewSealantAmount3();
	void ClickElblViewSealantAmount4();
	void ClickEbtnViewSealantAmountReset();
	void ClickElblAutoReset2();
//	void ClickWorkTotalInfoFlexgrid();
	void DblClickWorkTotalInfoFlexgrid();
	void ClickElblViewJigUsedA();
	void ClickElblViewJigUsedB();
	void ClickElblViewJigUsedC();
	void ClickElblViewJigUsedD();
	void ClickEbtnManualAuto();
	void ClickEbtnViewAutoMode();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	void ClickEbtnLog();
	void ClickProgressSealAmount2A();
//	void CellClickProgressSealAmount2(short nUniqueID);
	void ClickProgressSealAmount2B();
	void ClickProgressSealAmount2C();
	void ClickProgressSealAmount2D();
// 	void DblClickProgressSealAmount2A();
	void DblClickEbtnViewSealantAmountReset();
	void ClickEbtnNdlChange();
	void MouseDownWorkTotalInfoFlexgrid(short Button, short Shift, long x, long y);
	void MouseUpWorkTotalInfoFlexgrid(short Button, short Shift, long x, long y);
	void MouseDownEbtnViewStartA(short Button, short Shift, long x, long y);
	void MouseUpEbtnViewStartA(short Button, short Shift, long x, long y);
	void ClickEbtnViewStopA();
	void ClickEbtnViewHiddenSelect();
	void ClickEbtnViewDispDoneBit();
//	void ClickEbtnManualTest();

	
	void ClickEbtnViewBarcodeTest();
public:
	void SendData(short port_num, CString str);
	void DisplayBarcodeResult(int iHeadNo, CString strData);

	CString m_strHomeStatus;
	CString m_strHomeStatus_SPD;
	int m_nHomeProgressValue;
	int m_nHomeProgressValue_SPD;
	int m_nSPDHomeStatus_P[NOZZLE_MAX];
	int m_nSPDHomeStatus_G[NOZZLE_MAX];

	CDlg_IDLEPurgeMode* Dlg_IDLEPurgeMode;


};

#ifndef _DEBUG  // OctaPadDispenserView.cpp의 디버그 버전
inline COctaPadDispenserDoc* COctaPadDispenserView::GetDocument() const
   { return reinterpret_cast<COctaPadDispenserDoc*>(m_pDocument); }
#endif