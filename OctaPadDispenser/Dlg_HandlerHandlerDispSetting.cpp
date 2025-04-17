// Dlg_HandlerHandlerDispSetting.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_HandlerHandlerDispSetting.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Dlg_MessageBox_Alarm.h"
#include "Dlg_MessageBox_Normal.h"

#include "Dlg_TenKey.h"
#include "Dlg_Password.h"
#include "DlgManualBalanceSetting.h"

//#include "DefGlobal.h"

#define TIMER_SENSOR_DISPLAY	201
//#define TIMER_AREA_SENSOR_CAL	300
#define TIMER_CAL_STEP_DISPLAY  400
#define TIMER_BTN_CONTROL		500
#define TIMER_TIME_CHECK		600

#define TIMER_AUTO_SEQUEANCE_1	700
#define TIMER_AUTO_SEQUEANCE_2	800

// CDlg_HandlerHandlerDispSetting 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_HandlerHandlerDispSetting, CDialog)


CDlg_HandlerHandlerDispSetting::CDlg_HandlerHandlerDispSetting(CWnd* pParent /*=NULL*/)
: CDialog(CDlg_HandlerHandlerDispSetting::IDD, pParent)
{
	m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
	m_nPoint = First_Dot_Point;

	m_nLast_SeqNo = 0;
	m_bMonitorMoveLock = FALSE;

	for (int i=0; i<Fifth_Dot_Point;i++)
	{
		m_dPoint_X[i] = m_dPoint_Y[i] = 0.0;
		m_dPoint_X_Compare[i] = m_dPoint_Y_Compare[i] = 0.0;
	}

	m_nBalanceMeasureCount = 0;
}

CDlg_HandlerHandlerDispSetting::~CDlg_HandlerHandlerDispSetting()
{
}

void CDlg_HandlerHandlerDispSetting::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	//DDX_Control(pDX, IDC_TAB_HEAD_DISPN_SETTING, m_TabHead);
	//DDX_Control(pDX, IDC_BTN_H_HANDLER_EASY_LASER_AUTO_CAL, m_btnLaserZeroAutoCal);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_TOUCH, m_LedSigInput_Touch[0]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_TOUCH2, m_LedSigInput_Touch[1]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_TOUCH3, m_LedSigInput_Touch[2]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_TOUCH4, m_LedSigInput_Touch[3]);

	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_PUMP_ASSY1, m_LedSigInput_PumpAssy[0]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_PUMP_ASSY2, m_LedSigInput_PumpAssy[1]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_PUMP_ASSY3, m_LedSigInput_PumpAssy[2]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_PUMP_ASSY4, m_LedSigInput_PumpAssy[3]);

 	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_CAL_STEP1, m_LedSigInput_Cal_Step1);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_CAL_STEP2, m_LedSigInput_Cal_Step3);
 	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_CAL_STEP3, m_LedSigInput_Cal_Step4);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_CAL_STEP4, m_LedSigInput_Cal_Step5);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_CAL_STEP5, m_LedSigInput_Cal_Step2);

	

	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_HEAD_SELECT1, m_ctrlELblHeadSelect[NOZZLE_1]);
	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_HEAD_SELECT2, m_ctrlELblHeadSelect[NOZZLE_2]);
	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_HEAD_SELECT3, m_ctrlELblHeadSelect[NOZZLE_3]);
	DDX_Control(pDX, IDC_ELBL_HANDLER_EASY_HEAD_SELECT4, m_ctrlELblHeadSelect[NOZZLE_4]);

	DDX_Control(pDX, IDC_ELBL_VIEW_LASER1, m_ctrlElblView_LaserResult[NOZZLE_1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_LASER2, m_ctrlElblView_LaserResult[NOZZLE_2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_LASER3, m_ctrlElblView_LaserResult[NOZZLE_3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_LASER4, m_ctrlElblView_LaserResult[NOZZLE_4]);

	DDX_Control(pDX, IDC_ELBL_VIEW_LASER_MIN, m_ctrlElblView_LaserRangeMin);
	DDX_Control(pDX, IDC_ELBL_VIEW_LASER_MAX, m_ctrlElblView_LaserRangeMax);

	DDX_Control(pDX, IDC_EBTN_VIEW_CAL_LASER_ZERO, m_ctrlBTN_LaserZero);
	DDX_Control(pDX, IDC_EBTN_VIEW_CAL_NOZZLE_TOUCH, m_ctrlBTN_TouchZero);
	DDX_Control(pDX, IDC_EBTN_VIEW_CAL_MAINT_MOVE, m_ctrlBTN_MaintMove);
	DDX_Control(pDX, IDC_EBTN_VIEW_CAL_MASTER_JIG_Z_ZERO, m_ctrlBTN_MasterJigZzero);
	DDX_Control(pDX, IDC_EBTN_VIEW_CAL_JIG_Z_ALIGN, m_ctrlBTN_Z_Align);
	DDX_Control(pDX, IDC_EBTN_VIEW_CAL_AUTO, m_ctrlBTN_Cal_Auto);
	DDX_Control(pDX, IDC_EBTN_VIEW_CAL_NOZZLE_CENTER_XY, m_ctrlBTN_Nzl_Center_XY);
	DDX_Control(pDX, IDC_EBTN_VIEW_CAL_NOZZLE_CENTER_Z, m_ctrlBTN_Nzl_Center_Z);
	DDX_Control(pDX, IDC_EBTN_VIEW_CAL_NOZZLE_CENTER_INSERT_Z, m_ctrlBTN_Nzl_CenterInsert_Z);
	DDX_Control(pDX, IDC_EBTN_VIEW_CAL_NOZZLE_CENTER_Z_INC_UP, m_ctrlBTN_Nzl_Z_INC_UP);
	DDX_Control(pDX, IDC_EBTN_VIEW_CAL_NOZZLE_CENTER_SAVE, m_ctrlBTN_Nzl_Center_Save);

	DDX_Control(pDX, IDC_EBTN_VIEW_CAL_BALANCE_Z_DOWN, m_ctrlBTN_Balance_Z);

	DDX_Control(pDX, IDC_EBTN_VIEW_LASER_PREVIOUS, m_ctrlBTN_Laser_Prev);
	DDX_Control(pDX, IDC_EBTN_VIEW_LASER_NEXT, m_ctrlBTN_Laser_Next);
	DDX_Control(pDX, IDC_EBTN_VIEW_LASER_MEASUREMENT, m_ctrlBTN_Laser_Measure);
	DDX_Control(pDX, IDC_EBTN_VIEW_LASER_MEASUREMENT_AUTO, m_ctrlBTN_Laser_Measure_Auto);
}


BEGIN_MESSAGE_MAP(CDlg_HandlerHandlerDispSetting, CDialog)
	ON_WM_MOVE()
//	ON_BN_CLICKED(IDOK, &CDlg_HandlerHandlerDispSetting::OnBnClickedOk)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_DISP_CAL_MOVE_XY, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyDispCalMoveXY)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_DISP_CAL_DISP_DOT, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyDispCalDispDot)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_TOUCH_MOVE, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyNzlTouchMove)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_TOUCH_DOWN, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyTouchDown)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_TOUCH_SAVE_XY, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyTouchSaveXY)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_TOUCH_SAVE_Z, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyTouchSaveZ)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LASER_TOUCH_MOVE, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserTouchMove)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LASER_TOUCH_SAVE_XY, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserTouchSaveXY)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LASER_TOUCH_SAVE_Z, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserTouchSaveZ)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_DISP_CAL_MOVE_XYZ_LASER, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyDispCalMoveXyzLaser)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_DISP_CAL_MOVE_Z_DOWN, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyDispCalMoveZDown)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_DISP_CAL_MOVE_XYZ_AUTO_1, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyDispCalMoveXyzAuto)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LASER_TEST, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserTest)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_TOUCH_AUTO_CAL, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyTouchAutoCal)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LASER_AUTO_CAL, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserAutoCal)
	//ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_HEAD_DISPN_SETTING, &CDlg_HandlerHandlerDispSetting::OnTcnSelchangeTabHeadDispnSetting)
	ON_WM_TIMER()
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(IDC_BTN_ALIGN_CAL_CAMERA_ALIGN,  &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnAlignCalCameraAlign)
	ON_BN_CLICKED(IDC_BTN_ALIGN_CAL_CAMERA_ALIGN2, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnAlignCalCameraAlign)
	ON_BN_CLICKED(IDC_BTN_ALIGN_CAL_MOVE_XY_CAMERA_CENTER, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnAlignCalMoveXyCameraCenter)
	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_ALIGN_CAL_MOVE_XY_OFFSET, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyAlignCalMoveXyOffset)
	ON_BN_CLICKED(IDC_BTN_ALIGN_CAL_CAMERA_ALIGN_AND_SCALING, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnAlignCalCameraAlignAndScaling)
	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_ALIGN_CAL_MOVE_XY_AUTO, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyAlignCalMoveXyAuto)
	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_SAVE_ALIGN_FOV, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasySaveAlignFov)
//	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_DISP_CAL_MOVE_XY__DISP_XY, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyDispCalMoveXy)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_NOZZLE_CENTER_MOVE, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyNozzleCenterMove)
	ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_NOZZLE_CENTER_SAVE_XY, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyNozzleCenterSaveXy)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LASER_BASE_SAVE_XYZ, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserBaseSaveXyz)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LASER_ALIGN_MOVE, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserAlignMove)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LASER_BASE_TEST, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserBaseTest)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LASER_ALIGN_AUTO_CAL, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserAlignAutoCal)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_TOUCH_UP2, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyTouchUp2)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_POINT_NEXT, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyPointNext)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_POINT_PREVIOUS, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyPointPrevious)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LASER_MEASURE, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserMeasure)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_NZL_CENTER_MOVE_Z, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyNzlCenterMoveZ)
	//ON_BN_CLICKED(IDC_BTN_H_HANDLER_EASY_LASER_AUTO_MEASURE, &CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserAutoMeasure)
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CDlg_HandlerHandlerDispSetting, CDialog)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_LASER_ZERO, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalLaserZero, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_NOZZLE_TOUCH, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNozzleTouch, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_MAINT_MOVE, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalMaintMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_MASTER_JIG_Z_ZERO, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalMasterJigZzero, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_JIG_Z_ALIGN, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalJigZAlign, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_AUTO, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalAuto, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_CAL_AUTO_NIDDLE_CLEAN, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNiddleClean, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_JIG_CLAMP, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalJIGClamp, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_JIG_UNCLAMP, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalJIGClamp, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_NOZZLE_CENTER_XY, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNozzleCenterXy, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_NOZZLE_CENTER_Z, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNozzleCenterZ1, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_NOZZLE_CENTER_INSERT_Z, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNozzleCenterZ2, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_NOZZLE_CENTER_Z_INC_UP, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNozzleCenterZ_Inc, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_NOZZLE_CENTER_SAVE, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNozzleCenterSave, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_LASER_PREVIOUS, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewLaserPrevious, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_LASER_NEXT, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewLaserNext, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_LASER_MEASUREMENT, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewLaserMeasurement, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_LASER_MEASUREMENT_AUTO, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnViewLaserMeasurementAuto, VTS_NONE)
	//	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_HANDLER_DISP_SETTING_CLOSE, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnHandlerDispSettingClose, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_ELBL_GAP_POINT, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickElblGapPoint, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_ELBL_GAP_AUTO_CYCLE, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickElblGapAutoCycle, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_ELBL_VIEW_LASER_MIN, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickElblViewLaserMin, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_ELBL_VIEW_LASER_MAX, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickElblViewLaserMax, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_ELBL_HANDLER_EASY_HEAD_SELECT1, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickElblDispHeadSelect, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_ELBL_HANDLER_EASY_HEAD_SELECT2, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickElblDispHeadSelect, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_ELBL_HANDLER_EASY_HEAD_SELECT3, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickElblDispHeadSelect, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_ELBL_HANDLER_EASY_HEAD_SELECT4, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickElblDispHeadSelect, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_SKIP_DISP_CAL, DISPID_DBLCLICK, CDlg_HandlerHandlerDispSetting::DblClickEbtnSkipDispCal, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_SKIP_BUBBLE_REMOVAL_CAL, DISPID_DBLCLICK, CDlg_HandlerHandlerDispSetting::DblClickEbtnSkipBubbleRemoval, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_SKIP_MASTER_JIG_Z_ZERO_CAL, DISPID_DBLCLICK, CDlg_HandlerHandlerDispSetting::DblClickEbtnSkipMasterJigZZeroCal, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_CAL_AUTO_PURGE_REMOVAL, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalPurgeMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_PURGE_XYZ_MOVE, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalPurgeMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_BUBBLE_REMOVAL_START, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalPurgeMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_AIR_PURGE_XYZ_MOVE, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalPurgeMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_AIR_PURGE_VAC_ON, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalPurgeMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_AIR_PURGE_PURGE_ON, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalPurgeMove, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_CAL_AUTO_BALANCE, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_BALANCE_XY_MOVE, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_BALANCE_Z_DOWN, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_BALANCE_DISP_SHOT, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceMove, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_VIEW_CAL_BALANCE_SUCKTION, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceMove, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_CAL_BALANCE_ZERO_SET, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceControl, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_CAL_BALANCE_MEASURE_GET, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceControl, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_CAL_BALANCE_ZERO_SET2, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceControl, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_CAL_BALANCE_MEASURE_GET2, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceControl, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_CAL_BALANCE_ZERO_RESET, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceControl, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_CAL_BALANCE_ZERO_RESET2, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceControl, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_EBTN_CAL_BALANCE_MODE_AUTO, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceModeChange, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceMeasureEdit, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerDispSetting, IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2, DISPID_CLICK, CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceMeasureEdit, VTS_NONE)
END_EVENTSINK_MAP()


// CDlg_HandlerHandlerDispSetting 메시지 처리기입니다.

