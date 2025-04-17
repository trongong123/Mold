// Dlg_HandlerHandlerEasySetting.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Dlg_MessageBox_Alarm.h"
#include "Dlg_MessageBox_Normal.h"
#include "Dlg_TenKey.h"
#include "Dlg_Password.h"

//#include "DefGlobal.h"

#include "Dlg_HandlerHandlerEasySetting.h"

#define TIMER_MOTOR_POS_EASY		200
//#define TIMER_AREA_SENSOR_POS		300
#define TIMER_BTN_CONTROL_POS		400


BOOL	m_bEvent = FALSE;

TESTER_RECIPE m_TesterRecipe;


// CDlg_HandlerHandlerEasySetting 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_HandlerHandlerEasySetting, CDialog)

CDlg_HandlerHandlerEasySetting::CDlg_HandlerHandlerEasySetting(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_HandlerHandlerEasySetting::IDD, pParent)
{
	m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
}

CDlg_HandlerHandlerEasySetting::~CDlg_HandlerHandlerEasySetting()
{
}
  
void CDlg_HandlerHandlerEasySetting::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//DDX_Control(pDX, IDC_BTN_H_HANDLER_EASY_LOAD_MOVE, m_ctrlBtnLoadMove);
	//DDX_Control(pDX, IDC_BTN_H_HANDLER_EASY_LOAD_SAVE_XYZ, m_ctrlBtnLoadSaveXYZ);

	//DDX_Control(pDX, IDC_BTN_H_HANDLER_EASY_VISION_MOVE_FIRST, m_ctrlBtnAlignMoveFirst);
	//DDX_Control(pDX, IDC_BTN_H_HANDLER_EASY_VISION_SAVE_XY, m_ctrlBtnAlignSaveXY);
	DDX_Control(pDX, IDC_ELBL_EASY_SETTING_SIGLED_INPUT_TOUCH, m_LedSigInput_Touch[0]);
	DDX_Control(pDX, IDC_ELBL_EASY_SETTING_SIGLED_INPUT_TOUCH2, m_LedSigInput_Touch[1]);
	DDX_Control(pDX, IDC_ELBL_EASY_SETTING_SIGLED_INPUT_TOUCH3, m_LedSigInput_Touch[2]);
	DDX_Control(pDX, IDC_ELBL_EASY_SETTING_SIGLED_INPUT_TOUCH4, m_LedSigInput_Touch[3]);

	DDX_Control(pDX, IDC_EBTN_TEACH_POS_X, m_ctrlPosi_Teach[0]);
	DDX_Control(pDX, IDC_EBTN_TEACH_POS_Y, m_ctrlPosi_Teach[1]);
	DDX_Control(pDX, IDC_EBTN_TEACH_POS_Z1, m_ctrlPosi_Teach[2]);
	DDX_Control(pDX, IDC_EBTN_TEACH_POS_Z2, m_ctrlPosi_Teach[3]);
	DDX_Control(pDX, IDC_EBTN_TEACH_POS_Z3, m_ctrlPosi_Teach[4]);
	DDX_Control(pDX, IDC_EBTN_TEACH_POS_Z4, m_ctrlPosi_Teach[5]);

	DDX_Control(pDX, IDC_EBTN_CURRENT_POS_X, m_ctrlPosi_Current[0]);
	DDX_Control(pDX, IDC_EBTN_CURRENT_POS_Y, m_ctrlPosi_Current[1]);
	DDX_Control(pDX, IDC_EBTN_CURRENT_POS_Z1, m_ctrlPosi_Current[2]);
	DDX_Control(pDX, IDC_EBTN_CURRENT_POS_Z2, m_ctrlPosi_Current[3]);
	DDX_Control(pDX, IDC_EBTN_CURRENT_POS_Z3, m_ctrlPosi_Current[4]);
	DDX_Control(pDX, IDC_EBTN_CURRENT_POS_Z4, m_ctrlPosi_Current[5]);

// 	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_LOAD_XY_POS, m_ctrlELblLoadXY_Pos);
// 	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_ALIGN_XY_POS, m_ctrlELblAlignXY_Pos);
// 	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_PURGE_XZ_POS, m_ctrlELblPurgeX_Pos);
// 	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_JIG_Z_ALIGN_POS, m_ctrlELblJig_Z_Align_Pos);
// 	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_LASER_ZERO_POS, m_ctrlELblLaser_Zero_Pos);
// 	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_NOZZLE_TOUCH_POS, m_ctrlELblNzl_Touch_Pos);
//	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_CLEAN_XY_POS, m_ctrlELblCleanXY_Pos);
//	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_NOZZLE_CHANGE_XYZ_POS, m_ctrlELblNozzleChangeXYZ_Pos);
					
	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_HEAD_SELECT1, m_ctrlELblHeadSelect[NOZZLE_1]);
	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_HEAD_SELECT2, m_ctrlELblHeadSelect[NOZZLE_2]);
	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_HEAD_SELECT3, m_ctrlELblHeadSelect[NOZZLE_3]);
	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_HEAD_SELECT4, m_ctrlELblHeadSelect[NOZZLE_4]);

	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_DOOR_INTERLOCK, m_ctrlELblDoorInterlock);

	DDX_Control(pDX, IDC_EBTN_VIEW_POS_READY, m_ctrlBTN_Pos_Ready);
	DDX_Control(pDX, IDC_EBTN_VIEW_POS_NOZZLE_CHANGE, m_ctrlBTN_Pos_Change);
	DDX_Control(pDX, IDC_EBTN_VIEW_POS_PURGE, m_ctrlBTN_Pos_Purge);
	DDX_Control(pDX, IDC_EBTN_VIEW_POS_DIPPING, m_ctrlBTN_Pos_Dipping);
	DDX_Control(pDX, IDC_EBTN_VIEW_POS_NOZZLE_CENTER, m_ctrlBTN_Pos_Center);
	DDX_Control(pDX, IDC_EBTN_VIEW_POS_MASTER_JIG_Z, m_ctrlBTN_Pos_MasterJigZero_Z);
	DDX_Control(pDX, IDC_EBTN_VIEW_POS_JIG_Z_ALIGN, m_ctrlBTN_Pos_Z_Align);
	DDX_Control(pDX, IDC_EBTN_VIEW_POS_LASER_ZERO, m_ctrlBTN_Pos_Laser_Zero);
	DDX_Control(pDX, IDC_EBTN_VIEW_POS_NOZZLE_TOUCH, m_ctrlBTN_Pos_Nzl_Touch);
	DDX_Control(pDX, IDC_EBTN_VIEW_POS_NOZZLE_CLEAN, m_ctrlBTN_Pos_Nzl_Clean);
	DDX_Control(pDX, IDC_EBTN_TEACH_MOTION_START, m_ctrlBTN_Motion_Start);
	DDX_Control(pDX, IDC_EBTN_TEACH_POSITION_SAVE, m_ctrlBTN_Save_Position);



	//DDX_Control(pDX, IDC_TAB_HEAD_POSITION_SETTING, m_TabHead);
}

BEGIN_MESSAGE_MAP(CDlg_HandlerHandlerEasySetting, CDialog)
//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LOAD_MOVE, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyLoadMove)
//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LOAD_SAVE_XYZ, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyLoadSaveXy)

//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_VISION_MOVE_FIRST, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyVisionMoveFirst)
//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_VISION_SAVE_XY, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyVisionSaveXY)
//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LASER_MOVE, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyLaserMove)
//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_IMAGE_TEST, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyLaserTest)
//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_IMAGE_SAVE_Z, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyLaserSaveZ)


ON_WM_TIMER()

//ON_BN_CLICKED(IDOK, &CDlg_HandlerHandlerEasySetting::OnBnClickedOk)
//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_CLEAN_MOVE, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyCleanMove)
//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_CLEAN_SAVE_XY, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyCleanSaveXy)
//ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_HEAD_POSITION_SETTING, &CDlg_HandlerHandlerEasySetting::OnTcnSelchangeTabHead)
//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_PURGE_MOVE_XZ, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyPurgeMoveXz)
//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_PURGE_SAVE_XZ, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyPurgeSaveXz)
//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_NOZZLE_CHANGE_MOVE_XYZ, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyNozzleChangeMoveXyz)
//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_NOZZLE_CHANGE_SAVE_XYZ, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyNozzleChangeSaveXyz)
//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_DISP_FLAG, &CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyDispFlag)
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CDlg_HandlerHandlerEasySetting, CDialog)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_READY, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosReady, VTS_NONE)
	//	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_READY_SAVE, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosReadySave, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_NOZZLE_CHANGE, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNozzleChange, VTS_NONE)
	//	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_NZK_CHANGE_SAVE, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNzkChangeSave, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_PURGE, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosPurge, VTS_NONE)
	//	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_PURGE_SAVE, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosPurgeSave, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_DIPPING, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosDipping, VTS_NONE)
	//	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_DIPPING_SAVE, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosDippingSave, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_NOZZLE_CENTER, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNozzleCenter, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_MASTER_JIG_Z, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosMasterJigZ_Zero, VTS_NONE)
	//	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_NOZZLE_CENTER_SAVE, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNozzleCenterSave, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_JIG_Z_ALIGN, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosJigZAlign, VTS_NONE)
	//	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_JIG_Z_ALIGN_SAVE, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosJigZAlignSave, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_LASER_ZERO, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosLaserZero, VTS_NONE)
	//	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_LASER_ZERO_SAVE, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosLaserZeroSave, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_NOZZLE_TOUCH, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNozzleTouch, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_NOZZLE_CLEAN, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNozzleClean, VTS_NONE)
	//	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_NOZZLE_TOUCH_SAVE, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNozzleTouchSave, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_TEACH_MOTION_START, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnTeachMotionStart, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_TEACH_POSITION_SAVE, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPositionSave, VTS_NONE)
	//	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_HANDLER_EASY_SETTING_CLOSE2, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnHandlerEasySettingClose2, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_ELBL_HANDLER_EASY_HEAD_SELECT1, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickElblTeachHeadSelect, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_ELBL_HANDLER_EASY_HEAD_SELECT2, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickElblTeachHeadSelect, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_ELBL_HANDLER_EASY_HEAD_SELECT3, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickElblTeachHeadSelect, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_ELBL_HANDLER_EASY_HEAD_SELECT4, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickElblTeachHeadSelect, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_TEACH_POS_X, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPosX, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_TEACH_POS_Y, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPosY, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_TEACH_POS_Z1, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPosZ1, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_TEACH_POS_Z2, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPosZ2, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_TEACH_POS_Z3, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPosZ3, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_TEACH_POS_Z4, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPosZ4, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_ELBL_HANDLER_EASY_DOOR_INTERLOCK, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickElblHandlerEasyDoorInterlock, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_BALANCE_H1H3, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosBalanceH1H3, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_BALANCE_H2H4, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosBalanceH2H4, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerEasySetting, IDC_EBTN_VIEW_POS_READY_Z, DISPID_CLICK, CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosReadyZ, VTS_NONE)
END_EVENTSINK_MAP()

BOOL CDlg_HandlerHandlerEasySetting::PreTranslateMessage(MSG* pMsg)
{
	// It protects to finish program when ESC, ENTER Key is pressed.
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)
		{
			pMsg->wParam = NULL;
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CDlg_HandlerHandlerEasySetting::OnInitDialog()
{
	CDialog::OnInitDialog();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_OPEN,STEP_TEMP,_T("IDD_TEACH_EASY_SETTING"),_T("Easy Setting"));

	//BmpTabImg2.LoadBitmap(IDB_TAB_IMG_HEAD_2);
	//ImgList2.Create(32, 32, ILC_COLOR24 | ILC_MASK, 7, 0);
	//ImgList2.Add(&BmpTabImg2, RGB(192,192,192));

	//BmpTabImg3.LoadBitmap(IDB_TAB_IMG_HEAD_3);
	//ImgList3.Create(32, 32, ILC_COLOR24 | ILC_MASK, 7, 0);
	//ImgList3.Add(&BmpTabImg3, RGB(192,192,192));

	
	//m_TabHead.SetImageList(&ImgList2);

	//m_TabHead.InsertItem(0, _T("Head A"), 0);
	//m_TabHead.InsertItem(0, _T("Position Setting"), 0);

	//m_TabHead.SetCurSel(m_iHeadNo);

	CRect rectClient;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());
	if (pView != NULL)
	{	
		((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);
		SetWindowPos(NULL, rectClient.left+3, rectClient.top+50, 1018, 718, NULL);
	}

	GetWindowRect(&rectClient);

	// Jog //////////////////////////////////////////////////////
	if(_JOG_TYPE == 0)
	{
		m_dlgJog.m_iHeadNo = m_iHeadNo;		// 현재 설정 중인 Head 번호

		if(IsWindow(m_dlgJog.GetSafeHwnd())==FALSE)
		{
			m_dlgJog.Create(IDD_JOG, this);
		}
		m_dlgJog.ShowWindow(SW_SHOW);
		m_dlgJog.SetWindowPos(NULL, rectClient.left+400, rectClient.top+200, 0, 0, SWP_NOSIZE);
		//m_dlgJog.SetWindowPos(NULL, rectClient.left+5, rectClient.bottom+1, 0, 0, SWP_NOSIZE);
	}
	//////////////////////////////////////////////////////////////

	// Jog 2 //////////////////////////////////////////////////////
	if(_JOG_TYPE == 1)
	{
		if(IsWindow(m_dlgJog2.GetSafeHwnd())==FALSE)
		{
			m_dlgJog2.Create(IDD_JOG2, this);
		}
		m_dlgJog2.ShowWindow(SW_SHOW);
		m_dlgJog2.SetWindowPos(NULL, rectClient.left+400, rectClient.top+200, 0, 0, SWP_NOSIZE);
	}
	//////////////////////////////////////////////////////////////

	//HEAD Select 표시//
//	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_1] == TRUE)
//	{	
//		g_prcMain.m_bUseHeadSelect[NOZZLE_1] = TRUE;
//		m_ctrlELblHeadSelect[NOZZLE_1].SetBackColor(LIGHTGREEN);
//		m_ctrlELblHeadSelect[NOZZLE_1].SetForeColor(BLACK);
//	}
//	else
	{
		g_prcMain.m_bUseHeadSelect[NOZZLE_1] = FALSE;
		m_ctrlELblHeadSelect[NOZZLE_1].SetBackColor(DARKGRAY);
		m_ctrlELblHeadSelect[NOZZLE_1].SetForeColor(LIGHTGRAY);
	}
//	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_2] == TRUE)
//	{
//		g_prcMain.m_bUseHeadSelect[NOZZLE_2] = TRUE;
//		m_ctrlELblHeadSelect[NOZZLE_2].SetBackColor(LIGHTGREEN);
//		m_ctrlELblHeadSelect[NOZZLE_2].SetForeColor(BLACK);
//	}
//	else
	{
		g_prcMain.m_bUseHeadSelect[NOZZLE_2] = FALSE;
		m_ctrlELblHeadSelect[NOZZLE_2].SetBackColor(DARKGRAY);
		m_ctrlELblHeadSelect[NOZZLE_2].SetForeColor(LIGHTGRAY);
	}
//	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_3] == TRUE)
//	{
//		g_prcMain.m_bUseHeadSelect[NOZZLE_3] = TRUE;
//		m_ctrlELblHeadSelect[NOZZLE_3].SetBackColor(LIGHTGREEN);
//		m_ctrlELblHeadSelect[NOZZLE_3].SetForeColor(BLACK);
//	}
//	else
	{
		g_prcMain.m_bUseHeadSelect[NOZZLE_3] = FALSE;
		m_ctrlELblHeadSelect[NOZZLE_3].SetBackColor(DARKGRAY);
		m_ctrlELblHeadSelect[NOZZLE_3].SetForeColor(LIGHTGRAY);
	}
//	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_4] == TRUE)
//	{
//		g_prcMain.m_bUseHeadSelect[NOZZLE_4] = TRUE;
//		m_ctrlELblHeadSelect[NOZZLE_4].SetBackColor(LIGHTGREEN);
//		m_ctrlELblHeadSelect[NOZZLE_4].SetForeColor(BLACK);
//	}
//	else
	{	
		g_prcMain.m_bUseHeadSelect[NOZZLE_4] = FALSE;
		m_ctrlELblHeadSelect[NOZZLE_4].SetBackColor(DARKGRAY);
		m_ctrlELblHeadSelect[NOZZLE_4].SetForeColor(LIGHTGRAY);
	}


	m_iSelectedBtnID = IDC_EBTN_VIEW_POS_READY; // 현재 선택된 버튼 ID
	UpdateSelectedBtn(IDC_EBTN_VIEW_POS_READY);
	UpdateTeachPos(IDC_EBTN_VIEW_POS_READY);

	//Safety Door 해제// 작업자가 Door를 열고 셋업해야 함..
	if(g_pDevice_UserData->m_TesterSystemOption.bSafetyBypassEnable == FALSE) 
	{
		g_pDevice_Dio->Dio_OutBitWrite(OUT_DOOR_BY_PASS, TRUE); //DOOR BY PASS
	}

// 	Timer_Motor_Pos_Display();
	SetTimer(TIMER_MOTOR_POS_EASY, 200, NULL);
	SetTimer(TIMER_BTN_CONTROL_POS, 500, NULL);

	if(g_pDevice_UserData->m_TesterSystemOption.bDoorInterlock_UI_Display == TRUE)
	{
		if(g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE)
		{
			m_ctrlELblDoorInterlock.SetBackColor(LIGHTGREEN);
			m_ctrlELblDoorInterlock.SetCaption(_T("ON"));
		}
		else
		{
			m_ctrlELblDoorInterlock.SetBackColor(RED);
			m_ctrlELblDoorInterlock.SetCaption(_T("OFF"));
		}
	}
	else
	{
		((CBtnEnh *)GetDlgItem(IDC_ELBL_HANDLER_EASY_DOOR_TEXT))->ShowWindow(FALSE);
		m_ctrlELblDoorInterlock.ShowWindow(FALSE);
	}


	//if(g_pDevice_UserData->m_TesterSystemOption.bAreaIntelockEnable == TRUE)
	//{
	//	if(g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_Transfer_Mode == 0) //manual 투입 시에만 유효화, Auto Transfer 적용 시 area sensor 제거
	//	{
	//		SetTimer(TIMER_AREA_SENSOR_POS, 200, NULL);
	//	}
	//}


	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_HandlerHandlerEasySetting::DestroyWindow()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_CLOSE,STEP_TEMP,_T("IDD_TEACH_EASY_SETTING"),_T("Easy Setting"));


	if(g_pDevice_UserData->m_TesterSystemOption.bSafetyBypassEnable == FALSE) 
	{
		g_pDevice_Dio->Dio_OutBitWrite(OUT_DOOR_BY_PASS, FALSE); //DOOR BY PASS
	}

	//if(g_pDevice_UserData->m_TesterSystemOption.bAreaIntelockEnable == TRUE)
	//{
	//	if(g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_Transfer_Mode == 0) //manual 투입 시에만 유효화, Auto Transfer 적용 시 area sensor 제거
	//	{
	//		KillTimer(TIMER_AREA_SENSOR_POS);
	//	}
	//}

	KillTimer(TIMER_BTN_CONTROL_POS);
	KillTimer(TIMER_MOTOR_POS_EASY);

	if(_JOG_TYPE == 0)
		m_dlgJog.DestroyWindow();
	else
		m_dlgJog2.DestroyWindow();

	return CDialog::DestroyWindow();
}


