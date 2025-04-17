#pragma once
#include "afxwin.h"
#include "Control_ETC/3DBtnEnh/BtnEnh.h"

#include "Dlg_Jog.h"
#include "Dlg_Jog2.h"
#include "afxcmn.h"

#include "Dlg_MessageBox.h"

// #define SAVE_MODE_INPUT	0
// #define SAVE_MODE_MOTOR	1


// CDlg_HandlerHandlerEasySetting 대화 상자입니다.

class CDlg_HandlerHandlerEasySetting : public CDialog
{
	DECLARE_DYNAMIC(CDlg_HandlerHandlerEasySetting)

public:
	CDlg_HandlerHandlerEasySetting(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_HandlerHandlerEasySetting();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_TEACH_EASY_SETTING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	int	m_iHeadNo;		// 현재 설정 중인 Head 번호

	CBtnEnh m_ctrlPosi_Teach[6];
	CBtnEnh m_ctrlPosi_Current[6];

	int m_iSelectedBtnID; // 현재 선택된 버튼

	// Tab Control 관련 ///////////////
	//CTabCtrl m_TabHead;
	//CBitmap BmpTabImg2, BmpTabImg3;
	//CImageList ImgList2, ImgList3;

	void	UpdateHeadSelectData();
	BOOL	Timer_Area_Check();
	///////////////////////////////////

	Dlg_Jog m_dlgJog; 
	CDlg_Jog2 m_dlgJog2; 
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

	void Timer_Motor_Pos_Display();

	void ButtonActivation(BOOL bActvation);


	afx_msg void OnTimer(UINT_PTR nIDEvent);


	CBtnEnh m_ctrlBTN_Pos_Ready;
	CBtnEnh m_ctrlBTN_Pos_Change;
	CBtnEnh m_ctrlBTN_Pos_Purge;
	CBtnEnh m_ctrlBTN_Pos_Dipping;
	CBtnEnh m_ctrlBTN_Pos_Center;
	CBtnEnh m_ctrlBTN_Pos_MasterJigZero_Z;
	CBtnEnh m_ctrlBTN_Pos_Z_Align;
	CBtnEnh m_ctrlBTN_Pos_Laser_Zero;
	CBtnEnh m_ctrlBTN_Pos_Nzl_Touch;
	CBtnEnh m_ctrlBTN_Pos_Nzl_Clean;
	CBtnEnh m_ctrlBTN_Motion_Start;
	CBtnEnh m_ctrlBTN_Save_Position;

	CBtnEnh m_ctrlELblHeadSelect[4];

	CBtnEnh	m_ctrlELblDoorInterlock;

	CBtnEnh m_LedSigInput_Touch[4];
	

//	afx_msg void OnBnClickedOk();
	//afx_msg void OnBnClickedBtnHHandlerEasyCleanMove();
	//afx_msg void OnBnClickedBtnHHandlerEasyCleanSaveXy();
	//afx_msg void OnTcnSelchangeTabHead(NMHDR *pNMHDR, LRESULT *pResult);
	//afx_msg void OnBnClickedBtnHHandlerEasyPurgeMoveXz();
	//afx_msg void OnBnClickedBtnHHandlerEasyPurgeSaveXz();
	afx_msg void OnBnClickedBtnHHandlerEasyDispInspStart2();
	//afx_msg void OnBnClickedBtnHHandlerEasyNozzleChangeMoveXyz();
	//afx_msg void OnBnClickedBtnHHandlerEasyNozzleChangeSaveXyz();
	//afx_msg void OnBnClickedBtnHHandlerEasyDispFlag();
	DECLARE_EVENTSINK_MAP()
	void ClickEbtnViewPosReady();
	void ClickEbtnViewPosNozzleChange();
	void ClickEbtnViewPosPurge();
	void ClickEbtnViewPosDipping();
	void ClickEbtnViewPosNozzleCenter();
	void ClickEbtnViewPosMasterJigZ_Zero();
	void ClickEbtnViewPosJigZAlign();
	void ClickEbtnViewPosLaserZero();
	void ClickEbtnViewPosNozzleTouch();
	void ClickEbtnViewPosNozzleClean();
	void ClickEbtnViewPosBalanceH1H3();
	void ClickEbtnViewPosBalanceH2H4();
	void ClickEbtnViewPosReadyZ();

	void UpdateSelectedBtn(int BtnID);
	void UpdateTeachPos(int BtnID);

	void ClickEbtnTeachMotionStart();

	void MoveToReadyPos();
	void MoveToNeedleChangePos();
	void MoveToPurgePos();
	void MoveToDippingPos();
	void MoveToNozzleCenterCalPos();
	void MoveToMasterJigZZeroPos();
	void MoveToJigZAlignPos();
	void MoveToLaserZeroPos();
	void MoveToNozzleTouchPos();
	void MoveToNozzleCleanPos();
	void MoveToBalanceH1H3Pos();
	void MoveToBalanceH2H4Pos();

	void SaveReadyPos(BOOL bSaveMotorPosi);	// bSaveMotorPosi 1 : 현재 모터 좌표로 저장 // 0 : 입력값으로 저장
// 	void SaveNeedleChangePos(BOOL bSaveMotorPosi);
	void SavePurgePos(BOOL bSaveMotorPosi);
	void SaveDippingPos(BOOL bSaveMotorPosi);
	void SaveNozzleCenterPos(BOOL bSaveMotorPosi);
	void SaveMasterJigZ_ZeroPos(BOOL bSaveMotorPosi);
	void SaveJigZAlignPos();
	void SaveLaserZeroPos(BOOL bSaveMotorPosi);
	void SaveNeedleTouchPos(BOOL bSaveMotorPosi);
	void SaveNeedleCleanPos(BOOL bSaveMotorPosi);
	void SaveBalanceH1H3Pos(BOOL bSaveMotorPosi);
	void SaveBalanceH2H4Pos(BOOL bSaveMotorPosi);

	void ClickEbtnTeachPositionSave();
	void ClickElblTeachHeadSelect();

	void ClickEbtnTeachPosX();
	void ClickEbtnTeachPosY();
	void ClickEbtnTeachPosZ1();
	void ClickEbtnTeachPosZ2();
	void ClickEbtnTeachPosZ3();
	void ClickEbtnTeachPosZ4();

	void SaveTeachPosiByInput();
	void ClickElblHandlerEasyDoorInterlock();
};