BOOL CDlg_HandlerHandlerDispSetting::OnInitDialog()
{
	CDialog::OnInitDialog();

// 	for(int i = 0; i< NOZZLE_MAX; i++)
// 	{
// 		g_prcMain.bCalibrationComplete[i][0] = TRUE;
// 		g_prcMain.bCalibrationComplete[i][1] = TRUE;
// 		g_prcMain.bCalibrationComplete[i][2] = TRUE;
// 		g_prcMain.bCalibrationComplete[i][3] = TRUE;
// 		g_prcMain.bCalibrationComplete[i][4] = TRUE;
// 	}


	//BmpTabImg2.LoadBitmap(IDB_TAB_IMG_HEAD_2);
	//ImgList2.Create(32, 32, ILC_COLOR24 | ILC_MASK, 7, 0);
	//ImgList2.Add(&BmpTabImg2, RGB(192,192,192));

	//BmpTabImg3.LoadBitmap(IDB_TAB_IMG_HEAD_3);
	//ImgList3.Create(32, 32, ILC_COLOR24 | ILC_MASK, 7, 0);
	//ImgList3.Add(&BmpTabImg3, RGB(192,192,192));

	//if(m_iHeadNo == HEAD_A)
	//{	m_TabHead.SetImageList(&ImgList2);	}
	//else
	//{	m_TabHead.SetImageList(&ImgList3);	}

	/*m_TabHead.SetImageList(&ImgList2);

	m_TabHead.InsertItem(0, _T("Calibration"), 0);*/

	//m_TabHead.InsertItem(1, _T("Head B"), 1);

	//m_TabHead.SetCurSel(m_iHeadNo);
//	m_dlgJog.m_iHeadNo = m_iHeadNo;		// 현재 설정 중인 Head 번호

//	m_iCameraHeadNo = HEAD_A;
	m_iCameraHeadNo = m_iHeadNo;		// 현재 설정 중인 Head 번호

	m_nLast_SeqNo = 0;
	m_bMonitorMoveLock = FALSE;

	m_bNozzleCenterStep1 = FALSE;
	m_bNozzleCenterStep2 = FALSE;
	m_bNozzleCenterStep3 = FALSE;

	m_bCalibMode = FALSE;

	CRect rectClient;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc*)(pFrame->GetActiveDocument());

	if (pView != NULL)
	{	
		((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);
		SetWindowPos(NULL, rectClient.left+3, rectClient.top+50, 1018, 718, NULL);
	}

// 	if(IsWindow(m_dlgJog.GetSafeHwnd())==FALSE)
// 	{
// 		m_dlgJog.Create(IDD_JOG, this);
// 	}
// 	m_dlgJog.ShowWindow(SW_SHOW);

// 	GetDlgItem(IDC_ALIGN_DISPLAY_AB_DISP_SET)->GetWindowRect(&rectClient);
//	m_dlgJog.SetWindowPos(NULL, rectClient.left+400, rectClient.bottom+300, 0, 0, SWP_NOSIZE);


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

	ResetDisplayData(m_iHeadNo);

	//Safety Door 해제// 작업자가 Door를 열고 셋업해야 함..
	if(g_pDevice_UserData->m_TesterSystemOption.bSafetyBypassEnable == FALSE) 
	{
		g_pDevice_Dio->Dio_OutBitWrite(OUT_DOOR_BY_PASS, TRUE); //DOOR BY PASS
	}

	//if(g_pDevice_UserData->m_TesterSystemOption.bAreaIntelockEnable == TRUE)
	//{
	//	if(g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_Transfer_Mode == 0) //manual 투입 시에만 유효화, Auto Transfer 적용 시 area sensor 제거
	//	{
	//		SetTimer(TIMER_AREA_SENSOR_CAL, 200, NULL);
	//	}
	//}
	m_bTimeStart[0] = FALSE;
	m_bTimeStart[1] = FALSE;
	m_bTimeStart[2] = FALSE;

	m_bSeqStart = FALSE;
	m_nSeqStep = 0;

	((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetWindowText(_T("0.000"));
	((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetBackColor(WHITE);
	((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetWindowText(_T("0.000"));
	((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetBackColor(WHITE);

	//SetDlgItemText(IDC_EDIT_LASER_CURRENT_STEP, _T("0"));

	m_bBalanceManualModeOn = FALSE;
	GetDlgItem(IDC_EBTN_CAL_BALANCE_MODE_AUTO)->SetWindowText(_T("Auto Mode"));
	((CBtnEnh *)GetDlgItem(IDC_EBTN_CAL_AUTO_BALANCE))->EnableWindow(TRUE);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetClickable(FALSE);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetClickable(FALSE);


	SetTimer(TIMER_SENSOR_DISPLAY, 200, NULL);	//500

	SetTimer(TIMER_CAL_STEP_DISPLAY, 200, NULL);	//500

	SetTimer(TIMER_BTN_CONTROL, 500, NULL);

	SetTimer(TIMER_TIME_CHECK, 100, NULL);

	//-------------------------------------------
	//Auto 교정 중에만 사용
	((CBtnEnh*)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE6))->SetBackColorInterior(YELLOW);
	((CBtnEnh*)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE7))->SetBackColorInterior(YELLOW);
	((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetBackColor(WHITE);
	((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_STATUS))->SetBackColor(WHITE);
	KillTimer(TIMER_AUTO_SEQUEANCE_1);
	KillTimer(TIMER_AUTO_SEQUEANCE_2);
	//-------------------------------------------


	return TRUE;
}

BOOL CDlg_HandlerHandlerDispSetting::DestroyWindow()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_CLOSE,STEP_TEMP,_T("IDD_TEACH_DISP_SETTING"),_T("Disp Setting"));

	//////////////////////////////////////////////////////////////////////////
	if(g_pDevice_UserData->m_TesterSystemOption.bSafetyBypassEnable == FALSE) 
	{
		g_pDevice_Dio->Dio_OutBitWrite(OUT_DOOR_BY_PASS, FALSE); //DOOR BY PASS
	}

	//if(g_pDevice_UserData->m_TesterSystemOption.bAreaIntelockEnable == TRUE)
	//{
	//	if(g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_Transfer_Mode == 0) //manual 투입 시에만 유효화, Auto Transfer 적용 시 area sensor 제거
	//	{
	//		KillTimer(TIMER_AREA_SENSOR_CAL);
	//	}
	//}

	KillTimer(TIMER_SENSOR_DISPLAY);
	KillTimer(TIMER_CAL_STEP_DISPLAY);
	KillTimer(TIMER_BTN_CONTROL);
	KillTimer(TIMER_TIME_CHECK);

	KillTimer(TIMER_AUTO_SEQUEANCE_1);
	KillTimer(TIMER_AUTO_SEQUEANCE_2);


//	m_dlgJog.DestroyWindow();

	return CDialog::DestroyWindow();
}

void CDlg_HandlerHandlerDispSetting::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

// 	if(IsWindow(m_dlgJog.GetSafeHwnd()) == TRUE)
// 	{
// 		CRect rectClient;
// 
// 		GetDlgItem(IDC_ALIGN_DISPLAY_AB_DISP_SET)->GetWindowRect(&rectClient);
// 		m_dlgJog.SetWindowPos(NULL, rectClient.left+5, rectClient.bottom+5, 0, 0, SWP_NOSIZE);
// 	}
}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedOk()
//{
//	OnOK();
//}


//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyDispCalMoveZDown()
//{
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Dispenser Down Started by User"));
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Dispensing Down Position Start"));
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
////	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};
//
//	g_prcMain.m_bEQ_Running = TRUE;
//
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	//for(int i = 0; i++; i < NOZZLE_MAX;)
//	//{
//	//	dGap_Offset = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].CALIB_LASER_Z_OFFSET;  //_HEAD_Z_OFFSET_CALIB_A;
//	//}
//
//// Laser 값 무조건 사용하도록 수정 [7/25/2016 Administrator]
//	if (g_pDevice_Part->Head_Z_Move_Dispensing_Pos(m_iHeadNo, FALSE, TRUE
//		, TRUE, TRUE, -0.25, TRUE, 0) != TRUE)
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Dispensing Down Position Error"));
//		return;
//	}
//
//	g_prcMain.m_bEQ_Running = FALSE;
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyDispCalDispDot()
//{
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : One Shot Dispensing Started by User"));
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
//	//////////////////////////////////////////////////////////////////////////
//	// Point Dotting [0] 의 Data 가 없을 수 있으므로, 강제 토출로 변경함 300mSec
//	g_pDevice_Part->Dispensing_Start(m_iHeadNo, TRUE, 0.2);
//	//g_pDevice_Part->Dispensing_Start(m_iHeadNo, FALSE);
//
//	//Sleep(500);
//	
//	//g_pDevice_Part->Dispensing_Stop(m_iHeadNo);
//
//	Sleep(500);
//
//	g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE);
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserTouchMove()
//{
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Moving to Nozzle Touch position was Started by User"));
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
//	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};
//
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser XYZ Move NZL Touch Check Position Start"));
//	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
//	{
//		if (g_pDevice_Part->Head_XY_Move_Laser_Touch_Pos(m_iHeadNo, TRUE) == FALSE)
//		{	
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser XY Move NZL Touch Position Error"));	
//			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser XY Move NZL Touch Position Error"));	
//			return;	
//		}
//
//		if (g_pDevice_Part->Head_Z_Move_Laser_Zero_Pos(m_iHeadNo, TRUE, dGap_Offset) == FALSE)
//		{	
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser Z Move NZL Touch Position Error"));	
//			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Z Move NZL Touch Position Error"));	
//			return;	
//		}
//	}
//	else
//	{	
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
//		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move Up Error"));	
//		return;	
//	}
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Touch Check Position End"));
//
//	g_prcMain.m_bEQ_Running = FALSE;
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserTouchSaveXY()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Nozzle Touch X/Y Setting Teaching 적용 Started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to save Laser Nozzle Touch X/Y position ?");
//	Dlg_MessageBox.DoModal();
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
//	else
//	{
//		pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;
//
//		CString str = _T("");
//		double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;
//
//		m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
//		m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);
//
//		pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].LASER_TOUCH_POS;
//		pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].LASER_TOUCH_POS;	
//
//		str.Format(" Head%d Teaching data is changed: X_LASER_TOUCH_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
//		g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);
//		str.Format(" Head%d Teaching data is changed: Y_LASER_TOUCH_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
//		g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);
//
//		pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].LASER_TOUCH_POS = m_CurrentPos_X;
//		pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].LASER_TOUCH_POS = m_CurrentPos_Y;
//
//		//////////////////////////////////////////////////////////////////////////
//		// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
//		// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
//		// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
//		if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
//		{
//			CString str;
//			str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
////			AfxMessageBox(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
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

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserTouchSaveZ()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Nozzle Touch Z Setting Teaching 적용 Started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to save Laser Nozzle Touch Z position ?");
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
//		//선택된 Head update
//		UpdateHeadSelectData();
//
//		pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;
//
//		CString str = _T("");
//		double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];
//
//		for(int i = 0; i < NOZZLE_MAX; i++)
//		{
//			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//			{
//				m_CurrentPos_Z[i] = g_pDevice_Motion->GetCommandPos(axisZ[i]);
//
//				pointTemp_Z[i] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].LASER_TOUCH_ZERO_POS;	
//
//				str.Format(" Head%d Teaching data is changed: Z_LASER_TOUCH_ZERO_POS  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
//				g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);
//
//				pDoc->m_TesterTeach.Head_Z_Teach[i].LASER_TOUCH_ZERO_POS = m_CurrentPos_Z[i];
//			}
//		}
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
//			return;
//		}
//		//////////////////////////////////////////////////////////////////////////
//	}
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyNzlTouchMove()
//{
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Touch Check Started by User"));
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
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Touch Check Position Start"));
//	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
//	{
//		if (g_pDevice_Part->Head_XY_Move_Nzl_Touch_Pos(m_iHeadNo, TRUE))
//		{
//	
//		}
//		else
//		{	
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move NZL Touch Check Position Error"));	
//			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head XY Move NZL Touch Check Position Error"));	
//			return;	
//		}
//	}
//	else
//	{	
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
//		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move Up Error"));	
//		return;	
//	}
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move NZL Touch Check Position End"));
//
//	g_prcMain.m_bEQ_Running = FALSE;
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyTouchDown()
//{
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Touch Started by User"));
//
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Nozzle이 충돌할 수도 있습니다. Z Down 하시겠습니까 ?");
//	Dlg_MessageBox.DoModal();
//
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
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
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	if(g_pDevice_Part->Head_Z_Move_Nzl_Touch_Pos(m_iHeadNo, TRUE, 0.0) == FALSE)
//	{	
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Nozzle Touch Position Error"));	
//		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move Nozzle Touch Position Error"));	
//		return;	
//	}
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head Z Move Nozzle Touch Position End"));	
//
//	return;
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyTouchSaveXY()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Touch X/Y Setting Teaching 적용 Started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to save Nozzle Touch X/Y position ?");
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
//		double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;
//
//		m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisX[m_iHeadNo]);
//		m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisY[m_iHeadNo]);
//
//		pointTemp_X = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_TOUCH_POS;
//		pointTemp_Y = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_TOUCH_POS;	
//
//		str.Format(" Head%d Teaching data is changed: X_NZL_TOUCH_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_X, m_CurrentPos_X);
//		g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);
//		str.Format(" Head%d Teaching data is changed: Y_NZL_TOUCH_POS  %.3f -> %.3f ", m_iHeadNo, pointTemp_Y, m_CurrentPos_Y);
//		g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);
//
//		pDoc->m_TesterTeach.Head_X_Teach[m_iHeadNo].NZL_TOUCH_POS = m_CurrentPos_X;
//		pDoc->m_TesterTeach.Head_Y_Teach[m_iHeadNo].NZL_TOUCH_POS = m_CurrentPos_Y;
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
//			return;
//		}
//	}
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyTouchSaveZ()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Touch Z Setting Teaching 적용 Started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to save Nozzle Touch Z position ?");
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
//		//선택된 Head update
//		UpdateHeadSelectData();
//
//		pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;
//
//		CString str = _T("");
//
//		double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];
//
//		for(int i = 0; i < NOZZLE_MAX; i++)
//		{
//			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//			{
//				m_CurrentPos_Z[i] = g_pDevice_Motion->GetCommandPos(axisZ[i]);
//
//				pointTemp_Z[i] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].NZL_TOUCH_POS;	
//
//				str.Format(" Head%d Teaching data is changed: Z_LASER_TOUCH_ZERO_POS  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
//				g_pDevice_LogCtrl->SaveLog(LOG_TEACH, STEP_TEMP, str);
//
//				pDoc->m_TesterTeach.Head_Z_Teach[i].NZL_TOUCH_POS = m_CurrentPos_Z[i];
//			}
//		}
//
//		if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
//		{
//			CString str;
//			str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
//
//			CDlg_MessageBox Dlg_MessageBox;
//			Dlg_MessageBox.strMessage = str;
//			Dlg_MessageBox.DoModal();
//			return;
//		}
//	}
//}

BOOL CDlg_HandlerHandlerDispSetting::PreTranslateMessage(MSG* pMsg)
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

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyDispCalMoveXyzAuto()
//{
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Dispensing Point Auto Calibration Started by User"));
//
//	return;
//
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Dispensing Point Auto Calibration을 시작 하시겠습니까 ?");
//	Dlg_MessageBox.DoModal();
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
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
//	//상위 교정 동작 완료 하지 않았을 경우 Alarm 발생//
//	int nNozzleNo = 0;
//
//	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
//		{
//			if(g_prcMain.bCalibrationComplete[nNozzleNo][3] == FALSE)
//			{
//				CString str;
//				str.Format(_T("Head[%d] Calibration Step error, Please Excute Nozzle Center '3' Calibration Job"), nNozzleNo+1);
//
//				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//				CDlg_MessageBox Dlg_MessageBox;
//				Dlg_MessageBox.strMessage = str;
//				Dlg_MessageBox.DoModal();
//
//				return;
//			}
//		}
//	}
//
//	g_prcMain.m_bEQ_Running = TRUE;
//
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//
//	//OnBnClickedBtnHHandlerEasyDispCalMoveXyzLaser();
//
//	pFrame->XSleep(500);
//
//	//OnBnClickedBtnHHandlerEasyDispCalMoveXY();
//
//	pFrame->XSleep(500);
//
//	//OnBnClickedBtnHHandlerEasyDispCalMoveZDown();
//
//	pFrame->XSleep(500);
//
////	OnBnClickedBtnHHandlerEasyDispCalDispDot();
//
//	g_prcMain.m_bEQ_Running = FALSE;
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserTest()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	//COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Test Started by User"));
//
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	int i = 0;
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
//	}
//
//	double dValue = 0.0;
//
//	BOOL bOn[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{
//			//GAP-GO Signal Check
//			bOn[i] = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1 + i);	
//
//			if(bOn[i] == FALSE) //GO Signal 범위 밖이면, 0.25mm 내리거나 올려보자...//TEST 후에...//
//			{
//				g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
//
//				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
//				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
//				return;
//
//
//				CString strTemp;
//				strTemp.Format("Head%d - Laser Result : %.3f", i+1, g_pDevice_UserData->m_LaserJudgementResult[i].result);
//				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);
//			}
//		}
//	}
//
//	//파나소닉 Gap 센서 RS-485통신 //
//	double hlg1_data[NOZZLE_MAX];
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{
//			if(g_pHLG1Comm->Read_MeasData(i+1,&hlg1_data[i]) == FALSE)
//			{
//				g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
//
//				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
//				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
//				return;
//			}
//			else
//			{
//				g_pDevice_UserData->m_LaserJudgementResult[i].result = hlg1_data[i];
//
//				CString strTemp;
//				strTemp.Format("Head%d - Laser Result : %.3f", i+1, g_pDevice_UserData->m_LaserJudgementResult[i].result);
//				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);
//			}
//		}
//	}
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Test End"));
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserAutoCal()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();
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
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("AUTO : Laser zero cal. is started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to start Auto calibration of Laser zero ?");
//	Dlg_MessageBox.DoModal();
//
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
//
//	g_prcMain.m_bEQ_Running = TRUE;
//
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};
//
//	// Moving 시작 ////////////////////////////////////////////////////////////////////////////////////////
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser XYZ moving to Laser zero check position is Start"));
//	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
//	{
//		if (g_pDevice_Part->Head_XY_Move_Laser_Touch_Pos(m_iHeadNo, TRUE) == FALSE)
//		{	
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser XYZ moving to Laser zero check position is Error"));	
//			pView->ShortMsgDisplay(_T("Laser XYZ moving to Laser zero check position is Error"));	
//			g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE);
//			return;	
//		}
//
//		if (g_pDevice_Part->Head_Z_Move_Laser_Zero_Pos(m_iHeadNo, TRUE, dGap_Offset) == FALSE)
//		{	
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser Z Move NZL Touch Position Error"));	
//			pView->ShortMsgDisplay(_T("Laser Z Move NZL Touch Position Error"));	
//			return;	
//		}
//	}
//	else
//	{	
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving Up Error"));	
//		pView->ShortMsgDisplay(_T("Head Z Moving Up Error"));	
//		return;	
//	}
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser XYZ moving to Laser zero check position is End"));
//
//	Sleep(200);
//
//
//    int nNozzleNo = 0;
//	//GAP GO 확인//
//	BOOL bOn[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};
//
//	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
//		{
//			//GAP-GO Signal Check
//			bOn[nNozzleNo] = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1 + nNozzleNo);	
//
//			if(bOn[nNozzleNo] == FALSE) //GO Signal 범위 밖이면, 0.25mm 내리거나 올려보자...//TEST 후에...//
//			{
//				g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result = -999.999;
//
//				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
//				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
//				return;
//
//				CString strTemp;
//				strTemp.Format("Head%d - Laser Result : %.3f", nNozzleNo+1, g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result);
//				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);
//			}
//		}
//	}
//
//	// Laser 측정 시작 ///////////////////////////////////////////////////////////////////////////////////
//	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
//		{
//			g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result = -999.999;
//		}
//	}
//
//	double dValue = 0.0;
//
//	BOOL bCompleteGapHead[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};
//
//	double hlg1_data[NOZZLE_MAX];
//
//	//파나소닉 GAP//
//	for(int i=0; i<10; i++)
//	{
//		for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//		{
//			if((g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE) && (bCompleteGapHead[nNozzleNo] == FALSE))
//			{
//				if(g_pHLG1Comm->Read_MeasData(nNozzleNo+1,&hlg1_data[nNozzleNo]) == FALSE)
//				{
//					g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result = -999.999;
//					g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
//					pView->ShortMsgDisplay(_T("Laser Data Error"));
//					g_pDevice_Part->Head_Z_Move_Up_Pos(nNozzleNo, TRUE);
//					return;
//				}
//				g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result = hlg1_data[nNozzleNo];
//
//				CString strTemp;
//				strTemp.Format("Head%d - Laser Result : %.3f", nNozzleNo + 1, g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result);
//				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strTemp);
//				pView->ShortMsgDisplay(strTemp);
//
//				if((i==0 && fabs(hlg1_data[nNozzleNo]) > 0.5) || (i>0 && fabs(hlg1_data[nNozzleNo]) > 0.1))
//				{
//					strTemp.Format("Head%d - Laser Result : %.3f", nNozzleNo + 1, g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result);
//					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strTemp);
//					pView->ShortMsgDisplay(strTemp);
//					return;	
//				}
//
//				if(fabs(hlg1_data[nNozzleNo]) < 0.005)
//				{
//					pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;
//
//					CString str = _T("");
//					double m_CurrentPos_Z, pointTemp_Z;
//
//					m_CurrentPos_Z = g_pDevice_Motion->GetCommandPos(axisZ[nNozzleNo]);
//
//					pointTemp_Z = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[nNozzleNo].LASER_TOUCH_ZERO_POS;
//
//					str.Format(" Head%d Teaching data is changed: Z_LASER_TOUCH_ZERO_POS  %.3f -> %.3f ", nNozzleNo+1, pointTemp_Z, m_CurrentPos_Z);
//					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, str);
//
//					pDoc->m_TesterTeach.Head_Z_Teach[nNozzleNo].LASER_TOUCH_ZERO_POS = m_CurrentPos_Z;
//
//					if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
//					{
//						CString str;
//						str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
//
//						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//						g_pDevice_Part->Head_Z_Move_Up_Pos(nNozzleNo, TRUE);
//
//						CDlg_MessageBox Dlg_MessageBox;
//						Dlg_MessageBox.strMessage = str;
//						Dlg_MessageBox.DoModal();
//						return;
//					}
//					//////////////////////////////////////////////////////////////////////////
//					g_pDevice_Part->Single_Head_Z_Move_Up_Pos(nNozzleNo, TRUE);
//
//					strTemp.Format("Head%d - Laser Zero Position Setting End.", nNozzleNo + 1);
//					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strTemp);
//					pView->ShortMsgDisplay(strTemp);
//
//					bCompleteGapHead[nNozzleNo] = TRUE;
//
//					//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
//					g_prcMain.bCalibrationComplete[nNozzleNo][0] = TRUE;
//
//					//하위 교정 동작은 초기화 시키자//
//					g_prcMain.bCalibrationComplete[nNozzleNo][1] = FALSE;
//					g_prcMain.bCalibrationComplete[nNozzleNo][2] = FALSE;
//					g_prcMain.bCalibrationComplete[nNozzleNo][3] = FALSE;
//				}
//
//				if(bCompleteGapHead[nNozzleNo] == FALSE)
//				{
//					double dPos = 0.0;
//					dPos = g_pDevice_Motion->GetCommandPos(axisZ[nNozzleNo]) + (hlg1_data[nNozzleNo]);
//					if( g_pDevice_Motion->MoveAbs(axisZ[nNozzleNo], dPos, 5.0, 100.0, 100.0, 100, TRUE) == FALSE )
//					{ 
//						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving Up Error"));
//						pView->ShortMsgDisplay(_T("Head Z Moving Up Error"));
//						return;
//					}
//
//					pFrame->XSleep((int)(g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay*1000.0));					
//				}
//			}
//		}
//	}
//
//	Sleep(500);
//
//	g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE);
//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser Zero position Setting End"));
//	pView->ShortMsgDisplay(_T("Laser Zero position Setting End"));
//
//	g_prcMain.m_bEQ_Running = FALSE;
//
//	return;
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyTouchAutoCal()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("AUTO : Nozzle touch cal. is started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to start Auto calibration of Nozzle touch ?");
//	Dlg_MessageBox.DoModal();
//
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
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
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	//상위 교정 동작 완료 하지 않았을 경우 Alarm 발생//
//	int nNozzleNo = 0;
//
//	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
//		{
//			if(g_prcMain.bCalibrationComplete[nNozzleNo][0] == FALSE)
//			{
//				CString str;
//				str.Format(_T("Head[%d] Calibration Step error, Please Excute Laser Touch '0' Calibration Job"), nNozzleNo+1);
//
//				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//				CDlg_MessageBox Dlg_MessageBox;
//				Dlg_MessageBox.strMessage = str;
//				Dlg_MessageBox.DoModal();
//
//				return;
//			}
//		}
//	}
//
//	//Touch 센서 오염 방지를 위해 노즐 클리닝 후 작업 진행한다.//
//	//CIPG 본딩기//필요 시 기능 추가//
//	//g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("MANUAL : Nozzle Cleaning Position Move Start"));
//	//((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("MANUAL : Nozzle Cleaning Position Move Start"));
//	//
//
//	//if(g_pDevice_Part->Motion_Nozzle_Clean(m_iHeadNo) == FALSE)
//	//{
//	//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Nozzle Clean Error"));	
//	//	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Nozzle Clean Error"));
//
//	//	CDlg_MessageBox Dlg_MessageBox;
//	//	Dlg_MessageBox.strMessage = _T("NZL Touch cal. Nozzle Clean Error");
//	//	Dlg_MessageBox.DoModal();
//
//	//	return;	
//	//}
//
//	g_prcMain.m_bEQ_Running = TRUE;
//
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to NZL Touch cal. Position Start"));
//	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
//	{
//		if (g_pDevice_Part->Head_XY_Move_Nzl_Touch_Pos(m_iHeadNo, TRUE))
//		{
//
//		}
//		else
//		{	
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Moving to NZL Touch cal. Position Error"));	
//			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head XY Moving to NZL Touch cal. Position Error"));
//
//			CDlg_MessageBox Dlg_MessageBox;
//			Dlg_MessageBox.strMessage = _T("Head XY Moving to NZL Touch cal. Position Error");
//			Dlg_MessageBox.DoModal();
//
//			return;	
//		}
//	}
//	else
//	{	
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
//		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move Up Error"));	
//
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Head Z Move Up Error");
//		Dlg_MessageBox.DoModal();
//		
//		return;	
//	}
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to NZL Touch cal. Position End"));
//
//
//
//	if(g_pDevice_Part->Head_Z_Move_Nzl_Touch_Pos(m_iHeadNo, TRUE, -1.0) == FALSE) //-5.0
//	{	
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z moving to Nozzle touch cal. start position Error"));	
//		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z moving to Nozzle touch cal. start position Error"));
//
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Head Z moving to Nozzle touch cal. start position Error");
//		Dlg_MessageBox.DoModal();
//
//		return;	
//	}
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head Z moving to Nozzle touch cal. start position End"));	
//
//	unsigned short IOin[NOZZLE_MAX] = {IN_NOZZLE_TOUCH_1, IN_NOZZLE_TOUCH_2, IN_NOZZLE_TOUCH_3, IN_NOZZLE_TOUCH_4};
//
//	BOOL bCompleteGapHead[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};
//
//
//	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
//		{
//			bCompleteGapHead[nNozzleNo] = FALSE;
//		}
//		else
//		{
//			bCompleteGapHead[nNozzleNo] = TRUE;
//		}
//	}
//
//
//	nNozzleNo = 0;
//
//	int i=0;
//	for(i=0; i<20; i++) //45
//	{
//		if(i >= 20)
//		{
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z step moving to Nozzle touch position Error"));	
//			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z step moving to Nozzle touch position Error"));
//
//			CDlg_MessageBox Dlg_MessageBox;
//			Dlg_MessageBox.strMessage = _T("Head Z step moving to Nozzle touch position Error");
//			Dlg_MessageBox.DoModal();
//
//			return;	
//		}
//
//		if((bCompleteGapHead[NOZZLE_1] == TRUE)&&(bCompleteGapHead[NOZZLE_2] == TRUE)&&(bCompleteGapHead[NOZZLE_3] == TRUE)&&(bCompleteGapHead[NOZZLE_4] == TRUE))
//		{
//		  break;
//		}
//
//		for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//		{
//			if((g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE) && (bCompleteGapHead[nNozzleNo] == FALSE))
//			{
//				if(g_pDevice_Motion->MoveInc(axisZ[nNozzleNo], 0.25, 10.0, 100.0, 100.0, 100, TRUE) == FALSE)
//				{
//					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z step moving to Nozzle touch position Error"));	
//					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z step moving to Nozzle touch position Error"));
//
//					CDlg_MessageBox Dlg_MessageBox;
//					Dlg_MessageBox.strMessage = _T("Head Z step moving to Nozzle touch position Error");
//					Dlg_MessageBox.DoModal();
//
//					return;	
//				}
//
//				pFrame->XSleep(50); //50
//
//				if(g_pDevice_Dio->Dio_InBitRead( IOin[nNozzleNo]) == FALSE)
//				{
//					bCompleteGapHead[nNozzleNo] = TRUE;
////					break;
//				}
//			}
//		}
//	}
//
//	pFrame->XSleep(100);
//
//	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
//		{
//			bCompleteGapHead[nNozzleNo] = FALSE;
//		}
//		else
//		{
//			bCompleteGapHead[nNozzleNo] = TRUE;
//		}
//	}
//
//
//	for(i=0; i<30; i++)
//	{
//		if(i >= 30)
//		{
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z step moving to Nozzle touch position Error"));	
//			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z step moving to Nozzle touch position Error"));
//
//			CDlg_MessageBox Dlg_MessageBox;
//			Dlg_MessageBox.strMessage = _T("Head Z step moving to Nozzle touch position Error");
//			Dlg_MessageBox.DoModal();
//
//			return;	
//		}
//
//		if((bCompleteGapHead[NOZZLE_1] == TRUE)&&(bCompleteGapHead[NOZZLE_2] == TRUE)&&(bCompleteGapHead[NOZZLE_3] == TRUE)&&(bCompleteGapHead[NOZZLE_4] == TRUE))
//		{
//		  break;
//		}
//
//		for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//		{
//			if((g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE) && (bCompleteGapHead[nNozzleNo] == FALSE))
//			{
//				if(g_pDevice_Motion->MoveInc(axisZ[nNozzleNo], -0.01, 10.0, 100.0, 100.0, 100, TRUE) == FALSE)
//				{
//					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z step moving to Nozzle touch position Error"));	
//					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z step moving to Nozzle touch position Error"));
//
//					CDlg_MessageBox Dlg_MessageBox;
//					Dlg_MessageBox.strMessage = _T("Head Z step moving to Nozzle touch position Error");
//					Dlg_MessageBox.DoModal();
//
//					return;	
//				}
//
//				pFrame->XSleep(20); //20
//				if(g_pDevice_Dio->Dio_InBitRead( IOin[nNozzleNo]) == TRUE)
//				{
//					bCompleteGapHead[nNozzleNo] = TRUE;
////					break;
//				}
//			}
//		}
//	}
//
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;
//
//	CString str = _T("");
//	double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];
//
//	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//	{
//		if((g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE) && (bCompleteGapHead[nNozzleNo] == TRUE))
//		{
//			m_CurrentPos_Z[nNozzleNo] = g_pDevice_Motion->GetCommandPos(axisZ[nNozzleNo]);
//
//			pointTemp_Z[nNozzleNo] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[nNozzleNo].NZL_TOUCH_POS;
//
//			str.Format(" Head%d Teaching data is changed: Z_NZL_TOUCH_POS  %.3f -> %.3f ", nNozzleNo+1, pointTemp_Z[nNozzleNo], m_CurrentPos_Z[nNozzleNo]);
//			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, str);
//
//			pDoc->m_TesterTeach.Head_Z_Teach[nNozzleNo].NZL_TOUCH_POS = m_CurrentPos_Z[nNozzleNo];
//		}
//	}
//
//	//////////////////////////////////////////////////////////////////////////
//	// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
//	// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
//	// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
//	if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
//	{
//		CString str;
//		str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);
//
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = str;
//		Dlg_MessageBox.DoModal();
//		return;
//	}
//	//////////////////////////////////////////////////////////////////////////
//
//	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE) == FALSE)
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
//		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move Up Error"));	
//
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Head Z Move Up Error");
//		Dlg_MessageBox.DoModal();
//
//		return;	
//	}
//	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//	{
//		if((g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE) && (bCompleteGapHead[nNozzleNo] == TRUE))
//		{
//			//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
//			g_prcMain.bCalibrationComplete[nNozzleNo][1] = TRUE;
//
//			//하위 교정 동작은 초기화 시키자//
//			g_prcMain.bCalibrationComplete[nNozzleNo][2] = FALSE;
//			g_prcMain.bCalibrationComplete[nNozzleNo][3] = FALSE;
//		}
//	}
//
//	g_prcMain.m_bEQ_Running = FALSE;
//}

//void CDlg_HandlerHandlerDispSetting::OnTcnSelchangeTabHeadDispnSetting(NMHDR *pNMHDR, LRESULT *pResult)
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
//			ResetDisplayData(m_iHeadNo);
//			m_dlgJog.m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
//		}
//		break;
//	case 1: //HEAD_B:
//		{
//			m_TabHead.SetImageList(&ImgList3);
//			m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
//			ResetDisplayData(m_iHeadNo);
//			m_dlgJog.m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
//		}
//		break;
//
//	default:
//		{
//			m_TabHead.SetImageList(&ImgList2);
//			m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
//			ResetDisplayData(m_iHeadNo);
//
//			m_dlgJog.m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
//		}
//		break;
//	}
//	*pResult = 0;
//}

BOOL CDlg_HandlerHandlerDispSetting::ResetDisplayData(int iHeadNo)
{
	/*
	CString str = _T("");

	SetDlgItemText(IDC_ELBL_GAP_POINT, _T("1"));
	SetDlgItemText(IDC_ELBL_GAP_AUTO_CYCLE, _T("1"));

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		m_ctrlElblView_LaserResult[i].SetWindowText("-99.999");
		m_ctrlElblView_LaserResult[i].SetBackColor(WHITE);
	}

	//Laser Interlock Range Display//
	str.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin);
	m_ctrlElblView_LaserRangeMin.SetWindowText(str);

	str.Format("%.3f", g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax);
	m_ctrlElblView_LaserRangeMax.SetWindowText(str);
	*/

	return TRUE;
}

void CDlg_HandlerHandlerDispSetting::OnTimer(UINT_PTR nIDEvent)
{
	switch(nIDEvent) 
	{	
	case TIMER_SENSOR_DISPLAY:
		{
			Timer_Sensor_Display();
		}			
		break;

	//case TIMER_AREA_SENSOR_CAL:
	//	{
	//		if(Timer_Area_Check() == TRUE)
	//		{
	//			//Alarm 메시지 자동 Close
	//		}
	//	}	
	case TIMER_CAL_STEP_DISPLAY:
		{
			Timer_Cal_Step_Display();
		}			
		break;

	case TIMER_BTN_CONTROL:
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

			CString strTemp;
			int iNozzleNo = 0;

			if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE)				{	iNozzleNo = NOZZLE_1;	}
			else if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE)			{	iNozzleNo = NOZZLE_2;	}
			else if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)			{	iNozzleNo = NOZZLE_3;	}
			else if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)			{	iNozzleNo = NOZZLE_4;	}

			strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iNozzleNo].DropCondition.dTargetWeight);
			((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_TARGET_DROP))->SetWindowText(strTemp);
		}			
		break;
	case TIMER_TIME_CHECK:
		{
			CString strTemp = _T("");
			if(m_bTimeStart[0])
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_SUCTION_TIME))->GetBackColor() != YELLOW)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_SUCTION_TIME))->SetBackColor(YELLOW);	}
				else
				{
					m_dCurrentTime = ( 0.001 * (GetTickCount() - m_dwStartTime) );
					strTemp.Format(_T("%.2f"), m_dCurrentTime);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_SUCTION_TIME))->SetWindowText(strTemp);
				}			
			}

			if(m_bTimeStart[1])
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_DISPENSING_TIME))->GetBackColor() != YELLOW)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_DISPENSING_TIME))->SetBackColor(YELLOW);	}
				else
				{
					m_dCurrentTime = ( 0.001 * (GetTickCount() - m_dwStartTime) );
					strTemp.Format(_T("%.2f"), m_dCurrentTime);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_DISPENSING_TIME))->SetWindowText(strTemp);
				}
			}

			if(m_bTimeStart[2])
			{
				if(((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_TIME))->GetBackColor() != YELLOW)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_TIME))->SetBackColor(YELLOW);	}
				else
				{
					m_dCurrentTime = ( 0.001 * (GetTickCount() - m_dwStartTime) );
					strTemp.Format(_T("%.2f"), m_dCurrentTime);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_TIME))->SetWindowText(strTemp);
				}
			}
		}
		break;
	case TIMER_AUTO_SEQUEANCE_1:
		{
			if(((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE6))->GetBackColorInterior() != YELLOW)
			{	((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE6))->SetBackColorInterior(YELLOW);	}
			else
			{	((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE6))->SetBackColorInterior(WHITE);	}

			if(((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->GetBackColor() != YELLOW)
			{	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetBackColor(YELLOW);	}
			else
			{	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetBackColor(WHITE);	}

			CString strTemp = _T("");
			((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->GetWindowText(strTemp);
			if(strTemp == _T("ing") || strTemp == _T("ing.") || strTemp == _T("ing..") || strTemp == _T("ing...") || strTemp == _T("ing...."))
			{	strTemp += _T(".");		}
			else
			{	strTemp = _T("ing");	}

			((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetWindowText(strTemp);
		}
		break;
	case TIMER_AUTO_SEQUEANCE_2:
		{
			if(((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE7))->GetBackColorInterior() != YELLOW)
			{	((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE7))->SetBackColorInterior(YELLOW);	}
			else
			{	((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE7))->SetBackColorInterior(WHITE);	}

			if(((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_STATUS))->GetBackColor() != YELLOW)
			{	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_STATUS))->SetBackColor(YELLOW);	}
			else
			{	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_STATUS))->SetBackColor(WHITE);	}

			CString strTemp = _T("");
			((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_STATUS))->GetWindowText(strTemp);
			if(strTemp == _T("ing") || strTemp == _T("ing.") || strTemp == _T("ing..") || strTemp == _T("ing...") || strTemp == _T("ing...."))
			{	strTemp += _T(".");		}
			else
			{	strTemp = _T("ing");	}

			((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_STATUS))->SetWindowText(strTemp);
		}
		break;

	default:

		break;
	}
	CDialog::OnTimer(nIDEvent);
}

BOOL CDlg_HandlerHandlerDispSetting::Timer_Area_Check()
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
	}
	return TRUE;
}


void CDlg_HandlerHandlerDispSetting::Timer_Sensor_Display()
{
	BOOL bOn[NOZZLE_MAX], bLEDMode[NOZZLE_MAX];

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		bOn[i] = g_pDevice_Dio->Dio_InBitRead( IN_NOZZLE_TOUCH_1 + i);
		bLEDMode[i] = (m_LedSigInput_Touch[i].GetBackColor() == LIGHTGRAY) ? TRUE : FALSE;

		if( bOn[i] != bLEDMode[i] ) 
		{
			(bOn[i] == TRUE) ? m_LedSigInput_Touch[i].SetBackColor(LIGHTGRAY) : m_LedSigInput_Touch[i].SetBackColor(MIDRED);
		}

		//////////////////////////////////////////////////////////////////////////

		bOn[i] = g_pDeviceFAS_PR->Dio_InBitRead( IN_SPD_P1_ASSEMBLE_CHECK + (i * 9));
		bLEDMode[i] = (m_LedSigInput_PumpAssy[i].GetBackColor() == LIGHTGRAY) ? TRUE : FALSE;

		if( bOn[i] != bLEDMode[i] ) 
		{
			if(bOn[i] == TRUE)
			{
				if(m_LedSigInput_PumpAssy[i].GetBackColor() != LIGHTGREEN)
				{	 m_LedSigInput_PumpAssy[i].SetBackColor(LIGHTGREEN);	}
			}
			else
			{
				if(m_LedSigInput_PumpAssy[i].GetBackColor() != LIGHTGRAY)
				{	 m_LedSigInput_PumpAssy[i].SetBackColor(LIGHTGRAY);	}
			}
		}
	}

	BOOL bSuctionPosCheck = TRUE, bDispPosCheck = TRUE;
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		//선택된 해드 하나라도 정위치에 없으면 FALSE
		if(g_prcMain.m_bUseHeadSelect[i] != TRUE)
		{		continue;		}

		//Suction 위치 체크
		double dPos = 0.0;
		g_pDeviceFAS_PR->GetActualPos(SPD_AXIS_P1 + i, &dPos);
		if(		(g_pDevice_Part->Check_SPD_G_Position(i, G_CLOSE_POS, FALSE) != TRUE)
			||	(fabs(dPos - g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[i].SPD_P_Teach.dSuctionPosition) > 50) )
		{
			bSuctionPosCheck = FALSE;
		}

		//위치 체크
		if(		(g_pDevice_Part->Check_SPD_G_Position(i, G_OPEN_POS, FALSE) != TRUE)
			||	(fabs(dPos - g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[i].SPD_P_Teach.dDropBasePosition) > 50) )
		{
			bDispPosCheck = FALSE;
		}
	}

	if(bSuctionPosCheck)
	{
		if(((CBtnEnh*)GetDlgItem(IDC_ELBL_CAL_PUMP_SUCTION_POS_CHECK))->GetBackColor() != LIGHTGREEN)
		{	((CBtnEnh*)GetDlgItem(IDC_ELBL_CAL_PUMP_SUCTION_POS_CHECK))->SetBackColor(LIGHTGREEN);		}
	}
	else
	{
		if(((CBtnEnh*)GetDlgItem(IDC_ELBL_CAL_PUMP_SUCTION_POS_CHECK))->GetBackColor() != LIGHTGRAY)
		{	((CBtnEnh*)GetDlgItem(IDC_ELBL_CAL_PUMP_SUCTION_POS_CHECK))->SetBackColor(LIGHTGRAY);		}
	}

	if(bDispPosCheck)
	{
		if(((CBtnEnh*)GetDlgItem(IDC_ELBL_CAL_PUMP_DISPENSING_POS_CHECK))->GetBackColor() != LIGHTGREEN)
		{	((CBtnEnh*)GetDlgItem(IDC_ELBL_CAL_PUMP_DISPENSING_POS_CHECK))->SetBackColor(LIGHTGREEN);		}
	}
	else
	{
		if(((CBtnEnh*)GetDlgItem(IDC_ELBL_CAL_PUMP_DISPENSING_POS_CHECK))->GetBackColor() != LIGHTGRAY)
		{	((CBtnEnh*)GetDlgItem(IDC_ELBL_CAL_PUMP_DISPENSING_POS_CHECK))->SetBackColor(LIGHTGRAY);		}
	}
}

void CDlg_HandlerHandlerDispSetting::Timer_Cal_Step_Display()
{
	BOOL bCalibStep1[NOZZLE_MAX], bCalibStep2[NOZZLE_MAX], bCalibStep3[NOZZLE_MAX], bCalibStep4[NOZZLE_MAX], bCalibStep5[NOZZLE_MAX];

	int i = 0;

	//선택된 Head update
	UpdateHeadSelectData();

	if( (g_prcMain.m_bUseHeadSelect[0] == FALSE) && (g_prcMain.m_bUseHeadSelect[1] == FALSE)
		&& (g_prcMain.m_bUseHeadSelect[2] == FALSE) && (g_prcMain.m_bUseHeadSelect[3] == FALSE) )
	{
		for(i = 0; i < NOZZLE_MAX; i++)
		{
			bCalibStep1[i] = FALSE;
			bCalibStep2[i] = FALSE;
			bCalibStep3[i] = FALSE;
			bCalibStep4[i] = FALSE;
			bCalibStep5[i] = FALSE;
		}
	}
	else
	{
		for(i = 0; i < NOZZLE_MAX; i++)
		{
			bCalibStep1[i] = TRUE;
			bCalibStep2[i] = TRUE;
			bCalibStep3[i] = TRUE;
			bCalibStep4[i] = TRUE;
			bCalibStep5[i] = TRUE;
		}

		for(i = 0; i < NOZZLE_MAX; i++)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				if(g_prcMain.bCalibrationComplete[i][0] == TRUE)
				{
					bCalibStep1[i] =  TRUE;
				}
				else
				{
					bCalibStep1[i] =  FALSE;
				}

				if(g_prcMain.bCalibrationComplete[i][1] == TRUE)
				{
					bCalibStep2[i] =  TRUE;
				}
				else
				{
					bCalibStep2[i] =  FALSE;
				}

				if(g_prcMain.bCalibrationComplete[i][2] == TRUE)
				{
					bCalibStep3[i] =  TRUE;
				}
				else
				{
					bCalibStep3[i] =  FALSE;
				}

				if(g_prcMain.bCalibrationComplete[i][3] == TRUE)
				{
					bCalibStep4[i] =  TRUE;
				}
				else
				{
					bCalibStep4[i] =  FALSE;
				}

				if(g_prcMain.bCalibrationComplete[i][4] == TRUE)
				{
					bCalibStep5[i] =  TRUE;
				}
				else
				{
					bCalibStep5[i] =  FALSE;
				}
			}
		}
	}

	if((bCalibStep1[NOZZLE_1] == TRUE) && (bCalibStep1[NOZZLE_2] == TRUE) && (bCalibStep1[NOZZLE_3] == TRUE) && (bCalibStep1[NOZZLE_4] == TRUE))
	{
		m_LedSigInput_Cal_Step1.SetBackColor(LIGHTGREEN);
	}
	else
	{
		m_LedSigInput_Cal_Step1.SetBackColor(LIGHTGRAY);
	}

	if((bCalibStep2[NOZZLE_1] == TRUE) && (bCalibStep2[NOZZLE_2] == TRUE) && (bCalibStep2[NOZZLE_3] == TRUE) && (bCalibStep2[NOZZLE_4] == TRUE))
	{
		m_LedSigInput_Cal_Step2.SetBackColor(LIGHTGREEN);
	}
	else
	{
		m_LedSigInput_Cal_Step2.SetBackColor(LIGHTGRAY);
	}

	if((bCalibStep3[NOZZLE_1] == TRUE) && (bCalibStep3[NOZZLE_2] == TRUE) && (bCalibStep3[NOZZLE_3] == TRUE) && (bCalibStep3[NOZZLE_4] == TRUE))
	{
		m_LedSigInput_Cal_Step3.SetBackColor(LIGHTGREEN);
	}
	else
	{
		m_LedSigInput_Cal_Step3.SetBackColor(LIGHTGRAY);
	}

	if((bCalibStep4[NOZZLE_1] == TRUE) && (bCalibStep4[NOZZLE_2] == TRUE) && (bCalibStep4[NOZZLE_3] == TRUE) && (bCalibStep4[NOZZLE_4] == TRUE))
	{
		m_LedSigInput_Cal_Step4.SetBackColor(LIGHTGREEN);
	}
	else
	{
		m_LedSigInput_Cal_Step4.SetBackColor(LIGHTGRAY);
	}

	if((bCalibStep5[NOZZLE_1] == TRUE) && (bCalibStep5[NOZZLE_2] == TRUE) && (bCalibStep5[NOZZLE_3] == TRUE) && (bCalibStep5[NOZZLE_4] == TRUE))
	{
		m_LedSigInput_Cal_Step5.SetBackColor(LIGHTGREEN);
	}
	else
	{
		m_LedSigInput_Cal_Step5.SetBackColor(LIGHTGRAY);
	}
}

void CDlg_HandlerHandlerDispSetting::OnLButtonDown(UINT nFlags, CPoint point)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	// 	CRect rect;
	// 	m_AlignOverlay.GetWindowRect(&rect);
	// 	ScreenToClient(&rect);
	// 
	// 	dResaultOfLaserPointPosi[0] = m_AlignOverlay.m_InputData.FOV_WIDTH;
	// 	dResaultOfLaserPointPosi[1] = m_AlignOverlay.m_InputData.FOV_HEIGHT;
	// 
	// 	// Align 영역일 경우 //////////////////////////////////////////////////////////////////////////////////
	// 	if( (rect.left <= point.x) && (rect.top <= point.y) && (point.x <= rect.right) && (point.y <= rect.bottom) ) 
	// 	{
	// 		// point 를 FOV 좌표로 변환 
	// 		double FOV_X, FOV_Y;
	// 		FOV_X = (double)(point.x - (rect.left))	* m_AlignOverlay.m_InputData.FOV_WIDTH / (double)(rect.Width());
	// 		FOV_Y = (double)(rect.Height() - (point.y - (rect.top))) * m_AlignOverlay.m_InputData.FOV_HEIGHT / (double)(rect.Height());
	// 
	// 		dResaultOfLaserPointPosi[0] = FOV_X;
	// 		dResaultOfLaserPointPosi[1] = FOV_Y;
	// 
	// 		CString str;
	// 		str.Format("X : %.1f, Y : %.1f", FOV_X, FOV_Y);
	// 		AfxMessageBox(str);
	// 	}
	// 	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	CDialog::OnLButtonDown(nFlags, point);
}