void CDlg_HandlerHandlerEasySetting::OnTimer(UINT_PTR nIDEvent)
{
	switch(nIDEvent) 
	{	
	case TIMER_MOTOR_POS_EASY:
		{
			Timer_Motor_Pos_Display();
		}			
		break;

	//case TIMER_AREA_SENSOR_POS:
	//	{
	//		if(Timer_Area_Check() == TRUE)
	//		{
	//			//Alarm 메시지 자동 Close
	//		}
	//	}			
	//	break;

	case TIMER_BTN_CONTROL_POS:
		{
			//button control
			if(g_prcMain.m_bEQ_Running == FALSE)
			{
				ButtonActivation(TRUE);
			}
			else
			{
				ButtonActivation(FALSE);
			}
		}			
		break;


	default:

		break;
	}

	CDialog::OnTimer(nIDEvent);
}

BOOL CDlg_HandlerHandlerEasySetting::Timer_Area_Check()
{
	CString strLog = _T("");

	if(g_prcMain.m_bEQ_Running == TRUE) // && (ThreadData[Thread_DISP].nJobStep != STEP_IDLE))
	{
		if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR))
		{
			//Motion E-Stop or Stop
			g_pDevice_Motion->MoveStop_Emg(); //E-Stop -> Stop

			g_prcMain.m_bEQ_Running = FALSE;
			g_prcMain.m_bStopBtnClicked = TRUE;

			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Area Sensor have been detected. / All Axis Emergency Stop!!!"));


//			g_pDevice_Part->TowerLampControl(LAMP_EMERGENCY);		//알람 울리지 않고 Alarm Messag만 출력-고객사 요청

			return FALSE;
		}
		else
		{
			return TRUE;
		}
	}
	return TRUE;
}

void CDlg_HandlerHandlerEasySetting::Timer_Motor_Pos_Display()
{
	CString strTemp = _T("");

	strTemp.Format("%.3f", g_pDevice_Motion->GetCommandPos(HEAD_X));
	m_ctrlPosi_Current[HEAD_X].SetCaption(strTemp);

	strTemp.Format("%.3f", g_pDevice_Motion->GetCommandPos(HEAD_Y));
	m_ctrlPosi_Current[HEAD_Y].SetCaption(strTemp);

	strTemp.Format("%.3f", g_pDevice_Motion->GetCommandPos(HEAD_Z1_A));
	m_ctrlPosi_Current[HEAD_Z1_A].SetCaption(strTemp);

	strTemp.Format("%.3f", g_pDevice_Motion->GetCommandPos(HEAD_Z2_A));
	m_ctrlPosi_Current[HEAD_Z2_A].SetCaption(strTemp);

	strTemp.Format("%.3f", g_pDevice_Motion->GetCommandPos(HEAD_Z3_A));
	m_ctrlPosi_Current[HEAD_Z3_A].SetCaption(strTemp);

	strTemp.Format("%.3f", g_pDevice_Motion->GetCommandPos(HEAD_Z4_A));
	m_ctrlPosi_Current[HEAD_Z4_A].SetCaption(strTemp);

	BOOL bOn[NOZZLE_MAX], bLEDMode[NOZZLE_MAX];

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		bOn[i] = g_pDevice_Dio->Dio_InBitRead( IN_NOZZLE_TOUCH_1 + i);

		bLEDMode[i] = (m_LedSigInput_Touch[i].GetBackColor() == LIGHTGRAY) ? TRUE : FALSE;

		if( bOn[i] != bLEDMode[i] ) 
		{
			(bOn[i] == TRUE) ? m_LedSigInput_Touch[i].SetBackColor(LIGHTGRAY) : m_LedSigInput_Touch[i].SetBackColor(MIDRED);
		}
	}
	

/*
	CString strTemp = _T("");

	double dTemp_X_Min = 0.0f;
	double dTemp_X_Max = 0.0f;
	double dTemp_Y_Min = 0.0f;
	double dTemp_Y_Max = 0.0f;
	double dTemp_Z_Min = 0.0f;
	double dTemp_Z_Max = 0.0f;
	
	double dTemp_X_Posi = 0.0f;
	double dTemp_Y_Posi = 0.0f;
	double dTemp_Z_Posi = 0.0f;
	double dTemp_X_Posi_Act = 0.0f;
	double dTemp_Y_Posi_Act = 0.0f;
	double dTemp_Z_Posi_Act = 0.0f;

	//BOOL bOn1 = FALSE;
	BOOL bOn2 = FALSE;

	dTemp_X_Posi = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
	dTemp_Y_Posi = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);
	dTemp_Z_Posi = g_pDevice_Motion->GetCommandPos(axisZ[m_iHeadNo]);
	dTemp_X_Posi_Act = g_pDevice_Motion->GetActualPos(axisX[m_iHeadNo]);
	dTemp_Y_Posi_Act = g_pDevice_Motion->GetActualPos(axisY[m_iHeadNo]);
	dTemp_Z_Posi_Act = g_pDevice_Motion->GetActualPos(axisZ[m_iHeadNo]);

	//////////////////////////////////////////////////////////////////////////
	dTemp_X_Min = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CLEAN_POS - 1.52f;
	dTemp_X_Max = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CLEAN_POS + 1.52f;

	dTemp_Y_Min = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CLEAN_POS - 1.52f;
	dTemp_Y_Max = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CLEAN_POS + 1.52f;

	if ((dTemp_X_Posi > dTemp_X_Min) && (dTemp_X_Posi < dTemp_X_Max)
		&& (dTemp_Y_Posi > dTemp_Y_Min) && (dTemp_Y_Posi < dTemp_Y_Max))
	{
		m_ctrlELblLoadXY_Pos.SetBackColor(LIGHTGREEN);
		m_ctrlELblLoadXY_Pos.SetWindowText("Y");
	} 
	else
	{	
		m_ctrlELblLoadXY_Pos.SetBackColor(LIGHTRED);
		m_ctrlELblLoadXY_Pos.SetWindowText("N");
	}

//	 2. Align Pos Display
	dTemp_X_Min = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[m_iHeadNo] - 1.52f;//g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].ALIGN_POS_FIRST
	dTemp_X_Max = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[m_iHeadNo] + 1.52f;//g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].ALIGN_POS_FIRST

	dTemp_Y_Min = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[m_iHeadNo] - 1.52f;//g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].ALIGN_POS_FIRST
	dTemp_Y_Max = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[m_iHeadNo] + 1.52f;//g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].ALIGN_POS_FIRST	

	if ((dTemp_X_Posi > dTemp_X_Min) && (dTemp_X_Posi < dTemp_X_Max)
		&& (dTemp_Y_Posi > dTemp_Y_Min) && (dTemp_Y_Posi < dTemp_Y_Max))
	{
		m_ctrlELblAlignXY_Pos.SetBackColor(LIGHTGREEN);
		m_ctrlELblAlignXY_Pos.SetWindowText("Y");
	} 
	else
	{	
		m_ctrlELblAlignXY_Pos.SetBackColor(LIGHTRED);
		m_ctrlELblAlignXY_Pos.SetWindowText("N");
	}


	// 5. Purge Pos Display
	dTemp_X_Min = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_PURGE_POS - 1.52f;
	dTemp_X_Max = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_PURGE_POS + 1.52f;

	dTemp_Y_Min = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_PURGE_POS - 1.52f;
	dTemp_Y_Max = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_PURGE_POS + 1.52f;

	if ((dTemp_X_Posi > dTemp_X_Min) && (dTemp_X_Posi < dTemp_X_Max)
		&& (dTemp_Y_Posi > dTemp_Y_Min) && (dTemp_Y_Posi < dTemp_Y_Max))
	{
		m_ctrlELblPurgeX_Pos.SetBackColor(LIGHTGREEN);
		m_ctrlELblPurgeX_Pos.SetWindowText("Y");
	} 
	else
	{	
		m_ctrlELblPurgeX_Pos.SetBackColor(LIGHTRED);
		m_ctrlELblPurgeX_Pos.SetWindowText("N");
	}
	//

	// 6. Clear Pos Display
	dTemp_X_Min = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CLEAN_POS - 1.52f;
	dTemp_X_Max = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CLEAN_POS + 1.52f;

	dTemp_Y_Min = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CLEAN_POS - 1.52f;
	dTemp_Y_Max = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CLEAN_POS + 1.52f;	

	if ((dTemp_X_Posi > dTemp_X_Min) && (dTemp_X_Posi < dTemp_X_Max)
		&& (dTemp_Y_Posi > dTemp_Y_Min) && (dTemp_Y_Posi < dTemp_Y_Max))
	{
		m_ctrlELblCleanXY_Pos.SetBackColor(LIGHTGREEN);
		m_ctrlELblCleanXY_Pos.SetWindowText("Y");

		//GetDlgItem(IDC_ELBL_HANDLER_EASY_CLEAN_XY_POS)->EnableWindow(TRUE);
	} 
	else
	{	
		m_ctrlELblCleanXY_Pos.SetBackColor(LIGHTRED);
		m_ctrlELblCleanXY_Pos.SetWindowText("N");

		//GetDlgItem(IDC_ELBL_HANDLER_EASY_CLEAN_XY_POS)->EnableWindow(FALSE);
	}

	// 7. Nozzle Change Pos Display
	dTemp_X_Min = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CHANGE_POS - 1.52f;
	dTemp_X_Max = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CHANGE_POS + 1.52f;

	dTemp_Y_Min = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CHANGE_POS - 1.52f;
	dTemp_Y_Max = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CHANGE_POS + 1.52f;

	//dTemp_Z_Min = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[m_iHeadNo].NZL_CHANGE_POS - 1.52f;
	//dTemp_Z_Max = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[m_iHeadNo].NZL_CHANGE_POS + 1.52f;

	if ((dTemp_X_Posi > dTemp_X_Min) && (dTemp_X_Posi < dTemp_X_Max)&&
		(dTemp_Y_Posi > dTemp_Y_Min) && (dTemp_Y_Posi < dTemp_Y_Max))
	{
		m_ctrlELblNozzleChangeXYZ_Pos.SetBackColor(LIGHTGREEN);
		m_ctrlELblNozzleChangeXYZ_Pos.SetWindowText("Y");
	} 
	else
	{	
		m_ctrlELblNozzleChangeXYZ_Pos.SetBackColor(LIGHTRED);
		m_ctrlELblNozzleChangeXYZ_Pos.SetWindowText("N");
	}

	// 8. Jig Z Align Pos Display
	dTemp_X_Min = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_X[m_iHeadNo] - 1.52f;
	dTemp_X_Max = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_X[m_iHeadNo] + 1.52f;

	dTemp_Y_Min = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Y[m_iHeadNo] - 1.52f;
	dTemp_Y_Max = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Y[m_iHeadNo] + 1.52f;

	if ((dTemp_X_Posi > dTemp_X_Min) && (dTemp_X_Posi < dTemp_X_Max)&&
		(dTemp_Y_Posi > dTemp_Y_Min) && (dTemp_Y_Posi < dTemp_Y_Max))
	{
		m_ctrlELblJig_Z_Align_Pos.SetBackColor(LIGHTGREEN);
		m_ctrlELblJig_Z_Align_Pos.SetWindowText("Y");
	} 
	else
	{	
		m_ctrlELblJig_Z_Align_Pos.SetBackColor(LIGHTRED);
		m_ctrlELblJig_Z_Align_Pos.SetWindowText("N");
	}

	// 9. Laser Zero Pos Display
	dTemp_X_Min = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].LASER_TOUCH_POS - 1.52f;
	dTemp_X_Max = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].LASER_TOUCH_POS + 1.52f;

	dTemp_Y_Min = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].LASER_TOUCH_POS - 1.52f;
	dTemp_Y_Max = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].LASER_TOUCH_POS + 1.52f;

	if ((dTemp_X_Posi > dTemp_X_Min) && (dTemp_X_Posi < dTemp_X_Max)&&
		(dTemp_Y_Posi > dTemp_Y_Min) && (dTemp_Y_Posi < dTemp_Y_Max))
	{
		m_ctrlELblLaser_Zero_Pos.SetBackColor(LIGHTGREEN);
		m_ctrlELblLaser_Zero_Pos.SetWindowText("Y");
	} 
	else
	{	
		m_ctrlELblLaser_Zero_Pos.SetBackColor(LIGHTRED);
		m_ctrlELblLaser_Zero_Pos.SetWindowText("N");
	}

	// 10. Nozzle Touch Pos Display
	dTemp_X_Min = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_TOUCH_POS - 1.52f;
	dTemp_X_Max = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_TOUCH_POS + 1.52f;

	dTemp_Y_Min = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_TOUCH_POS - 1.52f;
	dTemp_Y_Max = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_TOUCH_POS + 1.52f;

	if ((dTemp_X_Posi > dTemp_X_Min) && (dTemp_X_Posi < dTemp_X_Max)&&
		(dTemp_Y_Posi > dTemp_Y_Min) && (dTemp_Y_Posi < dTemp_Y_Max))
	{
		m_ctrlELblNzl_Touch_Pos.SetBackColor(LIGHTGREEN);
		m_ctrlELblNzl_Touch_Pos.SetWindowText("Y");
	} 
	else
	{	
		m_ctrlELblNzl_Touch_Pos.SetBackColor(LIGHTRED);
		m_ctrlELblNzl_Touch_Pos.SetWindowText("N");
	}
*/
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
//// 1. Load
//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyLoadMove()
//{
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Load Move Started by User"));
//
//	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Close Door Open.!!!");
//		Dlg_MessageBox.DoModal();
//		return;
//	}
//
//	g_prcMain.m_bEQ_Running = TRUE;
//
//
//	// Laser Off
//	g_pCommLaser[m_iHeadNo].Laser_On(FALSE);
//	
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Ready Position Start"));
//	BOOL ret = TRUE;
//
//	// Head_XYZ_Move_Ready_Pos에서 Z축 이동한다... [6/14/2016 TOP_CM]
//	if (1)//g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE, FALSE) == TRUE)
//	{
//		//if(g_pDevice_Dio->Dio_InBitRead(IN_AREA_CHECK) == FALSE)
//		//{
//		//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Stop Moving, Area sensor is cheked"));	
//		//	((COctaPadDispenserView *)g_ptrView)->ShortMsgDisplay(_T("Stop Moving, Area sensor is cheked !"));
//		//	ret = FALSE;
//		//	return;
//		//}
//		if (g_pDevice_Part->Head_XYZ_Move_Ready_Pos(m_iHeadNo, TRUE, FALSE) == TRUE)
//		{	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Ready Position End"));	}
//		else
//		{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Moving to Ready Position is Error"));	ret = FALSE;	}
//	}
//	else
//	{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving Up Error"));	ret = FALSE;	}
//	
//
//	g_prcMain.m_bEQ_Running = FALSE;
//}


//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyLoadSaveXy()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Load X/Y/Z Setting Teaching 적용 Started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to save loading position ?");
//	Dlg_MessageBox.DoModal();
//
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
//
//	pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;
//
//	//CIPG 본딩//Z축은 사용자 입력에 의한 Teaching//
//	CString str = _T("");
//	double m_CurrentPos_X, m_CurrentPos_Y, m_CurrentPos_Z, pointTemp_X, pointTemp_Y, pointTemp_Z;
//	m_CurrentPos_X = m_CurrentPos_Y = m_CurrentPos_Z = pointTemp_X = pointTemp_Y = pointTemp_Z = 0.0;
//	m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
//	m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);
//	//m_CurrentPos_Z = g_pDevice_Motion->GetCommandPos(axisZ[m_iHeadNo]);
//
//	pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].READY_POS;
//	pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].READY_POS;
//	//pointTemp_Z = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[m_iHeadNo].READY_POS;
//
//	str.Format(" Head%d Teaching data is changed: X_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//	str.Format(" Head%d Teaching data is changed: Y_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//	//str.Format(" Head%d Teaching data is changed: Z_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Z, m_CurrentPos_Z);
//	//g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//	pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].READY_POS = m_CurrentPos_X;
//	pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].READY_POS = m_CurrentPos_Y;
//	//pDoc->m_TesterTeach.Head_Z_Teach[m_iHeadNo].READY_POS = m_CurrentPos_Z;
//
//	//////////////////////////////////////////////////////////////////////////
//	// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
//	// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
//	// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
//	if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
//	{
////			AfxMessageBox(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
//
//		CString str;
//		str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
//
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = str;
//		Dlg_MessageBox.DoModal();
//
//		return;
//	}
//	//////////////////////////////////////////////////////////////////////////
//}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
//// 2. Vision
//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyVisionMoveFirst()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Align Position Move Started by User"));
//	
//	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Align Position Start"));
//
//	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Close Door Open.!!!");
//		Dlg_MessageBox.DoModal();
//		return;
//	}
//
//	g_prcMain.m_bEQ_Running = TRUE;
//
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
//	{
//		if (g_pDevice_Part->Head_XY_Move_Niddle_Align_Pos(m_iHeadNo, TRAY_INPUT_1, 0, TRUE, FALSE))
//		{
//			if (! g_pDevice_Part->Head_Z_Move_Align_XY_Pos(m_iHeadNo, TRUE, TRUE))
//			{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Align Position Error"));	return;	}
//		}
//		else
//		{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Align Position Error"));	return;	}
//	}
//	else
//	{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	return;	}
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Align Position End"));
//
//	g_prcMain.m_bEQ_Running = FALSE;
//}


//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyVisionSaveXY()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Center X/Y Setting Teaching 적용 Started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to save Nozzle Center X/Y position ?");
//	Dlg_MessageBox.DoModal();
//
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
//
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	//////////////////////////////////////////////////////////////////////////
//	// Recipe에 저장... [9/5/2016 Administrator]
//	pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;
//
//	CString str = _T("");
//	double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;
//	double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];
//
//	///////////////////////////////////////////////////////////////////////////////////////////////////
//	m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisXY[m_iHeadNo][HEAD_X]);
//	m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisXY[m_iHeadNo][HEAD_Y]);
//
//	//for(int i = 0; i < NOZZLE_MAX; i++)
//	//{
//	//	if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//	//	{
//	//		m_CurrentPos_Z[i] = g_pDevice_Motion->GetCommandPos(axisZ[i]);
//	//	}
//	//}
//
//	pointTemp_X = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[m_iHeadNo];
//	pointTemp_Y = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[m_iHeadNo];
//
//	str.Format(" Head%d Recipe data is changed: X_ALIGN_POS_First  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_X, m_CurrentPos_X);
//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//	str.Format(" Head%d Recipe data is changed: Y_ALIGN_POS_First  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_Y, m_CurrentPos_Y);
//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//	//for(int i = 0; i < NOZZLE_MAX; i++)
//	//{
//	//	if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//	//	{
//	//		pointTemp_Z[i] = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Z[i];
//
//	//		str.Format(" Head%d Recipe data is changed: Z_ALIGN_POS_First  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
//	//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//	//	}
//	//}
//
//	pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[m_iHeadNo] = m_CurrentPos_X;
//	pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[m_iHeadNo] = m_CurrentPos_Y;
//
//	//for(int i = 0; i < NOZZLE_MAX; i++)
//	//{
//	//	if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//	//	{
//	//		pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Z[i] = m_CurrentPos_Z[i];
//	//	}
//	//}
//
//	if(!pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe Data File Save Error"));
////		AfxMessageBox("Recipe Data File Save Error");
//
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Recipe Data File Save Error");
//		Dlg_MessageBox.DoModal();
//	}
//	if(!pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("RecipeData File Read Error"));
////		AfxMessageBox("Recipe Data File Read Error");
//
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Recipe Data File Read Error");
//		Dlg_MessageBox.DoModal();
//	}
//
//	// 위치 갱신이 안되서 추가... [9/6/2016 Administrator]
//	g_pDevice_UserData->Get_Position_Table_of_Tray();
//
//	///////////////////////////////////////////////////////////////////////////////////////////////////
//}


////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////

//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyLaserMove()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Move Started by User"));
//
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY Move Laser Test Position Start"));
//
//	return;
//
//
//	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Close Door Open.!!!");
//		Dlg_MessageBox.DoModal();
//		return;
//	}
//
//	g_prcMain.m_bEQ_Running = TRUE;
//
//
//	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};
//
////	dGap_Offset[m_iHeadNo] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[m_iHeadNo].LASER_TOUCH_ZERO_TO_MASTER_JIG_OFFSET;
//
//
//	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
//	{
//		if (g_pDevice_Part->Head_XY_Move_Laser_CM_Pos(m_iHeadNo, 0, 0, 0, TRUE))
//		{
////			if (! g_pDevice_Part->Head_Z_Move_Laser_Zero_Pos(m_iHeadNo, TRUE, _HEAD_Z_OFFSET_5))
//			if (! g_pDevice_Part->Head_Z_Move_Laser_Zero_Pos(m_iHeadNo, TRUE, dGap_Offset))
//			{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Laser Test Position Error"));	return;	}
//		}
//		else
//		{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Laser Test Position Error"));	return;	}
//	}
//	else
//	{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	return;	}
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY Move Laser Test Position End"));
//
//	g_pDevice_LogCtrl->SaveLog(LOG_TEST, STEP_TEMP, _T("----------------------------------------------------------"));
//
//	pFrame->XSleep((int)(g_pDevice_UserData->m_TesterTeach.Process_Teach[m_iHeadNo].Laser_Start_Delay*1000.0));
//
//	g_pDevice_LogCtrl->m_strLogAdd.Format("[Teach Param] Laser_Start_Delay %.3f sec 완료",
//		(double)g_pDevice_UserData->m_TesterTeach.Process_Teach[m_iHeadNo].Laser_Start_Delay);
//
//	g_pDevice_LogCtrl->SaveLog(LOG_TEST, STEP_TEMP, _T(g_pDevice_LogCtrl->m_strLogAdd));
//	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T(g_pDevice_LogCtrl->m_strLogAdd));
//
//	g_prcMain.m_bEQ_Running = FALSE;
//}

//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyLaserTest()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();
//
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Test Started by User"));
//
//	g_pDevice_UserData->m_LaserJudgementResult[m_iHeadNo].result = 0.000;
//
//	double dValue = 0.0;
//
//	BOOL bOn = FALSE;
//
//	//LK-GO Signal Check
//	if(m_iHeadNo == NOZZLE_1)
//	{
//		bOn = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1);	
//	}
//	else if(m_iHeadNo == NOZZLE_2)
//	{
//		bOn = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_2);
//	}
//	else if(m_iHeadNo == NOZZLE_3)
//	{
//		bOn = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_3);
//	}
//	else if(m_iHeadNo == NOZZLE_4)
//	{
//		bOn = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_4);
//	}
//
//
//	if(bOn == FALSE) //GO Signal 범위 밖이면, 0.25mm 내리거나 올려보자...//TEST 후에...//
//	{
//		g_pDevice_UserData->m_LaserJudgementResult[m_iHeadNo].result = -999.999;
//
//		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
//		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
//		return;
//	}
//
//	//파나소닉 GAP 센서 변경 필요//
//
//	//if(m_iHeadNo == HEAD_A)
//	//{
//
//	//	if(g_pDevice_Motion->_get_Gap_Result(CONY_C1_AD, m_iHeadNo) != 0)
//	//	{
//	//		g_pDevice_UserData->m_LaserJudgementResult[m_iHeadNo].result = -999.999;
//
//	//		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
//	//		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
//	//		return;
//	//	}
//	//}
//	//else
//	//{
//	//	if(g_pDevice_Motion->_get_Gap_Result(CONY_C2_AD, m_iHeadNo) != 0)
//	//	{
//	//		g_pDevice_UserData->m_LaserJudgementResult[m_iHeadNo].result = -999.999;
//
//	//		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
//	//		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
//	//		return;
//	//	}
//	//}
//
//	double hlg1_data[4];
//
//	for(int NZL_Count = 0; NZL_Count < NOZZLE_MAX; NZL_Count++)
//	{
//		g_pHLG1Comm->Read_MeasData(NZL_Count+1,&hlg1_data[NZL_Count]);
//	}
//
//	CString strLaser;
//	strLaser.Format("Laser Result : 1: %.3f, 2: %.3f, 3: %.3f, 4: %.3f", hlg1_data[0],hlg1_data[1],hlg1_data[2],hlg1_data[3]);
//	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLaser);
//
//	//CString strTemp;
//	//strTemp.Format("Laser Result : %.3f", g_pDevice_UserData->m_LaserJudgementResult[m_iHeadNo].result);
//	//((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Test End"));
//}

// CM 상면에서 레이져가 '0'이 아니어도 Z 이동 없이 저장.
// 실 양산 중에는 Z 이동 없이 레이져 측정 진행 됨.
//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyLaserSaveZ()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser CM position Z offset teaching data saving started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to save Laser CM position Z offset teaching data ?");
//	Dlg_MessageBox.DoModal();
//
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
//	else
//	{
//		g_pDevice_UserData->m_LaserJudgementResult[m_iHeadNo].result = 0.000;
//
//		double dValue = 0.0;
//
//		BOOL bOn = FALSE;
//
//		//LK-GO Signal Check
//		if(m_iHeadNo == NOZZLE_1)
//		{
//			bOn = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1);	
//		}
//		else if(m_iHeadNo == NOZZLE_2)
//		{
//			bOn = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_2);
//		}
//		else if(m_iHeadNo == NOZZLE_3)
//		{
//			bOn = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_3);
//		}
//		else if(m_iHeadNo == NOZZLE_4)
//		{
//			bOn = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_4);
//		}
//
//
//		if(bOn == FALSE)
//		{
//			g_pDevice_UserData->m_LaserJudgementResult[m_iHeadNo].result = -999.999;
//
//			g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
//			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
//			return;
//		}
//
//		//파나소닉 GAP 센서 변경 필요//
//
//		//if(m_iHeadNo == HEAD_A)
//		//{
//		//	if(g_pDevice_Motion->_get_Gap_Result(CONY_C1_AD, m_iHeadNo) != 0)
//		//	{
//		//		g_pDevice_UserData->m_LaserJudgementResult[m_iHeadNo].result = -999.999;
//
//		//		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
//		//		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
//		//		return;
//		//	}
//		//}
//		//else
//		//{
//		//	if(g_pDevice_Motion->_get_Gap_Result(CONY_C2_AD, m_iHeadNo) != 0)
//		//	{
//		//		g_pDevice_UserData->m_LaserJudgementResult[m_iHeadNo].result = -999.999;
//
//		//		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
//		//		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
//		//		return;
//		//	}
//		//}
//
//		CString strTemp;
//		strTemp.Format("Laser Result : %.3f", g_pDevice_UserData->m_LaserJudgementResult[m_iHeadNo].result);
//		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);
//
//		pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;
//
//		CString str = _T("");
//		double m_CurrentPos_Z, pointTemp_Z, m_UpdatePos_Z;
//
//		m_CurrentPos_Z = g_pDevice_UserData->m_LaserJudgementResult[m_iHeadNo].result;
//
////		pointTemp_Z = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[m_iHeadNo].LASER_TOUCH_ZERO_TO_MASTER_JIG_OFFSET;
//
//		m_UpdatePos_Z = pointTemp_Z + m_CurrentPos_Z;
//
//		str.Format(" Head%d Teaching data is Updated: Z_Laser_offset  %.3f -> %.3f ", m_iHeadNo, pointTemp_Z, m_UpdatePos_Z);
//		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, str);
//
////		pDoc->m_TesterTeach.Head_Z_Teach[m_iHeadNo].LASER_TOUCH_ZERO_TO_MASTER_JIG_OFFSET	= m_UpdatePos_Z;
//
//		//////////////////////////////////////////////////////////////////////////
//		if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
//		{
//			CString str;
//			str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
//
//			CDlg_MessageBox Dlg_MessageBox;
//			Dlg_MessageBox.strMessage = str;
//			Dlg_MessageBox.DoModal();
//
//			return;
//		}
//		//////////////////////////////////////////////////////////////////////////
//	}
//}


//void CDlg_HandlerHandlerEasySetting::OnBnClickedOk()
//{
//	OnOK();
//}


//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyCleanMove()
//{
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Clean Move Started by User"));
//
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head X/Y/Z Move NZL Clean Position Start"));
//
//	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Close Door Open.!!!");
//		Dlg_MessageBox.DoModal();
//		return;
//	}
//
//	g_prcMain.m_bEQ_Running = TRUE;
//
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
//	{
//		if (g_pDevice_Part->Head_XY_Move_Nzl_Clean_Pos(m_iHeadNo, 0, TRUE) == TRUE)
//		{
//			if (! g_pDevice_Part->Head_Z_Move_Nzl_Clean_Pos(m_iHeadNo, TRUE))
//			{
//				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move NZL Clean Position Error"));	
//				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Moving to NZL Clean Position is Error"));	
//
//				return;	
//			}
//		}
//		else
//		{
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head X,Y Move NZL Clean position Error"));	
//			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y Moving to NZL Clean position is Error"));	
//			return;	
//		}
//	}
//	else
//	{	
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
//		return;	
//	}
//
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Clean Position End"));
//	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y,Z Moving to NZL Clean position is End"));
//
//	g_prcMain.m_bEQ_Running = FALSE;
//}

//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyCleanSaveXy()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Clean X/Y/Z Setting Teaching 적용 Started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to save Clean X/Y/Z position ?");
//	Dlg_MessageBox.DoModal();
//
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
//
//	{
//		pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;
//
//		CString str = _T("");
//		double m_CurrentPos_X, m_CurrentPos_Y, m_CurrentPos_Z1, m_CurrentPos_Z2, m_CurrentPos_Z3, m_CurrentPos_Z4, pointTemp_X, pointTemp_Y, pointTemp_Z1, pointTemp_Z2, pointTemp_Z3, pointTemp_Z4;
//
//		m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
//		m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);
//
//		m_CurrentPos_Z1 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_1]);
//		m_CurrentPos_Z2 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_2]);
//		m_CurrentPos_Z3 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_3]);
//		m_CurrentPos_Z4 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_4]);
//
//		pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CLEAN_POS;
//		pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CLEAN_POS;	
//
//		pointTemp_Z1 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_CLEAN;	
//		pointTemp_Z2 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_CLEAN;	
//		pointTemp_Z3 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_CLEAN;	
//		pointTemp_Z4 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_CLEAN;	
//
//		str.Format(" Head%d Teaching data is changed: X_NZL_CLEAN_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//		str.Format(" Head%d Teaching data is changed: Y_NZL_CLEAN_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//		if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE)
//		{
//			str.Format(" Head%d Teaching data is changed: Z_NZL_CLEAN_POS  %.3f -> %.3f ", NOZZLE_1, pointTemp_Z1, m_CurrentPos_Z1);
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_CLEAN = m_CurrentPos_Z1;
//		}
//		if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE)
//		{
//			str.Format(" Head%d Teaching data is changed: Z_NZL_CLEAN_POS  %.3f -> %.3f ", NOZZLE_2, pointTemp_Z2, m_CurrentPos_Z2);
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_CLEAN = m_CurrentPos_Z2;
//		}
//		if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
//		{
//			str.Format(" Head%d Teaching data is changed: Z_NZL_CLEAN_POS  %.3f -> %.3f ", NOZZLE_3, pointTemp_Z3, m_CurrentPos_Z3);
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_CLEAN = m_CurrentPos_Z3;
//		}
//		if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)
//		{
//			str.Format(" Head%d Teaching data is changed: Z_NZL_CLEAN_POS  %.3f -> %.3f ", NOZZLE_4, pointTemp_Z4, m_CurrentPos_Z4);
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_CLEAN = m_CurrentPos_Z4;
//		}
//
//		pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CLEAN_POS = m_CurrentPos_X;
//		pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CLEAN_POS = m_CurrentPos_Y;
//
//		//////////////////////////////////////////////////////////////////////////
//		// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
//		// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
//		// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
//		if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
//		{
////			AfxMessageBox(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
//
//			CString str;
//			str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
//
//			CDlg_MessageBox Dlg_MessageBox;
//			Dlg_MessageBox.strMessage = str;
//			Dlg_MessageBox.DoModal();
//
//			return;
//		}
//		//////////////////////////////////////////////////////////////////////////
//	}
//}

//void CDlg_HandlerHandlerEasySetting::OnTcnSelchangeTabHead(NMHDR *pNMHDR, LRESULT *pResult)
//{
//	int nIndex = 0;
//	nIndex = m_TabHead.GetCurSel();
//
//	switch(nIndex)
//	{
//	case 0: //HEAD_A:
//		{
//			m_TabHead.SetImageList(&ImgList2);
//			m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
//
//			m_dlgJog.m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
//		}
//		break;
//	//case 1: //HEAD_B:
//	//	{
//	//		m_TabHead.SetImageList(&ImgList3);
//	//		m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
//
//	//		m_dlgJog.m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
//	//	}
//	//	break;
//
//	default:
//		{
//			m_TabHead.SetImageList(&ImgList2);
//			m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
//
//			m_dlgJog.m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
//		}
//		break;
//	}
//	*pResult = 0;
//}