void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnAlignCalCameraAlign()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Finding first vision align mark is Error"));


	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();	

	//CString strTemp;
	//strTemp.Format("[Align Result First]X : %.3f mm Y : %.3f mm Angle : %.1f deg Match Score : %.1f %%",
	//	g_pDevice_UserData->m_AlignResult[m_iHeadNo].dX, g_pDevice_UserData->m_AlignResult[m_iHeadNo].dY, g_pDevice_UserData->m_AlignResult[m_iHeadNo].dTheta, g_pDevice_UserData->m_AlignResult[m_iHeadNo].dMatchScore);
	//g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, strTemp);
	//((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);
}

void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnAlignCalMoveXyCameraCenter()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Moving to camera center is started by User"));

	//if(AfxMessageBox(_T("Do you want to Move to camera center ?"), MB_OKCANCEL) == IDCANCEL)
	//{
	//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
	//	return;
	//}

	CDlg_MessageBox Dlg_MessageBox;
	Dlg_MessageBox.strMessage = _T("Do you want to Move to camera center ?");
	Dlg_MessageBox.DoModal();


	if(Dlg_MessageBox.bMessageOK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}


	double dDist[2];	double dVel[2];
	double dAcc[2];	double dDec[2]; double dJerk[2];

	dDist[0] = 0.0;
	dDist[1] = 0.0;

	dVel[0] = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_START;
	dVel[1] = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_START;

	dAcc[0] = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_ACCEL;
	dAcc[1] = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_ACCEL;
	dDec[0] = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_DECEL;
	dDec[1] = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_DECEL;

	dJerk[0] = 70.0f;
	dJerk[1] = 70.0f;

	if (g_pDevice_Motion->MoveIncMulti(2, axisXY[m_iHeadNo], dDist, dVel, dAcc, dDec, dJerk, TRUE))
	{
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY moving is done"));
		return;	
	}
	else
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Moving is Error"));	
		return;	
	}
}

void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyAlignCalMoveXyOffset()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Offset moving is started by User"));

	//if(AfxMessageBox(_T("Do you want to Move to Offset ?"), MB_OKCANCEL) == IDCANCEL)
	//{
	//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
	//	return;
	//}

	CDlg_MessageBox Dlg_MessageBox;
	Dlg_MessageBox.strMessage = _T("Do you want to Move to Offset ?");
	Dlg_MessageBox.DoModal();


	if(Dlg_MessageBox.bMessageOK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	// Align camera live on
//	CMTAlign_CameraLive(m_iHeadNo, TRUE);

	double dDist[2];	double dVel[2];
	double dAcc[2];	double dDec[2]; double dJerk[2];

	CString str;
	GetDlgItemText(IDC_EDIT_ALIGN_CAL_MOVE_DIST_X, str);
	dDist[0] = -atof(str);
	GetDlgItemText(IDC_EDIT_ALIGN_CAL_MOVE_DIST_Y, str);
	dDist[1] = -atof(str);

	dVel[0] = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_START;
	dVel[1] = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_START;

	dAcc[0] = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_ACCEL;
	dAcc[1] = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_ACCEL;
	dDec[0] = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[m_iHeadNo].SPEED_DECEL;
	dDec[1] = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[m_iHeadNo].SPEED_DECEL;

	dJerk[0] = 70.0f;
	dJerk[1] = 70.0f;

	if (g_pDevice_Motion->MoveIncMulti(2, axisXY[m_iHeadNo], dDist, dVel, dAcc, dDec, dJerk, TRUE))
	{
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY moving is done"));
		return;	
	}
	else
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Moving is Error"));	
		return;	
	}
}

void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnAlignCalCameraAlignAndScaling()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Finding second vision align mark is started by User"));

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();	


	//CString strTemp;
	//strTemp.Format("[Align Result Second]X : %.3f mm Y : %.3f mm Angle : %.1f deg Match Score : %.1f %%",
	//	g_pDevice_UserData->m_AlignResult[m_iHeadNo].dX, g_pDevice_UserData->m_AlignResult[m_iHeadNo].dY, g_pDevice_UserData->m_AlignResult[m_iHeadNo].dTheta, g_pDevice_UserData->m_AlignResult[m_iHeadNo].dMatchScore);
	//g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, strTemp);
	//((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T(strTemp));

	//// 센터간 거리로 scale 환산.
	//// scale 화면에 표시.

	//double dDist[2], dCamDist[2], dNewFov[2];
	//CString str;
	//GetDlgItemText(IDC_EDIT_ALIGN_CAL_MOVE_DIST_X, str);
	//dDist[0] = atof(str);
	//GetDlgItemText(IDC_EDIT_ALIGN_CAL_MOVE_DIST_Y, str);
	//dDist[1] = atof(str);

	//dCamDist[0] = (g_pDevice_UserData->m_AlignResult[m_iHeadNo].dX_Diff[1] - g_pDevice_UserData->m_AlignResult[m_iHeadNo].dX_Diff[0]);
	//dCamDist[1] = (g_pDevice_UserData->m_AlignResult[m_iHeadNo].dY_Diff[1] - g_pDevice_UserData->m_AlignResult[m_iHeadNo].dY_Diff[0]);

	//dNewFov[0] = (dDist[0] / dCamDist[0]) * g_pDevice_UserData->m_TesterTeach.Device_Setting.ALIGN_FOV_MM_X[m_iHeadNo];
	//dNewFov[1] = (dDist[1] / dCamDist[1]) * g_pDevice_UserData->m_TesterTeach.Device_Setting.ALIGN_FOV_MM_Y[m_iHeadNo];

	//str.Format(_T("%.3f"), dNewFov[0]);
	//SetDlgItemText(IDC_EDIT_ALIGN_CAL_FOV_X, str);//IDC_EDIT_ALIGN_CAL_MOVE_DIST_X

	//str.Format(_T("%.3f"), dNewFov[1]);
	//SetDlgItemText(IDC_EDIT_ALIGN_CAL_FOV_Y, str);//IDC_EDIT_ALIGN_CAL_MOVE_DIST_Y

	//UpdateData(FALSE);

	//strTemp.Format("[Align FOV] X : %.3f mm Y : %.3f mm", dNewFov[0], dNewFov[1]);
	//g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, strTemp);
	//((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T(strTemp));
}

void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyAlignCalMoveXyAuto()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasySaveAlignFov()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Saving scale is started by User"));

	CDlg_MessageBox Dlg_MessageBox;
	Dlg_MessageBox.strMessage = _T("Do you want to save the scale ?");
	Dlg_MessageBox.DoModal();


	if(Dlg_MessageBox.bMessageOK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

//	double dFov[HEAD_MAX];
//	CString str;
//	GetDlgItemText(IDC_EDIT_ALIGN_CAL_FOV_X, str);
//	dFov[0] = atof(str);
//	GetDlgItemText(IDC_EDIT_ALIGN_CAL_FOV_Y, str);
//	dFov[1] = atof(str);
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Setting FOV in Align DLL is started"));
//// 	if(CMTAlign_SetFOVValue(m_iHeadNo, dFov[0], dFov[1]) != 0)
//// 	{
//// 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, BTN_START, _T("MANUAL : Align FOV setting Error"));
//// 		AfxMessageBox(_T("Align FOV setting Error"));
//// 		return;
//// 	}
//
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	CFileFind fileFind;
//	CString strPath = _T("");
//
//	strPath.Format(_T("%s%s"), PATH_FILE_TEACH, _T("\\Device_Setting.ini"));
//
//	if(pDoc->m_INIManager.SetINIPath(strPath) == FALSE)
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, BTN_START, _T("MANUAL : Device_Setting.ini file reading Error"));
//		pDoc->m_INIManager.Release(); // 파일 닫기
////		AfxMessageBox(_T("Device_Setting.ini file reading Error"));
//
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Device_Setting.ini file reading Error");
//		Dlg_MessageBox.DoModal();
//
//		return;
//	}
//	else
//	{
//		if(30.0<dFov[0] || dFov[0]<1.0 || 30.0<dFov[1] || dFov[1]<1.0)
//		{
////			AfxMessageBox(_T("FOV scale is Error !"));
//
//			CDlg_MessageBox Dlg_MessageBox;
//			Dlg_MessageBox.strMessage = _T("FOV scale is Error !");
//			Dlg_MessageBox.DoModal();
//
//			return;
//		}
//
//		pDoc->m_TesterTeach.Device_Setting.ALIGN_FOV_MM_X[m_iHeadNo] = dFov[0];
//		pDoc->m_TesterTeach.Device_Setting.ALIGN_FOV_MM_Y[m_iHeadNo] = dFov[1];
//
//		CString strSection = _T("");
//
//		strSection.Format(_T("Head_%d"), m_iHeadNo);
//
//		pDoc->m_INIManager.SetValue(strSection, _T("ALIGN_FOV_MM_X"			), pDoc->m_TesterTeach.Device_Setting.ALIGN_FOV_MM_X[m_iHeadNo]			);
//		pDoc->m_INIManager.SetValue(strSection, _T("ALIGN_FOV_MM_Y"			), pDoc->m_TesterTeach.Device_Setting.ALIGN_FOV_MM_Y[m_iHeadNo]			);
//
//		pDoc->m_TesterTeach.Device_Setting = g_pDevice_UserData->m_TesterTeach.Device_Setting;
//	}
//	pDoc->m_INIManager.Release(); //파일 닫기
//
//	g_pDevice_UserData->m_TesterTeach.Device_Setting = pDoc->m_TesterTeach.Device_Setting;
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Saving FOV is done"));
//	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("MANUAL : Saving FOV is done"));
//
//	//FOV저장후 다시 읽어오기..... Device_Setting.ini [9/28/2016 TOP_CM]
//	EnterCriticalSection(critical_Changing_teach_data);
//	if ( !pDoc->ReadTeachDataAll() )
//	{
//		LeaveCriticalSection(critical_Changing_teach_data);
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Teach Data Read Error"));
////		AfxMessageBox("Teach Data Read Error");	 
//
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Teach Data Read Error");
//		Dlg_MessageBox.DoModal();
//
//		return;	
//	} 
//	LeaveCriticalSection(critical_Changing_teach_data);
}

CPoint CDlg_HandlerHandlerDispSetting::GetIntersection2Point(CPoint XY1, CPoint XY2)
{
	CPoint pResult(0,0);

	pResult.x = (XY1.x + XY2.x)/2;
	pResult.y = (XY1.y + XY2.y)/2;

	return pResult;
}

CPoint CDlg_HandlerHandlerDispSetting::GetIntersection3Point(CPoint XY1, CPoint XY2, CPoint XY3)
{

	int nCenterMethod = 0;
	CPoint pResult(0,0);

	switch(nCenterMethod)
	{
	case 0: //삼각형 무게 중심 G 일 경우.....
		pResult.x = (XY1.x + XY2.x + XY3.x)/3;
		pResult.y = (XY1.y + XY2.y + XY3.y)/3;
		break;
	case 1:
		break;
	case 2:
		break;
	}

	return pResult;
}

CPoint CDlg_HandlerHandlerDispSetting::GetIntersection4Point(CPoint XY1, CPoint XY2, CPoint XY3, CPoint XY4)
{
	double dIncrease1=0.0, dConstant1=0.0, dSameValue1=0.0;
	double dIncrease2=0.0, dConstant2=0.0, dSameValue2=0.0;

	//직선1...
	if (XY1.x == XY3.x) //Y축과 평행한 경우...
	{
		dSameValue1 = XY1.x;
	} 
	else //X축과 평행한 경우와 아닌 경우 포함...
	{
		dIncrease1 = (float)(XY3.y - XY1.y)/(XY3.x-XY1.x);	// 기울기 구하기
		dConstant1 = XY1.y - dIncrease1 * XY1.x;			// 상수값 구하기
	}
	//직선2...
	if (XY2.x == XY4.x) //Y축과 평행한 경우...
	{
		dSameValue2 = XY2.x;
	} 
	else //X축과 평행한 경우와 아닌 경우 포함...
	{
		dIncrease2 = (float)(XY4.y - XY2.y)/(XY4.x-XY2.x);	// 기울기 구하기
		dConstant2 = XY2.y - dIncrease2 * XY2.x;			// 상수값 구하기
	}

	//교점..
	CPoint pResult;
	if ((XY1.x == XY3.x) && (XY2.x == XY4.x)) 
	{
		return CPoint(0,0); //평행할 경우 교점 없음
	}

	if (XY1.x == XY3.x)
	{
		pResult = CPoint(dSameValue1, dIncrease2*dSameValue1+dConstant2); //직선1이 Y축에 평행할 경우 교점..
	}
	else if (XY2.x == XY4.x)
	{
		pResult = CPoint(dSameValue2, dIncrease1*dSameValue2+dConstant1); //직선2가 Y축에 평행할 경우 교점..
	}
	else
	{
		pResult.x = - (dConstant2 - dConstant1)/(dIncrease2 - dIncrease1);		// 교점의 좌표 X
		pResult.y = dIncrease1*pResult.x + dConstant1;							// 교점의 좌표 Y
	}
	return pResult;
}

void CDlg_HandlerHandlerDispSetting::UpdateHeadSelectData()
{
// 	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
// 	COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();
// 
// 	//HEAD Select update//
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_1_ENABLE) )->GetCheck() == TRUE )
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_1] = TRUE;
// 	}
// 	else
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_1] = FALSE;
// 	}
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_2_ENABLE) )->GetCheck() == TRUE )
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_2] = TRUE;
// 	}
// 	else
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_2] = FALSE;
// 	}
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_3_ENABLE) )->GetCheck() == TRUE )
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_3] = TRUE;
// 	}
// 	else
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_3] = FALSE;
// 	}
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_4_ENABLE) )->GetCheck() == TRUE )
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_4] = TRUE;
// 	}
// 	else
// 	{
// 		g_prcMain.m_bUseHeadSelect[NOZZLE_4] = FALSE;
// 	}
}
//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyNozzleCenterMove()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Center Move Started by User"));
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head Moving to Nozzle Center position for XY cal. is started"));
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
//	//상위 교정 동작 완료 하지 않았을 경우 Alarm 발생//
//	int nNozzleNo = 0;
//
//	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
//		{
//			if(g_prcMain.bCalibrationComplete[nNozzleNo][2] == FALSE)
//			{
//				CString str;
//				str.Format(_T("Head[%d] Calibration Step error, Please Excute Nozzle Touch '2' Calibration Job"), nNozzleNo+1);
//
//				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//				CDlg_MessageBox Dlg_MessageBox;
//				Dlg_MessageBox.strMessage = str;
//				Dlg_MessageBox.DoModal();
//
//				return;
//			}
//		}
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
//			{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Nozzle Center Position Error"));	return;	}
//		}
//		else
//		{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Nozzle Center Position Error"));	return;	}
//	}
//	else
//	{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	return;	}
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Nozzle Center Position End"));
//
//	g_prcMain.m_bEQ_Running = FALSE;
//}

void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyNozzleCenterSaveXy()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Center X/Y Setting Teaching 적용 Started by User"));

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to save Nozzle Center X/Y position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();


	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	//선택된 Head update
	UpdateHeadSelectData();

	// Recipe에 저장... 
	pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;

	CString str = _T("");
	double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;

	m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisXY[m_iHeadNo][HEAD_X]);
	m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisXY[m_iHeadNo][HEAD_Y]);

	pointTemp_X = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[m_iHeadNo];
	pointTemp_Y = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[m_iHeadNo];

	str.Format(" Head%d Recipe data is changed: X_ALIGN_POS_First  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_X, m_CurrentPos_X);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
	str.Format(" Head%d Recipe data is changed: Y_ALIGN_POS_First  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_Y, m_CurrentPos_Y);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

	pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[m_iHeadNo] = m_CurrentPos_X;
	pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[m_iHeadNo] = m_CurrentPos_Y;

	if(!pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe Data File Save Error"));

		CDlg_MessageBox_Normal Dlg_MessageBox;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Recipe Data File Save Error"), TRUE, FALSE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();
	}

	if(!pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("RecipeData File Read Error"));

		CDlg_MessageBox_Normal Dlg_MessageBox;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Recipe Data File Read Error"), TRUE, FALSE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();
	}

	// 위치 갱신이 안되서 추가... [9/6/2016 Administrator]
	//g_pDevice_UserData->Get_Position_Table_of_Tray();


	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
			g_prcMain.bCalibrationComplete[nNozzleNo][3] = TRUE;
		}
	}
}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserBaseSaveXyz()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Center X/Y Setting Teaching 적용 Started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to save JIG 'Z' Align X/Y/Z position ?");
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
//	// Recipe에 저장... 
//	pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;
//
//	CString str = _T("");
//	double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;
//	double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];
//	int i = 0;
//
//
//	m_CurrentPos_X = g_pDevice_Motion->GetCommandPos(axisXY[m_iHeadNo][HEAD_X]);
//	m_CurrentPos_Y = g_pDevice_Motion->GetCommandPos(axisXY[m_iHeadNo][HEAD_Y]);
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{
//			m_CurrentPos_Z[i] = g_pDevice_Motion->GetCommandPos(axisZ[i]);
//
//			//Laser Touch Zero Z위치와위 상대적 OFFSET으로 변경//
//			m_CurrentPos_Z[i] = m_CurrentPos_Z[i] - g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].LASER_TOUCH_ZERO_POS;
//		}
//	}
//
//	pointTemp_X = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_X[m_iHeadNo];
//	pointTemp_Y = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Y[m_iHeadNo];
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{
//			pointTemp_Z[i] = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Z[i];
//		}
//	}
//
//
//	str.Format(" Head%d Recipe data is changed: X_ALIGN_POS_LASER_BASE  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_X, m_CurrentPos_X);
//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//	str.Format(" Head%d Recipe data is changed: Y_ALIGN_POS_LASER_BASE  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_Y, m_CurrentPos_Y);
//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{
//			str.Format(" Nozzle%d Recipe data is changed: Z_ALIGN_POS_LASER_BASE  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_CurrentPos_Z[i]);
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//		}
//	}
//
//	pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_X[m_iHeadNo] = m_CurrentPos_X;
//	pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Y[m_iHeadNo] = m_CurrentPos_Y;
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{
//			pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Z[i] = m_CurrentPos_Z[i];
//		}
//	}
//
//	if(!pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe Data File Save Error"));
//
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Recipe Data File Save Error");
//		Dlg_MessageBox.DoModal();
//	}
//	if(!pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("RecipeData File Read Error"));
//
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Recipe Data File Read Error");
//		Dlg_MessageBox.DoModal();
//	}
//
//	// 위치 갱신이 안되서 추가... [9/6/2016 Administrator]
////	g_pDevice_UserData->Get_Position_Table_of_Tray();
//
//
//	//for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//	//{
//	//	if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
//	//	{
//	//		//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
//	//		g_prcMain.bCalibrationComplete[nNozzleNo][3] = TRUE;
//
//	//		//하위 교정 동작은 초기화 시키자//
//	//		g_prcMain.bCalibrationComplete[nNozzleNo][4] = FALSE;
//	//		g_prcMain.bCalibrationComplete[nNozzleNo][5] = FALSE;
//	//	}
//	//}
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserAlignMove()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Align Move Started by User"));
//
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Laser Align Position Start"));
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
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	int i = 0;
//
//	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{
//			dGap_Offset[i] = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Z[i];
//		}
//	}
//
//	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
//	{
//		if (g_pDevice_Part->Head_XY_Move_Laser_Jig_Align_Pos(m_iHeadNo, TRUE))
//		{
//			if (! g_pDevice_Part->Head_Z_Move_Laser_Zero_Pos(m_iHeadNo, TRUE, dGap_Offset))
//			{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Laser Align Position Error"));	return;	}
//		}
//		else
//		{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Laser Align Position Error"));	return;	}
//	}
//	else
//	{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	return;	}
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Laser Align Position End"));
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

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserBaseTest()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Test Started by User"));
//
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	int i = 0;
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
//	}
//
//	double dValue = 0.0;
//
//	BOOL bOn[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{
//			//GAP-GO Signal Check
//			bOn[i] = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1 + i);	
//
//			if(bOn[i] == FALSE) //GO Signal 범위 밖이면, 0.25mm 내리거나 올려보자...//TEST 후에...//
//			{
//				g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
//
//				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
//				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
//				return;
//
//
//				CString strTemp;
//				strTemp.Format("Head%d - Laser Result : %.3f", i+1, g_pDevice_UserData->m_LaserJudgementResult[i].result);
//				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);
//			}
//		}
//	}
//
//	//파나소닉 Gap 센서 RS-485통신 //
//	double hlg1_data[NOZZLE_MAX];
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{
//			if(g_pHLG1Comm->Read_MeasData(i+1,&hlg1_data[i]) == FALSE)
//			{
//				g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
//
//				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
//				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
//				return;
//			}
//			else
//			{
//				g_pDevice_UserData->m_LaserJudgementResult[i].result = hlg1_data[i];
//
//				CString strTemp;
//				strTemp.Format("Head%d - Laser Result : %.3f", i+1, g_pDevice_UserData->m_LaserJudgementResult[i].result);
//				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);
//			}
//		}
//	}
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{	
//			if ((g_pDevice_UserData->m_LaserJudgementResult[i].result > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax)
//				|| (g_pDevice_UserData->m_LaserJudgementResult[i].result < g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin))
//			{
//				CString strTemp;
//
//				strTemp.Format("Laser Min/Max Over ( %.3f )", g_pDevice_UserData->m_LaserJudgementResult[i].result);
//				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
//
//				strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);
//
//				m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
//				m_ctrlElblView_LaserResult[i].SetBackColor(RED);
//
//				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Min/Max Over Error"));
//				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Min/Max Over Error"));
//				return;
//			}
//			else
//			{
//				CString strTemp;
//				strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);
//
//				m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
//				m_ctrlElblView_LaserResult[i].SetBackColor(GREEN);
//			}
//		}
//	}
//
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Test End"));
//
//
//    //Laser 측정된 결과값을 offset에 적용한다//
//	// Recipe에 저장... 
//	pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;
//
//	CString str = _T("");
//	double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX], m_UpdatePos_Z[NOZZLE_MAX];
//
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{
//			m_CurrentPos_Z[i] = g_pDevice_UserData->m_LaserJudgementResult[i].result;
//			pointTemp_Z[i] = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Z[i];
//			m_UpdatePos_Z[i] = pointTemp_Z[i] + m_CurrentPos_Z[i];
//
//			str.Format(" Nozzle%d Recipe data is changed: Z_ALIGN_POS_LASER_BASE  %.3f -> %.3f ", i+1, pointTemp_Z[i], m_UpdatePos_Z[i]);
//			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, str);
//
//			pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Z[i] = m_UpdatePos_Z[i];
//		}
//	}
//
//	if(!pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe Data File Save Error"));
//
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Recipe Data File Save Error");
//		Dlg_MessageBox.DoModal();
//	}
//	if(!pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("RecipeData File Read Error"));
//
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("Recipe Data File Read Error");
//		Dlg_MessageBox.DoModal();
//	}
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserAlignAutoCal()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();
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
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("AUTO : Laser Jig Z Align. is started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to start Auto calibration of Laser Jig Z Align ?");
//	Dlg_MessageBox.DoModal();
//
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
//
//	//상위 교정 동작 완료 하지 않았을 경우 Alarm 발생//
//	int nNozzleNo = 0;
//
//	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
//		{
//			if(g_prcMain.bCalibrationComplete[nNozzleNo][1] == FALSE)
//			{
//				CString str;
//				str.Format(_T("Head[%d] Calibration Step error, Please Excute Nozzle Center '1' Calibration Job"), nNozzleNo+1);
//
//				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//				CDlg_MessageBox Dlg_MessageBox;
//				Dlg_MessageBox.strMessage = str;
//				Dlg_MessageBox.DoModal();
//
//				return;
//			}
//		}
//	}
//
//	g_prcMain.m_bEQ_Running = TRUE;
//
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	OnBnClickedBtnHHandlerEasyLaserAlignMove();
//
//	pFrame->XSleep(500);
//
//	OnBnClickedBtnHHandlerEasyLaserBaseTest();
//
//	g_prcMain.m_bEQ_Running = FALSE;
//
//	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
//		{
//			//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
//			g_prcMain.bCalibrationComplete[nNozzleNo][2] = TRUE;
//
//			//하위 교정 동작은 초기화 시키자//
//			g_prcMain.bCalibrationComplete[nNozzleNo][3] = FALSE;
//		}
//	}
//}


//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyTouchUp2()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Dispenser Up Started by User"));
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
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Dispensing Up Position Start"));
//	if (g_pDevice_Part->Head_Z_Move_Dispensing_Pos(m_iHeadNo, TRUE, TRUE, 0) != TRUE)
//	{	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Dispensing Up Position Error"));	return;	}
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyPointNext()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	GapPointMove(RIGHT);
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyPointPrevious()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	GapPointMove(LEFT);
//}

void CDlg_HandlerHandlerDispSetting::GapPointMove(int nDirection)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Manual Laser Poinst Move is started by User"));

	/*
	// Error 상태 체크
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Step is Error"));
		pView->ShortMsgDisplay(_T("Step is Error"));
		return;
	}

	//g_prcMain.m_bEQ_Running = TRUE;


	if (m_bMonitorMoveLock == FALSE)
	{
		m_bMonitorMoveLock = TRUE;

		int nConfirm_Gap_Point = 0;
		nConfirm_Gap_Point = m_nLast_SeqNo;

		CString strTemp = _T("");

		switch (nDirection)
		{
		case LEFT:
			{
				if(nConfirm_Gap_Point > 0)
				{
					nConfirm_Gap_Point = nConfirm_Gap_Point - 1;
				}
				else
				{
					m_bMonitorMoveLock = FALSE;
					return;
				}
			}
			break;
		case RIGHT:
			{
				if(nConfirm_Gap_Point < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nGapCountTotal - 1)
				{
					nConfirm_Gap_Point = nConfirm_Gap_Point + 1;
				}
				else
				{
					m_bMonitorMoveLock = FALSE;
					return;
				}
			}
			break;
		}

		int i = 0;

		for(i = 0; i < NOZZLE_MAX; i++)
		{	
			m_ctrlElblView_LaserResult[i].SetWindowText("0.0");
			m_ctrlElblView_LaserResult[i].SetBackColor(WHITE);
		}

		g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Laser Position Start"));

		double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};

		for(i = 0; i < NOZZLE_MAX; i++)
		{
		  if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		  {
			 //각 Laser 측정 포인트 Z 반영
			 dGap_Offset[i] = g_pDevice_UserData->dGap_Pos_Z[nConfirm_Gap_Point];

			 dGap_Offset[i] += g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i];
		  }
		}

		if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
		{
			if (g_pDevice_Part->Head_XY_Move_Laser_Point_Auto(HEAD_A, 0, 0, nConfirm_Gap_Point, TRUE))
			{
				if (! g_pDevice_Part->Head_Z_Move_Auto_Laser_Zero_Pos(HEAD_A, TRUE, dGap_Offset, 0, nConfirm_Gap_Point))				
				{
					g_prcMain.m_bEQ_Running = FALSE;

					m_bMonitorMoveLock = FALSE;
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Laser Position Error"));	
					return;	
				}
			}
			else
			{	
				g_prcMain.m_bEQ_Running = FALSE;

				m_bMonitorMoveLock = FALSE;
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Laser Position Error"));	
				return;
			}
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			m_bMonitorMoveLock = FALSE;
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
			return;	
		}

		//Laser 측정 Logic//
		pFrame->XSleep((int)(g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay*1000.0));					
		
		//CString strTemp = _T("");
		strTemp.Format("[Teach Param] Laser_Start_Delay %.3f sec 완료", 
			g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay);
		
		g_pDevice_LogCtrl->SaveLog(LOG_TEST, STEP_TEMP, strTemp);
		pView->ShortMsgDisplay(strTemp);

		int iHead = 0;
		for(iHead = 0; iHead < NOZZLE_MAX; iHead++)
		{
			g_pDevice_UserData->m_LaserJudgementResult[iHead].result = -999.999;
			g_pDevice_UserData->m_LaserJudgementResult[iHead].ResultCnt = 0; 
			g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;
		}

		double dValue = 0.0;
		BOOL bOn[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};

		iHead = 0;
		i = 0;

		for(i = 0; i < NOZZLE_MAX; i++)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				//GAP-GO Signal Check
				bOn[i] = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1 + i);	

				if(bOn[i] == FALSE) //GO Signal 범위 밖이면, 0.25mm 내리거나 올려보자...//TEST 후에...//
				{
					m_nLast_SeqNo = nConfirm_Gap_Point;

					CString strTmp = _T("");

					strTmp.Format(_T("%d"), m_nLast_SeqNo+1);
					SetDlgItemText(IDC_ELBL_GAP_POINT, strTmp);

					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
					g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;

					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
					pView->ShortMsgDisplay(_T("Laser Data Error"));
					m_bMonitorMoveLock = FALSE;
					return;
				}
			}
		}

		double hlg1_data[NOZZLE_MAX];

		for(i = 0; i < NOZZLE_MAX; i++)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{
				if(g_pHLG1Comm->Read_MeasData(i+1,&hlg1_data[i]) == FALSE)
				{
					m_nLast_SeqNo = nConfirm_Gap_Point;

					CString strTmp = _T("");

					strTmp.Format(_T("%d"), m_nLast_SeqNo+1);
					SetDlgItemText(IDC_ELBL_GAP_POINT, strTmp);

					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
					g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;

					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
					pView->ShortMsgDisplay(_T("Laser Data Error"));
					m_bMonitorMoveLock = FALSE;
					return;
				}

				g_pDevice_UserData->m_LaserJudgementResult[i].result = hlg1_data[i];

				g_pDevice_UserData->m_LaserJudgementResult[i].dGapResult[nConfirm_Gap_Point]
					= g_pDevice_UserData->m_LaserJudgementResult[i].result;

				strTemp.Format("Laser Result : %.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);
				pView->ShortMsgDisplay(strTemp);
				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
			}
		}

		for(i = 0; i < NOZZLE_MAX; i++)
		{
			if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			{	
				if ((g_pDevice_UserData->m_LaserJudgementResult[i].result > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax)
					|| (g_pDevice_UserData->m_LaserJudgementResult[i].result < g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin))
				{
					strTemp.Format("Laser Min/Max Over ( %.3f )", g_pDevice_UserData->m_LaserJudgementResult[i].result);
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);

					strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);

					m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
					m_ctrlElblView_LaserResult[i].SetBackColor(RED);
				}
				else
				{
					strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);

					m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
					m_ctrlElblView_LaserResult[i].SetBackColor(GREEN);
				}
			}
		}

		m_nLast_SeqNo = nConfirm_Gap_Point;

		CString strTmp = _T("");

		strTmp.Format(_T("%d"), m_nLast_SeqNo+1);
		SetDlgItemText(IDC_ELBL_GAP_POINT, strTmp);

		m_bMonitorMoveLock = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser Measurement Complete."));
	}
	else
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser Point Next Step Moving."));
	}
	*/
	//g_prcMain.m_bEQ_Running = FALSE;
}
//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserMeasure()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Manual Laser Poinst Move is started by User"));
//
//	// Error 상태 체크
//	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Step is Error"));
//		pView->ShortMsgDisplay(_T("Step is Error"));
//		return;
//	}
//
//	CString str;
//	int nConfirm_Gap_Point = 0;
//
//	GetDlgItemText(IDC_ELBL_GAP_POINT, str);
//	nConfirm_Gap_Point = atoi(str);
//
//	nConfirm_Gap_Point = nConfirm_Gap_Point - 1;
//
//	if((nConfirm_Gap_Point < 0) || (nConfirm_Gap_Point >= g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nGapCountTotal))
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser Point Range Over."));	
//		return;
//	}
//
//	CString strTemp = _T("");
//
//	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Laser Position Start"));
//
//	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};
//
//	int i = 0;
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{	
//		m_ctrlElblView_LaserResult[i].SetWindowText("0.0");
//		m_ctrlElblView_LaserResult[i].SetBackColor(WHITE);
//	}
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//	  if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//	  {
//		 //각 Laser 측정 포인트 Z 반영
//		 dGap_Offset[i] = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dGap_Pos_Z[nConfirm_Gap_Point];
//
//		 dGap_Offset[i] += g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i];
//	  }
//	}
//
//	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
//	{
//		if (g_pDevice_Part->Head_XY_Move_Laser_Point_Auto(HEAD_A, 0, 0, nConfirm_Gap_Point, TRUE))
//		{
//			if (! g_pDevice_Part->Head_Z_Move_Auto_Laser_Zero_Pos(HEAD_A, TRUE, dGap_Offset, 0, nConfirm_Gap_Point))				
//			{
//				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Laser Position Error"));	
//				return;	
//			}
//		}
//		else
//		{	
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Laser Position Error"));	
//			return;
//		}
//	}
//	else
//	{	
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
//		return;	
//	}
//
//	//Laser 측정 Logic//
//	pFrame->XSleep((int)(g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay*1000.0));					
//	
//	g_pDevice_LogCtrl->m_strLogAdd.Format("[Teach Param] Laser_Start_Delay %.3f sec 완료", 
//		g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay);
//
//	g_pDevice_LogCtrl->SaveLog(LOG_TEST, STEP_TEMP, _T(g_pDevice_LogCtrl->m_strLogAdd));
//	pView->ShortMsgDisplay(_T(g_pDevice_LogCtrl->m_strLogAdd));
//
//	int iHead = 0;
//	for(iHead = 0; iHead < NOZZLE_MAX; iHead++)
//	{
//		g_pDevice_UserData->m_LaserJudgementResult[iHead].result = -999.999;
//		g_pDevice_UserData->m_LaserJudgementResult[iHead].ResultCnt = 0; 
//		g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;
//	}
//
//	double dValue = 0.0;
//	BOOL bOn[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};
//
//	iHead = 0;
//	i = 0;
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{
//			//GAP-GO Signal Check
//			bOn[i] = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1 + i);	
//
//			if(bOn[i] == FALSE) //GO Signal 범위 밖이면, 0.25mm 내리거나 올려보자...//TEST 후에...//
//			{
//				g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
//				g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;
//
//				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
//				pView->ShortMsgDisplay(_T("Laser Data Error"));
//				return;
//			}
//		}
//	}
//
//	double hlg1_data[NOZZLE_MAX];
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{
//			if(g_pHLG1Comm->Read_MeasData(i+1,&hlg1_data[i]) == FALSE)
//			{
//				g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
//				g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;
//
//				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
//				pView->ShortMsgDisplay(_T("Laser Data Error"));
//				return;
//			}
//
//			g_pDevice_UserData->m_LaserJudgementResult[i].result = hlg1_data[i];
//
//			g_pDevice_UserData->m_LaserJudgementResult[i].dGapResult[nConfirm_Gap_Point]
//				= g_pDevice_UserData->m_LaserJudgementResult[i].result;
//
//			strTemp.Format("Laser Result : %.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);
//			pView->ShortMsgDisplay(strTemp);
//			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
//		}
//	}
//
//	for(i = 0; i < NOZZLE_MAX; i++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//		{	
//			if ((g_pDevice_UserData->m_LaserJudgementResult[i].result > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax)
//				|| (g_pDevice_UserData->m_LaserJudgementResult[i].result < g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin))
//			{
//				strTemp.Format("Laser Min/Max Over ( %.3f )", g_pDevice_UserData->m_LaserJudgementResult[i].result);
//				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
//
//				strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);
//
//				m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
//				m_ctrlElblView_LaserResult[i].SetBackColor(RED);
//			}
//			else
//			{
//				strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);
//
//				m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
//				m_ctrlElblView_LaserResult[i].SetBackColor(GREEN);
//			}
//		}
//	}
//
//	m_nLast_SeqNo = nConfirm_Gap_Point;
//
//
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser Measurement Complete."));
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyNzlCenterMoveZ()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Center Move Started by User"));
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head Moving to Nozzle Center position for XY cal. is started"));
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
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("AUTO : Nozzle Center Align. is started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to start calibration of Nozzle X,Y, Z Align ?");
//	Dlg_MessageBox.DoModal();
//
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
//
//
//	//상위 교정 동작 완료 하지 않았을 경우 Alarm 발생//
//	int nNozzleNo = 0;
//
//	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
//	{
//		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
//		{
//			if(g_prcMain.bCalibrationComplete[nNozzleNo][2] == FALSE)
//			{
//				CString str;
//				str.Format(_T("Head[%d] Calibration Step error, Please Excute Nozzle Touch '2' Calibration Job"), nNozzleNo+1);
//
//				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
//
//				CDlg_MessageBox Dlg_MessageBox;
//				Dlg_MessageBox.strMessage = str;
//				Dlg_MessageBox.DoModal();
//
//				return;
//			}
//		}
//	}
//
//	g_prcMain.m_bEQ_Running = TRUE;
//
//	//선택된 Head update
//	UpdateHeadSelectData();
//
//	//CIPG BONDING, Laser Base 기준으로 하여, 1st Point Z축 위치로 이동하여 셋팅 확인//
//
//	if (! g_pDevice_Part->Head_Z_Move_Align_XY_Pos(m_iHeadNo, FALSE, TRUE))
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Nozzle Center Position Error"));	
//		return;
//	}
//
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Nozzle Center Position End"));
//
//	g_prcMain.m_bEQ_Running = FALSE;
//}

//void CDlg_HandlerHandlerDispSetting::OnBnClickedBtnHHandlerEasyLaserAutoMeasure()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Auto Laser Measurement Started by User"));
//
//	CDlg_MessageBox Dlg_MessageBox;
//	Dlg_MessageBox.strMessage = _T("Do you want to Auto Laser Measurement ?");
//	Dlg_MessageBox.DoModal();
//
//
//	if(Dlg_MessageBox.bMessageOK == FALSE) 
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
//
//	CString strTemp = _T("");
//	CString str = _T("");
//
//	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};
//	int nCycle = 0;
//
//	GetDlgItemText(IDC_ELBL_GAP_AUTO_CYCLE, str);
//	nCycle = atoi(str);
//
//	if(nCycle <= 0)
//	{
//		AfxMessageBox("Cycle Input Range : 1 ~ 5000");
//		return;
//	}
//
//	if(nCycle > LASER_MEASURE_MAX)
//	{
//		AfxMessageBox("Cycle Input Range : 1 ~ 5000");
//		return;
//	}
//
//
//	int i = 0;
//
//	for(int ii = 0; ii < nCycle; ii++)
//	{
//		if( g_pDevice_Dio->Dio_InBitRead(IN_SW_STOP) == TRUE ) 
//		{
//			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Auto Laser Measurement Stop. by Stop Switch."));
//			pView->ShortMsgDisplay(_T("Auto Laser Measurement Stop. by Stop Switch."));
//			return;
//		}
//
//		for(int nPoint = 0; nPoint < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nGapCountTotal; nPoint++)
//		{
//			if( g_pDevice_Dio->Dio_InBitRead(IN_SW_STOP) == TRUE ) 
//			{
//				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Auto Laser Measurement Stop. by Stop Switch."));
//				pView->ShortMsgDisplay(_T("Auto Laser Measurement Stop. by Stop Switch."));
//				return;
//			}
//
//			for(i = 0; i < NOZZLE_MAX; i++)
//			{
//			  if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//			  {
//				 //각 Laser 측정 포인트 Z 반영
//				 dGap_Offset[i] = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dGap_Pos_Z[nPoint];
//
//				 dGap_Offset[i] += g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i];
//			  }
//			}
//
//			if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
//			{
//				if (g_pDevice_Part->Head_XY_Move_Laser_Point_Auto(HEAD_A, 0, 0, nPoint, TRUE))
//				{
//					if (! g_pDevice_Part->Head_Z_Move_Auto_Laser_Zero_Pos(HEAD_A, TRUE, dGap_Offset, 0, nPoint))				
//					{
//						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Laser Position Error"));	
//						return;	
//					}
//				}
//				else
//				{	
//					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Laser Position Error"));	
//					return;
//				}
//			}
//			else
//			{	
//				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
//				return;	
//			}
//
//			if( g_pDevice_Dio->Dio_InBitRead(IN_SW_OP_START) == TRUE ) 
//			{
//				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Auto Laser Measurement Stop. by Stop Switch."));
//				pView->ShortMsgDisplay(_T("Auto Laser Measurement Stop. by Stop Switch."));
//				return;
//			}
//
//			//Laser 측정 Logic//
//			pFrame->XSleep((int)(g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay*1000.0));					
//			
//			g_pDevice_LogCtrl->m_strLogAdd.Format("[Teach Param] Laser_Start_Delay %.3f sec 완료", 
//				g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay);
//
//			g_pDevice_LogCtrl->SaveLog(LOG_TEST, STEP_TEMP, _T(g_pDevice_LogCtrl->m_strLogAdd));
//			pView->ShortMsgDisplay(_T(g_pDevice_LogCtrl->m_strLogAdd));
//
//			int iHead = 0;
//			for(iHead = 0; iHead < NOZZLE_MAX; iHead++)
//			{
//				g_pDevice_UserData->m_LaserJudgementResult[iHead].result = -999.999;
//				g_pDevice_UserData->m_LaserJudgementResult[iHead].ResultCnt = 0; 
//				g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nPoint] = -999.999;
//			}
//
//			double dValue = 0.0;
//			BOOL bOn[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};
//
//			iHead = 0;
//			i = 0;
//
//			for(i = 0; i < NOZZLE_MAX; i++)
//			{
//				if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//				{
//					//GAP-GO Signal Check
//					bOn[i] = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1 + i);	
//
//					if(bOn[i] == FALSE) //GO Signal 범위 밖이면, 0.25mm 내리거나 올려보자...//TEST 후에...//
//					{
//						g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
//						g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nPoint] = -999.999;
//
//						g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
//						pView->ShortMsgDisplay(_T("Laser Data Error"));
//						return;
//					}
//				}
//			}
//
//			double hlg1_data[NOZZLE_MAX];
//
//			for(i = 0; i < NOZZLE_MAX; i++)
//			{
//				if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//				{
//					if(g_pHLG1Comm->Read_MeasData(i+1,&hlg1_data[i]) == FALSE)
//					{
//						g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
//						g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nPoint] = -999.999;
//
//						g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
//						pView->ShortMsgDisplay(_T("Laser Data Error"));
//						return;
//					}
//
//					g_pDevice_UserData->m_LaserJudgementResult[i].result = hlg1_data[i];
//
//					g_pDevice_UserData->m_LaserJudgementResult[i].dGapResult[nPoint]
//						= g_pDevice_UserData->m_LaserJudgementResult[i].result;
//
//					g_pDevice_UserData->m_LaserJudgementResult[i].dLaserMeasurement[ii][nPoint] = g_pDevice_UserData->m_LaserJudgementResult[i].result;
//
//					strTemp.Format("Laser Result : %.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);
//					pView->ShortMsgDisplay(strTemp);
//					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
//				}
//			}
//
//			for(i = 0; i < NOZZLE_MAX; i++)
//			{
//				if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
//				{	
//					if ((g_pDevice_UserData->m_LaserJudgementResult[i].result > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax)
//						|| (g_pDevice_UserData->m_LaserJudgementResult[i].result < g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin))
//					{
//						strTemp.Format("Laser Min/Max Over ( %.3f )", g_pDevice_UserData->m_LaserJudgementResult[i].result);
//						g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
//
//						strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);
//
//						m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
//						m_ctrlElblView_LaserResult[i].SetBackColor(RED);
//					}
//					else
//					{
//						strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);
//
//						m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
//						m_ctrlElblView_LaserResult[i].SetBackColor(GREEN);
//					}
//				}
//			}
//
//			//pDoc->SaveLaserMeasureData(ii);
//
//			//strTemp.Format("Cycle : %d", ii + 1);
//			//pView->ShortMsgDisplay(strTemp);
//
//
//			m_nLast_SeqNo = nPoint;
//
//			if( g_pDevice_Dio->Dio_InBitRead(IN_SW_STOP) == TRUE ) 
//			{
//				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Auto Laser Measurement Stop. by Stop Switch."));
//				pView->ShortMsgDisplay(_T("Auto Laser Measurement Stop. by Stop Switch."));
//				return;
//			}
//
//			Sleep(1000);
//		}
//
//		pDoc->SaveLaserMeasureData(ii);
//
//		strTemp.Format("Cycle : %d", ii + 1);
//		pView->ShortMsgDisplay(strTemp);
//	}
//
//	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser Measurement Complete."));
//	pView->ShortMsgDisplay(_T("Laser Measurement Complete."));
//}


void CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalLaserZero()
{
	/*
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("AUTO : Laser zero cal. is started by User"));

	if(m_bCalibMode == FALSE)
	{
// 		CDlg_MessageBox Dlg_MessageBox;
// 		Dlg_MessageBox.strMessage = _T("Do you want to start Auto calibration of Laser zero ?");
// 		Dlg_MessageBox.DoModal();
// 
// 		if(Dlg_MessageBox.bMessageOK == FALSE) 
// 		{
// 			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
// 			return;
// 		}

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to start Auto calibration of Laser zero ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	m_bCalibMode = FALSE;

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};

	// Moving 시작 ////////////////////////////////////////////////////////////////////////////////////////
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser XYZ moving to Laser zero check position is Start"));
	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Laser_Touch_Pos(m_iHeadNo, TRUE) == FALSE)
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser XYZ moving to Laser zero check position is Error"));	
			pView->ShortMsgDisplay(_T("Laser XYZ moving to Laser zero check position is Error"));	
			g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE);
			return;	
		}

		if (g_pDevice_Part->Head_Z_Move_Laser_Zero_Pos(m_iHeadNo, TRUE, dGap_Offset) == FALSE)
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser Z Move NZL Touch Position Error"));	
			pView->ShortMsgDisplay(_T("Laser Z Move NZL Touch Position Error"));	
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving Up Error"));	
		pView->ShortMsgDisplay(_T("Head Z Moving Up Error"));	
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser XYZ moving to Laser zero check position is End"));

	Sleep(200);
	// 자재 표면 문제로 인한 Laser sensor 오작동으로, 아래 delay 추가
	pFrame->XSleep((int)(g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay*1000.0));


    int nNozzleNo = 0;
	//GAP GO 확인//
	BOOL bOn[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};

	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			//GAP-GO Signal Check
			bOn[nNozzleNo] = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1 + nNozzleNo);	

			if(bOn[nNozzleNo] == FALSE) //GO Signal 범위 밖이면, 0.25mm 내리거나 올려보자...//TEST 후에...//
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result = -999.999;

				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
				return;

				CString strTemp;
				strTemp.Format("Head%d - Laser Result : %.3f", nNozzleNo+1, g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result);
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);
			}
		}
	}

	// Laser 측정 시작 ///////////////////////////////////////////////////////////////////////////////////
	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result = -999.999;
		}
	}

	double dValue = 0.0;

	BOOL bCompleteGapHead[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};

	double hlg1_data[NOZZLE_MAX];

	//파나소닉 GAP//
	for(int i=0; i<20; i++)
	{
		for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
		{
			if((g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE) && (bCompleteGapHead[nNozzleNo] == FALSE))
			{
				if(g_pHLG1Comm->Read_MeasData(nNozzleNo+1,&hlg1_data[nNozzleNo]) == FALSE)
				{
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result = -999.999;
					g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
					pView->ShortMsgDisplay(_T("Laser Data Error"));
					g_pDevice_Part->Head_Z_Move_Up_Pos(nNozzleNo, TRUE);
					return;
				}
				g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result = hlg1_data[nNozzleNo];

				CString strTemp;
				strTemp.Format("Head%d - Laser Result : %.3f", nNozzleNo + 1, g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result);
				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strTemp);
				pView->ShortMsgDisplay(strTemp);

				if((i==0 && fabs(hlg1_data[nNozzleNo]) > 0.5) || (i>0 && fabs(hlg1_data[nNozzleNo]) > 0.1))
				{
					g_prcMain.m_bEQ_Running = FALSE;

					strTemp.Format("Laser zero Set Error (Touch sensor) Head%d - Laser Result : %.3f", nNozzleNo + 1, g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result);
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strTemp);
					pView->ShortMsgDisplay(strTemp);

					strTemp.Format("Laser zero Set Error! Teach Head%d Laser Zero position(<0.5mm).", nNozzleNo + 1);
					CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
					Dlg_MSG_Alarm.Set_MB_Param(strTemp, FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
					Dlg_MSG_Alarm.DoModal();

					return;	
				}

				// 레이져 측정값이 일정 범위 이내이면 교정 완료.
				if(fabs(hlg1_data[nNozzleNo]) <= 0.010)	// 5um -> 10um -> 30um -> 10um
				{
					pDoc->m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

					CString str = _T("");
					double m_CurrentPos_Z, pointTemp_Z;

					m_CurrentPos_Z = g_pDevice_Motion->GetCommandPos(axisZ[nNozzleNo]);

					pointTemp_Z = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[nNozzleNo].LASER_TOUCH_ZERO_POS;

					str.Format("Head%d Teaching data is changed: Z_LASER_TOUCH_ZERO_POS  %.3f -> %.3f ", nNozzleNo+1, pointTemp_Z, m_CurrentPos_Z);
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, str);

					pView->Save_Gap_Result_Log(str);	// 레이져 전용 로그 파일에 추가 기록

					pDoc->m_TesterTeach.Head_Z_Teach[nNozzleNo].LASER_TOUCH_ZERO_POS = m_CurrentPos_Z;

					if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
					{
						g_prcMain.m_bEQ_Running = FALSE;

						CString str;
						str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo);

						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
						g_pDevice_Part->Head_Z_Move_Up_Pos(nNozzleNo, TRUE);

						CDlg_MessageBox Dlg_MessageBox;
						Dlg_MessageBox.strMessage = str;
						Dlg_MessageBox.DoModal();
						return;
					}
					//////////////////////////////////////////////////////////////////////////
					g_pDevice_Part->Single_Head_Z_Move_Up_Pos(nNozzleNo, TRUE);

					strTemp.Format("Head%d - Laser Zero Position Setting End. (retry : %d, Laser Result : %.3f)", nNozzleNo + 1, i, g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result);
					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strTemp);
					pView->ShortMsgDisplay(strTemp);

					pView->Save_Gap_Result_Log(strTemp);	// 레이져 전용 로그 파일에 추가 기록

					bCompleteGapHead[nNozzleNo] = TRUE;

					//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
					g_prcMain.bCalibrationComplete[nNozzleNo][0] = TRUE;

					//하위 교정 동작은 초기화 시키자//
					g_prcMain.bCalibrationComplete[nNozzleNo][1] = FALSE;
					g_prcMain.bCalibrationComplete[nNozzleNo][2] = FALSE;
					g_prcMain.bCalibrationComplete[nNozzleNo][3] = FALSE;
				}

				if(bCompleteGapHead[nNozzleNo] == FALSE)
				{
					double dPos = 0.0;
					dPos = g_pDevice_Motion->GetCommandPos(axisZ[nNozzleNo]) + (hlg1_data[nNozzleNo]);
					if( g_pDevice_Motion->MoveAbs(axisZ[nNozzleNo], dPos, 5.0, 100.0, 100.0, 100, TRUE) == FALSE )
					{ 
						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving Up Error"));
						pView->ShortMsgDisplay(_T("Head Z Moving Up Error"));
						return;
					}

					pFrame->XSleep((int)(g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay*1000.0));					
				}
			}
		}
	}

	pFrame->XSleep(500);

	g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE);

	pFrame->XSleep(50);

	// Laser Zero Cal. Error 시 알람 발생
	CString strTemp = _T("");
	BOOL bLaserZeroCalOK = TRUE;

	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if((g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE) && (bCompleteGapHead[nNozzleNo] == FALSE))
		{
			bLaserZeroCalOK = FALSE;

			strTemp.Format("Laser Zero Cal. Error (Touch sensor) Head%d - Laser Result : %.3f", nNozzleNo + 1, g_pDevice_UserData->m_LaserJudgementResult[nNozzleNo].result);
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strTemp);

			pView->Save_Gap_Result_Log(strTemp);	// 레이져 전용 로그 파일에 추가 기록
		}
	}

	// 에러 시 알람창 팝업
	if(bLaserZeroCalOK == FALSE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Laser Zero Cal. Error (Touch sensor)! Retry Cal. again."), FALSE, FALSE,FALSE,  TRUE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
	}
	else
	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Zero position Setting End"));
		pView->ShortMsgDisplay(_T("Laser Zero position Setting End"));
	}

	g_prcMain.m_bEQ_Running = FALSE;

	return;
	*/
}


void CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNozzleTouch()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("AUTO : Nozzle touch cal. is started by User"));

	if(m_bCalibMode == FALSE)
	{
// 		CDlg_MessageBox Dlg_MessageBox;
// 		Dlg_MessageBox.strMessage = _T("Do you want to start Auto calibration of Nozzle touch ?");
// 		Dlg_MessageBox.DoModal();
// 
// 		if(Dlg_MessageBox.bMessageOK == FALSE) 
// 		{
// 			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
// 			return;
// 		}

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to start Auto calibration of Nozzle touch ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	m_bCalibMode = FALSE;

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	if(		g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE
		&&	g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Head Select Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	//선택된 Head update
	UpdateHeadSelectData();
 
	//선택된 HEAD 에 Pump 장착 여부 매칭 확인
	CString strErrorMsg = _T("");
	BOOL bCheckOK = TRUE;
	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[iHeadNo] == TRUE)
		{
			if(g_pDevice_Part->Check_SPD_PumpDetect(iHeadNo) != TRUE)
			{
				bCheckOK = FALSE;
				strErrorMsg.Format(_T("Head[%d] Eanble/Pump Matching Error"), iHeadNo+1);
				break;
			}
		}
	}

	if(bCheckOK != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(strErrorMsg, FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	//상위 교정 동작 완료 하지 않았을 경우 Alarm 발생//
// 
// 	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
// 	{
// 		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
// 		{
// 			if(g_prcMain.bCalibrationComplete[nNozzleNo][0] == FALSE)
// 			{
// 				CString str;
// 				str.Format(_T("Head[%d] Calibration Step error, Please Excute Laser Touch '0' Calibration Job"), nNozzleNo+1);
// 
// 				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
// 
// 				CDlg_MessageBox Dlg_MessageBox;
// 				Dlg_MessageBox.strMessage = str;
// 				Dlg_MessageBox.DoModal();
// 
// 				return;
// 			}
// 		}
// 	}

	//Touch 센서 오염 방지를 위해 노즐 클리닝 후 작업 진행한다.//
	//CIPG 본딩기//필요 시 기능 추가//
	//g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("MANUAL : Nozzle Cleaning Position Move Start"));
	//((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("MANUAL : Nozzle Cleaning Position Move Start"));
	//

	//if(g_pDevice_Part->Motion_Nozzle_Clean(m_iHeadNo) == FALSE)
	//{
	//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Nozzle Clean Error"));	
	//	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Nozzle Clean Error"));

	//	CDlg_MessageBox Dlg_MessageBox;
	//	Dlg_MessageBox.strMessage = _T("NZL Touch cal. Nozzle Clean Error");
	//	Dlg_MessageBox.DoModal();

	//	return;	
	//}

	//현재 셋팅 기준 GAP Head 별 확인
	double dHeadGapDistance[NOZZLE_MAX] = {0.0, };
	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		dHeadGapDistance[iHeadNo] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[iHeadNo].NOZZLE_CENTER_FIRST_POS - g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[iHeadNo].NZL_TOUCH_POS;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to NZL Touch cal. Position Start"));
	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (!g_pDevice_Part->Head_XY_Move_Nzl_Touch_Pos(m_iHeadNo, TRUE))
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Moving to NZL Touch cal. Position Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head XY Moving to NZL Touch cal. Position Error"));

			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Head XY Moving to NZL Touch cal. Position Error"), TRUE, FALSE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move Up Error"));	

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Z Move Up Error"), TRUE, FALSE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();
		
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to NZL Touch cal. Position End"));



	if(g_pDevice_Part->Head_Z_Move_Nzl_Touch_Pos(m_iHeadNo, TRUE, -1.0) == FALSE) //-5.0
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z moving to Nozzle touch cal. start position Error"));	
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z moving to Nozzle touch cal. start position Error"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Z moving to Nozzle touch cal. start position Error"), TRUE, FALSE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head Z moving to Nozzle touch cal. start position End"));	

	unsigned short IOin[NOZZLE_MAX] = {IN_NOZZLE_TOUCH_1, IN_NOZZLE_TOUCH_2, IN_NOZZLE_TOUCH_3, IN_NOZZLE_TOUCH_4};

	BOOL bCompleteGapHead[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};


	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			bCompleteGapHead[nNozzleNo] = FALSE;
		}
		else
		{
			bCompleteGapHead[nNozzleNo] = TRUE;
		}
	}

	for(int i=0; i<20; i++) //45
	{
		if(i >= 19)
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z step moving to Nozzle touch position Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z step moving to Nozzle touch position Error"));

			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Z step moving to Nozzle touch position Error"), TRUE, FALSE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			return;	
		}

		if((bCompleteGapHead[NOZZLE_1] == TRUE)&&(bCompleteGapHead[NOZZLE_2] == TRUE)&&(bCompleteGapHead[NOZZLE_3] == TRUE)&&(bCompleteGapHead[NOZZLE_4] == TRUE))
		{
		  break;
		}

		for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
		{
			if((g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE) && (bCompleteGapHead[nNozzleNo] == FALSE))
			{
				if(g_pDevice_Motion->MoveInc(axisZ[nNozzleNo], 0.25, 10.0, 100.0, 100.0, 100, TRUE) == FALSE)
				{	
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z step moving to Nozzle touch position Error"));	
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z step moving to Nozzle touch position Error"));

					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Z step moving to Nozzle touch position Error"), TRUE, FALSE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();

					return;	
				}

				pFrame->XSleep(50); //50

				if(g_pDevice_Dio->Dio_InBitRead(IOin[nNozzleNo]) == FALSE)
				{
					bCompleteGapHead[nNozzleNo] = TRUE;
//					break;
				}
			}
		}
	}

	pFrame->XSleep(100);

	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			bCompleteGapHead[nNozzleNo] = FALSE;
		}
		else
		{
			bCompleteGapHead[nNozzleNo] = TRUE;
		}
	}

	// 30회까지 Step Down
	for(int i=0; i<30; i++)
	{
		if(i >= 30)
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z step moving to Nozzle touch position Error"));	
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z step moving to Nozzle touch position Error"));

			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Z step moving to Nozzle touch position Error"), TRUE, FALSE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			return;	
		}

		if((bCompleteGapHead[NOZZLE_1] == TRUE)&&(bCompleteGapHead[NOZZLE_2] == TRUE)&&(bCompleteGapHead[NOZZLE_3] == TRUE)&&(bCompleteGapHead[NOZZLE_4] == TRUE))
		{
		  break;
		}

		for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
		{
			if((g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE) && (bCompleteGapHead[nNozzleNo] == FALSE))
			{
				if(g_pDevice_Motion->MoveInc(axisZ[nNozzleNo], -0.01, 10.0, 100.0, 100.0, 100, TRUE) == FALSE)
				{
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z step moving to Nozzle touch position Error"));	
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z step moving to Nozzle touch position Error"));

					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Z step moving to Nozzle touch position Error"), TRUE, FALSE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();

					return;	
				}

				pFrame->XSleep(20); //20
				if(g_pDevice_Dio->Dio_InBitRead(IOin[nNozzleNo]) == TRUE)
				{
					bCompleteGapHead[nNozzleNo] = TRUE;
//					break;
				}
			}
		}
	}

	//////////////////////////////////////////////////////////////////////////
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	CString str = _T("");
	double m_CurrentPos_Z[NOZZLE_MAX], pointTemp_Z[NOZZLE_MAX];

	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if((g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE) && (bCompleteGapHead[nNozzleNo] == FALSE))
		{
			g_prcMain.m_bEQ_Running = FALSE;

			CString str;
			str.Format(_T("Head[%d] Touch Position Search Fail"), nNozzleNo+1);

			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(str, TRUE, FALSE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			return;
		}

		if((g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE) && (bCompleteGapHead[nNozzleNo] == TRUE))
		{
			pDoc->m_TesterTeach.Head_Z_Teach[nNozzleNo] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[nNozzleNo];

			m_CurrentPos_Z[nNozzleNo] = g_pDevice_Motion->GetActualPos(axisZ[nNozzleNo]);

			pointTemp_Z[nNozzleNo] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[nNozzleNo].NZL_TOUCH_POS;

			//Niddle Depth Spec Check
			if(		(m_CurrentPos_Z[nNozzleNo] - pointTemp_Z[nNozzleNo] < g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].dNiddleSpecMin)
				||	(m_CurrentPos_Z[nNozzleNo] - pointTemp_Z[nNozzleNo] > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].dNiddleSpecMax)	)
			{
				g_prcMain.m_bEQ_Running = FALSE;

				CString str;
				str.Format(_T("Head[%d] Niddle Depth Spec Out [Min:%.3f/Max:%.3f]"), nNozzleNo+1, 
					g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].dNiddleSpecMin, 
					g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].dNiddleSpecMax);

				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(str, TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();

				return;
			}

			str.Format(" Head%d Teaching data is changed: Z_NZL_TOUCH_POS  %.3f -> %.3f ", nNozzleNo+1, pointTemp_Z[nNozzleNo], m_CurrentPos_Z[nNozzleNo]);
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, str);

			pDoc->m_TesterTeach.Head_Z_Teach[nNozzleNo].NZL_TOUCH_POS = m_CurrentPos_Z[nNozzleNo];

			//Touch 위치 변경시 JIG 시작 위치도 변경
			pointTemp_Z[nNozzleNo] = pDoc->m_TesterTeach.Head_Z_Teach[nNozzleNo].NOZZLE_CENTER_FIRST_POS;
			str.Format(" Head%d Teaching data is changed: NOZZLE_CENTER_FIRST_POS  %.3f -> %.3f ", nNozzleNo+1, pointTemp_Z[nNozzleNo], m_CurrentPos_Z[nNozzleNo]+dHeadGapDistance[nNozzleNo]);
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, str);

			pDoc->m_TesterTeach.Head_Z_Teach[nNozzleNo].NOZZLE_CENTER_FIRST_POS = m_CurrentPos_Z[nNozzleNo] + dHeadGapDistance[nNozzleNo];

			//////////////////////////////////////////////////////////////////////////
			// 정상적으로 찾은 것만 세이브
			if( pDoc->SaveTeachData(m_iHeadNo, HEAD_FILE) == false )	
			{
				g_prcMain.m_bEQ_Running = FALSE;

				CString str;
				str.Format(_T("Head[%d] HEAD_FILE.INI file save error"), m_iHeadNo+1);

				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(str, TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();

				return;
			}

			//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
			g_prcMain.bCalibrationComplete[nNozzleNo][0] = TRUE;

			//하위 교정 동작은 초기화 시키자//
			g_prcMain.bCalibrationComplete[nNozzleNo][1] = FALSE;
			g_prcMain.bCalibrationComplete[nNozzleNo][2] = FALSE;
		}
	}

	
	//////////////////////////////////////////////////////////////////////////
	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE) == FALSE)
	{
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move Up Error"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Z Move Up Error"), TRUE, FALSE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		return;	
	}

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalMaintMove()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL :Maint Move Started by User"));
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head Moving to Maint Move is started"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to start Maint Move Position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	//해드 선택 없어도 동작 되게

	g_prcMain.m_bEQ_Running = TRUE;

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XYZ_Move_Ready_Pos(m_iHeadNo, TRUE, TRUE) == TRUE)
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Maint Position End"));
		}
		else
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XYZ Moving to Maint Position is Error"));
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving Up Error"));
	}

	g_prcMain.m_bEQ_Running = FALSE;
}


void CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalMasterJigZzero()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL :Master Jig Z Zero Move Started by User"));
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head Moving to Master Jig Z Zero position for XY cal. is started"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to start Master Jig Z Zero Position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	//상위 교정 동작 완료 하지 않았을 경우 Alarm 발생//
	int nNozzleNo = 0;

	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			if(g_prcMain.bCalibrationComplete[nNozzleNo][0] == FALSE)
			{
				CString str;
				str.Format(_T("Head[%d] Calibration Step error, Please Excute Nozzle Touch '1' Calibration Job"), nNozzleNo+1);

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

				CDlg_MessageBox_Normal Dlg_MessageBox;
				Dlg_MessageBox.Set_MB_Param(str, TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox.DoModal();

				return;
			}
		}
	}

	if(		g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE
		&&	g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Head Select Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	if(g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if(g_pDevice_Part->Head_XY_Move_MasterJigZ_Zero_Pos(m_iHeadNo, TRUE))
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

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Master Jig Z zero Position Error"));
			return;
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY Move Master Jig Z zero Position End"));

	
	//////////////////////////////////////////////////////////////////////////
	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if((g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE))
		{
			//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
			g_prcMain.bCalibrationComplete[nNozzleNo][1] = TRUE;

			//하위 교정 동작은 초기화 시키자//
			g_prcMain.bCalibrationComplete[nNozzleNo][2] = FALSE;
		}
	}

	g_prcMain.m_bEQ_Running = FALSE;

}

void CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalJigZAlign()
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	/*
	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("AUTO : Laser Jig Z Align. is started by User"));

	if(m_bCalibMode == FALSE)
	{
// 		CDlg_MessageBox Dlg_MessageBox;
// 		Dlg_MessageBox.strMessage = _T("Do you want to start Auto calibration of Laser Jig Z Align ?");
// 		Dlg_MessageBox.DoModal();
// 
// 		if(Dlg_MessageBox.bMessageOK == FALSE) 
// 		{
// 			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
// 			return;
// 		}

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to start Auto calibration of Laser Jig Z Align ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	m_bCalibMode = FALSE;

	//상위 교정 동작 완료 하지 않았을 경우 Alarm 발생//
	int nNozzleNo = 0;

	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			if(g_prcMain.bCalibrationComplete[nNozzleNo][1] == FALSE)
			{
				CString str;
				str.Format(_T("Head[%d] Calibration Step error, Please Excute Nozzle Center '1' Calibration Job"), nNozzleNo+1);

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

				CDlg_MessageBox Dlg_MessageBox;
				Dlg_MessageBox.strMessage = str;
				Dlg_MessageBox.DoModal();

				return;
			}
		}
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Align Move Started by User"));

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Laser Align Position Start"));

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
			// 정상인 경우 레이져 '0' 출력 // '0'이 아닌 오차값은 자동 보상해줌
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

	pFrame->XSleep(500);

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Laser Test Started by User"));

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
	}

	double dValue = 0.0;

	BOOL bOn[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			//GAP-GO Signal Check
			bOn[i] = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1 + i);	

			if(bOn[i] == FALSE) //GO Signal 범위 밖이면, 0.25mm 내리거나 올려보자...//TEST 후에...//
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;

				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
				return;


				CString strTemp;
				strTemp.Format("Head%d - Laser Result : %.3f", i+1, g_pDevice_UserData->m_LaserJudgementResult[i].result);
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);
			}
		}
	}

	//파나소닉 Gap 센서 RS-485통신 //
	double hlg1_data[NOZZLE_MAX];

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			if(g_pHLG1Comm->Read_MeasData(i+1,&hlg1_data[i]) == FALSE)
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;

				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Data Error"));
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Data Error"));
				return;
			}
			else
			{
				g_pDevice_UserData->m_LaserJudgementResult[i].result = hlg1_data[i];

				CString strTemp;
				strTemp.Format("Head%d - Laser Result : %.3f", i+1, g_pDevice_UserData->m_LaserJudgementResult[i].result);
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);
			}
		}
	}

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{	
			if ((g_pDevice_UserData->m_LaserJudgementResult[i].result > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax)
				|| (g_pDevice_UserData->m_LaserJudgementResult[i].result < g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin))
			{
				g_prcMain.m_bEQ_Running = FALSE;

				CString strTemp;

				strTemp.Format("Laser Min/Max Over ( %.3f )", g_pDevice_UserData->m_LaserJudgementResult[i].result);
				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);

				strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);

				m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
				m_ctrlElblView_LaserResult[i].SetBackColor(RED);

				g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Min/Max Over Error"));
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Laser Min/Max Over Error"));
				return;
			}
			else
			{
				CString strTemp;
				strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);

				m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
				m_ctrlElblView_LaserResult[i].SetBackColor(GREEN);
			}
		}
	}

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Laser Test End"));


    //Laser 측정된 결과값을 offset에 적용한다//
	// Recipe에 저장... 
	pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;

	CString str = _T("");
	double m_CurrentGap_Z[NOZZLE_MAX], GapTemp_Z[NOZZLE_MAX], m_UpdateGap_Z[NOZZLE_MAX];


	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			m_CurrentGap_Z[i] = g_pDevice_UserData->m_LaserJudgementResult[i].result;
			GapTemp_Z[i] = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i];
			m_UpdateGap_Z[i] = GapTemp_Z[i] + m_CurrentGap_Z[i];

			str.Format(" Nozzle%d Recipe data is changed: dALIGN_LASER_TOUCH_BASE_Z_OFFSET  %.3f -> %.3f ", i+1, GapTemp_Z[i], m_UpdateGap_Z[i]);
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, str);

			pDoc->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i] = m_UpdateGap_Z[i];
		}
	}

	if(!pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe Data File Save Error"));

		g_prcMain.m_bEQ_Running = FALSE;

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = _T("Recipe Data File Save Error");
		Dlg_MessageBox.DoModal();
	}
	if(!pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
	{
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("RecipeData File Read Error"));

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = _T("Recipe Data File Read Error");
		Dlg_MessageBox.DoModal();
	}

	// 레이져 표시값의 육안 확인을 위해, Cal. 적용된 위치로 보냄
	// dALIGN_LASER_TOUCH_BASE_Z_OFFSET 보상된 위치로 보냄 
	// 정상인 경우 레이져 '0' 출력
	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			dGap_Offset[i] = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i];
		}
	}
	if (! g_pDevice_Part->Head_Z_Move_Laser_Zero_Pos(m_iHeadNo, TRUE, dGap_Offset))
	{
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Laser Z Zero Position of Jig Error"));	
		//return;	
	}

	g_prcMain.m_bEQ_Running = FALSE;

	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
			g_prcMain.bCalibrationComplete[nNozzleNo][2] = TRUE;

			//하위 교정 동작은 초기화 시키자//
			g_prcMain.bCalibrationComplete[nNozzleNo][3] = FALSE;
		}
	}
	*/
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalAuto()
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("AUTO : Auto Calibration [Step1~Step2]. is started by User"));

// 	CDlg_MessageBox Dlg_MessageBox;
// 	Dlg_MessageBox.strMessage = _T("Do you want to start Auto calibration of [Step1~Step3] ?");
// 	Dlg_MessageBox.DoModal();
// 
// 	if(Dlg_MessageBox.bMessageOK == FALSE) 
// 	{
// 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
// 		return;
// 	}

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to start Auto calibration ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	m_bCalibMode = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	//교정 flag 초기화//
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{		
			g_prcMain.bCalibrationComplete[i][0] = FALSE;
			g_prcMain.bCalibrationComplete[i][1] = FALSE;
			g_prcMain.bCalibrationComplete[i][2] = FALSE;
			g_prcMain.bCalibrationComplete[i][3] = FALSE;
		}
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//Step1 : Laser Touch Zero
	ClickEbtnViewCalLaserZero();

	pFrame->XSleep(500);

	m_bCalibMode = TRUE;
	//Step2 : Nozzle Touch Zero
	ClickEbtnViewCalNozzleTouch();

	pFrame->XSleep(500);

	//m_bCalibMode = TRUE;
	//Step3 : Jig Z Align
	//ClickEbtnViewCalJigZAlign();

	g_prcMain.m_bEQ_Running = FALSE;
	m_bCalibMode = FALSE;

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Auto Calibration [Step1~Step2] Completed."));
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Auto Calibration [Step1~Step2] Completed."));
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNiddleClean()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Niddle Clean Move Started by User"));
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head Moving to Niddle Clean position is started"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	if(		g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE
		&&	g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Head Select Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to start Niddle Cleaning ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	if(g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if(g_pDevice_Part->Head_XY_Move_Nozzle_Clean_Pos(m_iHeadNo, g_prcMain.m_nNiddleShiftCount, TRUE))
		{
			if(!g_pDevice_Part->Head_Z_Move_Nozzle_Clean_Pos(m_iHeadNo, TRUE))
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Niddle Clean Position Error"));
				return;
			}
		}
		else
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Niddle Clean Position Error"));
			return;	
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
		return;	
	}

	Sleep(300);

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Niddle Cleaning Start"));

	if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE || g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE)
	{
		g_pDevice_Part->NozzleClean_CYL_On(NOZZLE_1, TRUE, FALSE);
	}

	if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE || g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)
	{
		g_pDevice_Part->NozzleClean_CYL_On(NOZZLE_3, TRUE, FALSE);
	}

	g_prcMain.m_nNiddleShiftCount++;


// 	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
// 	{	
// 		if(g_prcMain.m_bUseHeadSelect[iHeadNo] != TRUE)
// 		{		continue;		}
// 
// 		g_pDevice_Part->NozzleClean_CYL_On(iHeadNo, TRUE, TRUE);
// 	}

	Sleep(300);
	
	if(!g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
		return;	
	}

	g_pDevice_Part->NozzleClean_CYL_On(0, FALSE, FALSE);
	g_pDevice_Part->NozzleClean_CYL_On(1, FALSE, FALSE);
	g_pDevice_Part->NozzleClean_CYL_On(2, FALSE, FALSE);
	g_pDevice_Part->NozzleClean_CYL_On(3, FALSE, FALSE);

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Niddle Cleaning End"));

	g_prcMain.m_nNiddleCleanCount = 0;

	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalJIGClamp()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_VIEW_CAL_JIG_CLAMP:
		{
			for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNo] == TRUE)
				{
					g_pDevice_Part->JigClamp_On(iHeadNo, TRUE, FALSE);
				}
			}
		}
		break;
	case IDC_EBTN_VIEW_CAL_JIG_UNCLAMP:
		{
			g_pDevice_Part->JigClamp_On(0, FALSE, FALSE);
			g_pDevice_Part->JigClamp_On(1, FALSE, FALSE);
			g_pDevice_Part->JigClamp_On(2, FALSE, FALSE);
			g_pDevice_Part->JigClamp_On(3, FALSE, FALSE);
		}
		break;
	default:
		break;
	}
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNozzleCenterXy()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Center Move Started by User"));
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head Moving to Nozzle Center position for XY cal. is started"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	if(		g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE
		&&	g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Head Select Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to start Needle X/Y calibration ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	//상위 교정 동작 완료 하지 않았을 경우 Alarm 발생//
	int nNozzleNo = 0;

	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			if(g_prcMain.bCalibrationComplete[nNozzleNo][0] == FALSE)
			{
				CString str;
				str.Format(_T("Head[%d] Calibration Step error, Please Excute Nozzle Touch '1' Calibration Job"), nNozzleNo+1);

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);


				CDlg_MessageBox_Normal Dlg_MessageBox;
				Dlg_MessageBox_Normal.Set_MB_Param(str, TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;
			}
		}
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	if(g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if(!g_pDevice_Part->Head_XY_Move_Niddle_Zero_Pos(m_iHeadNo, TRAY_INPUT_1, 0, TRUE, FALSE))
		{
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Nozzle Center Position Error"));
			return;
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
		return;	
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY Move Nozzle Center Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
	m_bNozzleCenterStep1 = TRUE;
	m_bNozzleCenterStep2 = FALSE;
	m_bNozzleCenterStep3 = FALSE;
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNozzleCenterZ1()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	if(		g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE
		&&	g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Head Select Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to start Needle Z Jig No Insert Position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	//상위 교정 동작 완료 하지 않았을 경우 Alarm 발생//
	int nNozzleNo = 0;

	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			if(g_prcMain.bCalibrationComplete[nNozzleNo][0] == FALSE)
			{
				CString str;
				str.Format(_T("Head[%d] Calibration Step error, Please Excute Nozzle Touch '1' Calibration Job"), nNozzleNo+1);

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

				CDlg_MessageBox_Normal Dlg_MessageBox;
				Dlg_MessageBox_Normal.Set_MB_Param(str, TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();

				return;
			}
		}
	}

	if(m_bNozzleCenterStep1 == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Nozzle Center X/Y Cal.is not Completed."));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Nozzle Center X/Y Cal.is not Completed !"), FALSE, FALSE, FALSE, TRUE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}


	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();


	if(! g_pDevice_Part->Head_Z_Move_Align_XY_Pos(m_iHeadNo, TRUE, TRUE))
	{
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Nozzle Center No Insert Position Error"));	
		return;
	}	

	g_prcMain.m_bEQ_Running = FALSE;
	m_bNozzleCenterStep2 = TRUE;
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNozzleCenterZ2()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, FALSE, TRUE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	if(		g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE
		&&	g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Head Select Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	if(m_bNozzleCenterStep1 == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Nozzle Center X/Y Cal.is not Completed."));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Nozzle Center X/Y Cal.is not Completed !"), FALSE, FALSE, FALSE, TRUE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("AUTO : Nozzle Center Align. is started by User"));

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to start calibration of Nozzle Z Align ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
		return;
	}


	//상위 교정 동작 완료 하지 않았을 경우 Alarm 발생//
	int nNozzleNo = 0;

	for(nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			if(g_prcMain.bCalibrationComplete[nNozzleNo][0] == FALSE)
			{
				CString str;
				str.Format(_T("Head[%d] Calibration Step error, Please Excute Nozzle Touch '1' Calibration Job"), nNozzleNo+1);

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

				CDlg_MessageBox_Normal Dlg_MessageBox;
				Dlg_MessageBox_Normal.Set_MB_Param(str, TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();

				return;
			}
		}
	}

	g_prcMain.m_bEQ_Running = TRUE;

	//선택된 Head update
	UpdateHeadSelectData();

	if(! g_pDevice_Part->Head_Z_Move_Align_XY_Pos(m_iHeadNo, FALSE, TRUE))
	{
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Nozzle Center Insert Position Error"));	
		return;
	}

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head Z Move Nozzle Center Insert Position End"));

	g_prcMain.m_bEQ_Running = FALSE;
	m_bNozzleCenterStep3 = TRUE;
}


void CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNozzleCenterZ_Inc()
{
	if(		g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE
		&&	g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Head Select Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	if(m_bNozzleCenterStep1 == FALSE || (m_bNozzleCenterStep2 == FALSE && m_bNozzleCenterStep3 == FALSE))
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Nozzle Center X/Y Cal.is not Completed."));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Nozzle Center X/Y Cal.is not Completed !"), FALSE, FALSE, FALSE, TRUE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	//////////////////////////////////////////////////////////////////////////

	//Max 2mm
	double dMaxDist = 2.0;
	double dPos = 0.0;

	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[iHeadNo] == TRUE)
		{
			//현재 위치 및 Max 위치 확인
			dPos = g_pDevice_Motion->GetActualPos(axisZ[iHeadNo]);

			if(dPos >  g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[iHeadNo].NOZZLE_CENTER_FIRST_POS - dMaxDist)
			{
				//Z 축 0.1mm Up
				if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE) return;

				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_MOTION_HEAD)) return;
				if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR)) return;
				if (g_pDevice_UserData->m_TesterSystemOption.bTeaching_DoorInterlock == TRUE && g_pDevice_Part->CheckDoorInterlock() == FALSE) return;

				double dVel = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[iHeadNo].SPEED_JOG_START;	
				double acc  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[iHeadNo].SPEED_JOG_ACCEL;
				double dec  = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[iHeadNo].SPEED_JOG_DECEL;

				g_pDevice_Motion->MoveInc(axisZ[iHeadNo], -0.1, dVel, acc, dec, 100, FALSE);
			}
		}
	}
	
	//////////////////////////////////////////////////////////////////////////
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnViewCalNozzleCenterSave()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Center X/Y Setting Teaching 적용 Started by User"));


	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to save Nozzle Center X/Y position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	if((m_bNozzleCenterStep1 == FALSE) || ((m_bNozzleCenterStep2 == FALSE) && (m_bNozzleCenterStep3 == FALSE)))
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Nozzle Center X/Y/Z Cal.is not Completed."));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Nozzle Center X/Y/Z Cal.is not Completed !"), FALSE, FALSE, FALSE, TRUE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	//선택된 Head update
	UpdateHeadSelectData();

	// Recipe에 저장... 
	pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;

	CString str = _T("");
	double m_CurrentPos_X, m_CurrentPos_Y, pointTemp_X, pointTemp_Y;

	m_CurrentPos_X = g_pDevice_Motion->GetActualPos(axisXY[m_iHeadNo][HEAD_X]);
	m_CurrentPos_Y = g_pDevice_Motion->GetActualPos(axisXY[m_iHeadNo][HEAD_Y]);

	pointTemp_X = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[m_iHeadNo];
	pointTemp_Y = pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[m_iHeadNo];

	str.Format(" Head%d Recipe data is changed: X_ALIGN_POS_First  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_X, m_CurrentPos_X);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
	str.Format(" Head%d Recipe data is changed: Y_ALIGN_POS_First  %.3f -> %.3f ", m_iHeadNo+1, pointTemp_Y, m_CurrentPos_Y);
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

	pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[m_iHeadNo] = m_CurrentPos_X;
	pDoc->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[m_iHeadNo] = m_CurrentPos_Y;

	if(!pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe Data File Save Error"));

		CDlg_MessageBox_Normal Dlg_MessageBox;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Recipe Data File Save Error"), TRUE, FALSE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();
	}
	if(!pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("RecipeData File Read Error"));

		CDlg_MessageBox_Normal Dlg_MessageBox;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Recipe Data File Read Error"), TRUE, FALSE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();
	}
	
	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
			g_prcMain.bCalibrationComplete[nNozzleNo][2] = TRUE;
		}
	}

	g_prcMain.m_bEQ_Running = TRUE;
	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE) == FALSE)
	{
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Head Z Move Up Error"));	

		CDlg_MessageBox_Normal Dlg_MessageBox;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Z Move Up Error"), TRUE, FALSE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

	}
	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnViewLaserPrevious()
{
	g_prcMain.m_bEQ_Running = TRUE;
	GapPointMove(LEFT);
	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnViewLaserNext()
{
	g_prcMain.m_bEQ_Running = TRUE;
	GapPointMove(RIGHT);
	g_prcMain.m_bEQ_Running = FALSE;
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnViewLaserMeasurement()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Manual Laser Poinst Move is started by User"));

	/*
	// Error 상태 체크
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Step is Error"));
		pView->ShortMsgDisplay(_T("Step is Error"));
		return;
	}

	CString str;
	int nConfirm_Gap_Point = 0;

	GetDlgItemText(IDC_ELBL_GAP_POINT, str);
	nConfirm_Gap_Point = atoi(str);

	nConfirm_Gap_Point = nConfirm_Gap_Point - 1;

	if((nConfirm_Gap_Point < 0) || (nConfirm_Gap_Point >= g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nGapCountTotal))
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Laser Point Range Over."));	
		return;
	}

	CString strTemp = _T("");

	g_prcMain.m_bEQ_Running = TRUE;

	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Laser Position Start"));

	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};

	int i = 0;

	for(i = 0; i < NOZZLE_MAX; i++)
	{	
		m_ctrlElblView_LaserResult[i].SetWindowText("0.0");
		m_ctrlElblView_LaserResult[i].SetBackColor(WHITE);
	}

	for(i = 0; i < NOZZLE_MAX; i++)
	{
	  if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
	  {
		 //각 Laser 측정 포인트 Z 반영
		 dGap_Offset[i] = g_pDevice_UserData->dGap_Pos_Z[nConfirm_Gap_Point];

		 dGap_Offset[i] += g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i];
	  }
	}

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Laser_Point_Auto(HEAD_A, 0, 0, nConfirm_Gap_Point, TRUE))
		{
			if (! g_pDevice_Part->Head_Z_Move_Auto_Laser_Zero_Pos(HEAD_A, TRUE, dGap_Offset, 0, nConfirm_Gap_Point))				
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Laser Position Error"));	
				return;	
			}
		}
		else
		{	
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Laser Position Error"));	
			return;
		}
	}
	else
	{	
		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
		return;	
	}

	//Laser 측정 Logic//
	pFrame->XSleep((int)(g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay*1000.0));					

	//CString strTemp = _T("");
	strTemp.Format("[Teach Param] Laser_Start_Delay %.3f sec 완료", 
		g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay);
		
	g_pDevice_LogCtrl->SaveLog(LOG_TEST, STEP_TEMP, strTemp);
	pView->ShortMsgDisplay(strTemp);

	int iHead = 0;
	for(iHead = 0; iHead < NOZZLE_MAX; iHead++)
	{
		g_pDevice_UserData->m_LaserJudgementResult[iHead].result = -999.999;
		g_pDevice_UserData->m_LaserJudgementResult[iHead].ResultCnt = 0; 
		g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;
	}

	double dValue = 0.0;
	BOOL bOn[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};

	iHead = 0;
	i = 0;

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			//GAP-GO Signal Check
			bOn[i] = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1 + i);	

			if(bOn[i] == FALSE) //GO Signal 범위 밖이면, 0.25mm 내리거나 올려보자...//TEST 후에...//
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
				g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;

				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
				pView->ShortMsgDisplay(_T("Laser Data Error"));
				return;
			}
		}
	}

	double hlg1_data[NOZZLE_MAX];

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			if(g_pHLG1Comm->Read_MeasData(i+1,&hlg1_data[i]) == FALSE)
			{
				m_nLast_SeqNo = nConfirm_Gap_Point;

				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
				g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nConfirm_Gap_Point] = -999.999;

				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
				pView->ShortMsgDisplay(_T("Laser Data Error"));
				return;
			}

			g_pDevice_UserData->m_LaserJudgementResult[i].result = hlg1_data[i];

			g_pDevice_UserData->m_LaserJudgementResult[i].dGapResult[nConfirm_Gap_Point]
				= g_pDevice_UserData->m_LaserJudgementResult[i].result;

			strTemp.Format("Laser Result : %.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);
			pView->ShortMsgDisplay(strTemp);
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
		}
	}

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{	
			if ((g_pDevice_UserData->m_LaserJudgementResult[i].result > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax)
				|| (g_pDevice_UserData->m_LaserJudgementResult[i].result < g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin))
			{
				strTemp.Format("Laser Min/Max Over ( %.3f )", g_pDevice_UserData->m_LaserJudgementResult[i].result);
				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);

				strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);

				m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
				m_ctrlElblView_LaserResult[i].SetBackColor(RED);
			}
			else
			{
				strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);

				m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
				m_ctrlElblView_LaserResult[i].SetBackColor(GREEN);
			}
		}
	}

	m_nLast_SeqNo = nConfirm_Gap_Point;

	g_prcMain.m_bEQ_Running = FALSE;

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser Measurement Complete."));
	*/
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnViewLaserMeasurementAuto()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Auto Laser Measurement Started by User"));

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to Start Auto Laser Measurement ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Canceled by User"));
		return;
	}
	/*

	CString strTemp = _T("");
	CString str = _T("");

	double dGap_Offset[NOZZLE_MAX] = {0.0, 0.0, 0.0, 0.0};
	int nCycle = 0;

	GetDlgItemText(IDC_ELBL_GAP_AUTO_CYCLE, str);
	nCycle = atoi(str);

	if(nCycle <= 0)
	{
		AfxMessageBox("Cycle Input Range : 1 ~ 5000");
		return;
	}

	if(nCycle > LASER_MEASURE_MAX)
	{
		AfxMessageBox("Cycle Input Range : 1 ~ 5000");
		return;
	}

	strTemp.Format(_T("%d"), 0);
	SetDlgItemText(IDC_EDIT_LASER_CURRENT_STEP, strTemp);

	g_prcMain.m_bEQ_Running = TRUE;

	int i = 0;

	for(int ii = 0; ii < nCycle; ii++)
	{
		if( (g_prcMain.m_bStopBtnClicked == TRUE) || (g_pDevice_Dio->Dio_InBitRead(IN_SW_STOP) == TRUE) )
		{
			g_prcMain.m_bStopBtnClicked = FALSE;
			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Auto Laser Measurement Stop. by Stop Switch."));
			pView->ShortMsgDisplay(_T("Auto Laser Measurement Stop. by Stop Switch."));

			return;
		}

		for(int nPoint = 0; nPoint < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nGapCountTotal; nPoint++)
		{
			if( (g_prcMain.m_bStopBtnClicked == TRUE) || (g_pDevice_Dio->Dio_InBitRead(IN_SW_STOP) == TRUE) )
			{
				g_prcMain.m_bStopBtnClicked = FALSE;
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Auto Laser Measurement Stop. by Stop Switch."));
				pView->ShortMsgDisplay(_T("Auto Laser Measurement Stop. by Stop Switch."));
				return;
			}

			for(i = 0; i < NOZZLE_MAX; i++)
			{
			  if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
			  {
				 //각 Laser 측정 포인트 Z 반영
				 dGap_Offset[i] = g_pDevice_UserData->dGap_Pos_Z[nPoint];

				 dGap_Offset[i] += g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[i];
			  }
			}

			if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
			{
				if (g_pDevice_Part->Head_XY_Move_Laser_Point_Auto(HEAD_A, 0, 0, nPoint, TRUE))
				{
					if (! g_pDevice_Part->Head_Z_Move_Auto_Laser_Zero_Pos(HEAD_A, TRUE, dGap_Offset, 0, nPoint))				
					{
						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Laser Position Error"));	
						return;	
					}
				}
				else
				{	
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Laser Position Error"));	
					return;
				}
			}
			else
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	
				return;	
			}

			if( (g_prcMain.m_bStopBtnClicked == TRUE) || (g_pDevice_Dio->Dio_InBitRead(IN_SW_STOP) == TRUE) )
			{
				g_prcMain.m_bStopBtnClicked = FALSE;
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Auto Laser Measurement Stop. by Stop Switch."));
				pView->ShortMsgDisplay(_T("Auto Laser Measurement Stop. by Stop Switch."));
				return;
			}

			//Laser 측정 Logic//
			pFrame->XSleep((int)(g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay*1000.0));					
			
			CString strTemp = _T("");
			strTemp.Format("[Teach Param] Laser_Start_Delay %.3f sec 완료", 
				g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay);
				
			g_pDevice_LogCtrl->SaveLog(LOG_TEST, STEP_TEMP, strTemp);
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);

			int iHead = 0;
			for(iHead = 0; iHead < NOZZLE_MAX; iHead++)
			{
				g_pDevice_UserData->m_LaserJudgementResult[iHead].result = -999.999;
				g_pDevice_UserData->m_LaserJudgementResult[iHead].ResultCnt = 0; 
				g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nPoint] = -999.999;
			}

			double dValue = 0.0;
			BOOL bOn[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};

			iHead = 0;
			i = 0;

			for(i = 0; i < NOZZLE_MAX; i++)
			{
				if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
				{
					//GAP-GO Signal Check
					bOn[i] = g_pDevice_Dio->Dio_InBitRead( IN_GAP_GO_NOZZLE_1 + i);	

					if(bOn[i] == FALSE) //GO Signal 범위 밖이면, 0.25mm 내리거나 올려보자...//TEST 후에...//
					{
						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
						g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nPoint] = -999.999;

						g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
						pView->ShortMsgDisplay(_T("Laser Data Error"));
						return;
					}
				}
			}

			double hlg1_data[NOZZLE_MAX];

			for(i = 0; i < NOZZLE_MAX; i++)
			{
				if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
				{
					if(g_pHLG1Comm->Read_MeasData(i+1,&hlg1_data[i]) == FALSE)
					{
						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_UserData->m_LaserJudgementResult[i].result = -999.999;
						g_pDevice_UserData->m_LaserJudgementResult[iHead].dGapResult[nPoint] = -999.999;

						g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Laser Data Error"));
						pView->ShortMsgDisplay(_T("Laser Data Error"));
						return;
					}

					g_pDevice_UserData->m_LaserJudgementResult[i].result = hlg1_data[i];

					g_pDevice_UserData->m_LaserJudgementResult[i].dGapResult[nPoint]
						= g_pDevice_UserData->m_LaserJudgementResult[i].result;

					g_pDevice_UserData->m_LaserJudgementResult[i].dLaserMeasurement[ii][nPoint] = g_pDevice_UserData->m_LaserJudgementResult[i].result;

					strTemp.Format("Laser Result : %.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);
					pView->ShortMsgDisplay(strTemp);
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
				}
			}

			for(i = 0; i < NOZZLE_MAX; i++)
			{
				if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
				{	
					if ((g_pDevice_UserData->m_LaserJudgementResult[i].result > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax)
						|| (g_pDevice_UserData->m_LaserJudgementResult[i].result < g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin))
					{
						strTemp.Format("Laser Min/Max Over ( %.3f )", g_pDevice_UserData->m_LaserJudgementResult[i].result);
						g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);

						strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);

						m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
						m_ctrlElblView_LaserResult[i].SetBackColor(RED);
					}
					else
					{
						strTemp.Format("%.3f", g_pDevice_UserData->m_LaserJudgementResult[i].result);

						m_ctrlElblView_LaserResult[i].SetWindowText(strTemp);
						m_ctrlElblView_LaserResult[i].SetBackColor(GREEN);
					}
				}
			}

			//pDoc->SaveLaserMeasureData(ii);

			//strTemp.Format("Cycle : %d", ii + 1);
			//pView->ShortMsgDisplay(strTemp);


			m_nLast_SeqNo = nPoint;

			if( (g_prcMain.m_bStopBtnClicked == TRUE) || (g_pDevice_Dio->Dio_InBitRead(IN_SW_STOP) == TRUE) )
			{
				g_prcMain.m_bStopBtnClicked = FALSE;
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Auto Laser Measurement Stop. by Stop Switch."));
				pView->ShortMsgDisplay(_T("Auto Laser Measurement Stop. by Stop Switch."));
				return;
			}

			Sleep(1000);
		}

		pDoc->SaveLaserMeasureData(ii);

		strTemp.Format("Cycle : %d", ii + 1);
		pView->ShortMsgDisplay(strTemp);

		strTemp.Format(_T("%d"), ii + 1);
		SetDlgItemText(IDC_EDIT_LASER_CURRENT_STEP, strTemp);

	}

	g_prcMain.m_bEQ_Running = FALSE;

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Laser Measurement Complete."));
	pView->ShortMsgDisplay(_T("Laser Measurement Complete."));
	*/
}