//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyPurgeMoveXz()
//{
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Moving to Epoxy purge point is Started by User"));
//
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Moving to Head X/Y/Z to Epoxy purge position is Started"));
//
//	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Close Door Open.!!!");
//		Dlg_MessageBox.DoModal();
//		return;
//	}
//
//	g_prcMain.m_bEQ_Running = TRUE;
//
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
//	{
//		if (g_pDevice_Part->Head_XY_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE) == TRUE)
//		{
//			if (! g_pDevice_Part->Head_Z_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE))
//			{	
//				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving to Epoxy purge Position is Error"));	
//				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Moving to Epoxy purge Position is Error"));	
//				return;	
//			}
//		}
//		else
//		{	
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head X,Y Moving to Epoxy purge position is Error"));	
//			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y Moving to Epoxy purge position is Error"));	
//			return;	
//		}
//	}
//	else
//	{	
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
//		return;	
//	}
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head X,Y,Z Moving to Epoxy purge position is End"));
//	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y,Z Moving to Epoxy purge position is End"));
//
//	g_prcMain.m_bEQ_Running = FALSE;
//}

//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyPurgeSaveXz()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Purge X/Y/Z Setting Teaching saving is Started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to Save X/Y/Z teaching position for Purge ?");
//	Dlg_MessageBox.DoModal();
//
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
//
//	{
//		pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;
//
//		CString str = _T("");
//		double m_CurrentPos_X, m_CurrentPos_Y, m_CurrentPos_Z1, m_CurrentPos_Z2, m_CurrentPos_Z3, m_CurrentPos_Z4, pointTemp_X, pointTemp_Y, pointTemp_Z1, pointTemp_Z2, pointTemp_Z3, pointTemp_Z4;
//
//		m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
//		m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);
//		
//		m_CurrentPos_Z1 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_1]);
//		m_CurrentPos_Z2 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_2]);
//		m_CurrentPos_Z3 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_3]);
//		m_CurrentPos_Z4 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_4]);
//
//		pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_PURGE_POS;
//		pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_PURGE_POS;
//
//		pointTemp_Z1 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_PURGE_POS;	
//		pointTemp_Z2 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_PURGE_POS;	
//		pointTemp_Z3 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_PURGE_POS;	
//		pointTemp_Z4 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_PURGE_POS;	
//
//
//		str.Format(" Head%d Teaching data is changed: X_NZL_PURGE_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//		str.Format(" Head%d Teaching data is changed: Y_NZL_PURGE_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//
//		if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE)
//		{
//			str.Format(" Head%d Teaching data is changed: Z_NZL_PURGE_POS  %.3f -> %.3f ", NOZZLE_1, pointTemp_Z1, m_CurrentPos_Z1);
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_PURGE_POS = m_CurrentPos_Z1;
//		}
//		if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE)
//		{
//			str.Format(" Head%d Teaching data is changed: Z_NZL_PURGE_POS  %.3f -> %.3f ", NOZZLE_2, pointTemp_Z2, m_CurrentPos_Z2);
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_PURGE_POS = m_CurrentPos_Z2;
//		}
//		if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
//		{
//			str.Format(" Head%d Teaching data is changed: Z_NZL_PURGE_POS  %.3f -> %.3f ", NOZZLE_3, pointTemp_Z3, m_CurrentPos_Z3);
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_PURGE_POS = m_CurrentPos_Z3;
//		}
//		if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)
//		{
//			str.Format(" Head%d Teaching data is changed: Z_NZL_PURGE_POS  %.3f -> %.3f ", NOZZLE_4, pointTemp_Z4, m_CurrentPos_Z4);
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_PURGE_POS = m_CurrentPos_Z4;
//		}
//
//		pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_PURGE_POS = m_CurrentPos_X;
//		pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_PURGE_POS = m_CurrentPos_Y;
//
//		//////////////////////////////////////////////////////////////////////////
//		// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
//		// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
//		// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
//		if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
//		{
////			AfxMessageBox(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
//
//			CString str;
//			str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
//
//			CDlg_MessageBox Dlg_MessageBox;
//			Dlg_MessageBox.strMessage = str;
//			Dlg_MessageBox.DoModal();
//
//			return;
//		}
//		//////////////////////////////////////////////////////////////////////////
//	}
//}

//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyNozzleChangeMoveXyz()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Change Move Started by User"));
//
//	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Close Door Open.!!!");
//		Dlg_MessageBox.DoModal();
//		return;
//	}
//
//	g_prcMain.m_bEQ_Running = TRUE;
//
//
//	// Laser Off
//	g_pCommLaser[m_iHeadNo].Laser_On(FALSE);
//	
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Nozzle Change Position Start"));
//	BOOL ret = TRUE;
//
//	if (1)//g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE, FALSE) == TRUE)
//	{
//	/*	if(g_pDevice_Dio->Dio_InBitRead(IN_AREA_CHECK) == FALSE)
//		{
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Stop Moving, Area sensor is cheked"));	
//			((COctaPadDispenserView *)g_ptrView)->ShortMsgDisplay(_T("Stop Moving, Area sensor is cheked !"));
//			ret = FALSE;
//			return;
//		}*/
//		if (g_pDevice_Part->Head_XYZ_Move_Nozzle_Change_Pos(m_iHeadNo, TRUE, FALSE) == TRUE)
//		{	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Nozzle Change Position End"));	}
//		else
//		{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Moving to Nozzle Change Position is Error"));	ret = FALSE;	}
//	}
//	else
//	{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving Up Error"));	ret = FALSE;	}
//
//	g_prcMain.m_bEQ_Running = FALSE;
//}

//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyNozzleChangeSaveXyz()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Change X/Y/Z Setting Teaching 적용 Started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to save Nozzle Change position ?");
//	Dlg_MessageBox.DoModal();
//
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
//
//	{
//		pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;
//
//		//CIPG 본딩//Z축은 사용자 입력에 의한 Teaching//
//		CString str = _T("");
//		double m_CurrentPos_X, m_CurrentPos_Y, m_CurrentPos_Z, pointTemp_X, pointTemp_Y, pointTemp_Z;
//		m_CurrentPos_X = m_CurrentPos_Y = m_CurrentPos_Z = pointTemp_X = pointTemp_Y = pointTemp_Z = 0.0;
//		m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
//		m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);
//		//m_CurrentPos_Z = g_pDevice_Motion->GetCommandPos(axisZ[m_iHeadNo]);
//
//		pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CHANGE_POS;
//		pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CHANGE_POS;
//		//pointTemp_Z = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[m_iHeadNo].NZL_CHANGE_POS;
//
//		str.Format(" Head%d Teaching data is changed: X_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//		str.Format(" Head%d Teaching data is changed: Y_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//		//str.Format(" Head%d Teaching data is changed: Z_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Z, m_CurrentPos_Z);
//		//g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//		pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CHANGE_POS = m_CurrentPos_X;
//		pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CHANGE_POS = m_CurrentPos_Y;
//		//pDoc->m_TesterTeach.Head_Z_Teach[m_iHeadNo].NZL_CHANGE_POS = m_CurrentPos_Z;
//
//
//		if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
//		{
//			CString str;
//			str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
//
//			CDlg_MessageBox Dlg_MessageBox;
//			Dlg_MessageBox.strMessage = str;
//			Dlg_MessageBox.DoModal();
//
//			return;
//		}
//	}
//}

//void CDlg_HandlerHandlerEasySetting::OnBnClickedBtnHHandlerEasyDispFlag()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Dispensing Complete Flag Pushed by User"));
//
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Dispensing Complete Flag Pushed"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to initialize [Dispensing Complete Flag]?");
//	Dlg_MessageBox.DoModal();
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
//	else
//	{
//		g_prcMain.m_bDispensingComplete = TRUE;
//	}
//
//	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T(g_pDevice_LogCtrl->m_strLogAdd));
//}

void CDlg_HandlerHandlerEasySetting::UpdateHeadSelectData()
{
// 	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
// 	COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();
// 
// 	//HEAD Select update//
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_1_ENABLE_POS) )->GetCheck() == TRUE )
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_1] = TRUE;
// 	}
// 	else
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_1] = FALSE;
// 	}
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_2_ENABLE_POS) )->GetCheck() == TRUE )
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_2] = TRUE;
// 	}
// 	else
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_2] = FALSE;
// 	}
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_3_ENABLE_POS) )->GetCheck() == TRUE )
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_3] = TRUE;
// 	}
// 	else
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_3] = FALSE;
// 	}
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_4_ENABLE_POS) )->GetCheck() == TRUE )
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_4] = TRUE;
// 	}
// 	else
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_4] = FALSE;
// 	}
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosReady()
{
	m_iSelectedBtnID = IDC_EBTN_VIEW_POS_READY;
	UpdateSelectedBtn(m_iSelectedBtnID);		// 버튼 선택
	UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신

	return;
}

void CDlg_HandlerHandlerEasySetting::MoveToReadyPos()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Moving to Maint position is Started by User"));

	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;
	
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Maint Position Start"));
	BOOL ret = TRUE;


	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XYZ_Move_Ready_Pos(m_iHeadNo, TRUE, TRUE) == TRUE)
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Maint Position End"));	ret = FALSE;	

			//Jig Unclamp 추가
			g_pDevice_Part->JigClamp_On(0, FALSE, FALSE);
			g_pDevice_Part->JigClamp_On(1, FALSE, FALSE);
			g_pDevice_Part->JigClamp_On(2, FALSE, FALSE);
			g_pDevice_Part->JigClamp_On(3, FALSE, FALSE);
		}
		else
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XYZ Moving to Maint Position is Error"));	ret = FALSE;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving Up Error"));	ret = FALSE;	
	}

	g_prcMain.m_bEQ_Running = FALSE;
}

// void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosReadySave()
void CDlg_HandlerHandlerEasySetting::SaveReadyPos(BOOL bSaveMotorPosi)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Ready X/Y Position saving is started by User"));

// 	CDlg_MessageBox Dlg_MessageBox;
// 	Dlg_MessageBox.strMessage = _T("Do you want to save Ready X/Y position ?");
// 	Dlg_MessageBox.DoModal();
// 
// 
// 	if(Dlg_MessageBox.bMessageOK == FALSE) 
// 	{
// 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
// 		return;
// 	}

	pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

	//CIPG 본딩//Z축은 사용자 입력에 의한 Teaching//
	CString str = _T("");
	double m_CurrentPos_X, m_CurrentPos_Y, m_CurrentPos_Z, pointTemp_X, pointTemp_Y, pointTemp_Z;
	m_CurrentPos_X = m_CurrentPos_Y = m_CurrentPos_Z = pointTemp_X = pointTemp_Y = pointTemp_Z = 0.0;

	if(bSaveMotorPosi == TRUE)
	{
		m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
		m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);
		//m_CurrentPos_Z = g_pDevice_Motion->GetCommandPos(axisZ[0]);
	}
	else
	{
		GetDlgItemText(IDC_EBTN_TEACH_POS_X, str);
		m_CurrentPos_X = atof(str);
		GetDlgItemText(IDC_EBTN_TEACH_POS_Y, str);
		m_CurrentPos_Y = atof(str);
// 		GetDlgItemText(IDC_EBTN_TEACH_POS_Z1, str);
// 		m_CurrentPos_Z = atof(str);
	}

// 	if((m_CurrentPos_Z < 0.0) || (20.0 < m_CurrentPos_Z))
// 	{
// 		CString str;
// 		str.Format(_T("Maint Z Pos range(0~20) over error"));
// 
// 
// 		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
// 		Dlg_MSG_Alarm.Set_MB_Param(_T("Maint Z Pos range(0~20) over error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
// 		Dlg_MSG_Alarm.DoModal();
// 
// 		return;
// 	}

	pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].READY_POS;
	pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].READY_POS;
// 	pointTemp_Z = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[0].READY_POS;

	str.Format(" Head%d Teaching data is changed: X_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
	str.Format(" Head%d Teaching data is changed: Y_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
// 	str.Format(" Head%d Teaching data is changed: Z1_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Z, m_CurrentPos_Z);
// 	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
// 	str.Format(" Head%d Teaching data is changed: Z2_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Z, m_CurrentPos_Z);
// 	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
// 	str.Format(" Head%d Teaching data is changed: Z3_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Z, m_CurrentPos_Z);
// 	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
// 	str.Format(" Head%d Teaching data is changed: Z4_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Z, m_CurrentPos_Z);
// 	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

	pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].READY_POS = m_CurrentPos_X;
	pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].READY_POS = m_CurrentPos_Y;
	pDoc->m_TesterTeach.Head_Z_Teach[0].READY_POS = 1.0;
	pDoc->m_TesterTeach.Head_Z_Teach[1].READY_POS = 1.0;
	pDoc->m_TesterTeach.Head_Z_Teach[2].READY_POS = 1.0;
	pDoc->m_TesterTeach.Head_Z_Teach[3].READY_POS = 1.0;

	if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
	{
//			AfxMessageBox(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);

		CString str;
		str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = str;
		Dlg_MessageBox.DoModal();

		return;
	}
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNozzleChange()
{
	m_iSelectedBtnID = IDC_EBTN_VIEW_POS_NOZZLE_CHANGE;
	UpdateSelectedBtn(m_iSelectedBtnID);		// 버튼 선택
	UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신

	return;
}

void CDlg_HandlerHandlerEasySetting::MoveToNeedleChangePos()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Moving to Needle change position is Started by User"));

	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;
	
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Nozzle Change Position Start"));
	BOOL ret = TRUE;

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
// 		if (g_pDevice_Part->Head_XYZ_Move_Nozzle_Change_Pos(m_iHeadNo, TRUE, FALSE) == TRUE)
// 		{
// 			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Nozzle Change Position End"));
// 		}
// 		else
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Moving to Nozzle Change Position is Error"));	ret = FALSE;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving Up Error"));	ret = FALSE;	
	}

	g_prcMain.m_bEQ_Running = FALSE;
}

//void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNzkChangeSave()
// void CDlg_HandlerHandlerEasySetting::SaveNeedleChangePos(BOOL bSaveMotorPosi)
// {
// 	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
// 	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
// 
// 	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Saving Needle Change X/Y/Z Teaching Started by User"));
// 
// // 	CDlg_MessageBox Dlg_MessageBox;
// // 	Dlg_MessageBox.strMessage = _T("Do you want to save Needle Change position ?");
// // 	Dlg_MessageBox.DoModal();
// // 
// // 
// // 	if(Dlg_MessageBox.bMessageOK == FALSE) 
// // 	{
// // 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
// // 		return;
// // 	}
// 
// 	pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;
// 
// 	CString str = _T("");
// 	double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;
// 	double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];
// 	m_CurrentPos_X = m_CurrentPos_Y = pointTemp_X = pointTemp_Y = 0.0;
// 
// 	if(bSaveMotorPosi == TRUE)
// 	{
// 		m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
// 		m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);
// 	}
// 	else
// 	{
// 		GetDlgItemText(IDC_EBTN_TEACH_POS_X, str);
// 		m_CurrentPos_X = atof(str);
// 		GetDlgItemText(IDC_EBTN_TEACH_POS_Y, str);
// 		m_CurrentPos_Y = atof(str);
// 	}
// 
// 	pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CHANGE_POS;
// 	pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CHANGE_POS;
// 
// 	str.Format(" Head%d Teaching data is changed: X_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
// 	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
// 	str.Format(" Head%d Teaching data is changed: Y_READY_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
// 	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
// 
// 	pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CHANGE_POS = m_CurrentPos_X;
// 	pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CHANGE_POS = m_CurrentPos_Y;
// 
// 
// 		int Z_Posi_ID[NOZZLE_MAX] = {IDC_EBTN_TEACH_POS_Z1, IDC_EBTN_TEACH_POS_Z2, IDC_EBTN_TEACH_POS_Z3, IDC_EBTN_TEACH_POS_Z4};
// 		for(int i = 0; i < NOZZLE_MAX; i++)
// 		{
// 			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
// 			{
// 				if(bSaveMotorPosi == TRUE)
// 				{
// 					m_CurrentPos_Z[i] = g_pDevice_Motion->GetCommandPos(axisZ[i]);
// 				}
// 				else
// 				{
// 					GetDlgItemText(Z_Posi_ID[i], str);
// 					m_CurrentPos_Z[i] = atof(str);
// 				}
// 
// 				pointTemp_Z[i] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].NZL_CHANGE_POS;	
// 
// 				str.Format(" Head%d Teaching data is changed: Z NZL_CHANGE_POS  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
// 				g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);
// 
// 				pDoc->m_TesterTeach.Head_Z_Teach[i].NZL_CHANGE_POS = m_CurrentPos_Z[i];
// 			}
// 		}
// 
// 
// 	if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
// 	{
// 		CString str;
// 		str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
// 
// 		CDlg_MessageBox Dlg_MessageBox;
// 		Dlg_MessageBox.strMessage = str;
// 		Dlg_MessageBox.DoModal();
// 
// 		return;
// 	}
// }

void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosPurge()
{
	m_iSelectedBtnID = IDC_EBTN_VIEW_POS_PURGE;
	UpdateSelectedBtn(m_iSelectedBtnID);		// 버튼 선택
	UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신

	return;
}

void CDlg_HandlerHandlerEasySetting::MoveToPurgePos()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Moving to Epoxy purge point is Started by User"));

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Moving to Head X/Y/Z to Epoxy purge position is Started"));

	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE) == TRUE)
		{
			if (! g_pDevice_Part->Head_Z_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE))
			{	
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving to Epoxy purge Position is Error"));	
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Moving to Epoxy purge Position is Error"));	
				return;	
			}
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head X,Y Moving to Epoxy purge position is Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y Moving to Epoxy purge position is Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head X,Y,Z Moving to Epoxy purge position is End"));
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y,Z Moving to Epoxy purge position is End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