void CDlg_HandlerHandlerDispSetting::ButtonActivation(BOOL bActvation)
{
	m_ctrlBTN_LaserZero.SetEnabled(bActvation);
	m_ctrlBTN_TouchZero.SetEnabled(bActvation);
	m_ctrlBTN_Z_Align.SetEnabled(bActvation);

	((CBtnEnh*)GetDlgItem(IDC_EBTN_CAL_AUTO_NIDDLE_CLEAN))->SetEnabled(bActvation);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_CAL_JIG_CLAMP))->SetEnabled(bActvation);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_CAL_JIG_UNCLAMP))->SetEnabled(bActvation);
	m_ctrlBTN_Cal_Auto.SetEnabled(bActvation);
	m_ctrlBTN_Nzl_Center_XY.SetEnabled(bActvation);

	m_ctrlBTN_MasterJigZzero.SetEnabled(bActvation);
	m_ctrlBTN_MaintMove.SetEnabled(bActvation);

	//m_ctrlBTN_Nzl_Center_Z.SetEnabled(bActvation);
	//m_ctrlBTN_Nzl_Center_Save.SetEnabled(bActvation);

	m_ctrlBTN_Laser_Prev.SetEnabled(bActvation);

	m_ctrlBTN_Laser_Next.SetEnabled(bActvation);
	m_ctrlBTN_Laser_Measure.SetEnabled(bActvation);
	m_ctrlBTN_Laser_Measure_Auto.SetEnabled(bActvation);

	GetDlgItem(IDC_ELBL_GAP_POINT)->EnableWindow(bActvation);
	GetDlgItem(IDC_ELBL_GAP_AUTO_CYCLE)->EnableWindow(bActvation);

	//XY 위치 확인 후 Z축 클릭 Interlock
	double dCurPosX = 0.0, dCurPosY = 0.0;
	dCurPosX = g_pDevice_Motion->GetActualPos(HEAD_X_A);
	dCurPosY = g_pDevice_Motion->GetActualPos(HEAD_Y_A);

	//---------------------------------------------------------------------
	//Nozzle Cal
	if(		(fabs(dCurPosX - g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][TRAY_INPUT_1].dCM_Align_AbsPos_bySeq[0][HEAD_X]) > 0.1)
		||	(fabs(dCurPosY - g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][TRAY_INPUT_1].dCM_Align_AbsPos_bySeq[0][HEAD_Y]) > 0.1) )
	{
		m_ctrlBTN_Nzl_Center_Z.SetEnabled(FALSE);
		m_ctrlBTN_Nzl_CenterInsert_Z.SetEnabled(FALSE);
		m_ctrlBTN_Nzl_Z_INC_UP.SetEnabled(FALSE);
		m_ctrlBTN_Nzl_Center_Save.SetEnabled(FALSE);
	}
	else
	{
		m_ctrlBTN_Nzl_Center_Z.SetEnabled(bActvation);
		m_ctrlBTN_Nzl_CenterInsert_Z.SetEnabled(bActvation);
		m_ctrlBTN_Nzl_Z_INC_UP.SetEnabled(bActvation);
		m_ctrlBTN_Nzl_Center_Save.SetEnabled(bActvation);
	}
	//--------------------------------------------------------------------
	// Bubble
	((CBtnEnh *)GetDlgItem(IDC_EBTN_CAL_AUTO_PURGE_REMOVAL))->SetEnabled(bActvation);
	((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_PURGE_XYZ_MOVE))->SetEnabled(bActvation);
	((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_BUBBLE_REMOVAL_START))->SetEnabled(bActvation);
	((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_AIR_PURGE_XYZ_MOVE))->SetEnabled(bActvation);
	((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_AIR_PURGE_VAC_ON))->SetEnabled(bActvation);
	((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_AIR_PURGE_PURGE_ON))->SetEnabled(bActvation);


	
	if(m_bBalanceManualModeOn == TRUE)
	{	((CBtnEnh *)GetDlgItem(IDC_EBTN_CAL_AUTO_BALANCE))->SetEnabled(FALSE);	}
	else
	{	((CBtnEnh *)GetDlgItem(IDC_EBTN_CAL_AUTO_BALANCE))->SetEnabled(bActvation);	}

	((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_BALANCE_XY_MOVE))->SetEnabled(bActvation);
// 	((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_BALANCE_Z_DOWN))->SetEnabled(bActvation);
	((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_BALANCE_SUCKTION))->SetEnabled(bActvation);
// 	((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_BALANCE_DISP_SHOT))->SetEnabled(bActvation);
	((CBtnEnh *)GetDlgItem(IDC_EBTN_CAL_BALANCE_MODE_AUTO))->SetEnabled(bActvation);
	((CBtnEnh *)GetDlgItem(IDC_EBTN_CAL_BALANCE_ZERO_SET))->SetEnabled(bActvation);
	((CBtnEnh *)GetDlgItem(IDC_EBTN_CAL_BALANCE_MEASURE_GET))->SetEnabled(bActvation);
	((CBtnEnh *)GetDlgItem(IDC_EBTN_CAL_BALANCE_ZERO_RESET))->SetEnabled(bActvation);
	((CBtnEnh *)GetDlgItem(IDC_EBTN_CAL_BALANCE_ZERO_SET2))->SetEnabled(bActvation);
	((CBtnEnh *)GetDlgItem(IDC_EBTN_CAL_BALANCE_MEASURE_GET2))->SetEnabled(bActvation);
	((CBtnEnh *)GetDlgItem(IDC_EBTN_CAL_BALANCE_ZERO_RESET2))->SetEnabled(bActvation);

	//---------------------------------------------------------------------
	//Bubble Removal
	BOOL bUseBubbleRemoval = TRUE;
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
		{
			//X,Y,Z Position Check
			double dCurPosZ = 0.0;
			dCurPosZ = g_pDevice_Motion->GetActualPos(HEAD_Z1_A+i);

			if(		(fabs(dCurPosX - g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].NZL_PURGE_POS) > 0.1)
				||	(fabs(dCurPosY - g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].NZL_PURGE_POS) > 0.1)
				||	(fabs(dCurPosZ - g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[i].NZL_PURGE_POS) > 0.1)	)
			{	bUseBubbleRemoval = FALSE;	}
		}
	}

	//하나라도 Position 위치에 없으면 Disable
	((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_BUBBLE_REMOVAL_START))->SetEnabled(bUseBubbleRemoval);
	
	//---------------------------------------------------------------------
	//Balance
	
	if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE || g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
	{
		if(		(fabs(dCurPosX - g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].BAL_MEASURE_POS_H1H3) > 0.1)
			||	(fabs(dCurPosY - g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].BAL_MEASURE_POS_H1H3) > 0.1) )
		{	m_ctrlBTN_Balance_Z.SetEnabled(FALSE);	}
		else
		{	m_ctrlBTN_Balance_Z.SetEnabled(bActvation);	}

		BOOL bUseDispShot = TRUE;
		for(int i = 0; i < 2; i++)
		{
			int nNozzleNo[2] = {NOZZLE_1, NOZZLE_3};
			double dCurPosZ = g_pDevice_Motion->GetActualPos(HEAD_Z1_A+nNozzleNo[i]);
			if(g_prcMain.m_bUseHeadSelect[nNozzleNo[i]] == TRUE)
			{
				if(		(fabs(dCurPosX - g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].BAL_MEASURE_POS_H1H3) > 0.1)
					||	(fabs(dCurPosY - g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].BAL_MEASURE_POS_H1H3) > 0.1)
					||	(fabs(dCurPosZ - g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[nNozzleNo[i]].BAL_MEASURE_POS) > 0.1)	)
				{	bUseDispShot = FALSE;	}
			}
		}

		//하나라도 Position 위치에 없으면 Disable
		((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_BALANCE_DISP_SHOT))->SetEnabled(bUseDispShot);
	}
	else if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE || g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)
	{
		if(		(fabs(dCurPosX - g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].BAL_MEASURE_POS_H2H4) > 0.1)
			||	(fabs(dCurPosY - g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].BAL_MEASURE_POS_H2H4) > 0.1) )
		{	m_ctrlBTN_Balance_Z.SetEnabled(FALSE);	}
		else
		{	m_ctrlBTN_Balance_Z.SetEnabled(bActvation);	}

		BOOL bUseDispShot = TRUE;
		for(int i = 0; i < 2; i++)
		{
			int nNozzleNo[2] = {NOZZLE_2, NOZZLE_4};
			double dCurPosZ = g_pDevice_Motion->GetActualPos(HEAD_Z1_A+nNozzleNo[i]);
			if(g_prcMain.m_bUseHeadSelect[nNozzleNo[i]] == TRUE)
			{
				if(		(fabs(dCurPosX - g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].BAL_MEASURE_POS_H2H4) > 0.1)
					||	(fabs(dCurPosY - g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].BAL_MEASURE_POS_H2H4) > 0.1)
					||	(fabs(dCurPosZ - g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[nNozzleNo[i]].BAL_MEASURE_POS) > 0.1)	)
				{	bUseDispShot = FALSE;	}
			}
		}

		//하나라도 Position 위치에 없으면 Disable
		((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_BALANCE_DISP_SHOT))->SetEnabled(bUseDispShot);
	}
	else
	{	
		m_ctrlBTN_Balance_Z.SetEnabled(FALSE);
		((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_BALANCE_SUCKTION))->SetEnabled(FALSE);
		((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_BALANCE_DISP_SHOT))->SetEnabled(FALSE);
	}
}

//void CDlg_HandlerHandlerDispSetting::ClickEbtnHandlerDispSettingClose()
//{
//	OnOK();
//}

void CDlg_HandlerHandlerDispSetting::ClickElblGapPoint()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_GAP_POINT, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_GAP_POINT, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_HandlerHandlerDispSetting::ClickElblGapAutoCycle()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_GAP_AUTO_CYCLE, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_GAP_AUTO_CYCLE, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_HandlerHandlerDispSetting::ClickElblViewLaserMin()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_VIEW_LASER_MIN, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_VIEW_LASER_MIN, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_HandlerHandlerDispSetting::ClickElblViewLaserMax()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_VIEW_LASER_MAX, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		SetDlgItemText(IDC_ELBL_VIEW_LASER_MAX, m_Dlg_TenKey.m_strNewData);
	}
}

void CDlg_HandlerHandlerDispSetting::ClickElblDispHeadSelect()
{
	int iNozzleNo = NOZZLE_1;

	switch(GetFocus()->GetDlgCtrlID())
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
		//선택 됬을 때,
		g_prcMain.m_bUseHeadSelect[iNozzleNo] = TRUE;
		m_ctrlELblHeadSelect[iNozzleNo].SetBackColor(LIGHTGREEN);
		m_ctrlELblHeadSelect[iNozzleNo].SetForeColor(BLACK);
	}
}

void CDlg_HandlerHandlerDispSetting::DblClickEbtnSkipDispCal()
{
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Skip Cal. processing is started by User"));

	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			if(g_prcMain.bCalibrationComplete[nNozzleNo][0] != TRUE || g_prcMain.bCalibrationComplete[nNozzleNo][1] != TRUE)
			{
				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Check step 1 and 2 Calibration !"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Alarm.DoModal();

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Skip Cal. processing is canceled"));
				return;
			}
		}
	}

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Skip Cal. process ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
	{
		CDlg_Password Password;
		Password.DoModal();

		if(Password.m_bPasswordOkFlag == FALSE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Skip Cal. processing is canceled"));

			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Skip Cal. processing is canceled"), TRUE, FALSE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();
			return;
		}

		for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
		{
			if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
			{
				g_prcMain.bCalibrationComplete[nNozzleNo][2] = TRUE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Skip Cal. processing is confirmed by User"));
			}
		}
		return;
	}
	else 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Canceled by User"));
		return;
	}
}

void CDlg_HandlerHandlerDispSetting::DblClickEbtnSkipBubbleRemoval()
{
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Skip Bubble Removal. processing is started by User"));

// 	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
// 	{
// 		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
// 		{
// 			if(g_prcMain.bCalibrationComplete[nNozzleNo][0] != TRUE)
// 			{
// 				CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
// 				Dlg_MessageBox_Alarm.Set_MB_Param(_T("Check step 1 and 2 Calibration !"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
// 				Dlg_MessageBox_Alarm.DoModal();
// 
// 				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Skip Cal. processing is canceled"));
// 				return;
// 			}
// 		}
// 	}

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Skip Bubble Removal. process ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
	{
		CDlg_Password Password;
		Password.DoModal();

		if(Password.m_bPasswordOkFlag == FALSE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Skip Bubble Removal. processing is canceled"));

			CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
			Dlg_MessageBox_Alarm.Set_MB_Param(_T("Skip Bubble Removal. processing is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Alarm.DoModal();
			return;
		}

		for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
		{
			if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
			{
				g_prcMain.bCalibrationComplete[nNozzleNo][3] = TRUE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Skip Bubble Removal. processing is confirmed by User"));
			}
		}
		return;
	}
	else 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Canceled by User"));
		return;
	}
}

void CDlg_HandlerHandlerDispSetting::DblClickEbtnSkipMasterJigZZeroCal()
{
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Skip Master Jig Z Zero Cal processing is started by User"));

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Skip Master Jig Z Zero Cal process ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
	{
		CDlg_Password Password;
		Password.DoModal();

		if(Password.m_bPasswordOkFlag == FALSE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Skip Master Jig Z Zero Cal processing is canceled"));

			CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
			Dlg_MessageBox_Alarm.Set_MB_Param(_T("Skip Master Jig Z Zero Cal processing is canceled"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Alarm.DoModal();
			return;
		}

		for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
		{
			if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
			{
				g_prcMain.bCalibrationComplete[nNozzleNo][1] = TRUE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Skip Master Jig Z Zero Cal processing is confirmed by User"));
			}
		}
		return;
	}
	else 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Canceled by User"));
		return;
	}
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnCalPurgeMove()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Purge Cal Move Started by User"));
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head Moving to Nozzle Purge Cal. is started"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	if(		g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE
		&&	g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Head Select Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

// 	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
// 	{
// 		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
// 		{
// 			if(g_prcMain.bCalibrationComplete[nNozzleNo][2] == FALSE)
// 			{
// 				CString str;
// 				str.Format(_T("Head[%d] Calibration Step error, Please Excute Epoxy Purge '3' Calibration Job"), nNozzleNo+1);
// 
// 				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
// 
// 				CDlg_MessageBox Dlg_MessageBox;
// 				Dlg_MessageBox.strMessage = str;
// 				Dlg_MessageBox.DoModal();
// 
// 				return;
// 			}
// 		}
// 	}

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_CAL_AUTO_PURGE_REMOVAL:
		{
			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to Remove Auto Purge Sequeance ?"), TRUE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
				return;
			}

			//////////////////////////////////////////////////////////////////////////
			//Syringe Air Check
			BOOL bOk = TRUE;
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] != TRUE)
				{		continue;		}

				if(g_pDevice_Part->Check_SPD_SyringeAir(iHeadNozzleNo) != TRUE)
				{		bOk = FALSE;	}
			}

			if(bOk != TRUE)
			{
				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(_T("Syringe Air Check Error. Do you want to continue ?"), TRUE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();

				if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
				{
					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
					return;
				}
			}

			//////////////////////////////////////////////////////////////////////////
			g_prcMain.m_bEQ_Running = TRUE;
			SetTimer(TIMER_AUTO_SEQUEANCE_1, 800, NULL);

			if(g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
			{
				if (g_pDevice_Part->Head_XY_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE) == TRUE)
				{
					if(!g_pDevice_Part->Head_Z_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE))
					{
						g_prcMain.m_bEQ_Running = FALSE;
						KillTimer(TIMER_AUTO_SEQUEANCE_1);
						((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE6))->SetBackColorInterior(YELLOW);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetBackColor(LIGHTRED);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetWindowText(_T("Error"));

						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Purge Position Error"));
						return;
					}
				}
				else
				{
					g_prcMain.m_bEQ_Running = FALSE;
					KillTimer(TIMER_AUTO_SEQUEANCE_1);
					((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE6))->SetBackColorInterior(YELLOW);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetBackColor(LIGHTRED);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetWindowText(_T("Error"));

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Purge Position Error"));
					return;
				}
			}
			else
			{
				g_prcMain.m_bEQ_Running = FALSE;
				KillTimer(TIMER_AUTO_SEQUEANCE_1);
				((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE6))->SetBackColorInterior(YELLOW);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetBackColor(LIGHTRED);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetWindowText(_T("Error"));

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
				return;	
			}

			//////////////////////////////////////////////////////////////////////////
			m_dwStartTime = GetTickCount();
			m_bSeqStart = TRUE;
			m_nSeqStep = 0;

			m_dwStartTime = GetTickCount();
			m_bTimeStart[2] = TRUE;
			for(int i = 0; i < NOZZLE_MAX; i++)
			{
				g_prcMain.m_bHeadError[i] = FALSE;
			}

			BubbleRemovalSeq();

			m_bTimeStart[2] = FALSE;
			((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_TIME))->SetBackColor(LIGHTGREEN_1);

			//////////////////////////////////////////////////////////////////////////
			if(g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
			{
				if(g_pDevice_Part->Head_XY_Move_Air_Purge_Pos(m_iHeadNo, TRUE) == TRUE)
				{
					if(!g_pDevice_Part->Head_Z_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE))
					{
						g_prcMain.m_bEQ_Running = FALSE;
						KillTimer(TIMER_AUTO_SEQUEANCE_1);
						((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE6))->SetBackColorInterior(YELLOW);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetBackColor(LIGHTRED);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetWindowText(_T("Error"));

						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Purge Position Error"));
						return;
					}
				}
				else
				{
					g_prcMain.m_bEQ_Running = FALSE;
					KillTimer(TIMER_AUTO_SEQUEANCE_1);
					((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE6))->SetBackColorInterior(YELLOW);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetBackColor(LIGHTRED);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetWindowText(_T("Error"));

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Purge Position Error"));
					return;
				}
			}
			else
			{
				g_prcMain.m_bEQ_Running = FALSE;
				KillTimer(TIMER_AUTO_SEQUEANCE_1);
				((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE6))->SetBackColorInterior(YELLOW);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetBackColor(LIGHTRED);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetWindowText(_T("Error"));

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
				return;	
			}

			//////////////////////////////////////////////////////////////////////////
			g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G1_PURGE_ON, FALSE);
			g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G2_PURGE_ON, FALSE);
			g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G3_PURGE_ON, FALSE);
			g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G4_PURGE_ON, FALSE);

			BOOL bOn[4] = {FALSE, };
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				bOn[iHeadNozzleNo] = g_prcMain.m_bUseHeadSelect[iHeadNozzleNo];
			}

			//Purge On
			g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G1_PURGE_ON, bOn[0]);
			g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G2_PURGE_ON, bOn[1]);
			g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G3_PURGE_ON, bOn[2]);
			g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G4_PURGE_ON, bOn[3]);

			int nDelay = int(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dAirPurgeTime*1000.0);
			Sleep(nDelay);

			g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G1_PURGE_ON, FALSE);
			g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G2_PURGE_ON, FALSE);
			g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G3_PURGE_ON, FALSE);
			g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G4_PURGE_ON, FALSE);

			//////////////////////////////////////////////////////////////////////////
			//Maint 위치로
			if(g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
			{
				if(!g_pDevice_Part->Head_XYZ_Move_Ready_Pos(m_iHeadNo, TRUE, TRUE))
				{
					g_prcMain.m_bEQ_Running = FALSE;
					KillTimer(TIMER_AUTO_SEQUEANCE_1);
					((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE6))->SetBackColorInterior(YELLOW);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetBackColor(LIGHTRED);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetWindowText(_T("Error"));

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Ready Position Error"));
					return;
				}
			}
			else
			{
				g_prcMain.m_bEQ_Running = FALSE;
				KillTimer(TIMER_AUTO_SEQUEANCE_1);
				((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE6))->SetBackColorInterior(YELLOW);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetBackColor(LIGHTRED);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetWindowText(_T("Error"));

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
				return;	
			}

			g_prcMain.m_bEQ_Running = FALSE;
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Auto Bubble Removal, Air Purge Done"));

			KillTimer(TIMER_AUTO_SEQUEANCE_1);
			((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE6))->SetBackColorInterior(YELLOW);
			((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetBackColor(LIGHTGREEN);
			((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_STATUS))->SetWindowText(_T("Finish"));
		}
		break;
	case IDC_EBTN_VIEW_CAL_PURGE_XYZ_MOVE:
		{
			g_prcMain.m_bEQ_Running = TRUE;

			if(g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
			{
				if (g_pDevice_Part->Head_XY_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE) == TRUE)
				{
					if(!g_pDevice_Part->Head_Z_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE))
					{
						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Purge Position Error"));
						return;
					}
				}
				else
				{
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Purge Position Error"));
					return;
				}
			}
			else
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
				return;	
			}

			g_prcMain.m_bEQ_Running = FALSE;
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Purge Position End"));
		}
		break;
	case IDC_EBTN_VIEW_CAL_BUBBLE_REMOVAL_START:
		{
			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to Start Bubble Removal Sequeance ?"), TRUE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
				return;
			}

			//////////////////////////////////////////////////////////////////////////
			//Syringe Air Check
			BOOL bOk = TRUE;
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] != TRUE)
				{		continue;		}

				if(g_pDevice_Part->Check_SPD_SyringeAir(iHeadNozzleNo) != TRUE)
				{		bOk = FALSE;	}
			}

			if(bOk != TRUE)
			{
				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(_T("Syringe Air Check Error. Do you want to continue ?"), TRUE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();

				if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
				{
					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
					return;
				}
			}
			//////////////////////////////////////////////////////////////////////////

			//Purge 위치 확인
			double dPos[2] = {0.0, 0.0};
			dPos[0] = g_pDevice_Motion->GetActualPos(HEAD_X_A);
			dPos[1] = g_pDevice_Motion->GetActualPos(HEAD_Y_A);
			if(		(fabs(dPos[0] - g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].NZL_PURGE_POS) > 0.1)
				||	(fabs(dPos[1] - g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].NZL_PURGE_POS) > 0.1)	)
			{
				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(_T("X,Y Position is Different"), TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;
			}

			//시퀀스 시작
			g_prcMain.m_bEQ_Running = TRUE;

			m_dwStartTime = GetTickCount();
			m_bSeqStart = TRUE;
			m_nSeqStep = 0;
			
			m_dwStartTime = GetTickCount();
			m_bTimeStart[2] = TRUE;
			for(int i = 0; i < NOZZLE_MAX; i++)
			{
				g_prcMain.m_bHeadError[i] = FALSE;
			}

			BubbleRemovalSeq();

			m_bTimeStart[2] = FALSE;
			((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_TIME))->SetBackColor(LIGHTGREEN_1);
			g_prcMain.m_bEQ_Running = FALSE;
		}
		break;
	case IDC_EBTN_VIEW_CAL_AIR_PURGE_XYZ_MOVE:
		{
			g_prcMain.m_bEQ_Running = TRUE;

			//선택된 Head update
			UpdateHeadSelectData();
			if(g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
			{
				if(g_pDevice_Part->Head_XY_Move_Air_Purge_Pos(m_iHeadNo, TRUE) == TRUE)
				{
					if(!g_pDevice_Part->Head_Z_Move_Epoxy_Purge_Pos(m_iHeadNo, TRUE))
					{
						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Purge Position Error"));
						return;
					}
				}
				else
				{
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Purge Position Error"));
					return;
				}
			}
			else
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
				return;	
			}

			g_prcMain.m_bEQ_Running = FALSE;
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Purge Position End"));
		}
		break;
	case IDC_EBTN_VIEW_CAL_AIR_PURGE_VAC_ON:
		{
			BOOL bOn = g_pDevice_Dio->Dio_OutBitRead(OUT_TOPCON_VAC_SOL);
			
			if(bOn == TRUE)
			{
				//Vac on -> OFF
				((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_AIR_PURGE_VAC_ON))->SetWindowText(_T("VAC OFF"));
			}
			else
			{
				//Vac Off -> On
				((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_AIR_PURGE_VAC_ON))->SetWindowText(_T("VAC ON"));
			}

			g_pDevice_Dio->Dio_OutBitWrite(OUT_TOPCON_VAC_SOL, !bOn);
		}
		break;
	case IDC_EBTN_VIEW_CAL_AIR_PURGE_PURGE_ON:
		{
			BOOL bOn[4] = {FALSE, };
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				int nPurgeIO = OUT_SPD_G1_PURGE_ON + (iHeadNozzleNo*9);
				bOn[iHeadNozzleNo] = g_pDeviceFAS_PR->Dio_OutBitRead(nPurgeIO);


				if(g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] != TRUE)
				{
					g_pDeviceFAS_PR->Dio_OutBitWrite(nPurgeIO, FALSE);
					bOn[iHeadNozzleNo] = FALSE;
				}
				else
				{
					g_pDeviceFAS_PR->Dio_OutBitWrite(nPurgeIO, !bOn[iHeadNozzleNo]);
					bOn[iHeadNozzleNo] = !bOn[iHeadNozzleNo];
				}
			}

			if(bOn[0] || bOn[1] || bOn[2] || bOn[3])
			{
				//하나라도 켜져있으면 Purge On -> OFF
				((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_AIR_PURGE_PURGE_ON))->SetWindowText(_T("PURGE ON"));
			}
			else
			{
				((CBtnEnh *)GetDlgItem(IDC_EBTN_VIEW_CAL_AIR_PURGE_PURGE_ON))->SetWindowText(_T("PURGE OFF"));
			}
		}
		break;
	default:
		break;
	}
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceMove()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Nozzle Center Move Started by User"));
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head Moving to Nozzle Center position for XY cal. is started"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	if(		g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE
		&&	g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Head Select Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	for(int nNozzleNo = 0; nNozzleNo < NOZZLE_MAX; nNozzleNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[nNozzleNo] == TRUE)
		{
			if(g_prcMain.bCalibrationComplete[nNozzleNo][3] == FALSE)
			{
				CString str;
				str.Format(_T("Head[%d] Calibration Step error, Please Excute Epoxy Purge '4' Calibration Job"), nNozzleNo+1);

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(str, TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;
			}
		}
	}
	

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_CAL_AUTO_BALANCE:
		{
			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to Calibration Auto Balance ?"), TRUE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
				return;
			}

			//////////////////////////////////////////////////////////////////////////
			//Syringe Air Check
			BOOL bOk = TRUE;
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] != TRUE)
				{		continue;		}

				if(g_pDevice_Part->Check_SPD_SyringeAir(iHeadNozzleNo) != TRUE)
				{		bOk = FALSE;	}
			}

			if(bOk != TRUE)
			{
				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(_T("Syringe Air Check Error"), TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;

// 				if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
// 				{
// 					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
// 					return;
// 				}
			}
			//////////////////////////////////////////////////////////////////////////

			for(int i = 0; i < NOZZLE_MAX; i++)
			{
				g_prcMain.m_bHeadError[i] = FALSE;

				//캘하려는 해드만 SpecOk 정보 초기화
				if(g_prcMain.m_bUseHeadSelect[i] == TRUE)
				{	g_prcMain.m_bBalanceSpecOK[i] = FALSE;	}
			}

			SetTimer(TIMER_AUTO_SEQUEANCE_2, 800, NULL);

			g_prcMain.m_bEQ_Running = TRUE;
			m_bSeqStart = TRUE;
			m_nSeqStep = 0;
			m_nBalanceMeasureCount = 0;

			AutoBalanceSeq();

			m_bSeqStart = FALSE;

			for(int i = 0; i < NOZZLE_MAX; i++)
			{
				if(g_prcMain.m_bUseHeadSelect[i] != TRUE)
				{		continue;		}

				double dLastData = g_pDevice_UserData->m_dBalanceLastValue[i];
				double dTargetWeight = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[i].DropCondition.dTargetWeight;
				double dSpecInData = dTargetWeight * g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[i].DropCondition.dTargetError*0.01;

				if((dLastData < (dTargetWeight - dSpecInData)) || (dLastData > (dTargetWeight + dSpecInData)))
				{		g_pDevice_UserData->m_dBalanceLastValue[i] = 0.0;		}

				pView->Display_DropData(1, i, g_pDevice_UserData->m_dBalanceLastValue[i]);
			}

			//석션 위치로 전체 변경
			g_pDevice_Part->Suction_Start_SPD(FALSE);	

			//Maint 위치로
			if(g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
			{
				if(!g_pDevice_Part->Head_XYZ_Move_Ready_Pos(m_iHeadNo, TRUE, TRUE))
				{
					g_prcMain.m_bEQ_Running = FALSE;
					KillTimer(TIMER_AUTO_SEQUEANCE_2);
					((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE7))->SetBackColorInterior(YELLOW);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_STATUS))->SetBackColor(LIGHTRED);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_STATUS))->SetWindowText(_T("Error"));

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move Ready Position Error"));
					return;
				}
			}
			else
			{
				g_prcMain.m_bEQ_Running = FALSE;
				KillTimer(TIMER_AUTO_SEQUEANCE_2);
				((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE7))->SetBackColorInterior(YELLOW);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_STATUS))->SetBackColor(LIGHTRED);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_STATUS))->SetWindowText(_T("Error"));

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
				return;
			}

			g_prcMain.m_bEQ_Running = FALSE;
			KillTimer(TIMER_AUTO_SEQUEANCE_2);
			((CBtnEnh *)GetDlgItem(IDC_EBLB_CAL_NAME_TITLE7))->SetBackColorInterior(YELLOW);

			((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_STATUS))->SetBackColor(LIGHTGREEN);
			((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_STATUS))->SetWindowText(_T("Finish"));
		}
		break;
	case IDC_EBTN_VIEW_CAL_BALANCE_XY_MOVE:
		{			
			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to Move XY Balance Position ?"), TRUE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
				return;
			}

			g_prcMain.m_bEQ_Running = TRUE;

			if(g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
			{			
				if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE || g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
				{
					if(!g_pDevice_Part->Head_XY_Move_Bal_Measure_Pos(m_iHeadNo, 0, TRUE))
					{
						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move H1,H3 Balance Position Error"));	
						return;
					}
				}
				else if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE || g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)
				{
					if(!g_pDevice_Part->Head_XY_Move_Bal_Measure_Pos(m_iHeadNo, 1, TRUE))
					{
						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Move H2,H4 Balance Position Error"));	
						return;
					}
				}
				else
				{
					g_prcMain.m_bEQ_Running = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Select Error"));	
					return;
				}					
			}
			else
			{	
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));
				return;	
			}			
		}
		break;
	case IDC_EBTN_VIEW_CAL_BALANCE_Z_DOWN:
		{
			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to Move Balance Z Down Position ?"), TRUE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
				return;
			}

			g_prcMain.m_bEQ_Running = TRUE;

			//선택된 Head update
			UpdateHeadSelectData();

			//Encoder 위치 확인
			double dXCurPos = 0.0, dYCurPos = 0.0;

			if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE || g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
			{
				//위치 확인
				dXCurPos = g_pDevice_Motion->GetActualPos(HEAD_X_A);
				dYCurPos = g_pDevice_Motion->GetActualPos(HEAD_Y_A);
				if(		fabs(dXCurPos - g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].BAL_MEASURE_POS_H1H3) > 0.01
					||	fabs(dYCurPos - g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].BAL_MEASURE_POS_H1H3) > 0.01	)
				{
					g_prcMain.m_bEQ_Running = FALSE;
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Down Interlock XY Position Error"));	
					return;
				}

				if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE)
				{
					if(!g_pDevice_Part->Head_Z_Move_Bal_Measure_Pos(NOZZLE_1, TRUE))
					{
						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move H1 Balance Position Error"));	
						return;
					}
				}

				if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
				{
					if(!g_pDevice_Part->Head_Z_Move_Bal_Measure_Pos(NOZZLE_3, TRUE))
					{
						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move H3 Balance Position Error"));	
						return;
					}
				}
			}
			else if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE || g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)
			{
				//위치 확인
				dXCurPos = g_pDevice_Motion->GetActualPos(HEAD_X_A);
				dYCurPos = g_pDevice_Motion->GetActualPos(HEAD_Y_A);
				if(		fabs(dXCurPos - g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].BAL_MEASURE_POS_H2H4) > 0.01
					||	fabs(dYCurPos - g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].BAL_MEASURE_POS_H2H4) > 0.01	)
				{
					g_prcMain.m_bEQ_Running = FALSE;
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move Down Interlock XY Position Error"));	
					return;
				}

				if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE)
				{
					if(!g_pDevice_Part->Head_Z_Move_Bal_Measure_Pos(NOZZLE_2, TRUE))
					{
						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move H2 Balance Position Error"));	
						return;
					}
				}

				if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)
				{
					if(!g_pDevice_Part->Head_Z_Move_Bal_Measure_Pos(NOZZLE_4, TRUE))
					{
						g_prcMain.m_bEQ_Running = FALSE;

						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Move H4 Balance Position Error"));	
						return;
					}
				}
			}
			else
			{
				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Select Error"));	
				return;
			}			
		}
		break;
	case IDC_EBTN_VIEW_CAL_BALANCE_SUCKTION:
		{
			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to Suction Start ?"), TRUE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Canceled by User"));
				return;
			}

			//////////////////////////////////////////////////////////////////////////
			//Syringe Air Check
			BOOL bOk = TRUE;
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] != TRUE)
				{		continue;		}

				if(g_pDevice_Part->Check_SPD_SyringeAir(iHeadNozzleNo) != TRUE)
				{		bOk = FALSE;	}
			}

			if(bOk != TRUE)
			{
				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(_T("Syringe Air Check Error"), TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;

				// 				if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
				// 				{
				// 					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
				// 					return;
				// 				}
			}
			//////////////////////////////////////////////////////////////////////////
			
			//Head Error 초기화
			for(int i = 0; i < NOZZLE_MAX; i++)
			{
				g_prcMain.m_bHeadError[i] = FALSE;
			}

			m_dwStartTime = GetTickCount();
			m_bTimeStart[0] = TRUE;

			g_pDevice_Part->Suction_Start_SPD(FALSE);

			//End Check
			if(!g_pDevice_Part->Pump_StopCheck_SPD(0))
			{
				CString strTemp;
				strTemp.Format(_T("SPD Pump Stop Check Error"));
				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
			}

			m_bTimeStart[0] = FALSE;
			((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_CAL_SUCTION_TIME))->SetBackColor(LIGHTGREEN_1);

		}
		break;
	case IDC_EBTN_VIEW_CAL_BALANCE_DISP_SHOT:
		{
			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to Dispensing One Shot ?"), TRUE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
				return;
			}

			//////////////////////////////////////////////////////////////////////////
			//Syringe Air Check
			BOOL bOk = TRUE;
			for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] != TRUE)
				{		continue;		}

				if(g_pDevice_Part->Check_SPD_SyringeAir(iHeadNozzleNo) != TRUE)
				{		bOk = FALSE;	}
			}

			if(bOk != TRUE)
			{
				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(_T("Syringe Air Check Error"), TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;
			}
			//////////////////////////////////////////////////////////////////////////
			//Head Error 초기화
			for(int i = 0; i < NOZZLE_MAX; i++)
			{
				g_prcMain.m_bHeadError[i] = FALSE;
			}

			//////////////////////////////////////////////////////////////////////////
			// X,Y 위치와 선택 해드 오류 비교 (정위치가 아닌 곳에서 쏘는거 방지)
			double dXPos = g_pDevice_Motion->GetActualPos(axisX[0]);

			for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNo] != TRUE)
				{		continue;		}

				if(iHeadNo == NOZZLE_1 || iHeadNo == NOZZLE_3)
				{
					if(fabs(dXPos-g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].BAL_MEASURE_POS_H1H3) > 0.1)
					{
						g_prcMain.m_bHeadError[iHeadNo] = TRUE;	//에러로 처리

					}
				}
				else
				{
					if(fabs(dXPos-g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].BAL_MEASURE_POS_H2H4) > 0.1)
					{
						g_prcMain.m_bHeadError[iHeadNo] = TRUE;	//에러로 처리
					}
				}
			}

			//////////////////////////////////////////////////////////////////////////

			m_dwStartTime = GetTickCount();
			m_bTimeStart[1] = TRUE;

			g_pDevice_Part->Dispensing_Start_SPD(FALSE, TRUE);

			//End Check
			if(!g_pDevice_Part->Pump_StopCheck_SPD(1, TRUE))
			{
				CString strTemp;
				strTemp.Format(_T("SPD Pump Stop Check Error"));
				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
			}

			m_bTimeStart[1] = FALSE;
			((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_CAL_DISPENSING_TIME))->SetBackColor(LIGHTGREEN_1);

		}
		break;
	default:
		break;
	}

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XY Move Balance Position End"));

	g_prcMain.m_bEQ_Running = FALSE;

}

void CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceControl()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
	CString strTemp = _T("");

	switch(nIDEvent)
	{
	case IDC_EBTN_CAL_BALANCE_ZERO_SET:
		{
			if(		(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE)
				||	(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE)	)
			{
				if(!g_pDevice_CommBalance[0].SetZeroData())
				{
					CString strTemp;
					strTemp.Format(_T("Balance Zero Set Error"));
					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strTemp);
					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, FALSE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();
					return;
				}
				else
				{
					Sleep(100);
					double dValue = 0.0;	double dTagetWeight = 0.0;

					if(!g_pDevice_CommBalance[0].GetStableWeightValue(&dValue))
					{
						CString strTemp;
						strTemp.Format(_T("Balance#1 Get Data Error"), NOZZLE_1+1);
						g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strTemp);
						return;
					}

					strTemp.Format(_T("%.1f"), dValue*1000.0);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetWindowText(strTemp);
				}
			}
			else
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Select Error"));
				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Select Error"), TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;
			}
		}
		break;
	case IDC_EBTN_CAL_BALANCE_MEASURE_GET:
		{
			if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE)
			{
				double dValue = 0.0;	double dTagetWeight = 0.0;
				
				if(!g_pDevice_CommBalance[0].GetStableWeightValue(&dValue))
				{
					CString strTemp;
					strTemp.Format(_T("Balance#1 Get Data Error"), NOZZLE_1+1);
					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strTemp);
					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, FALSE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();
					return;
				}

				strTemp.Format(_T("%.1f"), dValue*1000.0);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetWindowText(strTemp);

				//범위 체크
				dTagetWeight = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_1].DropCondition.dTargetWeight;
				if(fabs((dValue*1000.0) - dTagetWeight) > (dTagetWeight * g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_1].DropCondition.dTargetError*0.01))
				{
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetBackColor(LIGHTRED);
					g_prcMain.bCalibrationComplete[NOZZLE_1][4] = FALSE;
				}
				else
				{
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetBackColor(LIGHTGREEN);
					g_prcMain.bCalibrationComplete[NOZZLE_1][4] = TRUE;
				}
			}
			else if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE)
			{
				double dValue = 0.0;	double dTagetWeight = 0.0;

 				if(!g_pDevice_CommBalance[0].GetStableWeightValue(&dValue))
				{
					CString strTemp;
					strTemp.Format(_T("Balance#1 Get Data Error"), NOZZLE_2+1);
					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strTemp);
					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, FALSE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();
					return;
				}

				strTemp.Format(_T("%.1f"), dValue*1000.0);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetWindowText(strTemp);

				//범위 체크
				dTagetWeight = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_2].DropCondition.dTargetWeight;
				if(fabs((dValue*1000.0) - dTagetWeight) > (dTagetWeight * g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_2].DropCondition.dTargetError*0.01))
				{
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetBackColor(LIGHTRED);
					g_prcMain.bCalibrationComplete[NOZZLE_2][4] = FALSE;
				}
				else
				{
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetBackColor(LIGHTGREEN);
					g_prcMain.bCalibrationComplete[NOZZLE_2][4] = TRUE;
				}
			}
			else
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Select Error"));	
				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Select Error"), TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;
			}			
		}
		break;
	case IDC_EBTN_CAL_BALANCE_ZERO_RESET:
		{
			if(		(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE)
				||	(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE)	)
			{
				if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE)
				{
					CString strTemp = _T(""), strText = _T("");
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->GetWindowText(strTemp);
					double dCurWeight = atof(strTemp);
					double dDropPos = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_1].SPD_P_Teach.dDropBasePosition;
					double dSuctionPos = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_1].SPD_P_Teach.dSuctionPosition;
					double dTargetWeight = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_1].DropCondition.dTargetWeight;
					double dTargetTime = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_1].InitCondition.dTargetShotTime;

					double dNewSuctionPos = 0.0;
					dNewSuctionPos = dDropPos - ((dDropPos-dSuctionPos)*dTargetWeight/dCurWeight);

					double dCurTime = 0.0;
					dCurTime = (dDropPos-dSuctionPos)/g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_1].InitCondition.dShotSpeed;

					double dCurTagetTimeSpeed = 0.0;
					dCurTagetTimeSpeed = (dDropPos-dSuctionPos)/dTargetTime;

					double dNewTime = 0.0;
					dNewTime = (dDropPos-dNewSuctionPos)/g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_1].InitCondition.dShotSpeed;

					double dNewTargetTimeSpped = 0.0;
					dNewTargetTimeSpped = (dDropPos-dNewSuctionPos)/dTargetTime;

					strTemp.Format(_T("Target Weight: %.1f // Current Weight: %.1f\n"), dTargetWeight, dCurWeight);
					strText += strTemp;

					strTemp.Format(_T("Target Time: %.1f // Current Speed: %.1f\n"), dTargetTime, g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_1].InitCondition.dShotSpeed);
					strText += strTemp;

					strTemp.Format(_T("Current SuctionPos: %.1f // New SuctionPos: %.1f\n"), dSuctionPos, dNewSuctionPos);
					strText += strTemp;

					strTemp.Format(_T("[Same Speed] Current Time: %.1f // New Time: %.1f\n"), dCurTime, dNewTime);
					strText += strTemp;

					strTemp.Format(_T("Current Target Speed: %.1f // New Target Speed: %.1f\n"), dCurTagetTimeSpeed, dNewTargetTimeSpped);
					strText += strTemp;

					AfxMessageBox(strText);
				}
				else
				{
					CString strTemp = _T(""), strText = _T("");
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->GetWindowText(strTemp);
					double dCurWeight = atof(strTemp);
					double dDropPos = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_2].SPD_P_Teach.dDropBasePosition;
					double dSuctionPos = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_2].SPD_P_Teach.dSuctionPosition;
					double dTargetWeight = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_2].DropCondition.dTargetWeight;
					double dTargetTime = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_2].InitCondition.dTargetShotTime;

					double dNewSuctionPos = 0.0;
					dNewSuctionPos = dDropPos - ((dDropPos-dSuctionPos)*dTargetWeight/dCurWeight);

					double dCurTime = 0.0;
					dCurTime = (dDropPos-dSuctionPos)/g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_2].InitCondition.dShotSpeed;

					double dCurTagetTimeSpeed = 0.0;
					dCurTagetTimeSpeed = (dDropPos-dSuctionPos)/dTargetTime;

					double dNewTime = 0.0;
					dNewTime = (dDropPos-dNewSuctionPos)/g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_2].InitCondition.dShotSpeed;

					double dNewTargetTimeSpped = 0.0;
					dNewTargetTimeSpped = (dDropPos-dNewSuctionPos)/dTargetTime;

					strTemp.Format(_T("Target Weight: %.1f // Current Weight: %.1f\n"), dTargetWeight, dCurWeight);
					strText += strTemp;

					strTemp.Format(_T("Target Time: %.1f // Current Speed: %.1f\n"), dTargetTime, g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_2].InitCondition.dShotSpeed);
					strText += strTemp;

					strTemp.Format(_T("Current SuctionPos: %.1f // New SuctionPos: %.1f\n"), dSuctionPos, dNewSuctionPos);
					strText += strTemp;

					strTemp.Format(_T("[Same Speed] Current Time: %.1f // New Time: %.1f\n"), dCurTime, dNewTime);
					strText += strTemp;

					strTemp.Format(_T("Current Target Speed: %.1f // New Target Speed: %.1f\n"), dCurTagetTimeSpeed, dNewTargetTimeSpped);
					strText += strTemp;

					AfxMessageBox(strText);
				}
				//Suction Position 계산 하는 걸로 변경

// 				if(!g_pDevice_CommBalance[0].SetZeroReset())
// 				{
// 					CString strTemp;
// 					strTemp.Format(_T("Balance Zero Reset Error"));
// 					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strTemp);
// 					return;
// 				}
// 				else
// 				{
// 					AfxMessageBox(_T("Reset SUccess"));
// 				}
			}
			else
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Select Error"));	
				return;
			}
		}
		break;
	case IDC_EBTN_CAL_BALANCE_ZERO_SET2:
		{
			if(		(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
				||	(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)	)
			{
				if(!g_pDevice_CommBalance[1].SetZeroData())
				{
					CString strTemp;
					strTemp.Format(_T("Balance Zero Set Error"));
					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strTemp);
					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, FALSE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();
					return;
				}
				else
				{
					Sleep(100);
					double dValue = 0.0;	double dTagetWeight = 0.0;

					if(!g_pDevice_CommBalance[1].GetStableWeightValue(&dValue))
					{
						CString strTemp;
						strTemp.Format(_T("Balance#2 Get Data Error"));
						g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strTemp);
						CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
						Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, FALSE, 0.0, 0.0);
						Dlg_MessageBox_Normal.DoModal();
						return;
					}

					strTemp.Format(_T("%.1f"), dValue*1000.0);
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetWindowText(strTemp);
				}
			}
			else
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Select Error"));
				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Select Error"), TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;
			}
		}
		break;
	case IDC_EBTN_CAL_BALANCE_MEASURE_GET2:
		{
			//Balance #2 측정
			if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
			{
				double dValue = 0.0;	double dTagetWeight = 0.0;

				if(!g_pDevice_CommBalance[1].GetStableWeightValue(&dValue))
				{
					CString strTemp;
					strTemp.Format(_T("Balance#2 Get Data Error"), NOZZLE_3+1);
					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strTemp);
					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, FALSE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();
					return;
				}

				strTemp.Format(_T("%.1f"), dValue*1000.0);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetWindowText(strTemp);

				//범위 체크
				dTagetWeight = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_3].DropCondition.dTargetWeight;
				if(fabs((dValue*1000.0) - dTagetWeight) > (dTagetWeight * g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_3].DropCondition.dTargetError*0.01))
				{
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetBackColor(LIGHTRED);
					g_prcMain.bCalibrationComplete[NOZZLE_3][4] = FALSE;
				}
				else
				{
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetBackColor(LIGHTGREEN);
					g_prcMain.bCalibrationComplete[NOZZLE_3][4] = TRUE;
				}
			}
			else if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)
			{
				//Balance #2 측정
				double dValue = 0.0;	double dTagetWeight = 0.0;

 				if(!g_pDevice_CommBalance[1].GetStableWeightValue(&dValue))
				{
					CString strTemp;
					strTemp.Format(_T("Balance#2 Get Data Error"), NOZZLE_4+1);
					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strTemp);
					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, FALSE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();
					return;
				}

				strTemp.Format(_T("%.1f"), dValue*1000.0);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetWindowText(strTemp);

				//범위 체크
				dTagetWeight = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_4].DropCondition.dTargetWeight;
				if(fabs((dValue*1000.0) - dTagetWeight) > (dTagetWeight * g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_4].DropCondition.dTargetError*0.01))
				{
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetBackColor(LIGHTRED);
					g_prcMain.bCalibrationComplete[NOZZLE_4][4] = FALSE;
				}
				else
				{
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetBackColor(LIGHTGREEN);
					g_prcMain.bCalibrationComplete[NOZZLE_4][4] = TRUE;
				}
			}
			else
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Select Error"));
				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Select Error"), TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
				return;
			}
		}
		break;
	case IDC_EBTN_CAL_BALANCE_ZERO_RESET2:
		{
			if(		(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
				||	(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)	)
			{
				if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
				{
					CString strTemp = _T(""), strText = _T("");
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->GetWindowText(strTemp);
					double dCurWeight = atof(strTemp);
					double dDropPos = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_3].SPD_P_Teach.dDropBasePosition;
					double dSuctionPos = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_3].SPD_P_Teach.dSuctionPosition;
					double dTargetWeight = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_3].DropCondition.dTargetWeight;
					double dTargetTime = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_3].InitCondition.dTargetShotTime;

					double dNewSuctionPos = 0.0;
					dNewSuctionPos = dDropPos - ((dDropPos-dSuctionPos)*dTargetWeight/dCurWeight);

					double dCurTime = 0.0;
					dCurTime = (dDropPos-dSuctionPos)/g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_3].InitCondition.dShotSpeed;

					double dCurTagetTimeSpeed = 0.0;
					dCurTagetTimeSpeed = (dDropPos-dSuctionPos)/dTargetTime;

					double dNewTime = 0.0;
					dNewTime = (dDropPos-dNewSuctionPos)/g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_3].InitCondition.dShotSpeed;

					double dNewTargetTimeSpped = 0.0;
					dNewTargetTimeSpped = (dDropPos-dNewSuctionPos)/dTargetTime;

					strTemp.Format(_T("Target Weight: %.1f // Current Weight: %.1f\n"), dTargetWeight, dCurWeight);
					strText += strTemp;

					strTemp.Format(_T("Target Time: %.1f // Current Speed: %.1f\n"), dTargetTime, g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_3].InitCondition.dShotSpeed);
					strText += strTemp;

					strTemp.Format(_T("Current SuctionPos: %.1f // New SuctionPos: %.1f\n"), dSuctionPos, dNewSuctionPos);
					strText += strTemp;

					strTemp.Format(_T("[Same Speed] Current Time: %.1f // New Time: %.1f\n"), dCurTime, dNewTime);
					strText += strTemp;

					strTemp.Format(_T("Current Target Speed: %.1f // New Target Speed: %.1f\n"), dCurTagetTimeSpeed, dNewTargetTimeSpped);
					strText += strTemp;

					AfxMessageBox(strText);
				}
				else
				{
					CString strTemp = _T(""), strText = _T("");
					((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->GetWindowText(strTemp);
					double dCurWeight = atof(strTemp);
					double dDropPos = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_4].SPD_P_Teach.dDropBasePosition;
					double dSuctionPos = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_4].SPD_P_Teach.dSuctionPosition;
					double dTargetWeight = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_4].DropCondition.dTargetWeight;
					double dTargetTime = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_4].InitCondition.dTargetShotTime;

					double dNewSuctionPos = 0.0;
					dNewSuctionPos = dDropPos - ((dDropPos-dSuctionPos)*dTargetWeight/dCurWeight);

					double dCurTime = 0.0;
					dCurTime = (dDropPos-dSuctionPos)/g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_4].InitCondition.dShotSpeed;

					double dCurTagetTimeSpeed = 0.0;
					dCurTagetTimeSpeed = (dDropPos-dSuctionPos)/dTargetTime;

					double dNewTime = 0.0;
					dNewTime = (dDropPos-dNewSuctionPos)/g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_4].InitCondition.dShotSpeed;

					double dNewTargetTimeSpped = 0.0;
					dNewTargetTimeSpped = (dDropPos-dNewSuctionPos)/dTargetTime;

					strTemp.Format(_T("Target Weight: %.1f // Current Weight: %.1f\n"), dTargetWeight, dCurWeight);
					strText += strTemp;

					strTemp.Format(_T("Target Time: %.1f // Current Speed: %.1f\n"), dTargetTime, g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_4].InitCondition.dShotSpeed);
					strText += strTemp;

					strTemp.Format(_T("Current SuctionPos: %.1f // New SuctionPos: %.1f\n"), dSuctionPos, dNewSuctionPos);
					strText += strTemp;

					strTemp.Format(_T("[Same Speed] Current Time: %.1f // New Time: %.1f\n"), dCurTime, dNewTime);
					strText += strTemp;

					strTemp.Format(_T("Current Target Speed: %.1f // New Target Speed: %.1f\n"), dCurTagetTimeSpeed, dNewTargetTimeSpped);
					strText += strTemp;

					AfxMessageBox(strText);
				}
// 				if(!g_pDevice_CommBalance[1].SetZeroReset())
// 				{
// 					CString strTemp;
// 					strTemp.Format(_T("Balance Zero Reset Error"));
// 					g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strTemp);
// 					return;
// 				}
// 				else
// 				{
// 					AfxMessageBox(_T("Reset SUccess"));
// 				}
			}
			else
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Select Error"));	
				return;
			}
		}
		break;
	default:
		break;
	}

// 	BOOL bCalOk = TRUE;
// 	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
// 	{
// 		if(g_prcMain.bCalibrationComplete[iHeadNo][2] != TRUE)
// 		{
// 			bCalOk = FALSE;
// 		}
// 	}
// 
// 	if(bCalOk != TRUE)
// 	{
// 
// 	}
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceModeChange()
{
	CString strTemp = _T("");

	GetDlgItemText(IDC_EBTN_CAL_BALANCE_MODE_AUTO, strTemp);
	if(strTemp == _T("Auto Mode"))
	{
		m_bBalanceManualModeOn = TRUE;
		GetDlgItem(IDC_EBTN_CAL_BALANCE_MODE_AUTO)->SetWindowText(_T("Manual Mode"));

		((CBtnEnh *)GetDlgItem(IDC_EBTN_CAL_AUTO_BALANCE))->EnableWindow(FALSE);
		((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetClickable(TRUE);
		((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetClickable(TRUE);
	}
	else
	{
		m_bBalanceManualModeOn = FALSE;
		GetDlgItem(IDC_EBTN_CAL_BALANCE_MODE_AUTO)->SetWindowText(_T("Auto Mode"));
		
		((CBtnEnh *)GetDlgItem(IDC_EBTN_CAL_AUTO_BALANCE))->EnableWindow(TRUE);
		((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetClickable(FALSE);
		((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetClickable(FALSE);
	}
}

void CDlg_HandlerHandlerDispSetting::ClickEbtnCalBalanceMeasureEdit()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();


	if(!m_bBalanceManualModeOn)
	{		return;		}

	if(		g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE
		&&	g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Head Select Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP:
		{
			if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE)
			{		return;			}

			int iHeadNo = 0;
			(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE) ? iHeadNo = NOZZLE_1 : iHeadNo = NOZZLE_2;
			
			CDlg_TenKey m_Dlg_TenKey;
			((CBtnEnh *)GetDlgItem(nIDEvent))->GetWindowText(m_Dlg_TenKey.m_strOldData);
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				CString strNewData = m_Dlg_TenKey.m_strNewData;		
				
				CDlgManualBalanceSetting Dlg_ManualBalance;
				Dlg_ManualBalance.m_iHeadNo = iHeadNo;
				Dlg_ManualBalance.m_dCurrentMeausredata = atof(strNewData);
				Dlg_ManualBalance.DoModal();
				
				((CBtnEnh *)GetDlgItem(nIDEvent))->SetWindowText(strNewData);

				if(iHeadNo == NOZZLE_1)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_LASTDATA_H1))->SetWindowText(strNewData);	}
				else
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_LASTDATA_H2))->SetWindowText(strNewData);	}

				if(Dlg_ManualBalance.m_bSpecIn == TRUE)
				{	
					((CBtnEnh *)GetDlgItem(nIDEvent))->SetBackColor(LIGHTGREEN_1);	
					g_pDevice_UserData->m_dBalanceLastValue[iHeadNo] = atof(strNewData);	
					g_prcMain.bCalibrationComplete[iHeadNo][4] = TRUE;
				}
				else
				{	
					((CBtnEnh *)GetDlgItem(nIDEvent))->SetBackColor(LIGHTRED);	
					g_pDevice_UserData->m_dBalanceLastValue[iHeadNo] = 0.0;
					g_prcMain.bCalibrationComplete[iHeadNo][4] = FALSE;
				}
			}
			else
			{
				((CBtnEnh *)GetDlgItem(nIDEvent))->SetWindowText(_T("0.0"));
				//Balance Last 값 Backup
				g_pDevice_UserData->m_dBalanceLastValue[iHeadNo] = 0.0;
				g_prcMain.bCalibrationComplete[iHeadNo][4] = FALSE;
			}

			pView->Display_DropData(1, iHeadNo, g_pDevice_UserData->m_dBalanceLastValue[iHeadNo]);
		}
		break;
	case IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2:
		{
			if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
			{		return;			}

			int iHeadNo = 0;
			(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE) ? iHeadNo = NOZZLE_3 : iHeadNo = NOZZLE_4;

			CDlg_TenKey m_Dlg_TenKey;
			((CBtnEnh *)GetDlgItem(nIDEvent))->GetWindowText(m_Dlg_TenKey.m_strOldData);
			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				CString strNewData = m_Dlg_TenKey.m_strNewData;

				CDlgManualBalanceSetting Dlg_ManualBalance;
				Dlg_ManualBalance.m_iHeadNo = iHeadNo;
				Dlg_ManualBalance.m_dCurrentMeausredata = atof(strNewData);
				Dlg_ManualBalance.DoModal();

				((CBtnEnh *)GetDlgItem(nIDEvent))->SetWindowText(strNewData);

				if(iHeadNo == NOZZLE_3)
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_LASTDATA_H3))->SetWindowText(strNewData);	}
				else
				{	((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_LASTDATA_H4))->SetWindowText(strNewData);	}

				if(Dlg_ManualBalance.m_bSpecIn == TRUE)
				{	
					((CBtnEnh *)GetDlgItem(nIDEvent))->SetBackColor(LIGHTGREEN_1);	
					g_pDevice_UserData->m_dBalanceLastValue[iHeadNo] = atof(strNewData);
					g_prcMain.bCalibrationComplete[iHeadNo][4] = TRUE;
				}
				else
				{	
					((CBtnEnh *)GetDlgItem(nIDEvent))->SetBackColor(LIGHTRED);	
					g_pDevice_UserData->m_dBalanceLastValue[iHeadNo] = 0.0;
					g_prcMain.bCalibrationComplete[iHeadNo][4] = FALSE;
				}
			}
			else
			{
				((CBtnEnh *)GetDlgItem(nIDEvent))->SetWindowText(_T("0.0"));
				//Balance Last 값 Backup
				g_pDevice_UserData->m_dBalanceLastValue[iHeadNo] = 0.0;
				g_prcMain.bCalibrationComplete[iHeadNo][4] = FALSE;
			}

			pView->Display_DropData(1, iHeadNo, g_pDevice_UserData->m_dBalanceLastValue[iHeadNo]);
		}
		break;
	default:
		break;
	}
}

void CDlg_HandlerHandlerDispSetting::BubbleRemovalSeq()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	CString strLog = _T("");
	CString strErrMsg = _T("");
	CTime StartTime;
	int nBubbleCnt = 0;

	while(m_bSeqStart)
	{
		switch(m_nSeqStep)
		{
		case 0:
			{
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_COUNT))->SetWindowText(_T("0"));

				BOOL bInterlockCheck = TRUE;
				for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
				{
					if(g_prcMain.m_bUseHeadSelect[iHeadNo] != TRUE)
					{		continue;		}

					if(		(g_bflagProcessOrgSPD[iHeadNo][0] != TRUE)
						||	(g_bflagProcessOrgSPD[iHeadNo][1] != TRUE)
						||	(g_pDevice_Part->Check_SPD_PumpDetect(iHeadNo) != TRUE)	
						||	(g_pDevice_Part->Check_SPD_Piston_CYL_Pos(iHeadNo, CYL_UP_POS, FALSE) != TRUE)	)
					{		bInterlockCheck = FALSE;	}
				}

				if(bInterlockCheck == TRUE)
				{		m_nSeqStep++;			}
				else
				{		m_nSeqStep = 99;		}				
			}
			break;
		case 1:
			{
				
				//현재 위치 확인 후 케이스 별로 진행
				long lPAxisNo[NOZZLE_MAX] = {SPD_AXIS_P1, SPD_AXIS_P2, SPD_AXIS_P3, SPD_AXIS_P4};
				double dPos[NOZZLE_MAX] = {0.0, };
				BOOL bDIspensingStatus = TRUE;

				for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
				{
					if(g_prcMain.m_bUseHeadSelect[iHeadNo] != TRUE)
					{		continue;		}

					g_pDeviceFAS_PR->GetActualPos(lPAxisNo[iHeadNo], &dPos[iHeadNo]);

					if(dPos[iHeadNo] < g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dDropBasePosition-10)
					{		bDIspensingStatus = FALSE;		}
				}

				//--------------------------------------------------------------------
				//Head Error가 1개라도 있을경우 에러로 처리
				for(int i = 0; i < NOZZLE_MAX; i++)
				{
					if(g_prcMain.m_bUseHeadSelect[i] != TRUE)
					{		continue;		}

					if(g_prcMain.m_bHeadError[i] == TRUE)
					{
						strErrMsg.Format(_T("Head[%d] Dispensing Shot Error"), i+1);
						m_nSeqStep = 99;
						break;
					}
				}

				if(m_nSeqStep == 99)
				{		break;		}

				//--------------------------------------------------------------------
				//Dispensing 위치가 아닌 Head가 하나라도 있으면 Dispensing Start
				if(bDIspensingStatus != TRUE)
				{
					//Dispensing Shot
					g_pDevice_Part->Dispensing_Start_SPD(TRUE, TRUE, FALSE);
					Sleep(100);
 					break;
				}

				m_nSeqStep++;
			}
			break;
		case 2:
			{
				strLog.Format(_T("%d"), nBubbleCnt);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_COUNT))->SetWindowText(strLog);

				// Bubble 위치 상승
				g_pDevice_Part->Suction_Start_SPD(TRUE, TRUE);

				//--------------------------------------------------------------------
				//Head Error가 1개라도 있을경우 에러로 처리
				for(int i = 0; i < NOZZLE_MAX; i++)
				{
					if(g_prcMain.m_bUseHeadSelect[i] != TRUE)
					{		continue;		}

					if(g_prcMain.m_bHeadError[i] == TRUE)
					{
						strErrMsg.Format(_T("Head[%d] SPD Suction Error"), i+1);
						m_nSeqStep = 99;
						break;
					}
				}

				if(m_nSeqStep == 99)
				{		break;		}
				//----------------------------------------------------------------------


				//////////////////////////////////////////////////////////////////////////
				StartTime = CTime::GetCurrentTime();
				m_nSeqStep++;
			}
			break;
		case 3:	
			{
				if(g_pDevice_UserData->m_TesterTeach.System_Setting.bUseOldPumpType == TRUE)
				{
					//Wait 5Sec
					CTime CurrentTime = CTime::GetCurrentTime();
					CTimeSpan dCurSecond = CurrentTime - StartTime;
					if(dCurSecond.GetTotalSeconds() < 10)
					{		break;		}
				}
				
				m_nSeqStep++;
			}
			break;
		case 4:
			{
				//Dispensing Shot
				g_pDevice_Part->Dispensing_Start_SPD(TRUE, TRUE, FALSE);

				//--------------------------------------------------------------------
				//Head Error가 1개라도 있을경우 에러로 처리
				for(int i = 0; i < NOZZLE_MAX; i++)
				{
					if(g_prcMain.m_bUseHeadSelect[i] != TRUE)
					{		continue;		}

					if(g_prcMain.m_bHeadError[i] == TRUE)
					{
						strErrMsg.Format(_T("Head[%d] SPD Dispensing Error"), i+1);
						m_nSeqStep = 99;
						break;
					}
				}

				if(m_nSeqStep == 99)
				{		break;		}
				//----------------------------------------------------------------------

				strLog.Format(_T("%d"), nBubbleCnt+1);
				((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_COUNT))->SetWindowText(strLog);

				StartTime = CTime::GetCurrentTime();

				m_nSeqStep++;
			}
			break;
		case 5:
			{
				CTime CurrentTime = CTime::GetCurrentTime();
				if(CurrentTime - StartTime < 2)
				{		break;			}

				//Count Check
				int nMaxCount = 0;
				for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
				{
					if(g_prcMain.m_bUseHeadSelect[iHeadNo] != TRUE)
					{		continue;		}

					nMaxCount = max(nMaxCount, g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nSupplyCount);
				}

				if(nBubbleCnt < nMaxCount-1)
				{
					nBubbleCnt++;
					m_nSeqStep = 2;
					break;
				}

				m_nSeqStep++;
			}
			break;
		case 6:
			{
				//Bubble 제거 완료시 Suction 위치로 충전 후 종료
				g_pDevice_Part->Suction_Start_SPD(TRUE);

				//--------------------------------------------------------------------
				//Head Error가 1개라도 있을경우 에러로 처리
				for(int i = 0; i < NOZZLE_MAX; i++)
				{
					if(g_prcMain.m_bUseHeadSelect[i] != TRUE)
					{		continue;		}

					if(g_prcMain.m_bHeadError[i] == TRUE)
					{
						strErrMsg.Format(_T("Head[%d] SPD Suction Error"), i+1);
						m_nSeqStep = 99;
						break;
					}
				}

				if(m_nSeqStep == 99)
				{		break;		}
				//----------------------------------------------------------------------

				m_nSeqStep = 100;
			}
			break;
		case 99:
			{
				g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE);

				for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
				{
					if(g_prcMain.m_bUseHeadSelect[iHeadNo] != TRUE)
					{		continue;		}

					g_prcMain.bCalibrationComplete[iHeadNo][3] = FALSE;
				}

				//ERROR
				
				m_bSeqStart = FALSE;
				((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_TIME))->SetBackColor(LIGHTRED);

				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(strErrMsg, TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();				
			}
			break;
		case 100:
			{
				g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE);

				for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
				{
					if(g_prcMain.m_bUseHeadSelect[iHeadNo] != TRUE)
					{		continue;		}

					g_prcMain.bCalibrationComplete[iHeadNo][3] = TRUE;
				}

				//END
				m_bSeqStart = FALSE;
				((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_CAL_BUBBLE_TIME))->SetBackColor(LIGHTGREEN_1);
			}
			break;
		default:
			break;
		}
	
		pFrame->XSleep(10);
	}

	m_nSeqStep = 0;
}

void CDlg_HandlerHandlerDispSetting::AutoBalanceSeq()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	CString strErrMsg = _T("");
	CTime StartTime;
	int nHeadType = 0;	//0: H1,H3 //1: H2,H4

	while(m_bSeqStart)
	{
		switch(m_nSeqStep)
		{
		case 0:
			{
				//Head Type Check
				if(nHeadType == 0)
				{
					if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE)
					{
						nHeadType++;
						break;
					}
				}
				else if(nHeadType == 1)
				{
					if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE && g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
					{
						nHeadType++;
						break;
					}
				}
				else
				{
					//종료
					m_nSeqStep = 100;
					break;
				}

				//Head Type 중 사용하는 Head 가 있을 경우 아래 작업 진행
				m_nSeqStep++;
			}
			break;
		case 1:
			{
				//Z축 UP
				if(!g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
				{
					strErrMsg.Format(_T("Head Z Move Up Error"));
					m_nSeqStep = 99;
					break;
				}

				m_nSeqStep++;
			}
			break;
		case 2:
			{
				//X, Y축 Move
				if(!g_pDevice_Part->Head_XY_Move_Bal_Measure_Pos(m_iHeadNo, nHeadType, TRUE))
				{
					strErrMsg.Format(_T("Head XY Move Balance Position Error"));
					m_nSeqStep = 99;
					break;
				}

				m_nSeqStep++;
			}
			break;
		case 3:
			{
				double dXCurPos = 0.0, dYCurPos = 0.0;
				//Z축 Down
				if(nHeadType == 0)
				{
					//위치 확인
					dXCurPos = g_pDevice_Motion->GetActualPos(HEAD_X_A);
					dYCurPos = g_pDevice_Motion->GetActualPos(HEAD_Y_A);
					if(		fabs(dXCurPos - g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].BAL_MEASURE_POS_H1H3) > 0.01
						||	fabs(dYCurPos - g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].BAL_MEASURE_POS_H1H3) > 0.01	)
					{
						strErrMsg.Format(_T("Head Z Move Down Interlock XY Position Error"));
						m_nSeqStep = 99;
						break;
					}

					if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_1] != TRUE && g_prcMain.m_bHeadError[NOZZLE_1] != TRUE)
					{
						if(!g_pDevice_Part->Head_Z_Move_Bal_Measure_Pos(NOZZLE_1, FALSE))
						{

							strErrMsg.Format(_T("Head Z Move H1 Balance Position Error"));
							m_nSeqStep = 99;
							break;
						}
					}

					if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_3] != TRUE && g_prcMain.m_bHeadError[NOZZLE_3] != TRUE)
					{
						if(!g_pDevice_Part->Head_Z_Move_Bal_Measure_Pos(NOZZLE_3, FALSE))
						{
							strErrMsg.Format(_T("Head Z Move H3 Balance Position Error"));
							m_nSeqStep = 99;
							break;
						}
					}
				}

				if(nHeadType == 1)
				{
					//위치 확인
					dXCurPos = g_pDevice_Motion->GetActualPos(HEAD_X_A);
					dYCurPos = g_pDevice_Motion->GetActualPos(HEAD_Y_A);
					if(		fabs(dXCurPos - g_pDevice_UserData->m_TesterTeach.Head_X_Teach[0].BAL_MEASURE_POS_H2H4) > 0.01
						||	fabs(dYCurPos - g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[0].BAL_MEASURE_POS_H2H4) > 0.01	)
					{
						strErrMsg.Format(_T("Head Z Move Down Interlock XY Position Error"));
						m_nSeqStep = 99;
						break;
					}

					if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_2] != TRUE && g_prcMain.m_bHeadError[NOZZLE_2] != TRUE)
					{
						if(!g_pDevice_Part->Head_Z_Move_Bal_Measure_Pos(NOZZLE_2, FALSE))
						{

							strErrMsg.Format(_T("Head Z Move H2 Balance Position Error"));
							m_nSeqStep = 99;
							break;
						}
					}

					if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_4] != TRUE && g_prcMain.m_bHeadError[NOZZLE_4] != TRUE)
					{
						if(!g_pDevice_Part->Head_Z_Move_Bal_Measure_Pos(NOZZLE_4, FALSE))
						{
							strErrMsg.Format(_T("Head Z Move H4 Balance Position Error"));
							m_nSeqStep = 99;
							break;
						}
					}
				}

				//////////////////////////////////////////////////////////////////////////
				StartTime = CTime::GetCurrentTime();

				m_nSeqStep++;
			}
			break;
		case 4:
			{
				CTime CurrentTime = CTime::GetCurrentTime();

				if(CurrentTime - StartTime > 10)
				{
					strErrMsg.Format(_T("Head Z Motion Done Check TimeOut Error"));
					m_nSeqStep = 99;
					break;
				}

				BOOL bMotionDoneOk = TRUE;
				if(nHeadType == 0)
				{
					if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_1] != TRUE && g_prcMain.m_bHeadError[NOZZLE_1] != TRUE)
					{
						if(g_pDevice_Motion->CheckMotionDone(HEAD_Z1_A) != TRUE)
						{			break;			}
					}

					if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_3] != TRUE && g_prcMain.m_bHeadError[NOZZLE_3] != TRUE)
					{
						if(g_pDevice_Motion->CheckMotionDone(HEAD_Z3_A) != TRUE)
						{			break;			}
					}
				}

				if(nHeadType == 1)
				{
					if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_2] != TRUE && g_prcMain.m_bHeadError[NOZZLE_2] != TRUE)
					{
						if(g_pDevice_Motion->CheckMotionDone(HEAD_Z2_A) != TRUE)
						{			break;			}
					}

					if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_4] != TRUE && g_prcMain.m_bHeadError[NOZZLE_4] != TRUE)
					{
						if(g_pDevice_Motion->CheckMotionDone(HEAD_Z4_A) != TRUE)
						{			break;			}
					}
				}

				Sleep(100);

				//////////////////////////////////////////////////////////////////////////
				//Next Seq
				m_nSeqStep++;
			}
			break;
		case 5:	//여기서부터 Repeat
			{
				//Balance Zero Set
				if(nHeadType == 0)
				{
					if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_1] != TRUE && g_prcMain.m_bHeadError[NOZZLE_1] != TRUE)
					{
						if(!g_pDevice_CommBalance[0].SetZeroData())
						{
							strErrMsg.Format(_T("Balance Zero Set Error"));
							m_nSeqStep = 99;
							break;
						}
						
						Sleep(100);
						double dValue = 0.0;	double dTagetWeight = 0.0;

						if(!g_pDevice_CommBalance[0].GetStableWeightValue(&dValue))
						{							
							strErrMsg.Format(_T("Balance#1 Get Data Error"));
							m_nSeqStep = 99;
							break;
						}

						//Display
						CString strVal = _T("");
						strVal.Format(_T("%.1f"), dValue*1000.0);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetWindowText(strVal);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetBackColor(LIGHTRED);
					}

					if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_3] != TRUE && g_prcMain.m_bHeadError[NOZZLE_3] != TRUE)
					{
						if(!g_pDevice_CommBalance[1].SetZeroData())
						{
							strErrMsg.Format(_T("Balance Zero Set Error"));
							m_nSeqStep = 99;
							break;
						}

						Sleep(100);
						double dValue = 0.0;	double dTagetWeight = 0.0;

						if(!g_pDevice_CommBalance[1].GetStableWeightValue(&dValue))
						{							
							strErrMsg.Format(_T("Balance#2 Get Data Error"));
							m_nSeqStep = 99;
							break;
						}

						//Display
						CString strVal = _T("");
						strVal.Format(_T("%.1f"), dValue*1000.0);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetWindowText(strVal);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetBackColor(LIGHTRED);
					}
				}
				else
				{
					if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE  && g_prcMain.m_bBalanceSpecOK[NOZZLE_2] != TRUE && g_prcMain.m_bHeadError[NOZZLE_2] != TRUE)
					{
						if(!g_pDevice_CommBalance[0].SetZeroData())
						{
							strErrMsg.Format(_T("Balance Zero Set Error"));
							m_nSeqStep = 99;
							break;
						}

						Sleep(100);
						double dValue = 0.0;	double dTagetWeight = 0.0;

						if(!g_pDevice_CommBalance[0].GetStableWeightValue(&dValue))
						{							
							strErrMsg.Format(_T("Balance#1 Get Data Error"));
							m_nSeqStep = 99;
							break;
						}

						//Display
						CString strVal = _T("");
						strVal.Format(_T("%.1f"), dValue*1000.0);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetWindowText(strVal);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetBackColor(LIGHTRED);
					}

					if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_4] != TRUE && g_prcMain.m_bHeadError[NOZZLE_4] != TRUE)
					{
						if(!g_pDevice_CommBalance[1].SetZeroData())
						{
							strErrMsg.Format(_T("Balance Zero Set Error"));
							m_nSeqStep = 99;
							break;
						}

						Sleep(100);
						double dValue = 0.0;	double dTagetWeight = 0.0;

						if(!g_pDevice_CommBalance[1].GetStableWeightValue(&dValue))
						{							
							strErrMsg.Format(_T("Balance#2 Get Data Error"));
							m_nSeqStep = 99;
							break;
						}

						//Display
						CString strVal = _T("");
						strVal.Format(_T("%.1f"), dValue*1000.0);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetWindowText(strVal);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetBackColor(LIGHTRED);
					}
				}

				//////////////////////////////////////////////////////////////////////////				
				StartTime = CTime::GetCurrentTime();
				m_nSeqStep++;
			}
			break;
		case 6:
			{
				CTime CurrentTime = CTime::GetCurrentTime();

				if(CurrentTime - StartTime < 2)			//Delay 2sec
				{		break;		}

				//-------------------------------------------

				//Suction 위치 이동
				m_dwStartTime = GetTickCount();
				m_bTimeStart[0] = TRUE;
				g_pDevice_Part->Suction_Start_SPD(TRUE, FALSE, nHeadType);
				m_bTimeStart[0] = FALSE;
				((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_CAL_SUCTION_TIME))->SetBackColor(LIGHTGREEN_1);
				
				//--------------------------------------------------------------------
				//Head Error가 1개라도 있을경우 에러로 처리
				for(int i = 0; i < NOZZLE_MAX; i++)
				{
					if(g_prcMain.m_bUseHeadSelect[i] != TRUE)
					{		continue;		}

					if(g_prcMain.m_bHeadError[i] == TRUE)
					{
						strErrMsg.Format(_T("Head[%d] SPD Suction Error"), i+1);
						m_nSeqStep = 99;
						break;
					}
				}

				if(m_nSeqStep == 99)
				{		break;		}
				//----------------------------------------------------------------------

				//////////////////////////////////////////////////////////////////////////
				StartTime = CTime::GetCurrentTime();
				m_nSeqStep++;
			}
			break;
		case 7:
			{
				if(g_pDevice_UserData->m_TesterTeach.System_Setting.bUseOldPumpType == TRUE)
				{
					CTimeSpan CurSecond = CTime::GetCurrentTime() - StartTime;
					if(CurSecond.GetSeconds() < 10)			//Delay 10sec
					{		break;		}
				}
				
				//-------------------------------------------

				m_dwStartTime = GetTickCount();
				m_bTimeStart[1] = TRUE;

				Sleep(100);
				g_pDevice_Part->Dispensing_Start_SPD(FALSE, TRUE, TRUE, nHeadType);

				//--------------------------------------------------------------------
				//Head Error가 1개라도 있을경우 에러로 처리
				for(int i = 0; i < NOZZLE_MAX; i++)
				{
					if(g_prcMain.m_bUseHeadSelect[i] != TRUE)
					{		continue;		}

					if(g_prcMain.m_bHeadError[i] == TRUE)
					{
						strErrMsg.Format(_T("Head[%d] SPD Dispensing Error"), i+1);
						m_nSeqStep = 99;
						break;
					}
				}

				if(m_nSeqStep == 99)
				{		break;		}
				//----------------------------------------------------------------------


				//////////////////////////////////////////////////////////////////////////			
				StartTime = CTime::GetCurrentTime();
				m_nSeqStep++;
			}
			break;
		case 8:	
			{
				CTime CurrentTime = CTime::GetCurrentTime();
				if(CurrentTime - StartTime > 60)			//Time Out 10sec
				{		
					strErrMsg.Format(_T("SPD Dispensing TimeOut"));
					m_nSeqStep = 99;
					break;
				}
				
				//DIspensing 한 축만 개별 DoneCheck
				if(nHeadType == 0)
				{
					if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_1] != TRUE && g_prcMain.m_bHeadError[NOZZLE_1] != TRUE)
					{
						double dPos = 0.0;
						g_pDeviceFAS_PR->GetActualPos(SPD_AXIS_P1, &dPos);

						if(		(g_pDeviceFAS_PR->GetAxisMotionEnd(SPD_AXIS_P1) != TRUE)
							||	(fabs(dPos-g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_1].SPD_P_Teach.dDropBasePosition) > 10) )
						{			break;			}
					}

					if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_3] != TRUE && g_prcMain.m_bHeadError[NOZZLE_3] != TRUE)
					{
						double dPos = 0.0;
						g_pDeviceFAS_PR->GetActualPos(SPD_AXIS_P3, &dPos);

						if(		(g_pDeviceFAS_PR->GetAxisMotionEnd(SPD_AXIS_P3) != TRUE)
							||	(fabs(dPos-g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_3].SPD_P_Teach.dDropBasePosition) > 10) )
						{			break;			}
					}
				}
				else
				{
					if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_2] != TRUE && g_prcMain.m_bHeadError[NOZZLE_2] != TRUE)
					{
						double dPos = 0.0;
						g_pDeviceFAS_PR->GetActualPos(SPD_AXIS_P2, &dPos);

						if(		(g_pDeviceFAS_PR->GetAxisMotionEnd(SPD_AXIS_P2) != TRUE)
							||	(fabs(dPos-g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_2].SPD_P_Teach.dDropBasePosition) > 10) )
						{			break;			}
					}

					if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE  && g_prcMain.m_bBalanceSpecOK[NOZZLE_4] != TRUE && g_prcMain.m_bHeadError[NOZZLE_4] != TRUE)
					{
						double dPos = 0.0;
						g_pDeviceFAS_PR->GetActualPos(SPD_AXIS_P4, &dPos);

						if(		(g_pDeviceFAS_PR->GetAxisMotionEnd(SPD_AXIS_P4) != TRUE)
							||	(fabs(dPos-g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[NOZZLE_4].SPD_P_Teach.dDropBasePosition) > 10) )
						{			break;			}
					}
				}

				m_bTimeStart[1] = FALSE;
				((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_CAL_DISPENSING_TIME))->SetBackColor(LIGHTGREEN_1);

				//////////////////////////////////////////////////////////////////////////
				//Next Seq
				StartTime = CTime::GetCurrentTime();

				m_nSeqStep++;
			}
			break;
		case 9:
			{
				CTimeSpan CurSecond = CTime::GetCurrentTime() - StartTime;
				if(CurSecond.GetSeconds() < 8)
				{			break;			}

				//////////////////////////////////////////////////////////////////////////
				//Balance 측정
				double dValue = 0.0;
				if(nHeadType == 0)
				{
					if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_1] != TRUE && g_prcMain.m_bHeadError[NOZZLE_1] != TRUE)
					{
						if(!g_pDevice_CommBalance[0].GetStableWeightValue(&dValue))
						{							
							strErrMsg.Format(_T("Balance#1 Get Data Error"));
							m_nSeqStep = 99;
							break;
						}

						//Display
						CString strVal = _T("");
						strVal.Format(_T("%.1f"), dValue*1000.0);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetWindowText(strVal);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_LASTDATA_H1))->SetWindowText(strVal);
					}

					if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_3] != TRUE && g_prcMain.m_bHeadError[NOZZLE_3] != TRUE)
					{
						if(!g_pDevice_CommBalance[1].GetStableWeightValue(&dValue))
						{							
							strErrMsg.Format(_T("Balance#2 Get Data Error"));
							m_nSeqStep = 99;
							break;
						}

						//Display
						CString strVal = _T("");
						strVal.Format(_T("%.1f"), dValue*1000.0);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetWindowText(strVal);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_LASTDATA_H3))->SetWindowText(strVal);
					}
				}
				else
				{
					if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_2] != TRUE && g_prcMain.m_bHeadError[NOZZLE_2] != TRUE)
					{
						if(!g_pDevice_CommBalance[0].GetStableWeightValue(&dValue))
						{							
							strErrMsg.Format(_T("Balance#1 Get Data Error"));
							m_nSeqStep = 99;
							break;
						}

						//Display
						CString strVal = _T("");
						strVal.Format(_T("%.1f"), dValue*1000.0);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP))->SetWindowText(strVal);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_LASTDATA_H2))->SetWindowText(strVal);
					}

					if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE	&& g_prcMain.m_bBalanceSpecOK[NOZZLE_4] != TRUE && g_prcMain.m_bHeadError[NOZZLE_4] != TRUE)
					{
						if(!g_pDevice_CommBalance[1].GetStableWeightValue(&dValue))
						{							
							strErrMsg.Format(_T("Balance#2 Get Data Error"));
							m_nSeqStep = 99;
							break;
						}

						//Display
						CString strVal = _T("");
						strVal.Format(_T("%.1f"), dValue*1000.0);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2))->SetWindowText(strVal);
						((CBtnEnh *)GetDlgItem(IDC_ELBL_VIEW_CAL_BALANCE_LASTDATA_H4))->SetWindowText(strVal);
					}
				}

				//////////////////////////////////////////////////////////////////////////
				
				m_nSeqStep++;
			}
			break;
		case 10:
			{
				//////////////////////////////////////////////////////////////////////////
				//Spec In Out 판정
				CString strTemp = _T(""), strText = _T("");				
				//---------------------------------------------------------------------		
				if(nHeadType == 0)
				{
					int nHeadIndex[2] = {NOZZLE_1, NOZZLE_3};
					UINT nID_Label[2] = {IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP, IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2};
					double dCurWeight = 0.0;		double dDropPos = 0.0;			double dSuctionPos = 0.0;
					double dTargetWeight = 0.0;		double dTargetSpecIn = 0.0;		double dTargetTime = 0.0;
				
					for(int i = 0; i < 2; i++)
					{
						int iHeadNo = nHeadIndex[i];
						if(		(g_prcMain.m_bUseHeadSelect[iHeadNo] == TRUE) 
							&&	(g_prcMain.m_bHeadError[iHeadNo] != TRUE) 
							&&	(g_prcMain.m_bBalanceSpecOK[iHeadNo] != TRUE)	)
						{
							((CBtnEnh *)GetDlgItem(nID_Label[i]))->GetWindowText(strTemp);
							dCurWeight = atof(strTemp);

							if(dCurWeight <= 0.0)
							{
								g_prcMain.m_bHeadError[iHeadNo] = TRUE;
								continue;
							}

							dDropPos	= g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dDropBasePosition;
							dSuctionPos	= g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dSuctionPosition;
							dTargetWeight = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetWeight;
							dTargetTime = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dTargetShotTime;

							//SpecIn Check
							dTargetSpecIn = dTargetWeight * g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetError*0.01;

							if(fabs(dTargetWeight - dCurWeight) < dTargetSpecIn)
							{
								//Spec In
								((CBtnEnh *)GetDlgItem(nID_Label[i]))->SetBackColor(LIGHTGREEN_1);
								g_prcMain.m_bBalanceSpecOK[iHeadNo] = TRUE;
								g_prcMain.bCalibrationComplete[iHeadNo][4] = TRUE;

								//////////////////////////////////////////////////////////////////////////
								//Shot Speed는 현재 위치 기준으로 Time 만 다시 Save
								double dCurrentSuctionPos = 0.0;
								dCurrentSuctionPos = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dSuctionPosition;

								double dNewTargetTimeSpped = 0.0;
								dNewTargetTimeSpped = (dDropPos-dCurrentSuctionPos)/dTargetTime;

								//SPD Parameter 저장
								pDoc->m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dShotSpeed = dNewTargetTimeSpped;

								if(!pDoc->SaveRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_SPD_FILE))
								{
									strErrMsg.Format(_T("SPD Save Error"));
									m_nSeqStep = 99;	//for문 나감
									break;
								}
								//////////////////////////////////////////////////////////////////////////

								//Balance Last 값 Backup
								g_pDevice_UserData->m_dBalanceLastValue[iHeadNo] = dCurWeight;
							}
							else
							{
								//Spec Out
								((CBtnEnh *)GetDlgItem(nID_Label[i]))->SetBackColor(LIGHTRED);
								g_prcMain.m_bBalanceSpecOK[iHeadNo] = FALSE;

								g_pDevice_UserData->m_dBalanceLastValue[iHeadNo] = 0.0;
								g_prcMain.bCalibrationComplete[iHeadNo][4] = FALSE;

								//확인 메세지 ---------
								CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
								strTemp.Format(_T("Head[%d][CurWeight:%.1f][T.Weight:%.1f]\nDo you want to continue ?"), iHeadNo+1, dCurWeight, dTargetWeight);
								Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, TRUE, 0.0, 0.0);
								Dlg_MessageBox_Normal.DoModal();


								if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
								{
									m_nSeqStep = 99;	//for문 나감
									break;
								}

								//계속 진행 ---------
								//신규 포지션 계산
								double dNewSuctionPos = 0.0;
								dNewSuctionPos = dDropPos - ((dDropPos-dSuctionPos)*dTargetWeight/dCurWeight);

								double dNewTargetTimeSpped = 0.0;
								dNewTargetTimeSpped = (dDropPos-dNewSuctionPos)/dTargetTime; 

								//SPD Parameter 저장
								pDoc->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dSuctionPosition = dNewSuctionPos;
								pDoc->m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dShotSpeed = dNewTargetTimeSpped;

								if(!pDoc->SaveRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_SPD_FILE))
								{
									strErrMsg.Format(_T("SPD Save Error"));
									m_nSeqStep = 99;	//for문 나감
									break;
								}
							}
						}
					}

					//////////////////////////////////////////////////////////////////////////
					if(m_nSeqStep == 99)	{	strErrMsg.Format(_T("User Canceled"));	break;		}

					if(g_prcMain.m_bHeadError[NOZZLE_1] == TRUE)
					{	strErrMsg.Format(_T("Head_1 SPD Pump Error")); m_nSeqStep = 99; break;	}

					if(g_prcMain.m_bHeadError[NOZZLE_3] == TRUE)
					{	strErrMsg.Format(_T("Head_3 SPD Pump Error")); m_nSeqStep = 99; break;	}
					//////////////////////////////////////////////////////////////////////////

					if(		((g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_1] == TRUE) &&	(g_prcMain.m_bUseHeadSelect[NOZZLE_3] != TRUE))
						||	((g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_3] == TRUE) &&	(g_prcMain.m_bUseHeadSelect[NOZZLE_1] != TRUE))
						||	(	(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_1] == TRUE)
							&&	(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_3] == TRUE))	 )						
					{
						//종료
						nHeadType++;	//다음 타입 확인
						m_nBalanceMeasureCount = 0;
						m_nSeqStep = 0;
						break;
					}
					else
					{
						//Cycle Count 확인 후 Repeat
						BOOL bRepeatOk = FALSE;
						for(int i = 0; i < 2; i++)
						{
							int iHeadNo = nHeadIndex[i];
							if(m_nBalanceMeasureCount < g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nMeasureCycle)
							{
								bRepeatOk = TRUE;
							}
						}
						
						if(bRepeatOk)
						{
							m_nBalanceMeasureCount++;
							m_nSeqStep = 0;
							break;
						}
						else
						{
							strErrMsg.Format(_T("Balance Measure Count Over cnt:%d"), m_nBalanceMeasureCount+1);
							m_nSeqStep = 99;
							break;
						}
					}
				}
				else
				{
					int nHeadIndex[2] = {NOZZLE_2, NOZZLE_4};
					UINT nID_Label[2] = {IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP, IDC_ELBL_VIEW_CAL_BALANCE_CURRENT_DROP2};
					double dCurWeight = 0.0;		double dDropPos = 0.0;			double dSuctionPos = 0.0;
					double dTargetWeight = 0.0;		double dTargetSpecIn = 0.0;		double dTargetTime = 0.0;

					for(int i = 0; i < 2; i++)
					{
						int iHeadNo = nHeadIndex[i];
						if(		(g_prcMain.m_bUseHeadSelect[iHeadNo] == TRUE)
							&&	(g_prcMain.m_bHeadError[iHeadNo] != TRUE)
							&&	(g_prcMain.m_bBalanceSpecOK[iHeadNo] != TRUE)	)
						{
							((CBtnEnh *)GetDlgItem(nID_Label[i]))->GetWindowText(strTemp);
							dCurWeight = atof(strTemp);

							if(dCurWeight <= 0.0)
							{
								g_prcMain.m_bHeadError[iHeadNo] = TRUE;
								continue;
							}

							dDropPos		= g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dDropBasePosition;
							dSuctionPos	= g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dSuctionPosition;
							dTargetWeight = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetWeight;
							dTargetTime = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dTargetShotTime;

							//SpecIn Check
							dTargetSpecIn = dTargetWeight * g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetError*0.01;

							if(fabs(dTargetWeight - dCurWeight) < dTargetSpecIn)
							{
								//Spec In
								((CBtnEnh *)GetDlgItem(nID_Label[i]))->SetBackColor(LIGHTGREEN_1);
								g_prcMain.m_bBalanceSpecOK[iHeadNo] = TRUE;
								g_prcMain.bCalibrationComplete[iHeadNo][4] = TRUE;

								//////////////////////////////////////////////////////////////////////////
								//Shot Speed는 현재 위치 기준으로 Time 만 다시 Save
								double dCurrentSuctionPos = 0.0;
								dCurrentSuctionPos = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dSuctionPosition;

								double dNewTargetTimeSpped = 0.0;
								dNewTargetTimeSpped = (dDropPos-dCurrentSuctionPos)/dTargetTime;

								//SPD Parameter 저장
								pDoc->m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dShotSpeed = dNewTargetTimeSpped;

								if(!pDoc->SaveRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_SPD_FILE))
								{
									strErrMsg.Format(_T("SPD Save Error"));
									m_nSeqStep = 99;	//for문 나감
									break;
								}
								//////////////////////////////////////////////////////////////////////////

								//Balance Last 값 Backup
								g_pDevice_UserData->m_dBalanceLastValue[iHeadNo] = dCurWeight;
							}
							else
							{
								//Spec Out
								((CBtnEnh *)GetDlgItem(nID_Label[i]))->SetBackColor(LIGHTRED);
								g_prcMain.m_bBalanceSpecOK[iHeadNo] = FALSE;
								g_prcMain.bCalibrationComplete[iHeadNo][4] = FALSE;

								g_pDevice_UserData->m_dBalanceLastValue[iHeadNo] = 0.0;

								//확인 메세지 ---------
								CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
								strTemp.Format(_T("Head[%d][CurWeight:%.1f][T.Weight:%.1f]\nDo you want to continue ?"), iHeadNo+1, dCurWeight, dTargetWeight);
								Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, TRUE, 0.0, 0.0);
								Dlg_MessageBox_Normal.DoModal();


								if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
								{
									m_nSeqStep = 99;	//for문 나감
									break;
								}

								//계속 진행 ---------

								//신규 포지션 계산
								double dNewSuctionPos = 0.0;
								dNewSuctionPos = dDropPos - ((dDropPos-dSuctionPos)*dTargetWeight/dCurWeight);

								double dNewTargetTimeSpped = 0.0;
								dNewTargetTimeSpped = (dDropPos-dNewSuctionPos)/dTargetTime; 

								//SPD Parameter 저장
								pDoc->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dSuctionPosition = dNewSuctionPos;
								pDoc->m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dShotSpeed = dNewTargetTimeSpped;

								if(!pDoc->SaveRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_SPD_FILE))
								{
									strErrMsg.Format(_T("SPD Save Error"));
									m_nSeqStep = 99;
									break;
								}
							}
						}
					}

					//////////////////////////////////////////////////////////////////////////
					if(m_nSeqStep == 99)	{	strErrMsg.Format(_T("User Canceled"));	break;		}

					if(g_prcMain.m_bHeadError[NOZZLE_2] == TRUE)
					{	strErrMsg.Format(_T("Head_2 SPD Pump Error")); m_nSeqStep = 99; break;	}

					if(g_prcMain.m_bHeadError[NOZZLE_4] == TRUE)
					{	strErrMsg.Format(_T("Head_4 SPD Pump Error")); m_nSeqStep = 99; break;	}
					//////////////////////////////////////////////////////////////////////////

					if(		(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_2] == TRUE) &&	(g_prcMain.m_bUseHeadSelect[NOZZLE_4] != TRUE)
						||	(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_4] == TRUE) &&	(g_prcMain.m_bUseHeadSelect[NOZZLE_2] != TRUE)
						||	(	(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_2] == TRUE)
						&&	(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE && g_prcMain.m_bBalanceSpecOK[NOZZLE_4] == TRUE))	 )						
					{
						//종료
						nHeadType++;	//다음 타입 확인
						m_nBalanceMeasureCount = 0;
						m_nSeqStep = 0;
						break;
					}
					else
					{
						//Cycle Count 확인 후 Repeat
						BOOL bRepeatOk = FALSE;
						for(int i = 0; i < 2; i++)
						{
							int iHeadNo = nHeadIndex[i];
							if(m_nBalanceMeasureCount < g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nMeasureCycle)
							{
								bRepeatOk = TRUE;
							}
						}

						if(bRepeatOk)
						{
							m_nBalanceMeasureCount++;
							m_nSeqStep = 0;
							break;
						}
						else
						{
							strErrMsg.Format(_T("Balance Measure Count Over cnt:%d"), m_nBalanceMeasureCount+1);
							m_nSeqStep = 99;
							break;
						}
					}
				}
			}
			break;
		case 99:
			{
				g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE);

				//ERROR
				m_bSeqStart = FALSE;

				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				Dlg_MessageBox_Normal.Set_MB_Param(strErrMsg, TRUE, FALSE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();
			}
			break;
		case 100:
			{
				//END
				m_bSeqStart = FALSE;

				g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE);

			}
			break;
		default:
			break;
		}

		pFrame->XSleep(10);
	}

	m_nSeqStep = 0;
}