// void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosPurgeSave()
void CDlg_HandlerHandlerEasySetting::SavePurgePos(BOOL bSaveMotorPosi)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Purge X/Y/Z Setting Teaching saving is Started by User"));

// 	CDlg_MessageBox Dlg_MessageBox;
// 	Dlg_MessageBox.strMessage = _T("Do you want to Save X/Y/Z teaching position for Purge ?");
// 	Dlg_MessageBox.DoModal();
// 
// 
// 	if(Dlg_MessageBox.bMessageOK == FALSE) 
// 	{
// 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
// 		return;
// 	}

	pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

	CString str = _T("");
	double m_CurrentPos_X, m_CurrentPos_Y, m_CurrentPos_Z1, m_CurrentPos_Z2, m_CurrentPos_Z3, m_CurrentPos_Z4, pointTemp_X, pointTemp_Y, pointTemp_Z1, pointTemp_Z2, pointTemp_Z3, pointTemp_Z4;

	if(bSaveMotorPosi == TRUE)
	{
		m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
		m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);

		m_CurrentPos_Z1 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_1]);
		m_CurrentPos_Z2 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_2]);
		m_CurrentPos_Z3 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_3]);
		m_CurrentPos_Z4 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_4]);
	}
	else
	{
		GetDlgItemText(IDC_EBTN_TEACH_POS_X, str);
		m_CurrentPos_X = atof(str);
		GetDlgItemText(IDC_EBTN_TEACH_POS_Y, str);
		m_CurrentPos_Y = atof(str);
		GetDlgItemText(IDC_EBTN_TEACH_POS_Z1, str);
		m_CurrentPos_Z1 = atof(str);
		GetDlgItemText(IDC_EBTN_TEACH_POS_Z2, str);
		m_CurrentPos_Z2 = atof(str);
		GetDlgItemText(IDC_EBTN_TEACH_POS_Z3, str);
		m_CurrentPos_Z3 = atof(str);
		GetDlgItemText(IDC_EBTN_TEACH_POS_Z4, str);
		m_CurrentPos_Z4 = atof(str);
	}

	pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_PURGE_POS;
	pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_PURGE_POS;

	pointTemp_Z1 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_PURGE_POS;	
	pointTemp_Z2 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_PURGE_POS;	
	pointTemp_Z3 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_PURGE_POS;	
	pointTemp_Z4 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_PURGE_POS;	


	str.Format(" Head%d Teaching data is changed: X_NZL_PURGE_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
	str.Format(" Head%d Teaching data is changed: Y_NZL_PURGE_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);


	if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE)
	{
		str.Format(" Head%d Teaching data is changed: Z_NZL_PURGE_POS  %.3f -> %.3f ", NOZZLE_1, pointTemp_Z1, m_CurrentPos_Z1);
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

		pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_PURGE_POS = m_CurrentPos_Z1;
	}
	if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE)
	{
		str.Format(" Head%d Teaching data is changed: Z_NZL_PURGE_POS  %.3f -> %.3f ", NOZZLE_2, pointTemp_Z2, m_CurrentPos_Z2);
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

		pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_PURGE_POS = m_CurrentPos_Z2;
	}
	if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
	{
		str.Format(" Head%d Teaching data is changed: Z_NZL_PURGE_POS  %.3f -> %.3f ", NOZZLE_3, pointTemp_Z3, m_CurrentPos_Z3);
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

		pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_PURGE_POS = m_CurrentPos_Z3;
	}
	if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)
	{
		str.Format(" Head%d Teaching data is changed: Z_NZL_PURGE_POS  %.3f -> %.3f ", NOZZLE_4, pointTemp_Z4, m_CurrentPos_Z4);
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

		pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_PURGE_POS = m_CurrentPos_Z4;
	}

	pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_PURGE_POS = m_CurrentPos_X;
	pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_PURGE_POS = m_CurrentPos_Y;

	//////////////////////////////////////////////////////////////////////////
	// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
	// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
	// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
	if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
	{
//			AfxMessageBox(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);

		CString str;
		str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = str;
		Dlg_MessageBox.DoModal();

		return;
	}
	//////////////////////////////////////////////////////////////////////////
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosDipping()
{
	m_iSelectedBtnID = IDC_EBTN_VIEW_POS_DIPPING;
	UpdateSelectedBtn(m_iSelectedBtnID);		// 버튼 선택
	UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신

	return;
}

void CDlg_HandlerHandlerEasySetting::MoveToDippingPos()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Clean Move Started by User"));

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head X/Y/Z Move NZL Clean Position Start"));

	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//220608 smkang Dipping Offset
	if(g_nDippingCount == g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nDipping_Offset_Col)
		g_nDippingCount = 0;
	else
		g_nDippingCount++;


	//선택된 Head update
	UpdateHeadSelectData();

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Nzl_Clean_Pos(m_iHeadNo, 0, TRUE) == TRUE)
		{
			if (! g_pDevice_Part->Head_Z_Move_Nzl_Clean_Pos(m_iHeadNo, TRUE))
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move NZL Clean Position Error"));	
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Moving to NZL Clean Position is Error"));	

				return;	
			}
		}
		else
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head X,Y Move NZL Clean position Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y Moving to NZL Clean position is Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		return;	
	}

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Clean Position End"));
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head X,Y,Z Moving to NZL Clean position is End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

// void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosDippingSave()
void CDlg_HandlerHandlerEasySetting::SaveDippingPos(BOOL bSaveMotorPosi)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Saving Dipping position X/Y/Z is started by User"));

// 	CDlg_MessageBox Dlg_MessageBox;
// 	Dlg_MessageBox.strMessage = _T("Do you want to save Dipping position X/Y/Z ?");
// 	Dlg_MessageBox.DoModal();
// 
// 
// 	if(Dlg_MessageBox.bMessageOK == FALSE) 
// 	{
// 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
// 		return;
// 	}

	{
		pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

		CString str = _T("");
		double m_CurrentPos_X, m_CurrentPos_Y, m_CurrentPos_Z1, m_CurrentPos_Z2, m_CurrentPos_Z3, m_CurrentPos_Z4, pointTemp_X, pointTemp_Y, pointTemp_Z1, pointTemp_Z2, pointTemp_Z3, pointTemp_Z4;

		if(bSaveMotorPosi == TRUE)
		{
			m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
			m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);

			m_CurrentPos_Z1 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_1]);
			m_CurrentPos_Z2 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_2]);
			m_CurrentPos_Z3 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_3]);
			m_CurrentPos_Z4 = g_pDevice_Motion->GetCommandPos(axisZ[NOZZLE_4]);
		}
		else
		{
			GetDlgItemText(IDC_EBTN_TEACH_POS_X, str);
			m_CurrentPos_X = atof(str);
			GetDlgItemText(IDC_EBTN_TEACH_POS_Y, str);
			m_CurrentPos_Y = atof(str);
			GetDlgItemText(IDC_EBTN_TEACH_POS_Z1, str);
			m_CurrentPos_Z1 = atof(str);
			GetDlgItemText(IDC_EBTN_TEACH_POS_Z2, str);
			m_CurrentPos_Z2 = atof(str);
			GetDlgItemText(IDC_EBTN_TEACH_POS_Z3, str);
			m_CurrentPos_Z3 = atof(str);
			GetDlgItemText(IDC_EBTN_TEACH_POS_Z4, str);
			m_CurrentPos_Z4 = atof(str);
		}

		pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CLEAN_POS;
		pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CLEAN_POS;	

		pointTemp_Z1 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_CLEAN;	
		pointTemp_Z2 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_CLEAN;	
		pointTemp_Z3 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_CLEAN;	
		pointTemp_Z4 = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_CLEAN;	

		str.Format(" Head%d Teaching data is changed: X_NZL_CLEAN_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
		str.Format(" Head%d Teaching data is changed: Y_NZL_CLEAN_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

		if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE)
		{
			str.Format(" Head%d Teaching data is changed: Z_NZL_CLEAN_POS  %.3f -> %.3f ", NOZZLE_1, pointTemp_Z1, m_CurrentPos_Z1);
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_CLEAN = m_CurrentPos_Z1;
		}
		if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE)
		{
			str.Format(" Head%d Teaching data is changed: Z_NZL_CLEAN_POS  %.3f -> %.3f ", NOZZLE_2, pointTemp_Z2, m_CurrentPos_Z2);
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_CLEAN = m_CurrentPos_Z2;
		}
		if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
		{
			str.Format(" Head%d Teaching data is changed: Z_NZL_CLEAN_POS  %.3f -> %.3f ", NOZZLE_3, pointTemp_Z3, m_CurrentPos_Z3);
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_CLEAN = m_CurrentPos_Z3;
		}
		if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)
		{
			str.Format(" Head%d Teaching data is changed: Z_NZL_CLEAN_POS  %.3f -> %.3f ", NOZZLE_4, pointTemp_Z4, m_CurrentPos_Z4);
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_CLEAN = m_CurrentPos_Z4;
		}

		pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CLEAN_POS = m_CurrentPos_X;
		pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CLEAN_POS = m_CurrentPos_Y;

		//////////////////////////////////////////////////////////////////////////
		// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
		// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
		// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
		if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
		{
//			AfxMessageBox(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);

			CString str;
			str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);

			CDlg_MessageBox Dlg_MessageBox;
			Dlg_MessageBox.strMessage = str;
			Dlg_MessageBox.DoModal();

			return;
		}
		//////////////////////////////////////////////////////////////////////////
	}
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNozzleCenter()
{
	m_iSelectedBtnID = IDC_EBTN_VIEW_POS_NOZZLE_CENTER;
	UpdateSelectedBtn(m_iSelectedBtnID);		// 버튼 선택
	UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosMasterJigZ_Zero()
{
	m_iSelectedBtnID = IDC_EBTN_VIEW_POS_MASTER_JIG_Z;
	UpdateSelectedBtn(m_iSelectedBtnID);		// 버튼 선택
	UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
}

void CDlg_HandlerHandlerEasySetting::MoveToNozzleCenterCalPos()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Align Position Move Started by User"));
	
	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XY Move Align Position Start"));

	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Niddle_Zero_Pos(m_iHeadNo, TRAY_INPUT_1, 0, TRUE, FALSE))
		{
			if (! g_pDevice_Part->Head_Z_Move_Align_XY_Pos(m_iHeadNo, TRUE, TRUE))
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Align Up position Error"));	
				return;	
			}
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Align Position Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
		return;
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY Move Align Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerHandlerEasySetting::MoveToMasterJigZZeroPos()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : MasterJig Z Zero Move Started by User"));

	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XY MasterJig Z Zero Position Start"));

	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_MasterJigZ_Zero_Pos(m_iHeadNo, TRUE))
		{
			if(!g_pDevice_Part->Head_Z_Move_Align_XY_Pos(m_iHeadNo, TRUE, TRUE))
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Master Jig Z Zero position Error"));	
				return;	
			}
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Master Jig Z Zero Position Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
		return;
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY Move Master Jig Z Zero Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

// void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNozzleCenterSave()
void CDlg_HandlerHandlerEasySetting::SaveNozzleCenterPos(BOOL bSaveMotorPosi)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Niddle Center X/Y position saving Started by User"));

// 	CDlg_MessageBox Dlg_MessageBox;
// 	Dlg_MessageBox.strMessage = _T("Do you want to save Nozzle Center X/Y position ?");
// 	Dlg_MessageBox.DoModal();
// 
// 
// 	if(Dlg_MessageBox.bMessageOK == FALSE) 
// 	{
// 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
// 		return;
// 	}

	//선택된 Head update
	UpdateHeadSelectData();

	//////////////////////////////////////////////////////////////////////////
	// Recipe에 저장... [9/5/2016 Administrator]
	pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;

	CString str = _T("");
	double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;
	//double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];

	///////////////////////////////////////////////////////////////////////////////////////////////////

	if(bSaveMotorPosi == TRUE)
	{
		m_CurrentPos_X = g_pDevice_Motion->GetActualPos(axisX[m_iHeadNo]);
		m_CurrentPos_Y = g_pDevice_Motion->GetActualPos(axisY[m_iHeadNo]);
	}
	else
	{
		GetDlgItemText(IDC_EBTN_TEACH_POS_X, str);
		m_CurrentPos_X = atof(str);
		GetDlgItemText(IDC_EBTN_TEACH_POS_Y, str);
		m_CurrentPos_Y = atof(str);
	}

	//for(int i = 0; i < NOZZLE_MAX; i++)
	//{
	//	if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
	//	{
	//		m_CurrentPos_Z[i] = g_pDevice_Motion->GetCommandPos(axisZ[i]);
	//	}
	//}

	pointTemp_X = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[m_iHeadNo];
	pointTemp_Y = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[m_iHeadNo];

	str.Format(" Head%d Recipe data is changed: X_ALIGN_POS_First  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_X, m_CurrentPos_X);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
	str.Format(" Head%d Recipe data is changed: Y_ALIGN_POS_First  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_Y, m_CurrentPos_Y);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

	//for(int i = 0; i < NOZZLE_MAX; i++)
	//{
	//	if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
	//	{
	//		pointTemp_Z[i] = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Z[i];

	//		str.Format(" Head%d Recipe data is changed: Z_ALIGN_POS_First  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
	//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
	//	}
	//}

	pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[m_iHeadNo] = m_CurrentPos_X;
	pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[m_iHeadNo] = m_CurrentPos_Y;

	//for(int i = 0; i < NOZZLE_MAX; i++)
	//{
	//	if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
	//	{
	//		pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Z[i] = m_CurrentPos_Z[i];
	//	}
	//}

	if(!pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe Data File Save Error"));
//		AfxMessageBox("Recipe Data File Save Error");

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = _T("Recipe Data File Save Error");
		Dlg_MessageBox.DoModal();
	}
	if(!pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("RecipeData File Read Error"));
//		AfxMessageBox("Recipe Data File Read Error");

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = _T("Recipe Data File Read Error");
		Dlg_MessageBox.DoModal();
	}

	//--------------------------------------------------------------------------------------------------------------------------
	//Z축 추가
// 	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Saving Nozzle Center Z Teaching Started by User"));
// 
// 	{
// 		pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;
// 
// 		CString str = _T("");
// 		double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];
// 
// 		int Z_Posi_ID[NOZZLE_MAX] = {IDC_EBTN_TEACH_POS_Z1, IDC_EBTN_TEACH_POS_Z2, IDC_EBTN_TEACH_POS_Z3, IDC_EBTN_TEACH_POS_Z4};
// 		for(int i = 0; i < NOZZLE_MAX; i++)
// 		{
// 			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
// 			{
// 				if(bSaveMotorPosi == TRUE)
// 				{
// 					m_CurrentPos_Z[i] = g_pDevice_Motion->GetActualPos(axisZ[i]);
// 				}
// 				else
// 				{
// 					GetDlgItemText(Z_Posi_ID[i], str);
// 					m_CurrentPos_Z[i] = atof(str);
// 				}
// 
// 				pointTemp_Z[i] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].NOZZLE_CENTER_FIRST_POS;	
// 
// 				str.Format(" Head%d Teaching data is changed: Z_NOZZLE_CENTER_FIRST_POS  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
// 				g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);
// 
// 				pDoc->m_TesterTeach.Head_Z_Teach[i].NOZZLE_CENTER_FIRST_POS = m_CurrentPos_Z[i];
// 			}
// 		}
// 
// 		if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
// 		{
// 			CString str;
// 			str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
// 			//			AfxMessageBox(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
// 
// 			CDlg_MessageBox Dlg_MessageBox;
// 			Dlg_MessageBox.strMessage = str;
// 			Dlg_MessageBox.DoModal();
// 
// 			return;
// 		}
// 		//////////////////////////////////////////////////////////////////////////
// 	}
// 
// 	//Z축 기준 위치가 변경된 경우, 해당 교정 flag를 초기화 한다.
// 	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
// 	{
// 		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
// 		{
// 			g_prcMain.bCalibrationComplete[nNozzleNo][1] = FALSE;
// 			g_prcMain.bCalibrationComplete[nNozzleNo][3] = FALSE;
// 		}
// 	}
	//--------------------------------------------------------------------------------------------------------------------------


	// 위치 갱신이 안되서 추가... [9/6/2016 Administrator]
	//g_pDevice_UserData->Get_Position_Table_of_Tray();

	///////////////////////////////////////////////////////////////////////////////////////////////////
}

void CDlg_HandlerHandlerEasySetting::SaveMasterJigZ_ZeroPos( BOOL bSaveMotorPosi )
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : MasterJig Z Zero X/Y position saving Started by User"));

	//선택된 Head update
	UpdateHeadSelectData();

	//////////////////////////////////////////////////////////////////////////
	// Recipe에 저장... [9/5/2016 Administrator]
	pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

	CString str = _T("");
	double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;
	//double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];

	///////////////////////////////////////////////////////////////////////////////////////////////////

	if(bSaveMotorPosi == TRUE)
	{
		m_CurrentPos_X = g_pDevice_Motion->GetActualPos(axisX[m_iHeadNo]);
		m_CurrentPos_Y = g_pDevice_Motion->GetActualPos(axisY[m_iHeadNo]);
	}
	else
	{
		GetDlgItemText(IDC_EBTN_TEACH_POS_X, str);
		m_CurrentPos_X = atof(str);
		GetDlgItemText(IDC_EBTN_TEACH_POS_Y, str);
		m_CurrentPos_Y = atof(str);
	}

	pointTemp_X = pDoc->m_TesterTeach.Head_X_Teach[0].MasterJigZ_Zero;
	pointTemp_Y = pDoc->m_TesterTeach.Head_Y_Teach[0].MasterJigZ_Zero;

	str.Format(" Head%d Teach data is changed: MasterJigZ_Zero  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_X, m_CurrentPos_X);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
	str.Format(" Head%d Teach data is changed: MasterJigZ_Zero  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_Y, m_CurrentPos_Y);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

	pDoc->m_TesterTeach.Head_X_Teach[0].MasterJigZ_Zero = m_CurrentPos_X;
	pDoc->m_TesterTeach.Head_Y_Teach[0].MasterJigZ_Zero = m_CurrentPos_Y;

	//////////////////////////////////////////////////////////////////////////
	//Z축 추가
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Saving MasterJigZ_Zero Teaching Started by User"));

	double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];

	int Z_Posi_ID[NOZZLE_MAX] = {IDC_EBTN_TEACH_POS_Z1, IDC_EBTN_TEACH_POS_Z2, IDC_EBTN_TEACH_POS_Z3, IDC_EBTN_TEACH_POS_Z4};
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			if(bSaveMotorPosi == TRUE)
			{
				m_CurrentPos_Z[i] = g_pDevice_Motion->GetActualPos(axisZ[i]);
			}
			else
			{
				GetDlgItemText(Z_Posi_ID[i], str);
				m_CurrentPos_Z[i] = atof(str);
			}

			pointTemp_Z[i] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].NOZZLE_CENTER_FIRST_POS;

			str.Format(" Head%d Teaching data is changed: Z_MasterJig_Z_Zero  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
			g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);

			pDoc->m_TesterTeach.Head_Z_Teach[i].NOZZLE_CENTER_FIRST_POS = m_CurrentPos_Z[i];
		}
	}

	if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
	{
		CString str;
		str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
		//			AfxMessageBox(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = str;
		Dlg_MessageBox.DoModal();

		return;
	}
	//////////////////////////////////////////////////////////////////////////

	//Z축 기준 위치가 변경된 경우, 해당 교정 flag를 초기화 한다.
// 	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
// 	{
// 		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
// 		{
// 			g_prcMain.bCalibrationComplete[nNozzleNo][1] = FALSE;
// 			g_prcMain.bCalibrationComplete[nNozzleNo][3] = FALSE;
// 		}
// 	}


	// 위치 갱신이 안되서 추가... [9/6/2016 Administrator]
	//g_pDevice_UserData->Get_Position_Table_of_Tray();

	///////////////////////////////////////////////////////////////////////////////////////////////////
}

void CDlg_HandlerHandlerEasySetting::ButtonActivation(BOOL bActvation)
{
	if(m_ctrlBTN_Pos_Ready.GetEnabled() != bActvation)
		m_ctrlBTN_Pos_Ready.SetEnabled(bActvation);
	if(m_ctrlBTN_Pos_Change.GetEnabled() != bActvation)
		m_ctrlBTN_Pos_Change.SetEnabled(bActvation);
	if(m_ctrlBTN_Pos_Purge.GetEnabled() != bActvation)
		m_ctrlBTN_Pos_Purge.SetEnabled(bActvation);
	if(m_ctrlBTN_Pos_Dipping.GetEnabled() != bActvation)
		m_ctrlBTN_Pos_Dipping.SetEnabled(bActvation);
	if(m_ctrlBTN_Pos_Center.GetEnabled() != bActvation)
		m_ctrlBTN_Pos_Center.SetEnabled(bActvation);
	if(m_ctrlBTN_Pos_MasterJigZero_Z.GetEnabled() != bActvation)
		m_ctrlBTN_Pos_MasterJigZero_Z.SetEnabled(bActvation);
	if(m_ctrlBTN_Pos_Z_Align.GetEnabled() != bActvation)
		m_ctrlBTN_Pos_Z_Align.SetEnabled(bActvation);
	if(m_ctrlBTN_Pos_Laser_Zero.GetEnabled() != bActvation)
		m_ctrlBTN_Pos_Laser_Zero.SetEnabled(bActvation);
	if(m_ctrlBTN_Pos_Nzl_Touch.GetEnabled() != bActvation)
		m_ctrlBTN_Pos_Nzl_Touch.SetEnabled(bActvation);
	if(m_ctrlBTN_Pos_Nzl_Clean.GetEnabled() != bActvation)
		m_ctrlBTN_Pos_Nzl_Clean.SetEnabled(bActvation);
	if(m_ctrlBTN_Motion_Start.GetEnabled() != bActvation)
		m_ctrlBTN_Motion_Start.SetEnabled(bActvation);
	if(m_ctrlBTN_Save_Position.GetEnabled() != bActvation)
		m_ctrlBTN_Save_Position.SetEnabled(bActvation);
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosJigZAlign()
{
	m_iSelectedBtnID = IDC_EBTN_VIEW_POS_JIG_Z_ALIGN;
	UpdateSelectedBtn(m_iSelectedBtnID);		// 버튼 선택
	UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
}

void CDlg_HandlerHandlerEasySetting::MoveToJigZAlignPos()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Align Move Started by User"));

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Laser Align Position Start"));

	/*
	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	int i = 0;

	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			dGap_Offset[i] = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i];
		}
	}

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Laser_Jig_Z_Zero_Pos(m_iHeadNo, TRUE))
		{
			// dALIGN_LASER_TOUCH_BASE_Z_OFFSET 보상된 위치로 보냄 
			// 정상인 경우 레이져 '0' 출력 // '0'이 아니면 조그로 조정하여 맞춘 후 저장
			if (! g_pDevice_Part->Head_Z_Move_Laser_Zero_Pos(m_iHeadNo, TRUE, dGap_Offset))
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Laser Z Zero Position of Jig Error"));	
				return;
			}
		}
		else
		{
			g_prcMain.m_bEQ_Running = FALSE;
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Laser Z Zero Position of Jig Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Laser Z Zero Position of Jig End"));

	g_pDevice_LogCtrl->SaveLog(LOG_TEST, STEP_TEMP, _T("----------------------------------------------------------"));

	pFrame->XSleep((int)(g_pDevice_UserData->m_TesterTeach.Process_Teach[m_iHeadNo].Laser_Start_Delay*1000.0));

	CString strTemp = _T("");
	strTemp.Format("[Teach Param] Laser_Start_Delay %.3f sec 완료", 
		g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay);
		
	g_pDevice_LogCtrl->SaveLog(LOG_TEST, STEP_TEMP, strTemp);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);

	g_prcMain.m_bEQ_Running = FALSE;

	*/
}

// void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosJigZAlignSave()
void CDlg_HandlerHandlerEasySetting::SaveJigZAlignPos()//BOOL bSaveMotorPosi)
{
	/*
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Niddle Z Base position saving Started by User"));

	//선택된 Head update
	UpdateHeadSelectData();

	// Recipe에 저장... 
	pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;

	CString str = _T("");
	double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;
	double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];
	int i = 0;

	m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
	m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			m_CurrentPos_Z[i] = g_pDevice_Motion->GetCommandPos(axisZ[i]);

			//Laser Touch Zero Z위치와위 상대적 OFFSET으로 변경//
			m_CurrentPos_Z[i] = m_CurrentPos_Z[i] - g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].LASER_TOUCH_ZERO_POS;
		}
	}

	pointTemp_X = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_X[m_iHeadNo];
	pointTemp_Y = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Y[m_iHeadNo];

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			pointTemp_Z[i] = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i];
		}
	}

	str.Format(" Head%d Recipe data is changed: X_ALIGN_POS_LASER_BASE  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_X, m_CurrentPos_X);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
	str.Format(" Head%d Recipe data is changed: Y_ALIGN_POS_LASER_BASE  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_Y, m_CurrentPos_Y);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			str.Format(" Nozzle%d Recipe data is changed: Z_ALIGN_POS_LASER_BASE  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
		}
	}

	pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_X[m_iHeadNo] = m_CurrentPos_X;
	pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Y[m_iHeadNo] = m_CurrentPos_Y;

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i] = m_CurrentPos_Z[i];
		}
	}

	if(!pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe Data File Save Error"));

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = _T("Recipe Data File Save Error");
		Dlg_MessageBox.DoModal();
	}
	if(!pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("RecipeData File Read Error"));

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = _T("Recipe Data File Read Error");
		Dlg_MessageBox.DoModal();
	}

	//Laser 기준 위치가 변경된 경우, 해당 교정 flag를 초기화 한다.
	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			g_prcMain.bCalibrationComplete[nNozzleNo][2] = FALSE;
			g_prcMain.bCalibrationComplete[nNozzleNo][3] = FALSE;
		}
	}
	*/
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosLaserZero()
{
	m_iSelectedBtnID = IDC_EBTN_VIEW_POS_LASER_ZERO;
	UpdateSelectedBtn(m_iSelectedBtnID);		// 버튼 선택
	UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신

	return;
}

void CDlg_HandlerHandlerEasySetting::MoveToLaserZeroPos()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Moving to Nozzle Touch position was Started by User"));

	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}	

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();
	
	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser XYZ Move NZL Touch Check Position Start"));
	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Laser_Touch_Pos(m_iHeadNo, TRUE) == FALSE)
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser XY Move NZL Touch Position Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser XY Move NZL Touch Position Error"));	
			return;	
		}

		if (g_pDevice_Part->Head_Z_Move_Laser_Zero_Pos(m_iHeadNo, TRUE, dGap_Offset) == FALSE)
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser Z Move NZL Touch Position Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Z Move NZL Touch Position Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move Up Error"));	
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Touch Check Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

// void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosLaserZeroSave()
void CDlg_HandlerHandlerEasySetting::SaveLaserZeroPos(BOOL bSaveMotorPosi)
{
	/*
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Saving Laser Nozzle Touch X/Y Teaching Started by User"));

// 	CDlg_MessageBox Dlg_MessageBox;
// 	Dlg_MessageBox.strMessage = _T("Do you want to save Laser Nozzle Touch X/Y position ?");
// 	Dlg_MessageBox.DoModal();
// 
// 	if(Dlg_MessageBox.bMessageOK == FALSE) 
// 	{
// 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
// 		return;
// 	}
	
	{
		pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

		CString str = _T("");
		double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;
		double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];

		if(bSaveMotorPosi == TRUE)
		{
			m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
			m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);
		}
		else
		{
			GetDlgItemText(IDC_EBTN_TEACH_POS_X, str);
			m_CurrentPos_X = atof(str);
			GetDlgItemText(IDC_EBTN_TEACH_POS_Y, str);
			m_CurrentPos_Y = atof(str);
		}

		pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].LASER_TOUCH_POS;
		pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].LASER_TOUCH_POS;	

		str.Format(" Head%d Teaching data is changed: X_LASER_TOUCH_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
		g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);
		str.Format(" Head%d Teaching data is changed: Y_LASER_TOUCH_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
		g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);

		pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].LASER_TOUCH_POS = m_CurrentPos_X;
		pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].LASER_TOUCH_POS = m_CurrentPos_Y;


		int Z_Posi_ID[NOZZLE_MAX] = {IDC_EBTN_TEACH_POS_Z1, IDC_EBTN_TEACH_POS_Z2, IDC_EBTN_TEACH_POS_Z3, IDC_EBTN_TEACH_POS_Z4};
		for(int i = 0; i < NOZZLE_MAX; i++)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				if(bSaveMotorPosi == TRUE)
				{
					m_CurrentPos_Z[i] = g_pDevice_Motion->GetCommandPos(axisZ[i]);
				}
				else
				{
					GetDlgItemText(Z_Posi_ID[i], str);
					m_CurrentPos_Z[i] = atof(str);
				}

				pointTemp_Z[i] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].LASER_TOUCH_ZERO_POS;	

				str.Format(" Head%d Teaching data is changed: Z_LASER_TOUCH_ZERO_POS  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
				g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);

				pDoc->m_TesterTeach.Head_Z_Teach[i].LASER_TOUCH_ZERO_POS = m_CurrentPos_Z[i];
			}
		}

		if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
		{
			CString str;
			str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
//			AfxMessageBox(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);

			CDlg_MessageBox Dlg_MessageBox;
			Dlg_MessageBox.strMessage = str;
			Dlg_MessageBox.DoModal();

			return;
		}
		//////////////////////////////////////////////////////////////////////////
	}

	//Laser 기준 위치가 변경된 경우, 해당 교정 flag를 초기화 한다.
	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			g_prcMain.bCalibrationComplete[nNozzleNo][0] = FALSE;
		}
	}
	*/
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNozzleTouch()
{
	m_iSelectedBtnID = IDC_EBTN_VIEW_POS_NOZZLE_TOUCH;
	UpdateSelectedBtn(m_iSelectedBtnID);		// 버튼 선택
	UpdateTeachPos(m_iSelectedBtnID);			// Teaching 모터위치값 갱신
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNozzleClean()
{
	m_iSelectedBtnID = IDC_EBTN_VIEW_POS_NOZZLE_CLEAN;
	UpdateSelectedBtn(m_iSelectedBtnID);		// 버튼 선택
	UpdateTeachPos(m_iSelectedBtnID);			// Teaching 모터위치값 갱신
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosBalanceH1H3()
{
	m_iSelectedBtnID = IDC_EBTN_VIEW_POS_BALANCE_H1H3;
	UpdateSelectedBtn(m_iSelectedBtnID);		// 버튼 선택
	UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
}	

void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosBalanceH2H4()
{
	m_iSelectedBtnID = IDC_EBTN_VIEW_POS_BALANCE_H2H4;
	UpdateSelectedBtn(m_iSelectedBtnID);		// 버튼 선택
	UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosReadyZ()
{
	if(!g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, FALSE))
	{
		CDlg_MessageBox_Normal dlgMsg;
		dlgMsg.Set_MB_Param(_T("Head Z Ready Move Error"), TRUE, FALSE, 0.0, 0.0);
		dlgMsg.DoModal();
	}
}

void CDlg_HandlerHandlerEasySetting::MoveToNozzleTouchPos()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Touch Check Started by User"));

	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Touch Check Position Start"));
	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Nzl_Touch_Pos(m_iHeadNo, TRUE))
		{
			//Z Down
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] != TRUE)
				{			continue;				}


				if(g_pDevice_Part->Head_Z_Move_Nzl_BaseTouch_Pos(iHeadNozzleNo, FALSE))
				{
					;
				}
				else
				{
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move NZL Touch Check Position Error"));	
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move NZL Touch Check Position Error"));	
					return;	
				}
			}
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move NZL Touch Check Position Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head XY Move NZL Touch Check Position Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move Up Error"));	
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Touch Check Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerHandlerEasySetting::MoveToNozzleCleanPos()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Clean Check Started by User"));

	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Clean Position Start"));
	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Nozzle_Clean_Pos(m_iHeadNo, 0, TRUE))
		{
			//Z Down
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] != TRUE)
				{			continue;				}


				if(!g_pDevice_Part->Head_Z_Move_Nozzle_Clean_Pos(iHeadNozzleNo, FALSE))
				{
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move NZL Clean Position Error"));	
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move NZL Clean Position Error"));	
					return;	
				}
			}
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move NZL Clean Position Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head XY Move NZL Clean Position Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move Up Error"));	
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Clean Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerHandlerEasySetting::MoveToBalanceH1H3Pos()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Balance H1, H3 Move Started by User"));

	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XY Move Balance H1, H3 Position Start"));

	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Bal_Measure_Pos(m_iHeadNo, 0, TRUE))
		{
			for(int iNozzleNo = 0; iNozzleNo < NOZZLE_MAX; iNozzleNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iNozzleNo] != TRUE || iNozzleNo == NOZZLE_2 || iNozzleNo == NOZZLE_4)
				{			continue;				}

				if(!g_pDevice_Part->Head_Z_Move_Bal_Measure_Pos(iNozzleNo, FALSE))
				{
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Balance Down position Error"));	
					return;	
				}
			}	
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Balance H1, H3 Position Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
		return;
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY Move Balance H1, H3 Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerHandlerEasySetting::MoveToBalanceH2H4Pos()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Align Position Move Started by User"));

	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XY Move Align Position Start"));

	if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Bal_Measure_Pos(m_iHeadNo, 1, TRUE))
		{
			for(int iNozzleNo = 0; iNozzleNo < NOZZLE_MAX; iNozzleNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iNozzleNo] != TRUE || iNozzleNo == NOZZLE_1 || iNozzleNo == NOZZLE_3)
				{			continue;				}

				if(!g_pDevice_Part->Head_Z_Move_Bal_Measure_Pos(iNozzleNo, FALSE))
				{
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Balance Down position Error"));	
					return;	
				}
			}
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Balance H2, H4 Position Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
		return;
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY Move Balance H2, H4 Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
}

// void CDlg_HandlerHandlerEasySetting::ClickEbtnViewPosNozzleTouchSave()
void CDlg_HandlerHandlerEasySetting::SaveNeedleTouchPos(BOOL bSaveMotorPosi)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Needle Touch X/Y Setting Teaching 적용 Started by User"));

// 	CDlg_MessageBox Dlg_MessageBox;
// 	Dlg_MessageBox.strMessage = _T("Do you want to save Needle Touch X/Y position ?");
// 	Dlg_MessageBox.DoModal();
// 
// 
// 	if(Dlg_MessageBox.bMessageOK == FALSE) 
// 	{
// 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
// 		return;
// 	}
	
	{
		//선택된 Head update
		UpdateHeadSelectData();

		pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

		CString str = _T("");
		double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;
		double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];

		if(bSaveMotorPosi == TRUE)
		{
			m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
			m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);
		}
		else
		{
			GetDlgItemText(IDC_EBTN_TEACH_POS_X, str);
			m_CurrentPos_X = atof(str);
			GetDlgItemText(IDC_EBTN_TEACH_POS_Y, str);
			m_CurrentPos_Y = atof(str);
		}

		pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_TOUCH_POS;
		pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_TOUCH_POS;	

		str.Format(" Head%d Teaching data is changed: X_NZL_TOUCH_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
		g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);
		str.Format(" Head%d Teaching data is changed: Y_NZL_TOUCH_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
		g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);

		pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_TOUCH_POS = m_CurrentPos_X;
		pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_TOUCH_POS = m_CurrentPos_Y;

		int Z_Posi_ID[NOZZLE_MAX] = {IDC_EBTN_TEACH_POS_Z1, IDC_EBTN_TEACH_POS_Z2, IDC_EBTN_TEACH_POS_Z3, IDC_EBTN_TEACH_POS_Z4};
		for(int i = 0; i < NOZZLE_MAX; i++)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				if(bSaveMotorPosi == TRUE)
				{
					m_CurrentPos_Z[i] = g_pDevice_Motion->GetCommandPos(axisZ[i]);
				}
				else
				{
					GetDlgItemText(Z_Posi_ID[i], str);
					m_CurrentPos_Z[i] = atof(str);
				}

				pointTemp_Z[i] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].NZL_TOUCH_POS;	

				str.Format(" Head%d Teaching data is changed: Z_LASER_TOUCH_ZERO_POS  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
				g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);

				pDoc->m_TesterTeach.Head_Z_Teach[i].NZL_TOUCH_POS = m_CurrentPos_Z[i];
			}
		}


		if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
		{
			CString str;
			str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);

			CDlg_MessageBox Dlg_MessageBox;
			Dlg_MessageBox.strMessage = str;
			Dlg_MessageBox.DoModal();
			return;
		}
	}

	//Touch 기준 위치가 변경된 경우, 해당 교정 flag를 초기화 한다.
	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			g_prcMain.bCalibrationComplete[nNozzleNo][0] = FALSE;
		}
	}
}


void CDlg_HandlerHandlerEasySetting::SaveNeedleCleanPos( BOOL bSaveMotorPosi )
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Needle Clean X/Y Setting Teaching 적용 Started by User"));

	// 	CDlg_MessageBox Dlg_MessageBox;
	// 	Dlg_MessageBox.strMessage = _T("Do you want to save Needle Touch X/Y position ?");
	// 	Dlg_MessageBox.DoModal();
	// 
	// 
	// 	if(Dlg_MessageBox.bMessageOK == FALSE) 
	// 	{
	// 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
	// 		return;
	// 	}


	//선택된 Head update
	UpdateHeadSelectData();

	pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

	CString str = _T("");
	double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;
	double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];

	if(bSaveMotorPosi == TRUE)
	{
		m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
		m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);
	}
	else
	{
		GetDlgItemText(IDC_EBTN_TEACH_POS_X, str);
		m_CurrentPos_X = atof(str);
		GetDlgItemText(IDC_EBTN_TEACH_POS_Y, str);
		m_CurrentPos_Y = atof(str);
	}

	pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CLEAN_POS;
	pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CLEAN_POS;	

	str.Format(" Head%d Teaching data is changed: X_NZL_CLEAN_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
	g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);
	str.Format(" Head%d Teaching data is changed: Y_NZL_CLEAN_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
	g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);

	pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_CLEAN_POS = m_CurrentPos_X;
	pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_CLEAN_POS = m_CurrentPos_Y;

	int Z_Posi_ID[NOZZLE_MAX] = {IDC_EBTN_TEACH_POS_Z1, IDC_EBTN_TEACH_POS_Z2, IDC_EBTN_TEACH_POS_Z3, IDC_EBTN_TEACH_POS_Z4};
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			if(bSaveMotorPosi == TRUE)
			{
				m_CurrentPos_Z[i] = g_pDevice_Motion->GetCommandPos(axisZ[i]);
			}
			else
			{
				GetDlgItemText(Z_Posi_ID[i], str);
				m_CurrentPos_Z[i] = atof(str);
			}

			pointTemp_Z[i] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].NZL_CLEAN_POS;	

			str.Format(" Head%d Teaching data is changed: Z_NZL_CLEAN_POS  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
			g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);

			pDoc->m_TesterTeach.Head_Z_Teach[i].NZL_CLEAN_POS = m_CurrentPos_Z[i];
		}
	}


	if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
	{
		CString str;
		str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = str;
		Dlg_MessageBox.DoModal();
		return;
	}
}	

void CDlg_HandlerHandlerEasySetting::SaveBalanceH1H3Pos( BOOL bSaveMotorPosi )
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Balance H1,H3 X/Y Setting Teaching 적용 Started by User"));

	{
		//선택된 Head update
		UpdateHeadSelectData();

		pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

		CString str = _T("");
		double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;
		double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];

		if(bSaveMotorPosi == TRUE)
		{
			m_CurrentPos_X = g_pDevice_Motion->GetActualPos(axisX[m_iHeadNo]);
			m_CurrentPos_Y = g_pDevice_Motion->GetActualPos(axisY[m_iHeadNo]);
		}
		else
		{
			GetDlgItemText(IDC_EBTN_TEACH_POS_X, str);
			m_CurrentPos_X = atof(str);
			GetDlgItemText(IDC_EBTN_TEACH_POS_Y, str);
			m_CurrentPos_Y = atof(str);
		}

		pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].BAL_MEASURE_POS_H1H3;
		pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].BAL_MEASURE_POS_H1H3;	

		str.Format(" Head%d Teaching data is changed: BAL_MEASURE_POS_H1H3  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
		g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);
		str.Format(" Head%d Teaching data is changed: BAL_MEASURE_POS_H1H3  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
		g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);

		pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].BAL_MEASURE_POS_H1H3 = m_CurrentPos_X;
		pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].BAL_MEASURE_POS_H1H3 = m_CurrentPos_Y;

		int Z_Posi_ID[NOZZLE_MAX] = {IDC_EBTN_TEACH_POS_Z1, IDC_EBTN_TEACH_POS_Z2, IDC_EBTN_TEACH_POS_Z3, IDC_EBTN_TEACH_POS_Z4};
		for(int i = 0; i < NOZZLE_MAX; i++)
		{
			if(i == NOZZLE_2 || i == NOZZLE_4)
			{		continue;		}

			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				if(bSaveMotorPosi == TRUE)
				{
					m_CurrentPos_Z[i] = g_pDevice_Motion->GetActualPos(axisZ[i]);
				}
				else
				{
					GetDlgItemText(Z_Posi_ID[i], str);
					m_CurrentPos_Z[i] = atof(str);
				}

				pointTemp_Z[i] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].BAL_MEASURE_POS;	

				str.Format(" Head%d Teaching data is changed: Z_BAL_MEASURE_POS  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
				g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);

				pDoc->m_TesterTeach.Head_Z_Teach[i].BAL_MEASURE_POS = m_CurrentPos_Z[i];
			}
		}


		if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
		{
			CString str;
			str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);

			CDlg_MessageBox Dlg_MessageBox;
			Dlg_MessageBox.strMessage = str;
			Dlg_MessageBox.DoModal();
			return;
		}
	}

	//Touch 기준 위치가 변경된 경우, 해당 교정 flag를 초기화 한다.
// 	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
// 	{
// 		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
// 		{
// 			g_prcMain.bCalibrationComplete[nNozzleNo][1] = FALSE;
// 		}
// 	}
}

void CDlg_HandlerHandlerEasySetting::SaveBalanceH2H4Pos( BOOL bSaveMotorPosi )
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Balance H2,H4 X/Y Setting Teaching 적용 Started by User"));

	{
		//선택된 Head update
		UpdateHeadSelectData();

		pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

		CString str = _T("");
		double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;
		double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];

		if(bSaveMotorPosi == TRUE)
		{
			m_CurrentPos_X = g_pDevice_Motion->GetActualPos(axisX[m_iHeadNo]);
			m_CurrentPos_Y = g_pDevice_Motion->GetActualPos(axisY[m_iHeadNo]);
		}
		else
		{
			GetDlgItemText(IDC_EBTN_TEACH_POS_X, str);
			m_CurrentPos_X = atof(str);
			GetDlgItemText(IDC_EBTN_TEACH_POS_Y, str);
			m_CurrentPos_Y = atof(str);
		}

		pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].BAL_MEASURE_POS_H2H4;
		pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].BAL_MEASURE_POS_H2H4;	

		str.Format(" Head%d Teaching data is changed: BAL_MEASURE_POS_H2H4  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
		g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);
		str.Format(" Head%d Teaching data is changed: BAL_MEASURE_POS_H2H4  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
		g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);

		pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].BAL_MEASURE_POS_H2H4 = m_CurrentPos_X;
		pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].BAL_MEASURE_POS_H2H4 = m_CurrentPos_Y;

		int Z_Posi_ID[NOZZLE_MAX] = {IDC_EBTN_TEACH_POS_Z1, IDC_EBTN_TEACH_POS_Z2, IDC_EBTN_TEACH_POS_Z3, IDC_EBTN_TEACH_POS_Z4};
		for(int i = 0; i < NOZZLE_MAX; i++)
		{
			if(i == NOZZLE_1 || i == NOZZLE_3)
			{		continue;		}

			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				if(bSaveMotorPosi == TRUE)
				{
					m_CurrentPos_Z[i] = g_pDevice_Motion->GetActualPos(axisZ[i]);
				}
				else
				{
					GetDlgItemText(Z_Posi_ID[i], str);
					m_CurrentPos_Z[i] = atof(str);
				}

				pointTemp_Z[i] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].BAL_MEASURE_POS;	

				str.Format(" Head%d Teaching data is changed: Z_BAL_MEASURE_POS  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
				g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);

				pDoc->m_TesterTeach.Head_Z_Teach[i].BAL_MEASURE_POS = m_CurrentPos_Z[i];
			}
		}


		if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
		{
			CString str;
			str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);

			CDlg_MessageBox Dlg_MessageBox;
			Dlg_MessageBox.strMessage = str;
			Dlg_MessageBox.DoModal();
			return;
		}
	}
}

void CDlg_HandlerHandlerEasySetting::UpdateSelectedBtn(int BtnID)
{
	if(BtnID == IDC_EBTN_VIEW_POS_READY)
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_READY))->SetBackColorInterior(YELLOW);	}
	else
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_READY))->SetBackColorInterior(LIGHTCYAN);	}

	if(BtnID == IDC_EBTN_VIEW_POS_PURGE)
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_PURGE))->SetBackColorInterior(YELLOW);	}
	else
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_PURGE))->SetBackColorInterior(LIGHTCYAN);	}

	if(BtnID == IDC_EBTN_VIEW_POS_NOZZLE_CHANGE)
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_NOZZLE_CHANGE))->SetBackColorInterior(YELLOW);	}
	else
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_NOZZLE_CHANGE))->SetBackColorInterior(LIGHTCYAN);	}

	if(BtnID == IDC_EBTN_VIEW_POS_DIPPING)
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_DIPPING))->SetBackColorInterior(YELLOW);	}
	else
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_DIPPING))->SetBackColorInterior(LIGHTCYAN);	}

	if(BtnID == IDC_EBTN_VIEW_POS_LASER_ZERO)
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_LASER_ZERO))->SetBackColorInterior(YELLOW);	}
	else
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_LASER_ZERO))->SetBackColorInterior(LIGHTCYAN);	}

	if(BtnID == IDC_EBTN_VIEW_POS_NOZZLE_TOUCH)
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_NOZZLE_TOUCH))->SetBackColorInterior(YELLOW);	}
	else
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_NOZZLE_TOUCH))->SetBackColorInterior(LIGHTCYAN);	}

	if(BtnID == IDC_EBTN_VIEW_POS_NOZZLE_CLEAN)
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_NOZZLE_CLEAN))->SetBackColorInterior(YELLOW);	}
	else
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_NOZZLE_CLEAN))->SetBackColorInterior(LIGHTCYAN);	}

	if(BtnID == IDC_EBTN_VIEW_POS_JIG_Z_ALIGN)
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_JIG_Z_ALIGN))->SetBackColorInterior(YELLOW);	}
	else
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_JIG_Z_ALIGN))->SetBackColorInterior(LIGHTBLUE);	}

	if(BtnID == IDC_EBTN_VIEW_POS_NOZZLE_CENTER)
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_NOZZLE_CENTER))->SetBackColorInterior(YELLOW);	}
	else
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_NOZZLE_CENTER))->SetBackColorInterior(LIGHTCYAN);	}

	if(BtnID == IDC_EBTN_VIEW_POS_MASTER_JIG_Z)
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_MASTER_JIG_Z))->SetBackColorInterior(YELLOW);	}
	else
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_MASTER_JIG_Z))->SetBackColorInterior(LIGHTCYAN);	}

	if(BtnID == IDC_EBTN_VIEW_POS_BALANCE_H1H3)
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_BALANCE_H1H3))->SetBackColorInterior(YELLOW);	}
	else
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_BALANCE_H1H3))->SetBackColorInterior(LIGHTCYAN);	}

	if(BtnID == IDC_EBTN_VIEW_POS_BALANCE_H2H4)
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_BALANCE_H2H4))->SetBackColorInterior(YELLOW);	}
	else
	{	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_POS_BALANCE_H2H4))->SetBackColorInterior(LIGHTCYAN);	}

	return;
}

void CDlg_HandlerHandlerEasySetting::UpdateTeachPos(int BtnID)
{
	CString strTemp = _T("");

	if(BtnID == IDC_EBTN_VIEW_POS_READY)
	{	
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].READY_POS);
		m_ctrlPosi_Teach[HEAD_X].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].READY_POS);
		m_ctrlPosi_Teach[HEAD_Y].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].READY_POS);
		m_ctrlPosi_Teach[HEAD_Z1_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].READY_POS);
		m_ctrlPosi_Teach[HEAD_Z2_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].READY_POS);
		m_ctrlPosi_Teach[HEAD_Z3_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z3_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].READY_POS);
		m_ctrlPosi_Teach[HEAD_Z4_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z4_A].SetEnabled(TRUE);
	}

	if(BtnID == IDC_EBTN_VIEW_POS_PURGE)
	{	
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].NZL_PURGE_POS);
		m_ctrlPosi_Teach[HEAD_X].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].NZL_PURGE_POS);
		m_ctrlPosi_Teach[HEAD_Y].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_PURGE_POS);
		m_ctrlPosi_Teach[HEAD_Z1_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z1_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_PURGE_POS);
		m_ctrlPosi_Teach[HEAD_Z2_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_PURGE_POS);
		m_ctrlPosi_Teach[HEAD_Z3_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z3_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_PURGE_POS);
		m_ctrlPosi_Teach[HEAD_Z4_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z4_A].SetEnabled(TRUE);
	}

// 	if(BtnID == IDC_EBTN_VIEW_POS_NOZZLE_CHANGE)
// 	{	
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].NZL_CHANGE_POS);
// 		m_ctrlPosi_Teach[HEAD_X].SetCaption(strTemp);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].NZL_CHANGE_POS);
// 		m_ctrlPosi_Teach[HEAD_Y].SetCaption(strTemp);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_CHANGE_POS);
// 		m_ctrlPosi_Teach[HEAD_Z1_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z1_A].SetEnabled(TRUE);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_CHANGE_POS);
// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetEnabled(TRUE);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_CHANGE_POS);
// 		m_ctrlPosi_Teach[HEAD_Z3_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z3_A].SetEnabled(TRUE);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_CHANGE_POS);
// 		m_ctrlPosi_Teach[HEAD_Z4_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z4_A].SetEnabled(TRUE);
// 	}

	if(BtnID == IDC_EBTN_VIEW_POS_DIPPING)
	{	
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].NZL_CLEAN_POS);
		m_ctrlPosi_Teach[HEAD_X].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].NZL_CLEAN_POS);
		m_ctrlPosi_Teach[HEAD_Y].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_CLEAN);
		m_ctrlPosi_Teach[HEAD_Z1_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z1_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_CLEAN);
		m_ctrlPosi_Teach[HEAD_Z2_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_CLEAN);
		m_ctrlPosi_Teach[HEAD_Z3_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z3_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_CLEAN);
		m_ctrlPosi_Teach[HEAD_Z4_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z4_A].SetEnabled(TRUE);
	}

	if(BtnID == IDC_EBTN_VIEW_POS_NOZZLE_CENTER)
	{	
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[0]);
		m_ctrlPosi_Teach[HEAD_X].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[0]);
		m_ctrlPosi_Teach[HEAD_Y].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NOZZLE_CENTER_FIRST_POS);
		m_ctrlPosi_Teach[HEAD_Z1_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z1_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NOZZLE_CENTER_FIRST_POS);
		m_ctrlPosi_Teach[HEAD_Z2_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NOZZLE_CENTER_FIRST_POS);
		m_ctrlPosi_Teach[HEAD_Z3_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z3_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NOZZLE_CENTER_FIRST_POS);
		m_ctrlPosi_Teach[HEAD_Z4_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z4_A].SetEnabled(TRUE);
	}

	if(BtnID == IDC_EBTN_VIEW_POS_MASTER_JIG_Z)
	{	
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].MasterJigZ_Zero);
		m_ctrlPosi_Teach[HEAD_X].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].MasterJigZ_Zero);
		m_ctrlPosi_Teach[HEAD_Y].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NOZZLE_CENTER_FIRST_POS);
		m_ctrlPosi_Teach[HEAD_Z1_A].SetCaption(strTemp);
		// 		m_ctrlPosi_Teach[HEAD_Z1_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NOZZLE_CENTER_FIRST_POS);
		m_ctrlPosi_Teach[HEAD_Z2_A].SetCaption(strTemp);
		// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NOZZLE_CENTER_FIRST_POS);
		m_ctrlPosi_Teach[HEAD_Z3_A].SetCaption(strTemp);
		// 		m_ctrlPosi_Teach[HEAD_Z3_A].SetEnabled(TRUE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NOZZLE_CENTER_FIRST_POS);
		m_ctrlPosi_Teach[HEAD_Z4_A].SetCaption(strTemp);
		// 		m_ctrlPosi_Teach[HEAD_Z4_A].SetEnabled(TRUE);
	}

// 	if(BtnID == IDC_EBTN_VIEW_POS_JIG_Z_ALIGN)
// 	{	
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_X[0]);
// 		m_ctrlPosi_Teach[HEAD_X].SetCaption(strTemp);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Y[0]);
// 		m_ctrlPosi_Teach[HEAD_Y].SetCaption(strTemp);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[NOZZLE_1]
// 		+ g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].LASER_TOUCH_ZERO_POS);
// 		m_ctrlPosi_Teach[HEAD_Z1_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z1_A].SetEnabled(TRUE);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[NOZZLE_2]
// 		+ g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].LASER_TOUCH_ZERO_POS);
// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetEnabled(TRUE);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[NOZZLE_3]
// 		+ g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].LASER_TOUCH_ZERO_POS);
// 		m_ctrlPosi_Teach[HEAD_Z3_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z3_A].SetEnabled(TRUE);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[NOZZLE_4]
// 		+ g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].LASER_TOUCH_ZERO_POS);
// 		m_ctrlPosi_Teach[HEAD_Z4_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z4_A].SetEnabled(TRUE);
// 	}

	if(BtnID == IDC_EBTN_VIEW_POS_NOZZLE_TOUCH)
	{	
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].NZL_TOUCH_POS);
		m_ctrlPosi_Teach[HEAD_X].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].NZL_TOUCH_POS);
		m_ctrlPosi_Teach[HEAD_Y].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_TOUCH_POS);
		m_ctrlPosi_Teach[HEAD_Z1_A].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_TOUCH_POS);
		m_ctrlPosi_Teach[HEAD_Z2_A].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_TOUCH_POS);
		m_ctrlPosi_Teach[HEAD_Z3_A].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_TOUCH_POS);
		m_ctrlPosi_Teach[HEAD_Z4_A].SetCaption(strTemp);
	}

	if(BtnID == IDC_EBTN_VIEW_POS_NOZZLE_CLEAN)
	{	
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].NZL_CLEAN_POS);
		m_ctrlPosi_Teach[HEAD_X].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].NZL_CLEAN_POS);
		m_ctrlPosi_Teach[HEAD_Y].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_CLEAN_POS);
		m_ctrlPosi_Teach[HEAD_Z1_A].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_CLEAN_POS);
		m_ctrlPosi_Teach[HEAD_Z2_A].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_CLEAN_POS);
		m_ctrlPosi_Teach[HEAD_Z3_A].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_CLEAN_POS);
		m_ctrlPosi_Teach[HEAD_Z4_A].SetCaption(strTemp);
	}

// 	if(BtnID == IDC_EBTN_VIEW_POS_LASER_ZERO)
// 	{	
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].LASER_TOUCH_POS);
// 		m_ctrlPosi_Teach[HEAD_X].SetCaption(strTemp);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].LASER_TOUCH_POS);
// 		m_ctrlPosi_Teach[HEAD_Y].SetCaption(strTemp);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].LASER_TOUCH_ZERO_POS);
// 		m_ctrlPosi_Teach[HEAD_Z1_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z1_A].SetEnabled(TRUE);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].LASER_TOUCH_ZERO_POS);
// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetEnabled(TRUE);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].LASER_TOUCH_ZERO_POS);
// 		m_ctrlPosi_Teach[HEAD_Z3_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z3_A].SetEnabled(TRUE);
// 
// 		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].LASER_TOUCH_ZERO_POS);
// 		m_ctrlPosi_Teach[HEAD_Z4_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z4_A].SetEnabled(TRUE);
// 	}

	if(BtnID == IDC_EBTN_VIEW_POS_BALANCE_H1H3)
	{
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].BAL_MEASURE_POS_H1H3);
		m_ctrlPosi_Teach[HEAD_X].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].BAL_MEASURE_POS_H1H3);
		m_ctrlPosi_Teach[HEAD_Y].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].BAL_MEASURE_POS);
		m_ctrlPosi_Teach[HEAD_Z1_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z1_A].SetEnabled(TRUE);

		strTemp.Format("0.000");
		m_ctrlPosi_Teach[HEAD_Z2_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetEnabled(FALSE);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].BAL_MEASURE_POS);
		m_ctrlPosi_Teach[HEAD_Z3_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z3_A].SetEnabled(TRUE);

		strTemp.Format("0.000");
		m_ctrlPosi_Teach[HEAD_Z4_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z4_A].SetEnabled(FALSE);
	}

	if(BtnID == IDC_EBTN_VIEW_POS_BALANCE_H2H4)
	{
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].BAL_MEASURE_POS_H2H4);
		m_ctrlPosi_Teach[HEAD_X].SetCaption(strTemp);

		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].BAL_MEASURE_POS_H2H4);
		m_ctrlPosi_Teach[HEAD_Y].SetCaption(strTemp);

		strTemp.Format("0.000");
		m_ctrlPosi_Teach[HEAD_Z1_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z1_A].SetEnabled(FALSE);
		
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].BAL_MEASURE_POS);
		m_ctrlPosi_Teach[HEAD_Z2_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z2_A].SetEnabled(TRUE);

		strTemp.Format("0.000");
		m_ctrlPosi_Teach[HEAD_Z3_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z3_A].SetEnabled(FALSE);
		
		strTemp.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].BAL_MEASURE_POS);
		m_ctrlPosi_Teach[HEAD_Z4_A].SetCaption(strTemp);
// 		m_ctrlPosi_Teach[HEAD_Z4_A].SetEnabled(TRUE);
	}
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnTeachMotionStart()
{
	//CString strTemp = _T("");
	
	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_READY)
	{	
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Maint position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Moving to Maint position is started by User"));
			MoveToReadyPos();
			return;
		}
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_PURGE)
	{	
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Purge position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Moving to Purge position is started by User"));
			MoveToPurgePos();
			return;
		}		
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CHANGE)
	{	
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Needle change position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Moving to Needle change position is started by User"));
			MoveToNeedleChangePos();
			return;
		}		
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_DIPPING)
	{	
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Dipping position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Moving to Dipping position is started by User"));
			MoveToDippingPos();
			return;
		}		
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CENTER)
	{	
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Nozzle center Cal. position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Moving to nozzle center position is started by User"));
			MoveToNozzleCenterCalPos();
			return;
		}		
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_MASTER_JIG_Z)
	{	
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Master Jig Z Zero position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Moving to Master Jig Z Zero position is started by User"));
			MoveToMasterJigZZeroPos();
			return;
		}		
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_JIG_Z_ALIGN)
	{	
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to JIG Z align position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Moving to JIG Z align position is started by User"));
			MoveToJigZAlignPos();
			return;
		}		
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_TOUCH)
	{	
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Nozzle touch position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Moving to Nozzle touch position is started by User"));
			MoveToNozzleTouchPos();
			return;
		}		
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CLEAN)
	{	
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Nozzle Clean position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Moving to Nozzle Clean position is started by User"));
			MoveToNozzleCleanPos();
			return;
		}		
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_LASER_ZERO)
	{	
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Laser Zero position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Moving to Laser Zero position is started by User"));
			MoveToLaserZeroPos();
			return;
		}		
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_BALANCE_H1H3)
	{	
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Balance (H1,H3) position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Moving to Balance H1,H3 position is started by User"));
			MoveToBalanceH1H3Pos();
			return;
		}		
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_BALANCE_H2H4)
	{	
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Balance (H2,H4) position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Moving to Balance H2,H4 position is started by User"));
			MoveToBalanceH2H4Pos();
			return;
		}		
	}
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPositionSave()
{
	//CString strTemp = _T("");

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_READY)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Maint position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Maint position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SaveReadyPos(TRUE);
			UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
			return;
		}
		else 
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_PURGE)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Saving Purge position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Purge position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SavePurgePos(TRUE);
			UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
			return;
		}		
		else 
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CHANGE)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Needle change position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Needle change position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			//SaveNeedleChangePos(TRUE);
			UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
			return;
		}		
		else 
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_DIPPING)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Dipping position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Dipping position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SaveDippingPos(TRUE);
			UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
			return;
		}		
		else 
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CENTER)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Nozzle center position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Nozzle center position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SaveNozzleCenterPos(TRUE);
			UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
			return;
		}		
		else 
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_MASTER_JIG_Z)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving MasterJig Z Zero position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save MasterJig Z Zero position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SaveMasterJigZ_ZeroPos(TRUE);
			UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
			return;
		}		
		else 
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_JIG_Z_ALIGN)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving JIG Z align position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save JIG Z align position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SaveJigZAlignPos();
			UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
			return;
		}		
		else 
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_TOUCH)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Nozzle touch position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save X/Y/Z Nozzle touch position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SaveNeedleTouchPos(TRUE);
			UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
			return;
		}		
		else 
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CLEAN)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Nozzle Clean position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save X/Y/Z Nozzle Clean position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SaveNeedleCleanPos(TRUE);
			UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
			return;
		}		
		else 
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_LASER_ZERO)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Laser Zero position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Laser Zero position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SaveLaserZeroPos(TRUE);
			UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
			return;
		}		
		else 
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_BALANCE_H1H3)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Balance H1, H3 position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Balance H1,H3 position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SaveBalanceH1H3Pos(TRUE);
			UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
			return;
		}		
		else 
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_BALANCE_H2H4)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Balance H2, H4 position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Balance H2,H4 position ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SaveBalanceH2H4Pos(TRUE);
			UpdateTeachPos(m_iSelectedBtnID);			// 모터위치 Teaching 값 갱신
			return;
		}		
		else 
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}
}

void CDlg_HandlerHandlerEasySetting::ClickElblTeachHeadSelect()
{
	int iNozzleNo = NOZZLE_1;

	switch (GetFocus()->GetDlgCtrlID())
	{
	case IDC_ELBL_HANDLER_EASY_HEAD_SELECT1:
		{
			iNozzleNo = NOZZLE_1;
		}
		break;
	case IDC_ELBL_HANDLER_EASY_HEAD_SELECT2:
		{
			iNozzleNo = NOZZLE_2;
		}
		break;
	case IDC_ELBL_HANDLER_EASY_HEAD_SELECT3:
		{
			iNozzleNo = NOZZLE_3;
		}
		break;
	case IDC_ELBL_HANDLER_EASY_HEAD_SELECT4:
		{
			iNozzleNo = NOZZLE_4;
		}
		break;
	default:
		break;
	}

	if(g_prcMain.m_bUseHeadSelect[iNozzleNo] == TRUE)
	{
		g_prcMain.m_bUseHeadSelect[iNozzleNo] = FALSE;
		m_ctrlELblHeadSelect[iNozzleNo].SetBackColor(DARKGRAY);
		m_ctrlELblHeadSelect[iNozzleNo].SetForeColor(LIGHTGRAY);
	}
	else
	{
		g_prcMain.m_bUseHeadSelect[iNozzleNo] = TRUE;
		m_ctrlELblHeadSelect[iNozzleNo].SetBackColor(LIGHTGREEN);
		m_ctrlELblHeadSelect[iNozzleNo].SetForeColor(BLACK);
	}
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPosX()
{
	return;

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_JIG_Z_ALIGN)
	{	return;	}

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_EBTN_TEACH_POS_X, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Saving X Teaching position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Teaching data to this Value ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
			return;
		}
		else
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by Wrong password"));

				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SetDlgItemText(IDC_EBTN_TEACH_POS_X, m_Dlg_TenKey.m_strNewData);
			SaveTeachPosiByInput();
		}
	}
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPosY()
{
	return;

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_JIG_Z_ALIGN)
	{	return;	}

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_EBTN_TEACH_POS_Y, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Saving Y Teaching position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Teaching data to this Value ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
			return;
		}
		else
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by Wrong password"));

				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SetDlgItemText(IDC_EBTN_TEACH_POS_Y, m_Dlg_TenKey.m_strNewData);
			SaveTeachPosiByInput();
		}
	}
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPosZ1()
{
	return;

	if(		m_iSelectedBtnID == IDC_EBTN_VIEW_POS_JIG_Z_ALIGN
		||	m_iSelectedBtnID == IDC_EBTN_VIEW_POS_READY
		||	m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CHANGE
		||	m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CENTER)
	{	return;	}

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_EBTN_TEACH_POS_Z1, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Saving Z1 Teaching position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Teaching data to this Value ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
			return;
		}
		else
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by Wrong password"));

				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SetDlgItemText(IDC_EBTN_TEACH_POS_Z1, m_Dlg_TenKey.m_strNewData);
			SaveTeachPosiByInput();
		}
	}
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPosZ2()
{
	return;

	if(		m_iSelectedBtnID == IDC_EBTN_VIEW_POS_JIG_Z_ALIGN
		||	m_iSelectedBtnID == IDC_EBTN_VIEW_POS_READY
		||	m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CHANGE
		||	m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CENTER)
	{	return;	}

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_EBTN_TEACH_POS_Z2, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Saving Z2 Teaching position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Teaching data to this Value ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
			return;
		}
		else
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by Wrong password"));

				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SetDlgItemText(IDC_EBTN_TEACH_POS_Z2, m_Dlg_TenKey.m_strNewData);
			SaveTeachPosiByInput();
		}
	}
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPosZ3()
{
	return;

	if(		m_iSelectedBtnID == IDC_EBTN_VIEW_POS_JIG_Z_ALIGN
		||	m_iSelectedBtnID == IDC_EBTN_VIEW_POS_READY
		||	m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CHANGE
		||	m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CENTER)
	{	return;	}

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_EBTN_TEACH_POS_Z3, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Saving Z3 Teaching position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Teaching data to this Value ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
			return;
		}
		else
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by Wrong password"));

				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SetDlgItemText(IDC_EBTN_TEACH_POS_Z3, m_Dlg_TenKey.m_strNewData);
			SaveTeachPosiByInput();
		}
	}
}

void CDlg_HandlerHandlerEasySetting::ClickEbtnTeachPosZ4()
{
	return;

	if(		m_iSelectedBtnID == IDC_EBTN_VIEW_POS_JIG_Z_ALIGN
		||	m_iSelectedBtnID == IDC_EBTN_VIEW_POS_READY
		||	m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CHANGE
		||	m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CENTER)
	{	return;	}

	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_EBTN_TEACH_POS_Z4, m_Dlg_TenKey.m_strOldData);
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Saving Z4 Teaching position is started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Teaching data to this Value ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
			return;
		}
		else
		{
			CDlg_Password Password;
			Password.DoModal();

			if(Password.m_bPasswordOkFlag == FALSE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by Wrong password"));

				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Saving is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();
				return;
			}

			SetDlgItemText(IDC_EBTN_TEACH_POS_Z4, m_Dlg_TenKey.m_strNewData);
			SaveTeachPosiByInput();
		}
	}
}

void CDlg_HandlerHandlerEasySetting::SaveTeachPosiByInput()
{
	//CString strTemp = _T("");

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_READY)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Maint position is started by User"));
		SaveReadyPos(FALSE);
		return;
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_PURGE)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Purge position is started by User"));
		SavePurgePos(FALSE);
		return;
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CHANGE)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Needle change position is started by User"));
		//SaveNeedleChangePos(FALSE);
		return;
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_DIPPING)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Dipping position is started by User"));
		SaveDippingPos(FALSE);
		return;
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CENTER)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Nozzle center position is started by User"));
		SaveNozzleCenterPos(FALSE);
		return;
	}

// 	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_JIG_Z_ALIGN)
// 	{	
// 		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving JIG Z align position is started by User"));
// 		SaveJigZAlignPos();
// 		return;
// 	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_TOUCH)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Nozzle touch position is started by User"));
		SaveNeedleTouchPos(FALSE);
		return;
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_NOZZLE_CLEAN)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Nozzle Clean position is started by User"));
		SaveNeedleCleanPos(FALSE);
		return;
	}

	if(m_iSelectedBtnID == IDC_EBTN_VIEW_POS_LASER_ZERO)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Saving Laser Zero position is started by User"));
		SaveLaserZeroPos(FALSE);
		return;
	}
}

void CDlg_HandlerHandlerEasySetting::ClickElblHandlerEasyDoorInterlock()
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	
	// Teaching Door Interlock을 해제하시겠습니까?

	if(g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == FALSE)
	{
		g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock = TRUE;
		m_ctrlELblDoorInterlock.SetBackColor(LIGHTGREEN);
		m_ctrlELblDoorInterlock.SetCaption(_T("ON"));

		return;
	}

	CDlg_MessageBox_Normal Dlg_MSG_Normal;
	Dlg_MSG_Normal.Set_MB_Param(_T("Do you want to off door interlock?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MSG_Normal.DoModal();

	if(Dlg_MSG_Normal.m_bClicked_OK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	CDlg_Password Password;
	Password.DoModal();

	if(Password.m_bPasswordOkFlag == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Door Interlock Off is canceled"));

		CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
		Dlg_MessageBox_Alarm.Set_MB_Param(_T("Door Interlock Off is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Alarm.DoModal();
		return;
	}
	else
	{
		m_ctrlELblDoorInterlock.SetBackColor(RED);
		m_ctrlELblDoorInterlock.SetCaption(_T("OFF"));
		g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock = FALSE;

	}
}
