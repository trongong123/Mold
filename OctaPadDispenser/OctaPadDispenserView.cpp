
// OctaPadDispenserView.cpp : COctaPadDispenserView 클래스의 구현
//

#include "stdafx.h"
#include "OctaPadDispenser.h"

#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "DefGlobal.h"

#include "Dlg_FileRecipeChange.h"
#include "Dlg_FileMechTeaching.h"
#include "Dlg_FileRecipeDraw.h"
//#include "CountDisplay.h"
#include "Dlg_Screw_Graph_Display.h"
#include "Dlg_Password.h"
#include "Dlg_HandlerDIOControl.h"
#include "Dlg_FileRecipeDrawDataInput.h"
#include "Dlg_FileRunModeSelect.h"
#include "Dlg_FileDataSelect.h"

#include "Dlg_HandlerINIT.h"
#include "Dlg_MessageBox_Alarm.h"
#include "Dlg_MessageBox_Normal.h"
#include "Dlg_Log.h"
#include "Dlg_Keyboard.h"
#include "Dlg_TenKey.h"

#include "Dlg_Dispensing_TEST.h"

#include "Dlg_FileIOSelect.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// COctaPadDispenserView

int		g_nGUIMode;	


extern int nOldTime[HEAD_MAX];

IMPLEMENT_DYNCREATE(COctaPadDispenserView, CFormView)

BEGIN_MESSAGE_MAP(COctaPadDispenserView, CFormView)
	ON_COMMAND(ID_APP_EXIT, &COctaPadDispenserView::OnAppExit)
	ON_WM_TIMER()
	ON_WM_CREATE()
	ON_MESSAGE(WM_POPUP_START_HOME, Func_StartHome)
	ON_MESSAGE(WM_POPUP_MSG_ALARM, PopupMsgBoxAlarm)
	ON_MESSAGE(WM_POPUP_MSG_NORMAL, PopupMsgBoxNormal)
	ON_MESSAGE(WM_MSGARRIVAL, OnGetData)
	ON_MESSAGE(WM_MEASUREDISP, OnMeasuredDataSave)

	ON_MESSAGE(WM_COMMCLOSE, &COctaPadDispenserView::OnThreadClosed)
	ON_MESSAGE(WM_COMMRECEIVE, &COctaPadDispenserView::OnReceive)

END_MESSAGE_MAP()

// COctaPadDispenserView 생성/소멸

//COctaPadDispenserView::COctaPadDispenserView()
//	: CFormView(COctaPadDispenserView::IDD)
//{
//	m_nErrorCode = 0;
//}

LRESULT COctaPadDispenserView::Func_StartHome(WPARAM wParam, LPARAM lParam)
{
	// 초기 프로그램 실행 시, 원점창 자동 실행
	CDlg_HandlerINIT Dlg_HandlerINIT;
	Dlg_HandlerINIT.DoModal();
	return 0;
}

LRESULT COctaPadDispenserView::OnThreadClosed( WPARAM length, LPARAM lpara )
{
	((CDevice_Comm *)lpara)->HandleClose();
	delete ((CDevice_Comm*)lpara);

	return 0;
}

LRESULT COctaPadDispenserView::OnReceive( WPARAM length, LPARAM lpara )
{
	CString str = _T(""), strLog = _T("");
	char data[20000];

	if(((CDevice_Comm *)lpara))
	{
		((CDevice_Comm *)lpara)->Receive(data, length);
		data[length] = _T('\0');
		str += _T("\r\n");
		for(int i = 0; i < length; i++)
		{
			str += data[i];
		}

		g_pDevice_CommBarcode[((CDevice_Comm *)lpara)->m_iPortNo].m_strBarcodeData = str;
		strLog.Format(_T("Port:%d ==> Receive: %s"), ((CDevice_Comm *)lpara)->m_iPortNo+1, str);
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strLog);
	}

	return 0;
}

COctaPadDispenserView::~COctaPadDispenserView()
{
}

void COctaPadDispenserView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_MSCOMM1, m_CommCtrl1);
	DDX_Control(pDX, IDC_MSCOMM2, m_CommCtrl2);
	DDX_Control(pDX, IDC_MSCOMM3, m_CommCtrl3);

	DDX_Control(pDX, IDC_ELBD_VIEW_TITLE_RECIPE_A, m_ctrlTitleRecipe[HEAD_A]);
	DDX_Control(pDX, IDC_ELBD_VIEW_SW_VER, m_ctrlSwVersion);

	DDX_Control(pDX, IDC_LST_MSG_LOG, m_ctrlLstMsgLog);

	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_STATUS_A, m_ctrlElblView_JigStatus[NOZZLE_1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_STATUS_B, m_ctrlElblView_JigStatus[NOZZLE_2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_STATUS_C, m_ctrlElblView_JigStatus[NOZZLE_3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_STATUS_D, m_ctrlElblView_JigStatus[NOZZLE_4]);

	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P1, m_ctrlElblView_DispDone[NOZZLE_1][0]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P2, m_ctrlElblView_DispDone[NOZZLE_1][1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P3, m_ctrlElblView_DispDone[NOZZLE_1][2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P4, m_ctrlElblView_DispDone[NOZZLE_1][3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P5, m_ctrlElblView_DispDone[NOZZLE_1][4]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P6, m_ctrlElblView_DispDone[NOZZLE_1][5]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P7, m_ctrlElblView_DispDone[NOZZLE_1][6]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P8, m_ctrlElblView_DispDone[NOZZLE_1][7]);

	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P9, m_ctrlElblView_DispDone[NOZZLE_1][8]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P10, m_ctrlElblView_DispDone[NOZZLE_1][9]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P11, m_ctrlElblView_DispDone[NOZZLE_1][10]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P12, m_ctrlElblView_DispDone[NOZZLE_1][11]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P13, m_ctrlElblView_DispDone[NOZZLE_1][12]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P14, m_ctrlElblView_DispDone[NOZZLE_1][13]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P15, m_ctrlElblView_DispDone[NOZZLE_1][14]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H1_P16, m_ctrlElblView_DispDone[NOZZLE_1][15]);

	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P1, m_ctrlElblView_DispDone[NOZZLE_2][0]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P2, m_ctrlElblView_DispDone[NOZZLE_2][1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P3, m_ctrlElblView_DispDone[NOZZLE_2][2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P4, m_ctrlElblView_DispDone[NOZZLE_2][3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P5, m_ctrlElblView_DispDone[NOZZLE_2][4]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P6, m_ctrlElblView_DispDone[NOZZLE_2][5]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P7, m_ctrlElblView_DispDone[NOZZLE_2][6]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P8, m_ctrlElblView_DispDone[NOZZLE_2][7]);

	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P9, m_ctrlElblView_DispDone[NOZZLE_2][8]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P10, m_ctrlElblView_DispDone[NOZZLE_2][9]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P11, m_ctrlElblView_DispDone[NOZZLE_2][10]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P12, m_ctrlElblView_DispDone[NOZZLE_2][11]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P13, m_ctrlElblView_DispDone[NOZZLE_2][12]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P14, m_ctrlElblView_DispDone[NOZZLE_2][13]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P15, m_ctrlElblView_DispDone[NOZZLE_2][14]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H2_P16, m_ctrlElblView_DispDone[NOZZLE_2][15]);

	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P1, m_ctrlElblView_DispDone[NOZZLE_3][0]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P2, m_ctrlElblView_DispDone[NOZZLE_3][1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P3, m_ctrlElblView_DispDone[NOZZLE_3][2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P4, m_ctrlElblView_DispDone[NOZZLE_3][3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P5, m_ctrlElblView_DispDone[NOZZLE_3][4]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P6, m_ctrlElblView_DispDone[NOZZLE_3][5]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P7, m_ctrlElblView_DispDone[NOZZLE_3][6]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P8, m_ctrlElblView_DispDone[NOZZLE_3][7]);

	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P9, m_ctrlElblView_DispDone[NOZZLE_3][8]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P10, m_ctrlElblView_DispDone[NOZZLE_3][9]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P11, m_ctrlElblView_DispDone[NOZZLE_3][10]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P12, m_ctrlElblView_DispDone[NOZZLE_3][11]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P13, m_ctrlElblView_DispDone[NOZZLE_3][12]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P14, m_ctrlElblView_DispDone[NOZZLE_3][13]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P15, m_ctrlElblView_DispDone[NOZZLE_3][14]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H3_P18, m_ctrlElblView_DispDone[NOZZLE_3][15]);

	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P1, m_ctrlElblView_DispDone[NOZZLE_4][0]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P2, m_ctrlElblView_DispDone[NOZZLE_4][1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P3, m_ctrlElblView_DispDone[NOZZLE_4][2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P4, m_ctrlElblView_DispDone[NOZZLE_4][3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P5, m_ctrlElblView_DispDone[NOZZLE_4][4]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P6, m_ctrlElblView_DispDone[NOZZLE_4][5]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P7, m_ctrlElblView_DispDone[NOZZLE_4][6]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P8, m_ctrlElblView_DispDone[NOZZLE_4][7]);

	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P9, m_ctrlElblView_DispDone[NOZZLE_4][8]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P10, m_ctrlElblView_DispDone[NOZZLE_4][9]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P11, m_ctrlElblView_DispDone[NOZZLE_4][10]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P12, m_ctrlElblView_DispDone[NOZZLE_4][11]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P13, m_ctrlElblView_DispDone[NOZZLE_4][12]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P14, m_ctrlElblView_DispDone[NOZZLE_4][13]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P15, m_ctrlElblView_DispDone[NOZZLE_4][14]);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISP_DONE_H4_P16, m_ctrlElblView_DispDone[NOZZLE_4][15]);

	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_USED_A, m_ctrlElblView_Use_or_Not[NOZZLE_1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_USED_B, m_ctrlElblView_Use_or_Not[NOZZLE_2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_USED_C, m_ctrlElblView_Use_or_Not[NOZZLE_3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_USED_D, m_ctrlElblView_Use_or_Not[NOZZLE_4]);

	DDX_Control(pDX, IDC_ELBL_VIEW_AIR_PRESSURE1, m_ctrlElblView_CurrentDrop[NOZZLE_1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_AIR_PRESSURE2, m_ctrlElblView_CurrentDrop[NOZZLE_2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_AIR_PRESSURE3, m_ctrlElblView_CurrentDrop[NOZZLE_3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_AIR_PRESSURE4, m_ctrlElblView_CurrentDrop[NOZZLE_4]);

	DDX_Control(pDX, IDC_ELBL_VIEW_AIR_PRESS_LIVE1, m_ctrlElblView_TargetDrop[NOZZLE_1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_AIR_PRESS_LIVE2, m_ctrlElblView_TargetDrop[NOZZLE_2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_AIR_PRESS_LIVE3, m_ctrlElblView_TargetDrop[NOZZLE_3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_AIR_PRESS_LIVE4, m_ctrlElblView_TargetDrop[NOZZLE_4]);

	DDX_Control(pDX, IDC_ELBL_VIEW_SEALANT_AMOUNT1, m_ctrlElblView_SealantAmount[NOZZLE_1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_SEALANT_AMOUNT2, m_ctrlElblView_SealantAmount[NOZZLE_2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_SEALANT_AMOUNT3, m_ctrlElblView_SealantAmount[NOZZLE_3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_SEALANT_AMOUNT4, m_ctrlElblView_SealantAmount[NOZZLE_4]);

	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_PIC1, m_ctrlElbl_View_Jig_Pic[NOZZLE_1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_PIC2, m_ctrlElbl_View_Jig_Pic[NOZZLE_2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_PIC3, m_ctrlElbl_View_Jig_Pic[NOZZLE_3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_PIC4, m_ctrlElbl_View_Jig_Pic[NOZZLE_4]);


	DDX_Control(pDX, IDC_ELBL_VIEW_RESULT_DISPLAY_A, m_ctrlELblViewResultDisplay);

	DDX_Control(pDX, IDC_ELBL_AUTO_RESET_TIME_DISPLAY, m_ctrlAutoCountReset);

// 	DDX_Control(pDX, IDC_PROGRESS_SEAL_AMOUNT_A, m_ctrlProgressSealantAmount[NOZZLE_1]);
// 	DDX_Control(pDX, IDC_PROGRESS_SEAL_AMOUNT_B, m_ctrlProgressSealantAmount[NOZZLE_2]);
// 	DDX_Control(pDX, IDC_PROGRESS_SEAL_AMOUNT_C, m_ctrlProgressSealantAmount[NOZZLE_3]);
// 	DDX_Control(pDX, IDC_PROGRESS_SEAL_AMOUNT_D, m_ctrlProgressSealantAmount[NOZZLE_4]);

	DDX_Control(pDX, IDC_PROGRESS_SEAL_AMOUNT2_A, m_ctrlProgressSealantAmount2[NOZZLE_1]);
	DDX_Control(pDX, IDC_PROGRESS_SEAL_AMOUNT2_B, m_ctrlProgressSealantAmount2[NOZZLE_2]);
	DDX_Control(pDX, IDC_PROGRESS_SEAL_AMOUNT2_C, m_ctrlProgressSealantAmount2[NOZZLE_3]);
	DDX_Control(pDX, IDC_PROGRESS_SEAL_AMOUNT2_D, m_ctrlProgressSealantAmount2[NOZZLE_4]);

	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_A1, m_ctrlDispensingTime[NOZZLE_1][0]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_B1, m_ctrlDispensingTime[NOZZLE_2][0]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_C1, m_ctrlDispensingTime[NOZZLE_3][0]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_D1, m_ctrlDispensingTime[NOZZLE_4][0]);

	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_A2, m_ctrlDispensingTime[NOZZLE_1][1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_B2, m_ctrlDispensingTime[NOZZLE_2][1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_C2, m_ctrlDispensingTime[NOZZLE_3][1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_D2, m_ctrlDispensingTime[NOZZLE_4][1]);

	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_A3, m_ctrlDispensingTime[NOZZLE_1][2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_B3, m_ctrlDispensingTime[NOZZLE_2][2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_C3, m_ctrlDispensingTime[NOZZLE_3][2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_D3, m_ctrlDispensingTime[NOZZLE_4][2]);

	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_A4, m_ctrlDispensingTime[NOZZLE_1][3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_B4, m_ctrlDispensingTime[NOZZLE_2][3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_C4, m_ctrlDispensingTime[NOZZLE_3][3]);
	DDX_Control(pDX, IDC_ELBL_VIEW_JIG_LASER_D4, m_ctrlDispensingTime[NOZZLE_4][3]);

	DDX_Control(pDX, IDC_WORK_TOTAL_INFO_FLEXGRID, m_WorkTotalInfoData);

	DDX_Control(pDX, IDC_EBTN_VIEW_AUTO_MODE, m_ctrlBTN_AutoMode);
	DDX_Control(pDX, IDC_EBTN_IO_DLG, m_ctrlBTN_IOControl);
	DDX_Control(pDX, IDC_EBTN_TEACH, m_ctrlBTNTeach);
	DDX_Control(pDX, IDC_EBTN_RECIPE_CHANGE, m_ctrlBTNRecipe);
	DDX_Control(pDX, IDC_EBTN_TRAY_RESET_A, m_ctrlBTN_StatusReset);
	DDX_Control(pDX, IDC_EBTN_VIEW_CHANGE_A, m_ctrlBTN_Ready);
	DDX_Control(pDX, IDC_EBTN_VIEW_START_A, m_ctrlBTN_Start);
	DDX_Control(pDX, IDC_EBTN_DUMMY_DISP, m_ctrlBTN_DummyDispensing);
	DDX_Control(pDX, IDC_EBTN_NDL_CHANGE, m_ctrlBTN_NDL_Change);
	DDX_Control(pDX, IDC_EBTN_VIEW_HOME, m_ctrlBTN_Home);
	DDX_Control(pDX, IDC_EBTN_VIEW_EXIT, m_ctrlBTN_Exit);
	DDX_Control(pDX, IDC_EBTN_MANUAL_AUTO, m_ctrlBTNModeChange);
	DDX_Control(pDX, IDC_EBTN_LOG, m_ctrlBTNLogView);

	DDX_Control(pDX, IDC_ELBL_VIEW_SYRINGE_TIME_H1, m_ctrlElblSyringeTime[0]);
	DDX_Control(pDX, IDC_ELBL_VIEW_SYRINGE_TIME_H2, m_ctrlElblSyringeTime[1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_SYRINGE_TIME_H3, m_ctrlElblSyringeTime[2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_SYRINGE_TIME_H4, m_ctrlElblSyringeTime[3]);

	DDX_Control(pDX, IDC_ELBL_VIEW_BARCODE_H1, m_ctrlElblBarcodeResult[0]);
	DDX_Control(pDX, IDC_ELBL_VIEW_BARCODE_H2, m_ctrlElblBarcodeResult[1]);
	DDX_Control(pDX, IDC_ELBL_VIEW_BARCODE_H3, m_ctrlElblBarcodeResult[2]);
	DDX_Control(pDX, IDC_ELBL_VIEW_BARCODE_H4, m_ctrlElblBarcodeResult[3]);
}

// COctaPadDispenserView 메시지 처리기
BEGIN_EVENTSINK_MAP(COctaPadDispenserView, CFormView)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_VIEW_HOME, DISPID_CLICK, COctaPadDispenserView::ClickHome, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_VIEW_CHANGE_A, DISPID_CLICK, COctaPadDispenserView::ClickDipping, VTS_NONE)
//	ON_EVENT(COctaPadDispenserView, IDC_EBTN_VIEW_START_A, DISPID_CLICK, COctaPadDispenserView::ClickStart, VTS_NONE)
//	ON_EVENT(COctaPadDispenserView, IDC_EBTN_VIEW_STOP_A, DISPID_CLICK, COctaPadDispenserView::ClickStop, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_RECIPE_CHANGE, DISPID_CLICK, COctaPadDispenserView::ClickEbtnRecipeChange, VTS_NONE)

	ON_EVENT(COctaPadDispenserView, IDC_EBTN_TRAY_RESET_A, DISPID_CLICK, COctaPadDispenserView::ClickEbtnTrayResetA, VTS_NONE)
	
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_IO_DLG, DISPID_CLICK, COctaPadDispenserView::ClickEbtnIoDlg, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_TEACH, DISPID_CLICK, COctaPadDispenserView::ClickEbtnTeach, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_MSCOMM1, 1, COctaPadDispenserView::OnCommMscomm1, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_MSCOMM2, 1, COctaPadDispenserView::OnCommMscomm2, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_MSCOMM3, 1, COctaPadDispenserView::OnCommMscomm3, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_VIEW_EXIT, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewExit, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_DUMMY_DISP, DISPID_CLICK, COctaPadDispenserView::ClickEbtnDummyDisp, VTS_NONE)
// 	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_AIR_PRESSURE1, DISPID_CLICK, COctaPadDispenserView::ClickElblViewAirPressure1, VTS_NONE)
// 	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_AIR_PRESSURE2, DISPID_CLICK, COctaPadDispenserView::ClickElblViewAirPressure2, VTS_NONE)
// 	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_AIR_PRESSURE3, DISPID_CLICK, COctaPadDispenserView::ClickElblViewAirPressure3, VTS_NONE)
// 	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_AIR_PRESSURE4, DISPID_CLICK, COctaPadDispenserView::ClickElblViewAirPressure4, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_SEALANT_AMOUNT1, DISPID_CLICK, COctaPadDispenserView::ClickElblViewSealantAmount1, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_SEALANT_AMOUNT2, DISPID_CLICK, COctaPadDispenserView::ClickElblViewSealantAmount2, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_SEALANT_AMOUNT3, DISPID_CLICK, COctaPadDispenserView::ClickElblViewSealantAmount3, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_SEALANT_AMOUNT4, DISPID_CLICK, COctaPadDispenserView::ClickElblViewSealantAmount4, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_AUTO_RESET2, DISPID_CLICK, COctaPadDispenserView::ClickElblAutoReset2, VTS_NONE)
//	ON_EVENT(COctaPadDispenserView, IDC_WORK_TOTAL_INFO_FLEXGRID, DISPID_CLICK, COctaPadDispenserView::ClickWorkTotalInfoFlexgrid, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_WORK_TOTAL_INFO_FLEXGRID, DISPID_DBLCLICK, COctaPadDispenserView::DblClickWorkTotalInfoFlexgrid, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_USED_A, DISPID_CLICK, COctaPadDispenserView::ClickElblViewJigUsedA, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_USED_B, DISPID_CLICK, COctaPadDispenserView::ClickElblViewJigUsedB, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_USED_C, DISPID_CLICK, COctaPadDispenserView::ClickElblViewJigUsedC, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_USED_D, DISPID_CLICK, COctaPadDispenserView::ClickElblViewJigUsedD, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_PIC1, DISPID_CLICK, COctaPadDispenserView::ClickElblViewJigUsedA, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_PIC2, DISPID_CLICK, COctaPadDispenserView::ClickElblViewJigUsedB, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_PIC3, DISPID_CLICK, COctaPadDispenserView::ClickElblViewJigUsedC, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_PIC4, DISPID_CLICK, COctaPadDispenserView::ClickElblViewJigUsedD, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_MANUAL_AUTO, DISPID_CLICK, COctaPadDispenserView::ClickEbtnManualAuto, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_VIEW_AUTO_MODE, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewAutoMode, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_LOG, DISPID_CLICK, COctaPadDispenserView::ClickEbtnLog, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_PROGRESS_SEAL_AMOUNT2_A, DISPID_CLICK, COctaPadDispenserView::ClickProgressSealAmount2A, VTS_NONE)
//	ON_EVENT(COctaPadDispenserView, IDC_PROGRESS_SEAL_AMOUNT2_A, 10, COctaPadDispenserView::CellClickProgressSealAmount2, VTS_I2)
	ON_EVENT(COctaPadDispenserView, IDC_PROGRESS_SEAL_AMOUNT2_B, DISPID_CLICK, COctaPadDispenserView::ClickProgressSealAmount2B, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_PROGRESS_SEAL_AMOUNT2_C, DISPID_CLICK, COctaPadDispenserView::ClickProgressSealAmount2C, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_PROGRESS_SEAL_AMOUNT2_D, DISPID_CLICK, COctaPadDispenserView::ClickProgressSealAmount2D, VTS_NONE)
// 	ON_EVENT(COctaPadDispenserView, IDC_PROGRESS_SEAL_AMOUNT2_A, DISPID_DBLCLICK, COctaPadDispenserView::DblClickProgressSealAmount2A, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_VIEW_SEALANT_AMOUNT_RESET, DISPID_DBLCLICK, COctaPadDispenserView::DblClickEbtnViewSealantAmountReset, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_NDL_CHANGE, DISPID_CLICK, COctaPadDispenserView::ClickEbtnNdlChange, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_WORK_TOTAL_INFO_FLEXGRID, DISPID_MOUSEDOWN, COctaPadDispenserView::MouseDownWorkTotalInfoFlexgrid, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(COctaPadDispenserView, IDC_WORK_TOTAL_INFO_FLEXGRID, DISPID_MOUSEUP, COctaPadDispenserView::MouseUpWorkTotalInfoFlexgrid, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_VIEW_START_A, DISPID_MOUSEDOWN, COctaPadDispenserView::MouseDownEbtnViewStartA, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_VIEW_START_A, DISPID_MOUSEUP, COctaPadDispenserView::MouseUpEbtnViewStartA, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(COctaPadDispenserView, IDC_EBTN_VIEW_STOP_A, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewStopA, VTS_NONE)
//	ON_EVENT(COctaPadDispenserView, IDC_EBTN_MANUAL_TEST, DISPID_CLICK, COctaPadDispenserView::ClickEbtnManualTest, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_AUTO_RESET_DISPLAY, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewHiddenSelect, VTS_NONE)

	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_A1, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_A2, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_A3, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_A4, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)

	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_B1, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_B2, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_B3, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_B4, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)

	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_C1, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_C2, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_C3, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_C4, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)

	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_D1, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_D2, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_D3, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)
	ON_EVENT(COctaPadDispenserView, IDC_ELBL_VIEW_JIG_LASER_D4, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewDispDoneBit, VTS_NONE)

	ON_EVENT(COctaPadDispenserView, IDC_EBTN_BARCODE_TEST, DISPID_CLICK, COctaPadDispenserView::ClickEbtnViewBarcodeTest, VTS_NONE)

END_EVENTSINK_MAP()

BOOL COctaPadDispenserView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	//  Window 클래스 또는 스타일을 수정합니다.

	return CFormView::PreCreateWindow(cs);
}

void COctaPadDispenserView::OnInitialUpdate()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	


// formview 에서 스크롤 없애기.... 
	CSize sizeTotal;
	sizeTotal.cx = 1024;
	sizeTotal.cy = 768;
	SetScaleToFitSize(sizeTotal);
////////////////////////////////////

	CFormView::OnInitialUpdate();
	GetParentFrame()->RecalcLayout();
	ResizeParentToFit();

#if _PC_TYPE
	// VS2008 로 변환 하면서 수정함. Main Frame의 ScrollBar 방지함.
	CSize sizeTmp;
	//	sizeTmp = GetTotalSize();
	sizeTmp.cx = 0;
	sizeTmp.cy = 0;
	SetScrollSizes(MM_TEXT, sizeTmp);
	this->Invalidate(FALSE);
#endif

	g_ptrView = (CFormView *)this;
	hwnd_Init = NULL;
	Dlg_IDLEPurgeMode = NULL;

	// 프로그램 시작
	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, "----------- Front Bonding M/C Application PGM Start -----------");

	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, pFrame->GetTitle()); // 수정내용 : 프로그램 시작시 프로그램 버젼을 로그로 남김.

	Func_Init_Folder();
	Func_Init_LogControl();


	////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////Device initial/////////////////////////////////////////////////////////////////////////////////////
	
	//Screw Graph, dsjung
	//Screw_Graph_A.Create(IDD_Screw_Graph_Display,this);
	//Screw_Graph_A.SetWindowPos(NULL,280,50 ,NULL,NULL,SWP_NOSIZE);
	//Screw_Graph_A.ShowWindow(SW_SHOW);


	//Screw_Graph_B.Create(IDD_Screw_Graph_Display,this);
	//Screw_Graph_B.SetWindowPos(NULL,480,50 ,NULL,NULL,SWP_NOSIZE);
	//Screw_Graph_B.ShowWindow(SW_SHOW);


	// 상태표시
	Func_MC_ResultDisplay(ALIGNCENTER, YELLOW, "Start HOME...");

	CString str;
	g_prcMain.bAdjust = FALSE;

	//Recipe 변경 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
	for(int iNozzle = 0; iNozzle < NOZZLE_MAX; iNozzle++)
	{
		for(int i = 0; i < 5; i++)
		{
			g_prcMain.bCalibrationComplete[iNozzle][i] =  FALSE;
		}
	}

	for(int iNozzle = 0; iNozzle < NOZZLE_MAX; iNozzle++)
	{
		g_prcMain.bAdjustComplete[iNozzle] = FALSE;
		g_prcMain.bMeasureComplete[iNozzle] = TRUE;
		g_prcMain.bInitDispensing[iNozzle] = FALSE;
		g_prcMain.nJigStatus[iNozzle] = JIG_DISABLE;
		g_prcMain.m_bUse_or_Not[iNozzle] = TRUE;
		g_prcMain.m_bStatusInit[iNozzle] = FALSE;

		//MJJANG
		m_bView_Jig_Pic_isShowed[iNozzle] = TRUE;
	}

	g_prcMain.m_nMeasureHead = HEAD_MAX;
	g_prcMain.bMeasureAll = TRUE;
	g_prcMain.m_bFirstStart = TRUE;

	g_prcMain.bStepMode = FALSE; //연속운전

	g_prcMain.bExchangeMode = TRUE; //Exchange


	//SW Version//
// 	CString strtemp = "";
// 	strtemp = SW_VERSION; 
	m_ctrlSwVersion.SetWindowText(SW_VERSION);

	g_prcMain.bBuzzerInit = TRUE;


	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	if(Func_MC_DoInitSystem(TRUE) != TRUE)	// 처음에는 모션보드 cool 초기화 안함.
	{
		//AfxMessageBox("System Initializing Error !");
	}

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
		{
			if(g_prcMain.m_bUse_or_Not[i] == FALSE)
			{
				m_ctrlElblView_Use_or_Not[i].SetWindowText("NOT USE");

				g_prcMain.nJigStatus[i] = JIG_DISABLE;
			}
			else
			{
				m_ctrlElblView_Use_or_Not[i].SetWindowText("USE");

				int iInJigDetect = IN_JIG_DETECT_1 + i;

				// Jig 감지센서 중, 센서 1로 Head1,2 대응, 센서 3으로 Head3,4 대응할 경우.
				if(pDoc->m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13 == TRUE) 
				{
					if(iInJigDetect == IN_JIG_DETECT_2)
					{	iInJigDetect = IN_JIG_DETECT_1;			}
					else if(iInJigDetect == IN_JIG_DETECT_4)
					{	iInJigDetect = IN_JIG_DETECT_3;			}
				}
					
				if(g_pDevice_Dio->Dio_InBitRead(iInJigDetect) == FALSE) //Unclamp
				{
					g_prcMain.nJigStatus[i] = JIG_READY_UNCLAMP;
				}
				else //Clamp
				{
					g_prcMain.nJigStatus[i] = JIG_READY_CLAMP;
				}
			}
		}
		else
		{
			g_prcMain.nJigStatus[i] = JIG_DISABLE;
			m_ctrlElblView_Use_or_Not[i].SetWindowText("NOT USE");
		}
	}

	// Main 화면에 Count up 갱신///////////////////////////////////////////////////////////////////////////////////
	
	CString strAmount = _T("0.000");
	double dAmount = 0.0;
	double dAmountPercentage = 0.0;
	CString strValue = "---";

	for(int iHeadNo = NOZZLE_1; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		strAmount = m_ctrlElblView_SealantAmount[iHeadNo].GetCaption();
		dAmount = atof(strAmount);


		//100g = 10을 기준으로 한다//
		//변경 : teaching에 설정된 실린지 입력량을 기준으로 현재량의 백분률 계산

		dAmountPercentage = 100 * (dAmount / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount); 

		if(dAmountPercentage > 100.0) dAmountPercentage = 100.0;

		m_ctrlProgressSealantAmount2[iHeadNo].SetProgressBarMax(100);
		m_ctrlProgressSealantAmount2[iHeadNo].SetProgressBarMin(0);
		m_ctrlProgressSealantAmount2[iHeadNo].SetProgressBarValue((int)(dAmountPercentage)); ///10));

		m_ctrlDispensingTime[iHeadNo][0].SetWindowText(strValue);
		m_ctrlDispensingTime[iHeadNo][1].SetWindowText(strValue);
		m_ctrlDispensingTime[iHeadNo][2].SetWindowText(strValue);
		m_ctrlDispensingTime[iHeadNo][3].SetWindowText(strValue);
	}

	for(int iHeadNo = NOZZLE_1; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		Display_DropData(0, iHeadNo, g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetWeight);
		Display_DropData(1, iHeadNo, 0.0);
	}


	//Safety Door 설정//
	if(g_pDevice_UserData->m_TesterSystemOption.bSafetyBypassEnable == TRUE) 
	{
		g_pDevice_Dio->Dio_OutBitWrite(OUT_DOOR_BY_PASS, TRUE); //DOOR BY PASS
	}
	else
	{
		g_pDevice_Dio->Dio_OutBitWrite(OUT_DOOR_BY_PASS, FALSE);
	}

	//smkang SW ON시 VAC SOL ON 동작 추가
	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bDispensingVac)
		g_pDevice_Dio->Dio_OutBitWrite(OUT_TOPCON_VAC_SOL, TRUE);


	// Sequence Start ///////////////////////////////////////////////////////////////////////////////////////////////
	Func_Init_Thread();	
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	if(Dlg_IDLEPurgeMode == NULL)
	{
		CRect rectWindow, rectTitle, rectClient;
		this->GetWindowRect(&rectWindow);
		((CBtnEnh *)GetDlgItem(IDC_ELBD_VIEW_TITLE))->GetWindowRect(&rectTitle);

		Dlg_IDLEPurgeMode = (CDlg_IDLEPurgeMode*)new CDlg_IDLEPurgeMode;
		Dlg_IDLEPurgeMode->Create(IDD_DLG_IDLE_PURGE_MODE, this);
		Dlg_IDLEPurgeMode->GetWindowRect(&rectClient);
		Dlg_IDLEPurgeMode->SetWindowPos(&wndTopMost, rectWindow.left+5, rectWindow.top+rectTitle.Height()+5, rectClient.Width(), rectClient.Height(), SWP_NOSIZE);
		Dlg_IDLEPurgeMode->ShowWindow(SW_HIDE);
	}


	//Auto Count Reset /////////////////////////////
	UpdateResetTime();
	m_bCountResetDone = FALSE;
	SetTimer(TIMER_COUNT_RESET, 10000, NULL);
	m_bCountSaveLogDone = FALSE;
	SetTimer(TIMER_COUNT_SAVE_LOG, 10010, NULL);

	//Timer 시작 전 상태 초기화
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		g_pDevice_UserData->m_dBalanceLastValue[i] = 0.0;
		m_nDispPattenNo[i] = 0;

		for(int j = 0; j < 10; j++)
		{
			m_nDispStatus[i][j] = RETURN_END+1;
		}
		
	}

	SetTimer(TIMER_DISP_TIME_CHECK_H1, 150, NULL);
	SetTimer(TIMER_DISP_TIME_CHECK_H2, 150, NULL);
	SetTimer(TIMER_DISP_TIME_CHECK_H3, 150, NULL);
	SetTimer(TIMER_DISP_TIME_CHECK_H4, 150, NULL);
	////////////////////////////////////////////////

	// 초기 프로그램 실행 시, 원점창 자동 실행
	// CDlg_HandlerINIT Dlg_HandlerINIT;
	// Dlg_HandlerINIT.DoModal();
 	HWND hWnd;
 	hWnd = GetSafeHwnd();
	::PostMessage(hWnd, WM_POPUP_START_HOME, 0, 0);
	////////////////////////////////////////////////////
}

COctaPadDispenserView::COctaPadDispenserView()
	: CFormView(COctaPadDispenserView::IDD)
{
	//m_bLoopTest_Chart = FALSE;
	//m_bThread_LoopTest_Chart = FALSE;

	m_nErrorCode = 0;

	//m_nStepNumHead = 0;
	//m_nStepNumLoad = 0;

	//m_strStepNumHead = _T("");
	//m_strStepNumLoad = _T("");	


}

BOOL COctaPadDispenserView::Func_MC_DoInitSystem(BOOL bBdInit)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	BOOL ret = FALSE;

	KillTimer(TIMER_EQP_PROCESS_STATUS);	// EQP_PROCESS_STATUS
	KillTimer(TIMER_SAVE_LAST_DATA);		// SAVE_LAST_DATA	
	KillTimer(TIMER_WORKING_SET);			
	KillTimer(TIMER_EXT_IO_MONITOR);
	KillTimer(TIMER_BUTTON_CONTROL);
	KillTimer(TIMER_OP_SW_CHECK);
	KillTimer(TIMER_SW_LED_SYNC);
	KillTimer(TIMER_STATUS_RESET);
	KillTimer(TIMER_DOOR_INTERLOCK);
	KillTimer(TIMER_DISPLAY_ERROR_STATUS);
	KillTimer(TIMER_JIG_STATUS);
// 	KillTimer(TIMER_DISP_PRESSURE_LOG);


//	KillTimer(TIMER_BAL_MEASURE);
	

	/*if(g_pDevice_UserData->m_TesterSystemOption.bAreaIntelockEnable == TRUE)
	{
		if(g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_Transfer_Mode == 0) //manual 투입 시에만 유효화, Auto Transfer 적용 시 area sensor 제거
		{
			KillTimer(TIMER_AREA_SENSOR);
		}
	}*/


	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, "----------- Start Machine Initializing -----------");

	Func_Init_System_OptionFileRead();	
	Func_Init_System_LastDataRead();
	Func_Init_System_TeachDataRead();

	g_prcMain.bGridView = TRUE;
	Init_WorkTotalInfoDataGridView();


#if _PC_TYPE
	if(bBdInit == TRUE)
	{	
		Func_Init_System_Device_Motion();
		
		Func_Init_System_Device_IO();
	}

	Func_Init_System_Device_SPD();
	Func_Init_System_Device_CommPort();

	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		int nPurgeNo = OUT_SPD_G1_PURGE_ON + (iHeadNo*9);
		g_pDeviceFAS_PR->Dio_OutBitWrite(nPurgeNo, FALSE);
	}

	//Topcon Vac Sol On
	//g_pDevice_Dio->Dio_OutBitWrite(OUT_HEAD1_TOPCON_SOL, TRUE); 
	//g_pDevice_Dio->Dio_OutBitWrite(OUT_HEAD2_TOPCON_SOL, TRUE); 

	



	//접속이 안되는 경우가 있어서...ㅠㅠ//
	//for(int iHead = 0; iHead < NOZZLE_MAX; iHead++)
	//{
	//	g_TopCon3.MakeTCPSocket(iHead); 
	//	Sleep(50);
	//}

	//CString strTemp = _T("");

// 	if(g_TopCon3.MakeTCPSocket(0) == false)
// 	{
// 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, "Air Controller is not Connected.");
// 
// 		//연결이 안되었을 경우, Reconnect등 retray 넣어보자..//
// 
// 		//pFrame->XSleep(200);
// 		//if(g_TopCon3.MakeTCPSocket(0) == false)
// 		{
// 			CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
// 			Dlg_MSG_Alarm.Set_MB_Param(_T("Air Controller is not Connected. Please Restart."), FALSE, FALSE, FALSE, TRUE, 1.0, 0.0);
// 			Dlg_MSG_Alarm.DoModal();
// 		}
// 	}
// 	else
// 	{
// 		Sleep(200);
// 
// 		for(int iHead = 0; iHead < NOZZLE_MAX; iHead++)
// 		{
// 			if(g_TopCon3.TopZeroSet(iHead) == false)    //zeroset
// 			{
// 				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, "Air Controller Zero Set Fail.");
// 
// 				CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
// 				Dlg_MSG_Alarm.Set_MB_Param(_T("Air Controller Zero Set Fail. Please Restart."), FALSE, FALSE, FALSE, TRUE, 1.0, 0.0);
// 				Dlg_MSG_Alarm.DoModal();
// 			}
// 
// 			Sleep(50);
// 		}
// 
// 		for(int iHead = 0; iHead < NOZZLE_MAX; iHead++)
// 		{
// 			if(g_TopCon3.LoadChannel(iHead, pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[iHead]) == 0)    //20kPa 초기화
// 			{
// 				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, "Air Controller Channel Load Fail.");
// 
// 				CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
// 				Dlg_MSG_Alarm.Set_MB_Param(_T("Air Controller Channel Load Fail. Please Restart."), FALSE, FALSE, FALSE, TRUE, 1.0, 0.0);
// 				Dlg_MSG_Alarm.DoModal();
// 			}
// 
// 			Sleep(50);
// 
// 			//2019.05.24//파라미터 초기화 삭제//topcon 저장된 파라미터 그대로 사용//
// 			//g_TopCon3.OnSetCondition(iHead);    //초기화 저장
// 		}
// 	}

	SetTimer(TIMER_OP_SW_CHECK, 200, NULL);
	SetTimer(TIMER_STATUS_RESET, 500, NULL);
	SetTimer(TIMER_SW_LED_SYNC, 100, NULL);
	

#endif

	////////////////////////////////////////////////////////////////////////////////////////////////////
	SetTimer(TIMER_EQP_PROCESS_STATUS, 500, NULL);	// EQP_PROCESS_STATUS
	SetTimer(TIMER_SAVE_LAST_DATA, 1000*60*10, NULL);	// SAVE_LAST_DATA
	SetTimer(TIMER_WORKING_SET, 1000*60*60, NULL);			
	SetTimer(TIMER_EXT_IO_MONITOR, 500, NULL);
	SetTimer(TIMER_DISPLAY_ERROR_STATUS, 850, NULL);


#if _PC_TYPE

	SetTimer(TIMER_BUTTON_CONTROL, 500, NULL);
	SetTimer(TIMER_DOOR_INTERLOCK, 100, NULL);
	SetTimer(TIMER_JIG_STATUS, 100, NULL);
	
	// TRUE : Dispensing 시 실시간 압력값을 로그에 저장
// 	if(g_pDevice_UserData->m_TesterTeach.System_Setting.bPressureLogSaveEnable == TRUE)
// 	{	SetTimer(TIMER_DISP_PRESSURE_LOG, 100, NULL);	}

	/*if(g_pDevice_UserData->m_TesterSystemOption.bAreaIntelockEnable == TRUE)
	{
		if(g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_Transfer_Mode == 0) //manual 투입 시에만 유효화, Auto Transfer 적용 시 area sensor 제거
		{
			SetTimer(TIMER_AREA_SENSOR, 200, NULL);
		}
	}*/

#endif

	g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);
	g_pDevice_Part->TowerLampControl(LAMP_ALL_OFF);


	g_pDevice_LogCtrl->m_nDayLimit_Log = g_pDevice_UserData->m_TesterTeach.System_Setting.LogFile_Remain_Period;

	return ret;
}

//////////////////////////////////////////////////////////////////////////
// 프로그램 시작시 DATA Read 및 초기치 설정
void COctaPadDispenserView::Func_Init_Thread()
{
	for(int ThreadNo=0;ThreadNo<Thread_Last;ThreadNo++)
	{
		ThreadData[ThreadNo].nJobStep			= STEP_ERROR;
		ThreadData[ThreadNo].ExitFlag			= FALSE;
	}

	g_prcDisp.m_nThreadIndex		= Thread_DISP;
//	g_prcDisp.m_iHeadNo				= HEAD_A;
	g_prcDisp.run_thread();

	g_prcMain.m_nThreadIndex				= Thread_MAIN;
	g_prcMain.run_thread();

	g_prcExternal.m_nThreadIndex			= Thread_EXTN;
	g_prcExternal.run_thread();
}

void COctaPadDispenserView::OnAppExit()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	//COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();	

	if(AfxMessageBox(_T("프로그램을 종료할까요?"), MB_OKCANCEL|MB_ICONQUESTION, NULL) == IDCANCEL)
	{		return;			}

	CString strTemp = _T("");
// 	strTemp.Format("Do you want to Close this program ?");
// 
// 	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
// 	Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, TRUE, 0.0, 0.0);
// 	Dlg_MessageBox_Normal.DoModal();
// 
// 	if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
// 	{	
// 		//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Dummy Dispensing motion is Canceled by User"));
// 		return;	
// 	}

	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, "----------- Machine stopping is started -----------");

	pDoc->SaveLastData(TRUE);

	g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_ALL_OFF);
	g_pDevice_Part->TowerLampControl(BUZZER_STOP);	

	//smkang SW ON시 VAC SOL OFF 동작 추가
	g_pDevice_Dio->Dio_OutBitWrite(OUT_TOPCON_VAC_SOL, FALSE);

	g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G1_PURGE_ON, FALSE);
	g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G2_PURGE_ON, FALSE);
	g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G3_PURGE_ON, FALSE);
	g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G4_PURGE_ON, FALSE);

// #if _PC_TYPE
// 	//220608 smkang TOPCON 0 채널로 설정 진행 (0 채널 배기상태)
// 	for(int iHead = 0; iHead < NOZZLE_MAX; iHead++)
// 	{
// 		g_TopCon3.LoadChannel(iHead, 0);
// 		Sleep(50);
// 
// 		g_TopCon3.TopZeroSet(iHead);
// 	}
// #endif
	KillTimer(TIMER_BUZZER_OFF);			// Error check
	KillTimer(TIMER_ONLINE_CHECK);			// Vision, CIM Online check
	KillTimer(TIMER_MOTOR_ALARM_CHECK);		// Motor alarm check
	KillTimer(TIMER_SUB_PRG_CHECK);			// sub program check
	KillTimer(TIMER_EQP_PROCESS_STATUS);	// EQP_PROCESS_STATUS
	KillTimer(TIMER_SAVE_LAST_DATA);		// SAVE_LAST_DATA
	KillTimer(TIMER_PASSFAIL_DISPLAY);		// Pass Fail Display
	KillTimer(TIMER_BUTTON_CONTROL);
	KillTimer(TIMER_OP_SW_CHECK);
	KillTimer(TIMER_SW_LED_SYNC);
	KillTimer(TIMER_STATUS_RESET);
	KillTimer(TIMER_DOOR_INTERLOCK);
	KillTimer(TIMER_JIG_STATUS);
// 	KillTimer(TIMER_DISP_PRESSURE_LOG);
	KillTimer(TIMER_EXT_IO_MONITOR);

	KillTimer(TIMER_DISP_TIME_CHECK_H1);
	KillTimer(TIMER_DISP_TIME_CHECK_H2);
	KillTimer(TIMER_DISP_TIME_CHECK_H3);
	KillTimer(TIMER_DISP_TIME_CHECK_H4);

//	KillTimer(TIMER_BAL_MEASURE);	
	
	/*if(g_pDevice_UserData->m_TesterSystemOption.bAreaIntelockEnable == TRUE)
	{
		if(g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_Transfer_Mode == 0) //manual 투입 시에만 유효화, Auto Transfer 적용 시 area sensor 제거
		{
			KillTimer(TIMER_AREA_SENSOR);
		}
	}*/

// 	pFrame->XSleep(1000);
	Func_Exit_System_Device_SPD();
	Func_Exit_System_Device_Motion_Servo();
	Func_Exit_System_Device_DIO();

	// Motion Board 종료
	g_pDevice_Motion->Motion_Library_Close();

	
	//kill thread
	g_prcMain.kill_thread();
	g_prcExternal.kill_thread();
	g_prcDisp.kill_thread();

	if(Dlg_IDLEPurgeMode != NULL)		{	Dlg_IDLEPurgeMode->DestroyWindow();		Sleep(10);	delete Dlg_IDLEPurgeMode;		Dlg_IDLEPurgeMode = NULL;	}

// 	if(g_pCommLaser != NULL)				{	delete [] g_pCommLaser;			g_pCommLaser = NULL;		}
// 	if(g_pHLG1Comm != NULL)					{	delete [] g_pHLG1Comm;			g_pHLG1Comm = NULL;			}

	if(g_pDevice_UserData != NULL)			{	delete [] g_pDevice_UserData;		g_pDevice_UserData = NULL;	}
	if(g_pDevice_Part != NULL)				{	delete [] g_pDevice_Part;			g_pDevice_Part = NULL;		}
	if(g_pDevice_Motion != NULL)			{	delete [] g_pDevice_Motion;			g_pDevice_Motion = NULL;	}
	if(g_pDevice_Dio != NULL)				{	delete [] g_pDevice_Dio;			g_pDevice_Dio = NULL;		}
	if(g_pDeviceFAS_PR != NULL)				{	delete [] g_pDeviceFAS_PR;			g_pDeviceFAS_PR = NULL;		}

	if(g_pDevice_LogCtrl != NULL)		
	{	
		g_pDevice_LogCtrl->DestroyWindow();
		delete []g_pDevice_LogCtrl;
		g_pDevice_LogCtrl		= NULL;	
	}

	pFrame->AppExit();
}

void COctaPadDispenserView::Func_Init_Folder()
{
	// 프로그램 운용에 필요한 폴더 생성 ////////////////////////////////////////////////////////////////////	

	// 로그저장에 필요한 폴더 생성 ////////////////////////////////////////////////////////////////////

	if (g_pDevice_LogCtrl->IsExistFolder(PATH_LOG_LOG_ERROR)!=TRUE)			{ g_pDevice_LogCtrl->OnCreateFolder(PATH_LOG_LOG_ERROR); }
	//if (g_pDevice_LogCtrl->IsExistFolder(PATH_LOG_LOG_ERROR_VISION)!=TRUE)	{ g_pDevice_LogCtrl->OnCreateFolder(PATH_LOG_LOG_ERROR_VISION); }
	//if (g_pDevice_LogCtrl->IsExistFolder(PATH_LOG_LOG_RT)!=TRUE)			{ g_pDevice_LogCtrl->OnCreateFolder(PATH_LOG_LOG_RT); }

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////	

	//if (g_pDevice_LogCtrl->IsExistFolder(PATH_VISION_ALIGN_IMEGE)!=TRUE)	{ g_pDevice_LogCtrl->OnCreateFolder(PATH_VISION_ALIGN_IMEGE); }	
}

void COctaPadDispenserView::Func_Init_LogControl()
{
	// 초기 Log ctrl 객체 생성 ////////////////////////////////////////////////////////////////////
	BOOL bCreate = g_pDevice_LogCtrl->Create(_T("STATIC"), "", WS_CHILD|WS_VISIBLE, CRect(0, 0, 20, 20), this, 1234);
	if(!bCreate) AfxMessageBox(_T("Error to create 'Log control'"));

	g_pDevice_LogCtrl->m_strPositionName[NOZZLE_1]	= _T("HEAD_A");
//	g_pDevice_LogCtrl->m_strPositionName[2]	= _T("      ");

	g_pDevice_LogCtrl->m_iPositionNo_Default = HEAD_A+1;
	g_pDevice_LogCtrl->m_nDayLimit_Log = 30;

	g_pDevice_LogCtrl->OnStartLogEngine(PATH_LOG, TRUE);

	//VS2008, 좌측상단박스 속성(Invisible)
	g_pDevice_LogCtrl->ShowWindow(SW_HIDE);
}

void COctaPadDispenserView::Func_Init_System_OptionFileRead()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	
	/////////////////////////////////////////////////////////////////////////////////////////////////

	// Option 화일 열기
	// CTesterDoc::SaveOptionData() 함수 제거, Aging mode 변경 시에 CTesterDoc::ReadSystemOptionData() 호출
	// 프로그램 시작 시에만 파일 내용 무시하고, m_bOptionTestNotePC 변수 제외한 나머지 변수를 양산 모드로 강제설정함.
	// m_bOptionTestNotePC 변수 리딩 후 양산모드 변수로 셋팅함.
	if(!pDoc->Read_SystemOptionData()) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Option file read Error"));
		AfxMessageBox("Option file read Error");
		g_pDevice_UserData->m_TesterSystemOption.bTestNotePC								= FALSE;	
		g_pDevice_UserData->m_TesterSystemOption.bAgingModeEnable							= FALSE;
		g_pDevice_UserData->m_TesterSystemOption.bRetryTest									= TRUE;
		g_pDevice_UserData->m_TesterSystemOption.bAreaIntelockEnable						= TRUE;
		g_pDevice_UserData->m_TesterSystemOption.bSafetyBypassEnable						= TRUE;
	}

	if(!pDoc->Read_DryRunData()) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Dry Run file read Error"));
		AfxMessageBox("Dry Run file read Error");

		g_pDevice_UserData->m_TesterDryRunCondition.dX_Pos[0]						= 5.0;
		g_pDevice_UserData->m_TesterDryRunCondition.dX_Pos[1]						= 100.0;
		g_pDevice_UserData->m_TesterDryRunCondition.dY_Pos[0]						= 5.0;
		g_pDevice_UserData->m_TesterDryRunCondition.dY_Pos[1]						= 100.0;
		g_pDevice_UserData->m_TesterDryRunCondition.dZ_Pos[0]						= 5.0;
		g_pDevice_UserData->m_TesterDryRunCondition.dZ_Pos[1]						= 10.0;
	}
}

void COctaPadDispenserView::Func_Init_System_LastDataRead()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	//COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();	


	// Work Info Data Read
	if( !pDoc->ReadWorkInfoData() ) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Work Info data File Read Error"));
		AfxMessageBox("Work Info data File Read Error");
	}

	// 도포량 Count down 변수 초기화///////////////////////////////////////////////////////////////////////////////
	if( !pDoc->ReadLastData(TRUE) ) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Last data File Read Error"));
		AfxMessageBox("Last data File Read Error");
	}

	// Recipe data 읽어옴.. /////////////////////////////////////////////////////////////////////////////////////////

	if( !pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE) ) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe File Read Error"));
		AfxMessageBox("Recipe File Read Error");
	}
	if( !pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, TRAY_INFORMATION_FILE) ) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Tray File Read Error"));
		AfxMessageBox("Tray File Read Error");
	}

	if( !pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_SPD_FILE) ) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("SPD File Read Error"));
		AfxMessageBox("Tray File Read Error");
	}

	// Teaching file을 리딩하지 않을 수도 있으므로, 미리 최종 position 갱신
	//g_pDevice_UserData->Get_Position_Table_of_Tray();

	Display_RecipeTitle_Change(HEAD_A, g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName);
}

void COctaPadDispenserView::Func_Init_System_TeachDataRead()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	
	//COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();	

	EnterCriticalSection(critical_Changing_teach_data);
	if ( !pDoc->ReadTeachDataAll() )
	{
		LeaveCriticalSection(critical_Changing_teach_data);
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Teach Data Read Error"));
		AfxMessageBox("Teach Data Read Error");	 
		return;	
	} 
	LeaveCriticalSection(critical_Changing_teach_data);
}

void COctaPadDispenserView::Func_Init_System_Device_Motion()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	int ret = 0;

	if (g_pDevice_UserData->m_TesterSystemOption.bTestNotePC == TRUE) return;

	// 보드 초기화 //Ajin
	if(g_pDevice_Motion->Motion_Board_Init(0, TRUE) == FALSE)
	{
		g_pDevice_Motion->m_bBDInitStatus = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Motion Board Init Fail !"));

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Motion Board Init Fail ! Check EzManager RTOS !"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}	

	g_pDevice_Motion->m_bBDInitStatus = TRUE;
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Board Init OK !!!"));
}

void COctaPadDispenserView::Func_Init_System_Device_IO()
{
	//output 상태는 그대로 유지한다. carrier up 상태 / topcon vac sol on 상태등 그대로 유지하자//2019.05.24//
	return;

	if (g_pDevice_UserData->m_TesterSystemOption.bTestNotePC == TRUE) return;

	////////////////////////////////////////////////////////////////////////////
	//// AJIN IO 콘트롤러
	//if( g_pDevice_Dio->Dio_Board_Init(0, TRUE) == FALSE)	// AJIN Library 초기화 
	//{
	//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("AJIN Controller IO Open Error"));
	//	AfxMessageBox("AJIN Controller IO Open Error");	
	//	return;
	//}
	//g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("AJIN Controller IO Open OK !!!"));

	////////////////////////////////////////////////////////////////////////////
	// Output 초기화 (FALSE)

	for (int i = 0; i < MAX_OUTPUT_NO; i++)
	{	
		g_pDevice_Dio->Dio_OutBitWrite(i, FALSE);//YJCHO
	}
}

void COctaPadDispenserView::Func_Init_System_Device_SPD()
{
	if(g_pDevice_UserData->m_TesterSystemOption.bTestNotePC == TRUE) return;

	if(!g_pDeviceFAS_PR->Motion_Port_Open())
	{
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("SPD Device Open Port Error!!"));
		return;
	}

	if(!g_pDeviceFAS_PR->Motion_Axis_Basic_Parameter())
	{
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("SPD Basic Parmeter Set Fail!!"));
		return;
	}

	//////////////////////////////////////////////////////////////////////////

// 	for(int iAxis=0; iAxis<AXIS_CNT_ALL; iAxis++)
// 		g_pDevice_Motion->SetCommandPos(iAxis, 0.0);
// 
	g_pDeviceFAS_PR->ServoAlarmResetAll();
 	Sleep(100);

	g_pDeviceFAS_PR->ServoEnableAll(TRUE);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("All Servo are Enabled"));
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("SPD Board Init Success"));

}


void COctaPadDispenserView::Func_Init_System_Device_CommPort()
{
	if (g_pDevice_UserData->m_TesterSystemOption.bTestNotePC == TRUE) return;

	BOOL ret = TRUE;
	CString str = _T("");

	for(int i = 0; i < 2; i++)
	{
		g_pDevice_CommBalance[i].ClosePort();
		Sleep(50);

		if(i == 0)
		{
			if(g_pDevice_CommBalance[i].OpenPort(g_pDevice_UserData->m_TesterTeach.Device_Setting.COMPORT_BALANCE1) != TRUE)
			{
				str.Format(_T("Balance_%d Open Port Error! [PortNo: %d]"), i+1, g_pDevice_UserData->m_TesterTeach.Device_Setting.COMPORT_BALANCE1);
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
			}
			else
			{
				//Test 통신 해보기
			}
		}
		else
		{
			if(g_pDevice_CommBalance[i].OpenPort(g_pDevice_UserData->m_TesterTeach.Device_Setting.COMPORT_BALANCE2) != TRUE)
			{
				str.Format(_T("Balance_%d Open Port Error! [PortNo: %d]"), i+1, g_pDevice_UserData->m_TesterTeach.Device_Setting.COMPORT_BALANCE2);
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
			}
			else
			{
				//Test 통신 해보기
			}
		}		
	}

	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		g_pDevice_CommBarcode[iHeadNo].m_iHeadNo = iHeadNo;
		g_pDevice_CommBarcode[iHeadNo].ClosePort();

		if(g_pDevice_CommBarcode[iHeadNo].OpenPort(g_pDevice_UserData->m_TesterTeach.Device_Setting.COMPORT_BARCODE[iHeadNo], CBR_115200) != TRUE)
		{
			str.Format(_T("Barcode_%d Open Port Error! [PortNo: %d]"), iHeadNo+1, g_pDevice_UserData->m_TesterTeach.Device_Setting.COMPORT_BARCODE[iHeadNo]);
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);
		}
		else
		{
			;
		}
	}


	
	// Serial 통신 초기화.
// 	m_CommCtrl1.PortInitialize(BALANCE1_PORT);
// 	m_CommCtrl1.SetPortOpen( true );
// 	Sleep(100);
// 	if(!m_CommCtrl1.GetPortOpen()) AfxMessageBox("Balance #1 open Error !");
// 
// 	m_CommCtrl2.PortInitialize(BALANCE2_PORT);
// 	m_CommCtrl2.SetPortOpen( true );
// 	Sleep(100);
// 	if(!m_CommCtrl2.GetPortOpen()) AfxMessageBox("Balance #2 open Error !");

	//m_CommCtrl2.PortInitialize(SCREW1_PORT);
	//m_CommCtrl2.SetPortOpen( true );
	//Sleep(100);
	//if(!m_CommCtrl2.GetPortOpen()) AfxMessageBox("Screw #1 open Error !");

	//m_CommCtrl3.PortInitialize(SCREW2_PORT);
	//m_CommCtrl3.SetPortOpen( true );
	//Sleep(100);
	//if(!m_CommCtrl3.GetPortOpen()) AfxMessageBox("Screw #2 open Error !");

//  	g_pHLG1Comm->Open(LASER_PORT);
	//g_pHLG1Comm->Open(g_pDevice_UserData->m_TesterTeach.Device_Setting.COMPORT_LASER);



	// Serial Comm 초기화 
	//CString strTmp = _T("");

	//Balance
	//g_pCommBalance.Balance_ClosePort();

	//if(!g_pCommBalance.Balance_OpenPort(BALANCE_PORT))
	//{
	//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Balance open Error !"));
	//	AfxMessageBox(_T("Balance open Error !"));
	//}
}

void COctaPadDispenserView::Func_Exit_System_Device_Motion_Servo()
{
	if (g_pDevice_UserData->m_TesterSystemOption.bTestNotePC == TRUE) return;

	g_pDevice_Motion->ServoEnableAll(0, FALSE);
}

void COctaPadDispenserView::Func_Exit_System_Device_DIO()
{
	//output 상태는 그대로 유지한다. carrier up 상태 / topcon vac sol on 상태등 그대로 유지하자//2019.05.24//
	return;



	if (g_pDevice_UserData->m_TesterSystemOption.bTestNotePC == TRUE) return;

	int nMaxOutput = MAX_OUTPUT_NO;

	for (int i = 0; i < nMaxOutput; i++)
	{	
		g_pDevice_Dio->Dio_OutBitWrite(i, FALSE);		
	}
}

void COctaPadDispenserView::Func_Exit_System_Device_SPD()
{
	if (g_pDevice_UserData->m_TesterSystemOption.bTestNotePC == TRUE) return;

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("SPD Device Servo OFF"));
	//Display_MC_ShortMsgDisplay(_T("SPD Device Servo OFF"));

	//Purge I/O Off
	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		int nPurgeNo = OUT_SPD_G1_PURGE_ON + (iHeadNo*9);
		g_pDeviceFAS_PR->Dio_OutBitWrite(nPurgeNo, FALSE);
	}

	for(int iAxisNo = 0; iAxisNo < SPD_AXIS_MAX; iAxisNo++)
	{
		g_pDeviceFAS_PR->ServoEnable(iAxisNo, FALSE);
	}

	Sleep(50);

	//연결 종료
	g_pDeviceFAS_PR->Motion_Port_Close();
}

void COctaPadDispenserView::Func_Exit_System_Device_CommPort()
{
	if (g_pDevice_UserData->m_TesterSystemOption.bTestNotePC == TRUE) return;

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Device Comport Close"));

	for(int i = 0; i < 2; i++)
	{
		CString str = _T("");

		if(g_pDevice_CommBalance[i].m_bConnected == TRUE)
		{
			g_pDevice_CommBalance[i].ClosePort();
		}
	}

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		g_pDevice_CommBarcode[i].ClosePort();
	}
}

//////////////////////////////////////////////////////////////////////////
BOOL COctaPadDispenserView::Timeout(DWORD dwStartTime, int nTimeOutSec)
{
	DWORD dwCurTick = GetTickCount();
	double dCalcTmp = 0.0;

	if (dwCurTick>=dwStartTime)
	{
		dCalcTmp = (dwCurTick - dwStartTime)*0.001;
		if(nTimeOutSec > fabs(dCalcTmp))
		{
			return TRUE;
		}

		if(1000 < fabs(dCalcTmp))
		{
			return TRUE;
		}
	} 
	else
	{
		dCalcTmp = (0xFFFFFFFF-(dwStartTime-dwCurTick))*0.001;
		if(nTimeOutSec > fabs(dCalcTmp))
		{
			return TRUE;
		}

		if(1000 < fabs(dCalcTmp))
		{
			return TRUE;
		}
	}
	//ThreadData[m_nThreadIndex].nJobStep		= STEP_ERROR;
	return FALSE;
}
//////////////////////////////////////////////////////////////////////////

int COctaPadDispenserView::Processing_Home()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	int nAlarm = 0;

	int ret = 0;
	int iAxisNo = 0;
	int iNozzleNo = 0;

	CString strLog;

	BOOL bAlarmCheck = FALSE;

	INT m_nStep = 100;

	for(iAxisNo = 0; iAxisNo < 6; iAxisNo++)
	{
		if(g_bHomeEnableAxisList[iAxisNo] == TRUE)
		{
			g_bflagProcessOrg[iAxisNo] = FALSE;
		}
	}

	if(g_pDevice_Motion->m_bBDInitStatus != TRUE)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Motion Board Fail ! Check EzManager RTOS !"), FALSE, FALSE, FALSE, TRUE, 1.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return FALSE;
	}

	//----------------------------------------------------------------------------------------------
	// Board 인식이 되어도 Basic Parameter 및 Home Parameter 재설정 + 축 정보 확인 +  Limit 2개 동시 감지 여부
	//1. 축정보 확인
	long lAxisCnt = g_pDevice_Motion->Get_Info_AllAxisCount();
	if(lAxisCnt != AXIS_CNT_ALL)
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		strLog.Format(_T("Axis Count Check Fail [AxisInfo: %d/%d]"), lAxisCnt, AXIS_CNT_ALL);
		Dlg_MSG_Alarm.Set_MB_Param(strLog, FALSE, FALSE, FALSE, TRUE, 1.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return FALSE;
	}

	//Limit 동시 감지 여부 확인
	for(int i = 0; i < AXIS_CNT_ALL; i++)
	{
		if(g_pDevice_Motion->CheckLimitSensor(i, ERR_ALL_LIMIT) == ERR_ALL_LIMIT)
		{
			CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
			strLog.Format(_T("AxisName[%s] Limit Sensor All Detect Error"), g_pDevice_Motion->GetAxisName(i));
			Dlg_MSG_Alarm.Set_MB_Param(strLog, FALSE, FALSE, FALSE, TRUE, 1.0, 0.0);
			Dlg_MSG_Alarm.DoModal();

			return FALSE;
		}
	}

	//Limit 까지 이상이 없다면 파라미터 재설정
	if(!g_pDevice_Motion->Motion_Axis_Basic_Parameter(0))
	{
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		strLog.Format(_T("Motion Basic Parameter Setting Error"));
		Dlg_MSG_Alarm.Set_MB_Param(strLog, FALSE, FALSE, FALSE, TRUE, 1.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return FALSE;
	}

	g_pDevice_Motion->Motion_Axis_Home_Parameter(0);

	//----------------------------------------------------------------------------------------------

	if(g_bHomeFirstStartMode == TRUE)	//MJJANG // 초기 원점창에서 모든축을 원점 잡을때 True. // 개별축일 경우 False.
	{
		//Conveyor 모터, 컨베이어 축가변 모터는 원점을 자동으로 잡지 않는다.//

		//////////////////////////////////////////////////////////////////////////
		// Bit 초기화
		g_prcMain.m_bTrayReadyPosi = FALSE;

		g_prcMain.m_bDualStartBtnClicked = FALSE;
		g_prcMain.m_bTrayChangeBtnClicked = FALSE;
		g_prcMain.m_bTrayChangeManual = FALSE;
		g_prcMain.m_bStopBtnClicked = FALSE;
		g_prcMain.m_bMeasureBtnClicked = FALSE;
		g_prcMain.m_bNozzleCleanBtnClicked = FALSE;
		g_prcMain.m_bDummyDispBtnClicked = FALSE;

		g_prcMain.m_bDispensingComplete = FALSE;

		for(iNozzleNo = 0; iNozzleNo < NOZZLE_MAX; iNozzleNo++)
		{
			g_prcMain.m_bUseHeadSelect[iNozzleNo] = FALSE;
			g_prcMain.m_bAutoAlarm[iNozzleNo] = FALSE;
			//		g_prcMain.m_bDisp_On_Off[iNozzleNo] = TRUE;

			//교정 동작 무조건 다시 진행 될 수 있도록//
			g_prcMain.bCalibrationComplete[iNozzleNo][0] = FALSE;
			g_prcMain.bCalibrationComplete[iNozzleNo][1] = FALSE;
			g_prcMain.bCalibrationComplete[iNozzleNo][2] = FALSE;
			g_prcMain.bCalibrationComplete[iNozzleNo][3] = FALSE;
			g_prcMain.bCalibrationComplete[iNozzleNo][4] = FALSE;
		}

		g_prcMain.m_nUsedHead = NOZZLE_MAX;

		g_prcMain.m_bTransWait = FALSE;
		g_prcMain.m_nPatNo = 0;
		g_prcMain.m_bLoadWaitingStop = FALSE;

		g_prcMain.m_nGapMeasurePoint = 0;

		g_prcMain.m_bEQ_Running = TRUE;

		g_prcMain.bBuzzerInit = FALSE;

		//////////////////////////////////////////////////////////////////////////

		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("HOME : Home searching Start !"));	
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : Home searching Start !"));	

		m_strHomeStatus = _T("HOME : Home searching Start !");
		m_strHomeStatus_SPD = _T("HOME : Home searching Start !");
		m_nHomeProgressValue = 0;
		m_nHomeProgressValue_SPD = 0;

		if(hwnd_Init != NULL)
		{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

		// 초기 AJIN보드의 알람에러 해제 잘 안됨.
		g_pDevice_Motion->ServoAlarmResetAll();
		pFrame->XSleep(800);
		g_pDevice_Motion->ServoAlarmResetAll();
	}

	// Motor Org searching //////////////////////////////////////////////////////////////////////////

	int nSPDHomeStep = 0;
	DWORD	dwSPDLastTick = 0;
	CString strErrMsg = _T("");

	while(TRUE)
	{
		if (!g_pDevice_Part->CheckStopInputEvent(HEAD_A))
		{	
			strErrMsg.Format(_T("Stop Input Error!!"));
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strErrMsg);
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);

			m_nStep = 8000;
		}

		if (g_pDevice_Part->Check_MotionServoAlarm() == TRUE)
		{	
			strErrMsg.Format(_T("[ERROR] Servo Alarm Error"));
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strErrMsg);
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);

			m_nStep = 8000;
		}

		// Home 진행시 Area Sensor 감지시 Stop
		// 무조건 Area sensor 감지
		if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR_NO_SKIP)) //Door Snsor Interlock 추가 하자...//
		{
			g_pDevice_Motion->Motion_Stop(); //E-Stop 변경 검토...//

			strErrMsg.Format(_T("[ERROR] Area Sensor is detected."));
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strErrMsg);
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);

			m_nStep = 8000;
		}

		if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
		{
			g_pDevice_Motion->Motion_Stop();
			
			strErrMsg.Format(_T("[ERROR] Door Sensor is detected."));
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strErrMsg);
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);

			m_nStep = 8000;
		}

		if (!g_pDevice_Part->Check_EMS_Switch())
		{
			g_pDevice_Motion->Motion_Stop();

			if(g_pDevice_Dio->Dio_InBitRead(IN_SW_SERVO_POWER) == FALSE)
			{	strErrMsg.Format(_T("[ERROR] Servo Amp Power Off"));	}

			if(g_pDevice_Dio->Dio_InBitRead(IN_ACC_EMG) == TRUE)
			{	strErrMsg.Format(_T("[ERROR] EMG SW is detected."));	}

			if(g_pDevice_Dio->Dio_InBitRead(IN_SW_CONTROL_POWER) == FALSE)
			{	strErrMsg.Format(_T("[ERROR] Control Power Switch Off."));	}
			
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strErrMsg);
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);

			m_nStep = 8000;
		}

		switch(nSPDHomeStep)
		{
		case 0:
			{
				for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
				{
					m_nSPDHomeStatus_P[iHeadNozzleNo] = 0;
					m_nSPDHomeStatus_G[iHeadNozzleNo] = 0;
				}

				m_strHomeStatus_SPD = _T("HOME : SPD Pump Home Search Start. Alarm Check");
				m_nHomeProgressValue_SPD = 20;
				if(hwnd_Init != NULL)
				{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

				//전체축 Alarm Check
				for(int iAxisNo = 0; iAxisNo < SPD_AXIS_MAX; iAxisNo++)
				{
					if(g_pDeviceFAS_PR->GetServoAlarm(iAxisNo) == TRUE)
					{
						g_pDeviceFAS_PR->ServoAlarmReset(iAxisNo);
					}

					pFrame->XSleep(100);
					//ServoOn Check
					if(g_pDeviceFAS_PR->GetServoEnable(iAxisNo) != TRUE)
					{
						g_pDeviceFAS_PR->ServoEnable(iAxisNo, TRUE);
					}
				}

				//Alarm 있는 축 확인 => 있으면 Error
				BOOL bAlarmCheck = FALSE;
				for(int iAxisNo = 0; iAxisNo < SPD_AXIS_MAX; iAxisNo++)
				{
					if(g_pDeviceFAS_PR->GetServoAlarm(iAxisNo) == TRUE)
					{
						bAlarmCheck = TRUE;
					}
				}

				if(bAlarmCheck == TRUE)
				{
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, nSPDHomeStep, _T("HOME : SPD Axis Alarm Check Error"));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : SPD Axis Alarm Check Error"));
					nSPDHomeStep = 99;
					break;
				}
				//////////////////////////////////////////////////////////////////////////

				nSPDHomeStep++;
			}
			break;
		case 1:
			{
				m_strHomeStatus_SPD = _T("HOME : SPD Pump Cylinder Check...");
				m_nHomeProgressValue_SPD = 20;
				if(hwnd_Init != NULL)
				{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}


				//Piston 센서 체크 (Up Sensor On && Down Sensor False) => 아닐경우 Up 으로 만들기 => 안되면 Error
				for(int iHeadNo = 0; iHeadNo < SPD_HEAD_MAX; iHeadNo++)
				{
					if(g_pDevice_Part->Check_SPD_Piston_CYL_Pos(iHeadNo, CYL_UP_POS, FALSE) != TRUE)
					{
						g_pDevice_Part->SPD_Piston_CYL_Move(iHeadNo, CYL_UP_POS, FALSE);
					}
				}

				pFrame->XSleep(1000);

				BOOL bPistonUpCheck = TRUE;
				for(int iHeadNo = 0; iHeadNo < SPD_HEAD_MAX; iHeadNo++)
				{
					if(g_pDevice_Part->Check_SPD_Piston_CYL_Pos(iHeadNo, CYL_UP_POS, FALSE) != TRUE)
					{
						bPistonUpCheck = FALSE;
					}
				}
				if(bPistonUpCheck != TRUE)
				{
					m_strHomeStatus_SPD = _T("HOME :  SPD Piston CYL Up Check Error");
					if(hwnd_Init != NULL)
					{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, nSPDHomeStep, _T("HOME : SPD Piston CYL Up Check Error"));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : SPD Piston CYL Up Check Error"));
					nSPDHomeStep = 99;
					break;
				}

				//////////////////////////////////////////////////////////////////////////
				//Gate 위치 체크
				BOOL bGateOpenCheck = FALSE;
				for(int iHeadNo = 0; iHeadNo < SPD_HEAD_MAX; iHeadNo++)
				{
					if(g_pDevice_Part->Check_SPD_G_Position(iHeadNo, G_OPEN_POS, FALSE) == TRUE)
					{
						//시계방향 45도 움직이고 Home 잡기
						g_pDevice_Part->Move_SPD_G_IncMove(iHeadNo, 260);	
						Sleep(1000);
					}

					if(g_pDevice_Part->Check_SPD_G_Position(iHeadNo, G_OPEN_POS, FALSE) == TRUE)
					{
						bGateOpenCheck = TRUE;
						break;
					}
				}

				if(bGateOpenCheck == TRUE)
				{
					m_strHomeStatus_SPD = _T("HOME : Gate Open Position Check Error");
					if(hwnd_Init != NULL)
					{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, nSPDHomeStep, _T("HOME : SPD Gate Open Position Check Error"));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : SPD Gate Open Position Check Error"));
					nSPDHomeStep = 99;
					break;
				}
				//////////////////////////////////////////////////////////////////////////
				for(int i = 0; i < NOZZLE_MAX; i++)
				{
					m_nSPDHomeStatus_G[i] = 1;
				}

				m_strHomeStatus_SPD = _T("HOME : SPD Gate Axis Home Search Start");
				m_nHomeProgressValue_SPD = 40;

				if(hwnd_Init != NULL)
				{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

				// Gate Motor Home Seraching == Gate Open Position//
				for(int iGAxisNo = SPD_AXIS_G1; iGAxisNo < SPD_AXIS_G4+1; iGAxisNo++)
				{
					g_pDeviceFAS_PR->Motion_Home_Start(iGAxisNo);
					pFrame->XSleep(200);

					strLog.Format(_T("[MOTION] SPD G Axis[%d] Homing..."), iGAxisNo);
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, nSPDHomeStep, _T(strLog));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T(strLog));
				}
				dwSPDLastTick = GetTickCount();

				nSPDHomeStep++;
			}
			break;
		case 2:
			{
				if(!Timeout(dwSPDLastTick, 60))
				{
					m_strHomeStatus_SPD = _T("HOME : SPD Gate Axis 60sec Time out Error");
					if(hwnd_Init != NULL)
					{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, nSPDHomeStep, _T("HOME : Gate Axis Home searching 60sec Time out Error"));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : Gate Axis Home searching 60sec Time out Error"));
					nSPDHomeStep = 99;
					break;
				}

				BOOL*	bError		= new BOOL;
				BOOL*	bHomeEnd	= new BOOL;
				int*	iLimit		= new int;
				*bError		= FALSE;
				*bHomeEnd	= TRUE;
				*iLimit		= 0;

				int nHomeAllRst = RETURN_END;

				for(int iGAxisNo = SPD_AXIS_G1; iGAxisNo < SPD_AXIS_G4+1; iGAxisNo++)
				{
					g_pDeviceFAS_PR->GetAxisState(long(iGAxisNo), bError, bHomeEnd, iLimit);
					pFrame->XSleep(10);

					if(*bError == TRUE)
					{
						for(int i=0; i<SPD_AXIS_MAX; i++)
						{
							g_pDeviceFAS_PR->MoveStop(long(i));
						}

						nHomeAllRst = RETURN_ERROR;						
					}

					if(*bHomeEnd == FALSE)
					{
						nHomeAllRst = RETURN_CONTINUE;
					}
				}

				if(nHomeAllRst != RETURN_END)
				{
					if(nHomeAllRst == RETURN_ERROR)
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, nSPDHomeStep, _T("HOME : SPD Axis Motor Alarm Error"));
						((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : SPD Axis Motor Alarm Error"));

						for(int i = 0; i < NOZZLE_MAX; i++)
						{
							m_nSPDHomeStatus_G[i] = -1;
						}

						m_strHomeStatus_SPD = _T("HOME : SPD Gate Axis Home Error");
						if(hwnd_Init != NULL)
						{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

						nSPDHomeStep = 99;
					}
					break;
				}

				//Home 완료시 SetCommand 0.0
				for(int iGAxisNo = SPD_AXIS_G1; iGAxisNo < SPD_AXIS_G4+1; iGAxisNo++)
				{
					g_pDeviceFAS_PR->ServoClearPosition(iGAxisNo);
				}

				//Open Sensor 감지를 위한 동작... Home Offset Move => 마지막 Ready 위치 이동으로 변경
				for(int iHeadNo = 0; iHeadNo < SPD_HEAD_MAX; iHeadNo++)
				{
					g_pDevice_Part->Move_SPD_G_GatePos(iHeadNo, G_CLOSE_POS, FALSE);
				}

				for(int i = 0; i < NOZZLE_MAX; i++)
				{
					m_nSPDHomeStatus_G[i] = 2;
					m_nSPDHomeStatus_P[i] = 1;
				}

				m_strHomeStatus_SPD = _T("HOME : SPD Pump Axis Home Search Start");
				m_nHomeProgressValue_SPD = 60;
				if(hwnd_Init != NULL)
				{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

				// P Axis Home Search
				for(int iPAxisNo = SPD_AXIS_P1; iPAxisNo < SPD_AXIS_P4+1; iPAxisNo++)
				{
					g_pDeviceFAS_PR->Motion_Home_Start(iPAxisNo);
					pFrame->XSleep(100);

					strLog.Format(_T("[MOTION] SPD P Axis[%d] Homing..."), iPAxisNo);
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, nSPDHomeStep, _T(strLog));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T(strLog));
				}
				dwSPDLastTick = GetTickCount();

				nSPDHomeStep++;
			}
			break;
		case 3:
			{
				if(!Timeout(dwSPDLastTick, 60))
				{
					m_strHomeStatus_SPD = _T("HOME : SPD Pump Axis 60sec Time out Error");
					if(hwnd_Init != NULL)
					{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, nSPDHomeStep, _T("HOME : Pump Axis Home searching 60sec Time out Error"));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : Pump Axis Home searching 60sec Time out Error"));
					nSPDHomeStep = 99;
					break;
				}

				BOOL*	bError		= new BOOL;
				BOOL*	bHomeEnd	= new BOOL;
				int*	iLimit		= new int;
				*bError		= FALSE;
				*bHomeEnd	= TRUE;
				*iLimit		= 0;

				int nHomeAllRst = RETURN_END;

				for(int iPAxisNo = SPD_AXIS_P1; iPAxisNo < SPD_AXIS_P4+1; iPAxisNo++)
				{
					g_pDeviceFAS_PR->GetAxisState(long(iPAxisNo), bError, bHomeEnd, iLimit);
					pFrame->XSleep(10);

					if(*bError == TRUE)
					{
						for(int i=0; i < SPD_AXIS_MAX; i++)
						{
							g_pDeviceFAS_PR->MoveStop(long(i));
						}

						nHomeAllRst = RETURN_ERROR;						
					}

					if(*bHomeEnd == FALSE)
					{
						nHomeAllRst = RETURN_CONTINUE;
					}
				}

				if(nHomeAllRst != RETURN_END)
				{
					if(nHomeAllRst == RETURN_ERROR)
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, nSPDHomeStep, _T("HOME : SPD Axis Motor Alarm Error"));
						((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : SPD Axis Motor Alarm Error"));

						for(int i = 0; i < NOZZLE_MAX; i++)
						{
							m_nSPDHomeStatus_P[i] = -1;
						}

						m_strHomeStatus_SPD = _T("HOME : SPD Pump Axis Home Error");
						if(hwnd_Init != NULL)
						{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

						nSPDHomeStep = 99;
					}
					break;
				}

				//Home 완료시 SetCommand 0.0  SetActualPos 0.0
				for(int iPAxisNo = SPD_AXIS_P1; iPAxisNo < SPD_AXIS_P4+1; iPAxisNo++)
				{
					g_pDeviceFAS_PR->ServoClearPosition(iPAxisNo);
				}

				for(int i = 0; i < NOZZLE_MAX; i++)
				{
					m_nSPDHomeStatus_P[i] = 2;
				}

				m_strHomeStatus_SPD = _T("HOME : SPD Pump Axis Home Search OK");
				m_nHomeProgressValue_SPD = 80;
				if(hwnd_Init != NULL)
				{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

				nSPDHomeStep++;
			}
			break;
		case 4:
			{
				//실린더 Up 상태 재확인 => 아니면 Error
				BOOL bPistonUpCheck = TRUE;
				for(int iHeadNo = 0; iHeadNo < SPD_HEAD_MAX; iHeadNo++)
				{
					if(g_pDevice_Part->Check_SPD_Piston_CYL_Pos(iHeadNo, CYL_UP_POS, FALSE) != TRUE)
					{
						bPistonUpCheck = FALSE;
					}
				}

				if(bPistonUpCheck != TRUE)
				{
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, nSPDHomeStep, _T("HOME : Piston Cylinder Up Pos Check Error"));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : Piston Cylinder Up Pos Check Error"));
					nSPDHomeStep = 99;
					break;
				}

				m_strHomeStatus_SPD = _T("HOME : SPD Ready Position Move");
				m_nHomeProgressValue_SPD = 90;
				if(hwnd_Init != NULL)
				{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

				nSPDHomeStep++;
			}
			break;
		case 5:
			{
				for(int iHeadNo = 0; iHeadNo < SPD_HEAD_MAX; iHeadNo++)
				{
					g_pDevice_Part->Move_SPD_P_ReadyPos(iHeadNo, FALSE);
				}

				//////////////////////////////////////////////////////////////////////////
				dwSPDLastTick = GetTickCount();
				nSPDHomeStep++;
			}
			break;
		case 6:
			{			
				if(!Timeout(dwSPDLastTick, 30))
				{
					m_strHomeStatus_SPD = _T("HOME : SPD Pump Axis 30sec Time out Error");
					if(hwnd_Init != NULL)
					{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, nSPDHomeStep, _T("HOME : Pump Axis Ready Move 30sec Timeout Error"));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : Pump Axis Ready Move 30sec Timeout Error"));
					nSPDHomeStep = 99;
					break;
				}
				//////////////////////////////////////////////////////////////////////////
				BOOL bDoneCheck = TRUE;
				long lPAxis[4] = {SPD_AXIS_P1, SPD_AXIS_P2, SPD_AXIS_P3, SPD_AXIS_P4};
				
				for(int iHeadNo = 0; iHeadNo < SPD_HEAD_MAX; iHeadNo++)
				{
					double dPos = 0.0;
					g_pDeviceFAS_PR->GetActualPos(lPAxis[iHeadNo], &dPos);

					if(		(g_pDeviceFAS_PR->GetAxisMotionEnd(lPAxis[iHeadNo]) != TRUE)
						||	(fabs(dPos-g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dSuctionPosition) > 10))
					{
						bDoneCheck = FALSE;
						break;
					}
				}

				if(bDoneCheck != TRUE)
				{		break;		}
				
				//////////////////////////////////////////////////////////////////////////

				m_strHomeStatus_SPD = _T("HOME : SPD Pump Axis Home Search OK");
				m_nHomeProgressValue_SPD = 100;
				if(hwnd_Init != NULL)
				{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

				nSPDHomeStep = 100;	//Home 완료
			}
			break;
		case 99:
			{	pFrame->XSleep(5);	}
			break;
		case 100:
			{	pFrame->XSleep(5);	}
			break;
		default:
			break;
		}

		////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		if(nSPDHomeStep == 99)
		{
			//SPD Home Error 면 아래 Home Sequence 중단
			strErrMsg.Format(_T("SPD Home Sequence Error. Home STOP"));
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
			((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
			m_nStep = 8000;
		}

		////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		switch(m_nStep) 
		{
		case 100:
			if(    (g_bHomeEnableAxisList[HEAD_Z1_A] == FALSE) 
				&& (g_bHomeEnableAxisList[HEAD_Z2_A] == FALSE) 
				&& (g_bHomeEnableAxisList[HEAD_Z3_A] == FALSE) 
				&& (g_bHomeEnableAxisList[HEAD_Z4_A] == FALSE) )
			{
				m_nStep = 110;
				break;
			}

			//////////////////////////////////////////////////////////////////////////
			m_strHomeStatus = _T("HOME : Head Z1 ~ Z4 Home Search Start...");
			m_nHomeProgressValue = 20;
			if(hwnd_Init != NULL)
			{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

			if(g_bHomeEnableAxisList[HEAD_Z1_A] == TRUE)
			{
				g_pDevice_Motion->ServoEnable(HEAD_Z1_A, TRUE);
				g_pDevice_Motion->CheckServoEnable(HEAD_Z1_A);
				Sleep(200);
				if( g_pDevice_Motion->HomeStart(HEAD_Z1_A) == FALSE)
				{
					g_pDevice_Motion->MoveStop(HEAD_Z1_A);
					strErrMsg.Format(_T("HEAD Z1 Home searching start Error"));
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
					m_nStep = 8000;
					break;
				}
				else 
				{
					strLog.Format("[MOTION] Head Z1 Homing...");
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T(strLog));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T(strLog));

					m_dwLastTick = GetTickCount();
					m_nStep = 101;
				}
			}

			if(g_bHomeEnableAxisList[HEAD_Z2_A] == TRUE)
			{
				g_pDevice_Motion->ServoEnable(HEAD_Z2_A, TRUE);
				g_pDevice_Motion->CheckServoEnable(HEAD_Z2_A);
				Sleep(200);
				if( g_pDevice_Motion->HomeStart(HEAD_Z2_A) == FALSE)
				{
					g_pDevice_Motion->MoveStop(HEAD_Z2_A);
					strErrMsg.Format(_T("HEAD Z2 Home searching start Error"));
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
					m_nStep = 8000;
					break;
				}
				else 
				{
					strLog.Format("[MOTION] Head Z2 Homing...");
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, m_nStep, _T(strLog));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T(strLog));

					m_dwLastTick = GetTickCount();
					m_nStep = 101;
				}
			}

			if(g_bHomeEnableAxisList[HEAD_Z3_A] == TRUE)
			{
				g_pDevice_Motion->ServoEnable(HEAD_Z3_A, TRUE);
				g_pDevice_Motion->CheckServoEnable(HEAD_Z3_A);
				Sleep(200);
				if( g_pDevice_Motion->HomeStart(HEAD_Z3_A) == FALSE)
				{
					g_pDevice_Motion->MoveStop(HEAD_Z3_A);
					strErrMsg.Format(_T("HEAD Z3 Home searching start Error"));
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
					m_nStep = 8000;
					break;
				}
				else 
				{
					strLog.Format("[MOTION] Head Z3 Homing...");
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, m_nStep, _T(strLog));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T(strLog));

					m_dwLastTick = GetTickCount();
					m_nStep = 101;
				}
			}

			if(g_bHomeEnableAxisList[HEAD_Z4_A] == TRUE)
			{
				g_pDevice_Motion->ServoEnable(HEAD_Z4_A, TRUE);
				g_pDevice_Motion->CheckServoEnable(HEAD_Z4_A);
				pFrame->XSleep(200);	
				if( g_pDevice_Motion->HomeStart(HEAD_Z4_A) == FALSE)
				{
					g_pDevice_Motion->MoveStop(HEAD_Z4_A);

					strErrMsg.Format(_T("HEAD Z4 Home searching start Error"));
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
					m_nStep = 8000;
					break;
				}
				else 
				{
					strLog.Format("[MOTION] Head Z4 Homing...");
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, m_nStep, _T(strLog));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T(strLog));

					m_dwLastTick = GetTickCount();
					m_nStep = 101;
				}
			}
			//////////////////////////////////////////////////////////////////////////


			break;
		case 101:
			{
				// uHomeResult 설정
				// HOME_SUCCESS          = 0x01    // 홈 완료
				// HOME_SEARCHING        = 0x02    // 홈검색중
				// HOME_ERR_GNT_RANGE    = 0x10    // 홈 검색 범위를 벗어났을경우
				// HOME_ERR_USER_BREAK   = 0x11    // 속도 유저가 임의로 정지명령을 내렸을경우
				// HOME_ERR_VELOCITY     = 0x12    // 속도 설정 잘못했을경우
				// HOME_ERR_AMP_FAULT    = 0x13    // 서보팩 알람 발생 에러
				// HOME_ERR_NEG_LIMIT    = 0x14    // (-)방향 구동중 (+)리미트 센서 감지 에러    
				// HOME_ERR_POS_LIMIT    = 0x15    // (+)방향 구동중 (-)리미트 센서 감지 에러
				// HOME_ERR_NOT_DETECT   = 0x16    // 지정한 신호 검출하지 못 할 경우 에러
				// HOME_ERR_UNKNOWN      = 0xFF

				if(!Timeout(m_dwLastTick, 60))
				{
					strErrMsg.Format(_T("HOME : Head Z Home searching 60sec Time out Error"));
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
					m_nStep = 8000;
					break;
				}

				int uHomeResult[NOZZLE_MAX];
				uHomeResult[NOZZLE_1] = g_pDevice_Motion->GetHomeState(HEAD_Z1_A);
				uHomeResult[NOZZLE_2] = g_pDevice_Motion->GetHomeState(HEAD_Z2_A);
				uHomeResult[NOZZLE_3] = g_pDevice_Motion->GetHomeState(HEAD_Z3_A);
				uHomeResult[NOZZLE_4] = g_pDevice_Motion->GetHomeState(HEAD_Z4_A);

				if(g_bHomeEnableAxisList[HEAD_Z1_A] == TRUE)
				{
					if(uHomeResult[NOZZLE_1] != HOME_SUCCESS	&&	uHomeResult[NOZZLE_1] != HOME_SEARCHING)
					{
						g_pDevice_Motion->MoveStop(HEAD_Z1_A);

						strErrMsg.Format(_T("HOME : Head Z1 Home searching Error"));
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
						((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
						m_nStep = 8000;
						break;
					}
				}
				if(g_bHomeEnableAxisList[HEAD_Z2_A] == TRUE)
				{
					if(uHomeResult[NOZZLE_2] != HOME_SUCCESS	&&	uHomeResult[NOZZLE_2] != HOME_SEARCHING)
					{
						g_pDevice_Motion->MoveStop(HEAD_Z2_A);

						strErrMsg.Format(_T("HOME : Head Z2 Home searching Error"));
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
						((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
						m_nStep = 8000;
						break;
					}
				}
				if(g_bHomeEnableAxisList[HEAD_Z3_A] == TRUE)
				{
					if(uHomeResult[NOZZLE_3] != HOME_SUCCESS	&&	uHomeResult[NOZZLE_3] != HOME_SEARCHING)
					{
						g_pDevice_Motion->MoveStop(HEAD_Z3_A);

						strErrMsg.Format(_T("HOME : Head Z3 Home searching Error"));
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
						((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
						m_nStep = 8000;
						break;
					}
				}
				if(g_bHomeEnableAxisList[HEAD_Z4_A] == TRUE)
				{
					if(uHomeResult[NOZZLE_4] != HOME_SUCCESS	&&	uHomeResult[NOZZLE_4] != HOME_SEARCHING)
					{
						g_pDevice_Motion->MoveStop(HEAD_Z4_A);

						strErrMsg.Format(_T("HOME : Head Z4 Home searching Error"));
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
						((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
						m_nStep = 8000;
						break;
					}
				}


				if(	   ((g_bHomeEnableAxisList[HEAD_Z1_A] == FALSE) || (uHomeResult[NOZZLE_1] == HOME_SUCCESS))
					&& ((g_bHomeEnableAxisList[HEAD_Z2_A] == FALSE) || (uHomeResult[NOZZLE_2] == HOME_SUCCESS)) 
					&& ((g_bHomeEnableAxisList[HEAD_Z3_A] == FALSE) || (uHomeResult[NOZZLE_3] == HOME_SUCCESS)) 
					&& ((g_bHomeEnableAxisList[HEAD_Z4_A] == FALSE) || (uHomeResult[NOZZLE_4] == HOME_SUCCESS)) )
				{	
					for(int iAxisNo = HEAD_Z1_A; iAxisNo <= HEAD_Z4_A; iAxisNo++)
					{
						if(g_bHomeEnableAxisList[iAxisNo] == TRUE)
						{
							g_bflagProcessOrg[iAxisNo] = TRUE;
						}
					}

					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, m_nStep, _T("HOME : HEAD Z Home searching End"));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : HEAD Z Home searching OK"));
					m_dwLastTick = GetTickCount();
		
					m_nStep = 110;
				}

				m_strHomeStatus = _T("HOME : Head Z1 ~ Z4 Home Search Success");
				m_nHomeProgressValue = 40;
				if(hwnd_Init != NULL)
				{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

				Sleep(300);
			}
			break;

			//////////////////////////////////////////////////////////////////////////
		case 110:
			if(    (g_bHomeEnableAxisList[HEAD_X_A] == FALSE) 
				&& (g_bHomeEnableAxisList[HEAD_Y_A] == FALSE) )
			{
				m_nStep = 9000;
				break;
			}

			m_strHomeStatus = _T("HOME : Head X,Y Home Search Start...");
			m_nHomeProgressValue = 60;
			if(hwnd_Init != NULL)
			{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

			if(g_bHomeEnableAxisList[HEAD_X_A] == TRUE)
			{
				g_pDevice_Motion->ServoEnable(HEAD_X_A, TRUE);
				pFrame->XSleep(1000);	
			}
			if(g_bHomeEnableAxisList[HEAD_Y_A] == TRUE)
			{
				g_pDevice_Motion->ServoEnable(HEAD_Y_A, TRUE);
				pFrame->XSleep(1000);	
			}

			if(g_bHomeEnableAxisList[HEAD_X_A] == TRUE)
			{
				if( g_pDevice_Motion->HomeStart(HEAD_X_A) == FALSE )
				{	
					strErrMsg.Format(_T("HOME : HEAD X Home searching start Error"));
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
					m_nStep = 8000;
					break;
				}
				strLog.Format("[MOTION] Head X Homing...");
				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, m_nStep, _T(strLog));
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T(strLog));
			}
			if(g_bHomeEnableAxisList[HEAD_Y_A] == TRUE)
			{
				if( g_pDevice_Motion->HomeStart(HEAD_Y_A) == FALSE )
				{	
					strErrMsg.Format(_T("HOME : HEAD Y Home searching start Error"));
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
					m_nStep = 8000;
					break;
				}

				strLog.Format("[MOTION] Head Y Homing...");
				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, m_nStep, _T(strLog));
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T(strLog));
			}
			m_dwLastTick = GetTickCount();
			m_nStep = 120;

			break;

		case 120:
			if(!Timeout(m_dwLastTick, 60))
			{
				strErrMsg.Format(_T("HOME : Header X Y Home searching 60sec Time out Error"));
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
				m_nStep = 8000;
				break;
			}

			// 무조건 Area sensor 감지
			if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR_NO_SKIP))
			{

				g_pDevice_Motion->Motion_Stop(); //E-Stop 변경 검토...//

				m_nStep = 8000;

				strErrMsg.Format(_T("Area Sensor is detected. / All Axis  are Stopped !"));
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strErrMsg);
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
				
			}

			if(	   ((g_bHomeEnableAxisList[HEAD_X_A] == FALSE) || (g_pDevice_Motion->CheckHomeEnd(HEAD_X_A) == TRUE))
				&& ((g_bHomeEnableAxisList[HEAD_Y_A] == FALSE) || (g_pDevice_Motion->CheckHomeEnd(HEAD_Y_A) == TRUE)) )
			{	
				strLog.Format("[MOTION] HEAD X,Y Homing 완료");
				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T(strLog));


 				// 모터 공진으로 인해, 소량 이동함.
				if( g_pDevice_Motion->MoveInc(HEAD_Y_A, 10, 25, TRUE) == FALSE )
 				{	
					strErrMsg.Format(_T("HOME : HEAD Y Moving Error"));
 					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
 					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
 					m_nStep = 8000;
 					break;
 				}

				g_bflagProcessOrg[HEAD_X_A] = TRUE;
				g_bflagProcessOrg[HEAD_Y_A] = TRUE;

				m_strHomeStatus = _T("HOME : Head X,Y Home Search Sucess!!");
				m_nHomeProgressValue = 80;
				if(hwnd_Init != NULL)
				{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

				//////////////////////////////////////////////////////////////////////////
				m_dwLastTick = GetTickCount();
				m_nStep = 290;				
			}
			break;

			//////////////////////////////////////////////////////////////////////////
		case 290:
			if(!Timeout(m_dwLastTick, 60))
			{
				strErrMsg.Format(_T("HOME : SPD Home Search Check 60sec Time out Error"));
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, m_nStep, strErrMsg);
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strErrMsg);
				m_nStep = 8000;
				break;
			}

			pFrame->XSleep(10);

			if(nSPDHomeStep == 100)
			{
				//SPD Home 완료 확인 후 시퀀스 종료
				m_nStep = 9000;
			}
			break;
		case 8000:// err
			{
				// 상태표시
				Func_MC_ResultDisplay(ALIGNCENTER, MIDRED, "ERROR");

				for(iAxisNo = 0; iAxisNo < 6; iAxisNo++)
				{
					if(g_bHomeEnableAxisList[iAxisNo] == TRUE)
					{
						g_bflagProcessOrg[iAxisNo] = FALSE;
					}
				}

				for(int iHeadNo = 0; iHeadNo < SPD_HEAD_MAX; iHeadNo++)
				{
					g_bflagProcessOrgSPD[iHeadNo][0] = FALSE;
					g_bflagProcessOrgSPD[iHeadNo][1] = FALSE;
				}

				g_prcMain.m_bEQ_Running = FALSE;

				g_pDevice_Motion->MoveStop_All();
				g_pDeviceFAS_PR->MoveStop_All();

				//---------------------------------------------------
				m_strHomeStatus = strErrMsg;
				if(hwnd_Init != NULL)
				{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}
				//---------------------------------------------------

				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, m_nStep, _T("HOME : Home searching FAIL !"));
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : Home searching FAIL !"));

				g_pDevice_Part->TowerLampControl(LAMP_EMERGENCY);	

				return FALSE;
			}			
			break;

		case 9000://정상 동작완료
			{
				//////////////////////////////////////////////////////////////////////////
				//SPD LAST Check
				BOOL bGateOpenCheck = TRUE;
				BOOL bPumpPosCheck = TRUE;
				for(int iHeadNo = 0; iHeadNo < SPD_HEAD_MAX; iHeadNo++)
				{
					g_bflagProcessOrgSPD[iHeadNo][0] = TRUE;	//P축
					g_bflagProcessOrgSPD[iHeadNo][1] = TRUE;	//G축

					if(g_pDevice_Part->Check_SPD_G_Position(iHeadNo, G_CLOSE_POS, FALSE) != TRUE)
					{
						bGateOpenCheck = FALSE;
					}

					long lPAxisNo[4] = {SPD_AXIS_P1, SPD_AXIS_P2, SPD_AXIS_P3, SPD_AXIS_P4};
					double dPos = 0.0;
					g_pDeviceFAS_PR->GetActualPos(lPAxisNo[iHeadNo], &dPos);

					if(fabs(dPos - g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dSuctionPosition) > 5.0)
					{
						bPumpPosCheck = FALSE;
					}				
				}

				if(bGateOpenCheck != TRUE)
				{
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, m_nStep, _T("HOME : Gate Open Sensor Check FAIL !"));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : Gate Open Sensor Check FAIL !"));
					m_nStep = 8000;
					break;
				}

				if(bPumpPosCheck != TRUE)
				{
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, m_nStep, _T("HOME : Pump Position Check FAIL !"));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : Pump Position Check FAIL !"));
					m_nStep = 8000;
					break;
				}
				//////////////////////////////////////////////////////////////////////////

				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, m_nStep, _T("HOME : Home searching OK !"));
				((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("HOME : Home searching OK !"));

				m_strHomeStatus = _T("HOME : All Axis Home searching OK !");
				m_nHomeProgressValue = 100;
				if(hwnd_Init != NULL)
				{	::SendMessage(hwnd_Init, WM_USER_MESSAGE1, NULL, NULL);	}

				g_pDevice_Part->TowerLampControl(LAMP_FINISH);
				g_prcDisp.m_nDummyDispCurCycleCnt_BeforeStart = 0;

				for(iAxisNo = 0; iAxisNo < 6; iAxisNo++)
				{
					if(g_bHomeEnableAxisList[iAxisNo] == TRUE)
					{
						g_bflagProcessOrg[iAxisNo] = TRUE;
					}
				}
				g_prcMain.m_bEQ_Running = FALSE;


				if(g_bHomeFirstStartMode == TRUE) 	//MJJANG	// 초기 원점창에서 모든축을 원점 잡을때 True. // 개별축일 경우 False.	
				{
					g_bHomeFirstStartMode = FALSE;
				}


				for(int nIndex=0;nIndex<Thread_Last;nIndex++)
				{
					ThreadData[nIndex].nJobStep			= STEP_IDLE;
				}

				g_pDevice_Part->JigClamp_On(0, FALSE, FALSE);
				g_pDevice_Part->JigClamp_On(1, FALSE, FALSE);
				g_pDevice_Part->JigClamp_On(2, FALSE, FALSE);
				g_pDevice_Part->JigClamp_On(3, FALSE, FALSE);

				g_pDevice_Part->NozzleClean_CYL_On(0, FALSE, FALSE);
				g_pDevice_Part->NozzleClean_CYL_On(2, FALSE, FALSE);

				return TRUE;
			}
			break;
		default:
			break;
		}
	}
}

// COctaPadDispenserView 진단

#ifdef _DEBUG
void COctaPadDispenserView::AssertValid() const
{
	CFormView::AssertValid();
}

void COctaPadDispenserView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

COctaPadDispenserDoc* COctaPadDispenserView::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(COctaPadDispenserDoc)));
	return (COctaPadDispenserDoc*)m_pDocument;
}
#endif //_DEBUG

void COctaPadDispenserView::Display_Jig_Status()
{
	// Status 상태 표시 갱신 ////////////////////////////////////////////////////////////////////////

	//	nJigStatus[HEAD_MAX]; //0 : Disable, 1 : Ready Clamp, 2 : Ready Unclamp  3 : PASS, 4 : Laser Fail, 5 : Processing

	for(int iHeadNo = NOZZLE_1; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		if(g_prcMain.nJigStatus[iHeadNo] == JIG_DISABLE) //Disable (Recipe No 선택, Not USE 선택)
		{
			//m_ctrlElblView_JigStatus[iHeadNo].SetWindowText("Disable");
			if(m_ctrlElblView_JigStatus[iHeadNo].GetBackColor() != DARKGRAY)
			{	m_ctrlElblView_JigStatus[iHeadNo].SetBackColor(DARKGRAY);	}
			//m_ctrlElblView_JigStatus[iHeadNo].SetBackColor(WHITE);
		}
		else if(g_prcMain.nJigStatus[iHeadNo] == JIG_READY_UNCLAMP) //Ready Unclamp
		{
			if(g_prcMain.m_bDispensingComplete == FALSE)
			{
				if(m_ctrlElblView_JigStatus[iHeadNo].GetBackColor() != WHITE)
				{	
					m_ctrlElblView_JigStatus[iHeadNo].SetBackColor(WHITE);	
				}
			}
			else
			{
				if(g_prcMain.m_bStatusInit[iHeadNo] == TRUE)
				{
					//m_ctrlElblView_JigStatus[iHeadNo].SetWindowText("Ready");
					if(m_ctrlElblView_JigStatus[iHeadNo].GetBackColor() != WHITE)
					{
						m_ctrlElblView_JigStatus[iHeadNo].SetBackColor(WHITE);	
					}
				}
			}
		}
		else if(g_prcMain.nJigStatus[iHeadNo] == JIG_READY_CLAMP) //Ready Clamp
		{
			if(g_prcMain.m_bDispensingComplete == FALSE)
			{
				if(m_ctrlElblView_JigStatus[iHeadNo].GetBackColor() != WHITE)
				{	m_ctrlElblView_JigStatus[iHeadNo].SetBackColor(WHITE);	}
			}
			else
			{
				if(g_prcMain.m_bStatusInit[iHeadNo] == TRUE)
				{
					//m_ctrlElblView_JigStatus[iHeadNo].SetWindowText("Ready");
					//m_ctrlElblView_JigStatus[iHeadNo].SetBackColor(GREEN);
					if(m_ctrlElblView_JigStatus[iHeadNo].GetBackColor() != WHITE)
					{	
						m_ctrlElblView_JigStatus[iHeadNo].SetBackColor(WHITE);	
					}
				}
			}
		}
		else if(g_prcMain.nJigStatus[iHeadNo] == JIG_PASS) //PASS
		{
			//m_ctrlElblView_JigStatus[iHeadNo].SetWindowText("PASS");
			if(m_ctrlElblView_JigStatus[iHeadNo].GetBackColor() != GREEN)
			{	m_ctrlElblView_JigStatus[iHeadNo].SetBackColor(GREEN);	}
		}
// 		else if(g_prcMain.nJigStatus[iHeadNo] == JIG_HEIGHT_FAIL) //Height Fail
// 		{
// 			//m_ctrlElblView_JigStatus[iHeadNo].SetWindowText("Laser Fail");
// 			if(m_ctrlElblView_JigStatus[iHeadNo].GetBackColor() != RED)
// 			{	m_ctrlElblView_JigStatus[iHeadNo].SetBackColor(RED);	}
// 		}
		else if(g_prcMain.nJigStatus[iHeadNo] == JIG_PROCESSING) //Processing
		{
			//m_ctrlElblView_JigStatus[iHeadNo].SetWindowText("Processing");
			if(m_ctrlElblView_JigStatus[iHeadNo].GetBackColor() != YELLOW)
			{	m_ctrlElblView_JigStatus[iHeadNo].SetBackColor(YELLOW);	}
		}
		else //default//disable
		{
			//m_ctrlElblView_JigStatus[iHeadNo].SetWindowText("Disable");
			if(m_ctrlElblView_JigStatus[iHeadNo].GetBackColor() != DARKGRAY)
			{	m_ctrlElblView_JigStatus[iHeadNo].SetBackColor(DARKGRAY);	}
		}

		int iInJigDetect = IN_JIG_DETECT_1 + iHeadNo;

		// Jig 감지센서 중, 센서 1로 Head1,2 대응, 센서 3으로 Head3,4 대응할 경우.
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13 == TRUE) 
		{
			if(iInJigDetect == IN_JIG_DETECT_2)
			{	iInJigDetect = IN_JIG_DETECT_1;			}
			else if(iInJigDetect == IN_JIG_DETECT_4)
			{	iInJigDetect = IN_JIG_DETECT_3;			}
		}

		if( (  (g_pDevice_Dio->Dio_InBitRead(iInJigDetect) == TRUE) 
			|| (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedJigDetect == FALSE))
			&& (g_prcMain.nJigStatus[iHeadNo] != JIG_DISABLE)) //Clamp
		{
			if(m_bView_Jig_Pic_isShowed[iHeadNo] == FALSE)
			{
				m_ctrlElbl_View_Jig_Pic[iHeadNo].ShowWindow(TRUE);	//Jig 화면 이미지 보임
				m_bView_Jig_Pic_isShowed[iHeadNo] = TRUE;
			}
		}
		else
		{
			if(m_bView_Jig_Pic_isShowed[iHeadNo] == TRUE)
			{
				m_ctrlElbl_View_Jig_Pic[iHeadNo].ShowWindow(FALSE);	//Jig 화면 이미지 숨김
				m_bView_Jig_Pic_isShowed[iHeadNo] = FALSE;
			}
		}
	}
}

void COctaPadDispenserView::OnTimer(UINT_PTR nIDEvent)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	CTime time;
	CString str;
	CString strWeightDisplay = _T("");

	CString strAirPressureDisplay = _T("");
	double dTempAIR[NOZZLE_MAX] = {0.0, };

	int nHeadCount = 0;
	int nCalibCount = 0;


	switch(nIDEvent) 
	{
// 		case TIMER_DISP_PRESSURE_LOG:
// 		{
// 			if(ThreadData[Thread_DISP].nJobStep == DISP_DROP_START)
// 			{
// 				int nTempAIR[4] = {0, 0, 0, 0};
// 				CString strAirPressureLog;
// 
// 				//Diap Pressure 모니터링
// // 				for(int i = 0; i < NOZZLE_MAX; i++)
// // 				{
// // 					nTempAIR[i] = g_TopCon3.GetTopPressure(i) / 1000; //kPa
// // 				}
// 
// 				strAirPressureLog.Format(" == Pressure ==  H1 %d kPa, H2 %d kPa, H3 %d kPa, H4 %d kPa", nTempAIR[0], nTempAIR[1], nTempAIR[2], nTempAIR[3]);
// 				g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, strAirPressureLog);
// 			}
// 		}
// 		break;

	case TIMER_BUZZER_OFF:

		//			Func_BuzzerOff();
		break;

	case TIMER_EXT_IO_MONITOR:
		{
			UINT nID[4] = {IDC_ELBL_VIEW_SYRINGE_TIME_H1, IDC_ELBL_VIEW_SYRINGE_TIME_H2, IDC_ELBL_VIEW_SYRINGE_TIME_H3, IDC_ELBL_VIEW_SYRINGE_TIME_H4};
			for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
			{
				int nSyringeTimeLimit = g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Sealant_LifeTime;
				int nYear = 0, nMonth = 0, nDay = 0, nHour = 0, nMinute = 0, nSecond = 0;
				CString strDate = g_pDevice_UserData->strLastSyringeChangeTime[iHeadNo];

				COleDateTime tOleStart;

				if(atoi(strDate) <= 0)
				{	tOleStart = COleDateTime::GetCurrentTime();	}
				else
				{
					nYear = atoi(strDate.Left(4));
					nMonth = atoi(strDate.Mid(4,2));
					nDay = atoi(strDate.Mid(6,2));
					nHour = atoi(strDate.Mid(8,2));
					nMinute = atoi(strDate.Mid(10,2));
					nSecond = atoi(strDate.Right(2));

					tOleStart.SetDateTime(nYear, nMonth, nDay, nHour, nMinute, nSecond);
				}
				
				CTime tStart(tOleStart.GetYear(), tOleStart.GetMonth(), tOleStart.GetDay(), tOleStart.GetHour(), tOleStart.GetMinute(), tOleStart.GetSecond());
				//--------------------------------------------------------------------
				CTime tEndTime;
				CTimeSpan tRemainTime;
				CTimeSpan tElapseTime;
				CString strDisplay = _T(""), strHour= _T(""), strMin= _T(""), strSec= _T("");
				int nHours = 0;
				//-------------------------------------------------------------------------------------
				
				tEndTime = tStart + CTimeSpan(nSyringeTimeLimit/24,(nSyringeTimeLimit%24),0,0);
				tRemainTime = tEndTime - CTime::GetCurrentTime();
				tElapseTime = CTime::GetCurrentTime() - tStart;

				//남은 시간 Display
// 				nHours = tRemainTime.GetTotalHours();
// 				strDisplay.Format(_T("%02d:%02d:%02d"), nHours, tRemainTime.GetMinutes(), tRemainTime.GetSeconds());
// 				m_ctrlElblSyringeTime[iHeadNo].SetWindowText(strDisplay);

				//경과 시간 Display
				nHours = tElapseTime.GetTotalHours();
				strDisplay.Format(_T("%02d:%02d:%02d"), nHours, tElapseTime.GetMinutes(), tElapseTime.GetSeconds());
				m_ctrlElblSyringeTime[iHeadNo].SetWindowText(strDisplay);


				//남은 시간 경고 확인
				if(tRemainTime.GetTotalMinutes() < g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Sealant_WariningTime)
				{
					//빨간 경고 변경
					if(m_ctrlProgressSealantAmount2[iHeadNo].GetBackColor() != RED)
					{
						m_ctrlProgressSealantAmount2[iHeadNo].SetBackColor(RED);
						((CBtnEnh*)GetDlgItem(nID[iHeadNo]))->SetBackColor(LIGHTRED);
					}
				}
				else
				{
					if(m_ctrlProgressSealantAmount2[iHeadNo].GetBackColor() != STEELBLUE)
					{
						m_ctrlProgressSealantAmount2[iHeadNo].SetBackColor(STEELBLUE);
						((CBtnEnh*)GetDlgItem(nID[iHeadNo]))->SetBackColor(WHITE);
					}
				}
			}
		}
		break;
	case TIMER_DISP_TIME_CHECK_H1:
		{
			// -1: Fail, 0: 진행중, 1: 완료, 그외: 초기화
			CString strTemp = _T("");
			int iHeadNo = NOZZLE_1;
			int nPatternNo = m_nDispPattenNo[iHeadNo];
			switch(m_nDispStatus[iHeadNo][nPatternNo])
			{
			case RETURN_ERROR:
				{
					if(m_ctrlDispensingTime[iHeadNo][nPatternNo].GetBackColor() != LIGHTRED)
					{	m_ctrlDispensingTime[iHeadNo][nPatternNo].SetBackColor(LIGHTRED);	}
				}
				break;
			case RETURN_CONTINUE:
				{
// 					if(g_prcMain.bDispDone[iHeadNo][m_nDispPattenNo[iHeadNo]] == FALSE)
// 					{
						if(m_ctrlDispensingTime[iHeadNo][nPatternNo].GetBackColor() != YELLOW)
						{	m_ctrlDispensingTime[iHeadNo][nPatternNo].SetBackColor(YELLOW);	}

						double dCurrentTIme = (0.001 * (GetTickCount() - m_dwDispStartTime[iHeadNo]));
						strTemp.Format(_T("%.2f"), dCurrentTIme);
						m_ctrlDispensingTime[iHeadNo][nPatternNo].SetCaption(strTemp);
// 					}
				}
				break;
			case RETURN_END:
				{
					if(m_ctrlDispensingTime[iHeadNo][nPatternNo].GetBackColor() != LIGHTGREEN)
					{	m_ctrlDispensingTime[iHeadNo][nPatternNo].SetBackColor(LIGHTGREEN);	}
				}
				break;
			default:
				{
					for(int iPttrNo = 0; iPttrNo < 4; iPttrNo++)
					{
						if(m_ctrlDispensingTime[iHeadNo][iPttrNo].GetBackColor() != WHITE)
						{	m_ctrlDispensingTime[iHeadNo][iPttrNo].SetBackColor(WHITE);	}

						m_ctrlDispensingTime[iHeadNo][iPttrNo].SetCaption(_T("0.0"));
					}					
				}
				break;
			}
		}
		break;
	case TIMER_DISP_TIME_CHECK_H2:
		{
			// -1: Fail, 0: 진행중, 1: 완료, 그외: 초기화
			CString strTemp = _T("");
			int iHeadNo = NOZZLE_2;
			int nPatternNo = m_nDispPattenNo[iHeadNo];
			switch(m_nDispStatus[iHeadNo][nPatternNo])
			{
			case RETURN_ERROR:
				{
					if(m_ctrlDispensingTime[iHeadNo][nPatternNo].GetBackColor() != LIGHTRED)
					{	m_ctrlDispensingTime[iHeadNo][nPatternNo].SetBackColor(LIGHTRED);	}
				}
				break;
			case RETURN_CONTINUE:
				{
					if(m_ctrlDispensingTime[iHeadNo][nPatternNo].GetBackColor() != YELLOW)
					{	m_ctrlDispensingTime[iHeadNo][nPatternNo].SetBackColor(YELLOW);	}

					double dCurrentTIme = (0.001 * (GetTickCount() - m_dwDispStartTime[iHeadNo]));
					strTemp.Format(_T("%.2f"), dCurrentTIme);
					m_ctrlDispensingTime[iHeadNo][nPatternNo].SetCaption(strTemp);
				}
				break;
			case RETURN_END:
				{
					if(m_ctrlDispensingTime[iHeadNo][nPatternNo].GetBackColor() != LIGHTGREEN)
					{	m_ctrlDispensingTime[iHeadNo][nPatternNo].SetBackColor(LIGHTGREEN);	}
				}
				break;
			default:
				{
					for(int iPttrNo = 0; iPttrNo < 4; iPttrNo++)
					{
						if(m_ctrlDispensingTime[iHeadNo][iPttrNo].GetBackColor() != WHITE)
						{	m_ctrlDispensingTime[iHeadNo][iPttrNo].SetBackColor(WHITE);	}

						m_ctrlDispensingTime[iHeadNo][iPttrNo].SetCaption(_T("0.0"));
					}
				}
				break;
			}
		}
		break;
	case TIMER_DISP_TIME_CHECK_H3:
		{
			// -1: Fail, 0: 진행중, 1: 완료, 그외: 초기화
			CString strTemp = _T("");
			int iHeadNo = NOZZLE_3;
			int nPatternNo = m_nDispPattenNo[iHeadNo];
			switch(m_nDispStatus[iHeadNo][nPatternNo])
			{
			case RETURN_ERROR:
				{
					if(m_ctrlDispensingTime[iHeadNo][nPatternNo].GetBackColor() != LIGHTRED)
					{	m_ctrlDispensingTime[iHeadNo][nPatternNo].SetBackColor(LIGHTRED);	}
				}
				break;
			case RETURN_CONTINUE:
				{
					if(m_ctrlDispensingTime[iHeadNo][nPatternNo].GetBackColor() != YELLOW)
					{	m_ctrlDispensingTime[iHeadNo][nPatternNo].SetBackColor(YELLOW);	}

					double dCurrentTIme = (0.001 * (GetTickCount() - m_dwDispStartTime[iHeadNo]));
					strTemp.Format(_T("%.2f"), dCurrentTIme);
					m_ctrlDispensingTime[iHeadNo][nPatternNo].SetCaption(strTemp);
				}
				break;
			case RETURN_END:
				{
					if(m_ctrlDispensingTime[iHeadNo][nPatternNo].GetBackColor() != LIGHTGREEN)
					{	m_ctrlDispensingTime[iHeadNo][nPatternNo].SetBackColor(LIGHTGREEN);	}
				}
				break;
			default:
				{
					for(int iPttrNo = 0; iPttrNo < 4; iPttrNo++)
					{
						if(m_ctrlDispensingTime[iHeadNo][iPttrNo].GetBackColor() != WHITE)
						{	m_ctrlDispensingTime[iHeadNo][iPttrNo].SetBackColor(WHITE);	}

						m_ctrlDispensingTime[iHeadNo][iPttrNo].SetCaption(_T("0.0"));
					}
				}
				break;
			}
		}
		break;
	case TIMER_DISP_TIME_CHECK_H4:
		{
			// -1: Fail, 0: 진행중, 1: 완료, 그외: 초기화
			CString strTemp = _T("");
			int iHeadNo = NOZZLE_4;
			int nPatternNo = m_nDispPattenNo[iHeadNo];
			switch(m_nDispStatus[iHeadNo][nPatternNo])
			{
			case RETURN_ERROR:
				{
					if(m_ctrlDispensingTime[iHeadNo][nPatternNo].GetBackColor() != LIGHTRED)
					{	m_ctrlDispensingTime[iHeadNo][nPatternNo].SetBackColor(LIGHTRED);	}
				}
				break;
			case RETURN_CONTINUE:
				{
					if(m_ctrlDispensingTime[iHeadNo][nPatternNo].GetBackColor() != YELLOW)
					{	m_ctrlDispensingTime[iHeadNo][nPatternNo].SetBackColor(YELLOW);	}

					double dCurrentTIme = (0.001 * (GetTickCount() - m_dwDispStartTime[iHeadNo]));
					strTemp.Format(_T("%.2f"), dCurrentTIme);
					m_ctrlDispensingTime[iHeadNo][nPatternNo].SetCaption(strTemp);
				}
				break;
			case RETURN_END:
				{
					if(m_ctrlDispensingTime[iHeadNo][nPatternNo].GetBackColor() != LIGHTGREEN)
					{	m_ctrlDispensingTime[iHeadNo][nPatternNo].SetBackColor(LIGHTGREEN);	}
				}
				break;
			default:
				{
					for(int iPttrNo = 0; iPttrNo < 4; iPttrNo++)
					{
						if(m_ctrlDispensingTime[iHeadNo][iPttrNo].GetBackColor() != WHITE)
						{	m_ctrlDispensingTime[iHeadNo][iPttrNo].SetBackColor(WHITE);	}

						m_ctrlDispensingTime[iHeadNo][iPttrNo].SetCaption(_T("0.0"));
					}
				}
				break;
			}
		}
		break;

	case TIMER_COUNT_SAVE_LOG:	// 수율 정보 관리를 위해, 1시간 마다 로그 파일에 일괄 저장함.
		{
			CTime cTime = CTime::GetCurrentTime();
			int iMinute = cTime.GetMinute();

			// 로그 저장 전
			if(m_bCountSaveLogDone == FALSE)
			{
				if(	(1 <= iMinute) && (iMinute <10)	)
				{
					// 리셋 전, 기존 수율정보 로그에 저장
					SaveWorkInfoDataLog();
					m_bCountSaveLogDone = TRUE;
				}
			}
			// 로그 저장 후
			else
			{
				if(	(10 <= iMinute) )
				{
					m_bCountSaveLogDone = FALSE;
				}
			}
		}
		break;

	case TIMER_COUNT_RESET:
		{
			if(    (g_prcMain.m_bEQ_Running == FALSE) //Run중일때는 강제 reset 못함//
				&& (m_bCountResetDone == FALSE) )
			{
				if(    (g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour != 99)
					&& (g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute != 99) )
				{
					CTime cTime = CTime::GetCurrentTime();
					int iHour = cTime.GetHour();	
					int iMinute = cTime.GetMinute();

					BOOL bReset = FALSE;

					// 설정 시간이 23시 이전
					if(g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour < 23)
					{
						// 지정 시간보다 1시간 초과이면 리셋하지 않음.
						if((g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour * 60 
							+ g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute
							+ 60*1)
							< (iHour *60 + iMinute) )
						{
							break;
						}

						// 지정 시간 이상이면 리셋
						if((g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour * 60 
							+ g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute
							)//+ 60*1)
							<= (iHour *60 + iMinute) )
						{
							bReset = TRUE;
						}
					}
					// 리셋 시간이 23시 이후일 경우
					else
					{
						// 24시 전후로 문제 발생 대응 // 리셋 시간이 23시일 경우
						if( cTime.GetHour() == 23 )
						{
							// 지정 시간 이상이면 리셋
							if((g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour * 60 
								+ g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute
								)//+ 60*1)
								<= (iHour *60 + iMinute) )
							{
								bReset = TRUE;
							}
						}
						// '0' 시 이후
						else
						{
							// 23시 이후로 지정된 리셋시간 이후 60분 이내이면 리셋
							if( ((60 - g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute)
								+ (cTime.GetHour()*60 + cTime.GetMinute()) )
								<= 60)
							{
								bReset = TRUE;
							}
						}
					}

					if(bReset == TRUE)
					{
						// 리셋 전, 기존 수율정보 로그에 저장
						SaveWorkInfoDataLog();

						for(int i = 0; i < NOZZLE_MAX; i++)
						{
							g_pDevice_UserData->m_WorkDataInfo[i].m_nWorkCount = 0;
							g_pDevice_UserData->m_WorkDataInfo[i].m_nOkCount = 0;
							g_pDevice_UserData->m_WorkDataInfo[i].m_nNgCount = 0;
							g_pDevice_UserData->m_WorkDataInfo[i].m_dNgRate = 0.0;
							g_pDevice_UserData->m_WorkDataInfo[i].m_dPreTactTime = 0.0;
							g_pDevice_UserData->m_WorkDataInfo[i].m_dAverageTactTime = 0.0;
							g_pDevice_UserData->m_WorkDataInfo[i].m_dCurrentTactTime = 0.0;
						}
						SaveWorkInfoDataFile();
						m_bCountResetDone = TRUE;

						g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Auto Reset all head Work count is done."));

						// 리셋 후, 변경된 수율정보 로그에 저장
						SaveWorkInfoDataLog();
					}
				}
			}
			// 리셋 후
			if(m_bCountResetDone == TRUE)
			{
				CTime cTime = CTime::GetCurrentTime();

				// 설정 시간이 23시 이전
				if(g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour < 23)
				{
					// 리셋 후 1시간 동안은 리셋 완료상태 유지하여, 재리셋 방지
					if((g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour * 60 
						+ g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute
						+ 60*1)
						< (cTime.GetHour()*60 + cTime.GetMinute()) )
					{
						m_bCountResetDone = FALSE;
					}
				}
				// 설정 시간이 23시 이후
				else
				{
					// 24시 전후로 문제 발생 대응 // 리셋 시간이 23시일 경우, 0시 이후 완료상태 해지
					if( cTime.GetHour() != 23 )
					{
						// 리셋 후 1시간 동안은 리셋 완료상태 유지하여, 재리셋 방지
						// 리셋 후 60분 초과되면 리셋 완료 변수 초기화
						if( ((60 - g_pDevice_UserData->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute)
							+ (cTime.GetHour()*60 + cTime.GetMinute()) )
							> 60)
						{
							m_bCountResetDone = FALSE;
						}
					}
				}
			}
		}
		break;

		// 페이지 폴트 초기화 
	case TIMER_WORKING_SET:
		{
		//time = CTime::GetCurrentTime();			

		// 워킹셋 메모리 초기화를 날짜가 바뀔때 실행한다. - how2b
		// 	if(time.GetDay() != pFrame->m_wDay) {
		// 		SetProcessWorkingSetSize(GetCurrentProcess(), -1, -1);
		// 				
		// 		pFrame->m_wDay = time.GetDay();
		// 	}
		// 워킹셋 메모리 초기화를 시간이 바뀔때 실행한다. - how2b
		//if(time.GetHour() != pFrame->m_wHour) 
		//{
			//SetProcessWorkingSetSize(GetCurrentProcess(), -1, -1);

			HANDLE hProcess = NULL;
			int i = 0;

			for (i=0; i<0xffff; i+=4)
			{
				//PROCESS_SET_QUOTA, PROCESS_ALL_ACCESS
				hProcess = OpenProcess(PROCESS_VM_OPERATION | PROCESS_SET_QUOTA, FALSE, i);

				if (hProcess)
				{
					SetProcessWorkingSetSize( hProcess, -1, -1 );
					CloseHandle(hProcess);
				}

				hProcess = NULL;
			}				

		//	pFrame->m_wHour = time.GetHour();
		//}
		}
		break;

		// Vision Online, CIM Online Check
	case TIMER_ONLINE_CHECK:
		{
			if (g_pDevice_UserData->m_TesterSystemOption.bAgingModeEnable == FALSE)
			{

			} 
			else
			{
				
			}
		}
		break;

	case TIMER_MOTOR_ALARM_CHECK:	// Motor alarm check				

		/////////////////////////////////////////////////////////////////////////////////////////////////
			if (g_pDevice_UserData->m_TesterSystemOption.bTestNotePC == FALSE)   
			{
				BOOL ret = TRUE;
				for(int iNozzleNo = 0; iNozzleNo < NOZZLE_MAX; iNozzleNo++)
				{
					if(g_bflagProcessOrg[iNozzleNo] == FALSE)
					{
						ret = FALSE;
					}
				}
				if(ret == TRUE)
				{

				}	
			}
		break;

	case TIMER_SUB_PRG_CHECK:	// sub program check

		/////////////////////////////////////////////////////////////////////////////////////////////////
		if (g_pDevice_UserData->m_TesterSystemOption.bTestNotePC == FALSE) 
		{
			//				Func_SUB_PRG_CHECK();	
		}
		///////////////////////////////////////////////////////////////	
		break;

	case TIMER_EQP_PROCESS_STATUS:
		{
			Display_DispDoneStatus();
			Display_Jig_Status();
		}
		break;

	case TIMER_DISPLAY_ERROR_STATUS:
		{
			if (	(ThreadData[Thread_MAIN].nJobStep == STEP_ERROR)
				||	(ThreadData[Thread_DISP].nJobStep == STEP_ERROR) )
			{
				if(((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE))->GetBackColorInterior() != TOMATO)
				{
					((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE))->SetBackColorInterior(TOMATO);
					((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE))->SetCaption(_T("Error"));
				}
			}
			else
			{
				if(g_prcMain.m_nRunMode == RUN_AUTO)
				{
					if(((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE))->GetBackColorInterior() != LIGHTGREEN)
					{
						((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE))->SetBackColorInterior(LIGHTGREEN);
						((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE))->SetCaption(_T("Auto Run"));
					}
				}
				else
				{
					if(((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE))->GetBackColorInterior() != LIGHTGRAY)
					{
						((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE))->SetBackColorInterior(LIGHTGRAY);

						switch (g_prcMain.m_nRunMode)
						{
						case RUN_PASS_WITH_LASER:
							((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE))->SetCaption(_T("Pass Run    (with Laser)"));
							break;
						case RUN_PASS_NO_LASER:
							((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE))->SetCaption(_T("Pass Run    (No Laser)"));
							break;
						case RUN_DRY:
							((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE))->SetCaption(_T("Dry Run"));
							break;
						case RUN_DISP_TEST:
							((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE))->SetCaption(_T("Disp Run (Weight)"));
							break;
						default:
							((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE))->SetCaption(_T("Auto Run"));
							break;
						}
					}
				}
			}
		}
		break;

	case TIMER_SAVE_LAST_DATA:
		{
			COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
			pDoc->SaveLastData(TRUE);
		}
		break;

	case TIMER_BAL_MEASURE:

		if(g_prcMain.nTimerCount > -1) g_prcMain.nTimerCount++;

		break;

	case TIMER_AREA_SENSOR:
		{
//			if(Timer_Area_Check() == FALSE)
//			{
				KillTimer(TIMER_AREA_SENSOR);

//				CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
//				Dlg_MSG_Alarm.Set_MB_Param(_T("Area Sensor Check Error!"), FALSE, FALSE, TRUE, FALSE, 0.0, 0.0);
//				Dlg_MSG_Alarm.DoModal();

//				SetTimer(TIMER_AREA_SENSOR, 200, NULL);
//			}
//			else
//			{
//				;
//			}
		}			
		break;

	case TIMER_OP_SW_CHECK:
		{
			// RESET // 최소 부저라도 종료
			if(g_pDevice_Dio->Dio_InBitRead(IN_RESET_SW) == TRUE)
			{	
				g_pDevice_Part->TowerLampControl(LAMP_STOP,HEAD_A);
			}

			// 아래 동작하지 않음
			if(		(g_prcMain.m_bEQ_Running == FALSE)
				&& 	(ThreadData[Thread_DISP].nJobStep != STEP_IDLE) )
			{
				// 에러 시, 패널 리셋버튼으로 클리어, Disp step을 Idle로 변경함
				// 에러 시, 리셋버튼으로 클리어? 가능?
				if(g_pDevice_Dio->Dio_InBitRead(IN_RESET_SW) == TRUE)
				{	
					KillTimer(TIMER_OP_SW_CHECK);

					g_pDevice_Part->TowerLampControl(LAMP_STOP,HEAD_A);

					g_prcMain.m_bStopBtnClicked = TRUE;
					g_prcMain.m_bDualStartBtnClicked = FALSE;

					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Reset button is Clicked"));
					((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Reset button is Clicked"));
					ThreadData[Thread_DISP].nJobStep = STEP_IDLE;

					SetTimer(TIMER_OP_SW_CHECK, 200, NULL);
				}
			}

			// EMG 
			if(g_pDevice_Part->Check_EMS_Switch() == FALSE)
			{
				KillTimer(TIMER_OP_SW_CHECK);
				//AfxMessageBox(_T("EMG switch is Checked. Reset Alarm"), MB_OK);

				CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
				Dlg_MSG_Alarm.Set_MB_Param(_T("EMG switch is Checked. Reset Alarm"), FALSE, FALSE, TRUE, FALSE, 100.0, 0.0);
				Dlg_MSG_Alarm.DoModal();
				
				SetTimer(TIMER_OP_SW_CHECK, 200, NULL);
			}
//220712 smkang 
			if( g_pDevice_Dio->Dio_InBitRead(IN_SW_STOP) == TRUE )
			{
				KillTimer(TIMER_OP_SW_CHECK);
				g_prcMain.m_bStopBtnClicked = TRUE;

				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Motion is stoped by Stop Switch!"));
				SetTimer(TIMER_OP_SW_CHECK, 200, NULL);
				
			}
		
		}			
		break;

	case TIMER_BUTTON_CONTROL:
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

			//Diap Pressure // Disp Manual On/off
// 			for(int i = 0; i < NOZZLE_MAX; i++)
// 			{
// 				CString strTemp = "", strTarget = "";
// 				m_ctrlElblView_TargetDrop[i].GetWindowText(strTemp);
// 				strTarget.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[i].DropCondition.dTargetWeight);
// 				if(strTemp != strTarget)
// 				{
// 					m_ctrlElblView_TargetDrop[i].SetWindowText(strTarget);
// 				}
// 			}
		}			
		break;

	case TIMER_JIG_STATUS:
		{

//			if((g_prcMain.m_bDispensingComplete == FALSE) && (g_prcMain.m_bEQ_Running == FALSE))
			if(g_prcMain.m_bEQ_Running == FALSE)
			{
				//jig detect status
				for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
				{
					if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[iHeadNo] == TRUE)
					{
						if(g_prcMain.m_bUse_or_Not[iHeadNo] == FALSE)
						{
							g_prcMain.nJigStatus[iHeadNo] = JIG_DISABLE;
						}
						else
						{
							// 레시피 로딩 시, 초기화 되면서 m_bUse_or_Not 변수가 자동 On 되는 경우에 대응
							CString str = _T("");
							m_ctrlElblView_Use_or_Not[iHeadNo].GetWindowTextA(str);
							if(str == _T("NOT USE"))
							{	m_ctrlElblView_Use_or_Not[iHeadNo].SetWindowText("USE");	}
							////////////////////////////////////////////////////////////////////////////

							int iInJigDetect = IN_JIG_DETECT_1 + iHeadNo;

							// Jig 감지센서 중, 센서 1로 Head1,2 대응, 센서 3으로 Head3,4 대응할 경우.
							if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13 == TRUE) 
							{
								if(iInJigDetect == IN_JIG_DETECT_2)
								{	iInJigDetect = IN_JIG_DETECT_1;			}
								else if(iInJigDetect == IN_JIG_DETECT_4)
								{	iInJigDetect = IN_JIG_DETECT_3;			}
							}

							if(g_pDevice_Dio->Dio_InBitRead(iInJigDetect) == FALSE) //Unclamp
							{
								// disp point 완료 변수 리셋 //////////////////////////////////
								/*/ 다른 곳에서nJigStatus를 변경해서 아래 코드 동작하지 않음
								if(		(g_prcMain.nJigStatus[iHeadNo] == JIG_PASS)
									||	(g_prcMain.nJigStatus[iHeadNo] == JIG_HEIGHT_FAIL)	)
								{
									for(int k=0; k<100; k++)
									{
										g_prcMain.bDispDone[iHeadNo][k] = FALSE;		
									}
								}
								*/

								BOOL ret = TRUE;
								int i = 0;

								//if(		(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[iHeadNo] == TRUE)
								//	&&	(g_prcMain.m_bUse_or_Not[iHeadNo] == TRUE)	)
								{
									for(i=0; i<g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; i++)
									{
										
										if(g_prcMain.bDispDone[iHeadNo][i] != TRUE) // 도포 리페어를 위한, 도포 작업 완료 정보 저장 변수
										{
											ret = FALSE;
										}
									}
									if(ret == TRUE)
									{
										for(int j = 0; j < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; j++)
										{
											m_nDispPattenNo[iHeadNo] = j;
											m_nDispStatus[iHeadNo][j] = RETURN_END+1;
										}

										for(int k=0; k<100; k++)
										{
											g_prcMain.bDispDone[iHeadNo][k] = FALSE;		
										}
									}
								}
								///////////////////////////////////////////////////////////////

								g_prcMain.nJigStatus[iHeadNo] = JIG_READY_UNCLAMP;
							}
							else //Clamp
							{
								g_prcMain.nJigStatus[iHeadNo] = JIG_READY_CLAMP;
							}
						}
					}
					else
					{
						g_prcMain.nJigStatus[iHeadNo] = JIG_DISABLE;
					}
				}
			}
		}			
		break;

	case TIMER_STATUS_RESET: //Auto Transfer Mode에서는 해당 Timer 살리지 말아야 하나?  //Auto Transfer Mode에서 해당 센서 사용하면 사용 가능//
		{
			/* int nStatusInitComplete = TRUE;

			if(g_prcMain.m_bEQ_Running == FALSE)
			{
				for(int i = 0; i < NOZZLE_MAX; i++)
				{
					if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
					{
						if(g_prcMain.m_bUse_or_Not[i] == TRUE)
						{
							if(g_prcMain.m_bStatusInit[i] == FALSE)
							{
								nStatusInitComplete = FALSE;
							}
						}
					}
				}
			}
			if(nStatusInitComplete == TRUE)
			{
				for(int i = 0; i < NOZZLE_MAX; i++)
				{
					//Status Reset
					TrayReset(i);
				}
			}
		break; */


			int nUseHeadCount = 0;
			int nStatusInitCount = 0;

			//button control
			if(g_prcMain.m_bEQ_Running == FALSE)
			{
				if(g_prcMain.m_bDispensingComplete == TRUE) //Laser Error , Dispensing 완료 후 Tray Change 위치 온 상태//
				{
					for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
					{
						if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[iHeadNo] == TRUE)
						{
							if(g_prcMain.m_bUse_or_Not[iHeadNo] == TRUE)
							{
								int iInJigDetect = IN_JIG_DETECT_1 + iHeadNo;

								// Jig 감지센서 중, 센서 1로 Head1,2 대응, 센서 3으로 Head3,4 대응할 경우.
								if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13 == TRUE) 
								{
									if(iInJigDetect == IN_JIG_DETECT_2)
									{	iInJigDetect = IN_JIG_DETECT_1;			}
									else if(iInJigDetect == IN_JIG_DETECT_4)
									{	iInJigDetect = IN_JIG_DETECT_3;			}
								}

								if(g_pDevice_Dio->Dio_InBitRead(iInJigDetect) == FALSE) //Unclamp
								{
									//Status Reset 조건 해당//
									g_prcMain.m_bStatusInit[iHeadNo] = TRUE;

									///////////////////////////////////////////////////////////////
									// disp point 완료 변수 리셋 //////////////////////////////////
									BOOL ret = TRUE;
									int i = 0;

									//if(		(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[iHeadNo] == TRUE)
									//	&&	(g_prcMain.m_bUse_or_Not[iHeadNo] == TRUE)	)
									{
										for(i=0; i<g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; i++)
										{
											
											if(g_prcMain.bDispDone[iHeadNo][i] != TRUE) // 도포 리페어를 위한, 도포 작업 완료 정보 저장 변수
											{
												ret = FALSE;
											}
										}
										if(ret == TRUE)
										{
											for(int k=0; k<100; k++)
											{
												g_prcMain.bDispDone[iHeadNo][k] = FALSE;		
											}
										}
									}
									///////////////////////////////////////////////////////////////
								}
							}
						}
					}
					
					for(int i = 0; i < NOZZLE_MAX; i++)
					{
						if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
						{
							if(g_prcMain.m_bUse_or_Not[i] == TRUE)
							{
								nUseHeadCount++;

								if(g_prcMain.m_bStatusInit[i] == TRUE)
								{
									nStatusInitCount++;
								}
							}
						}
					}

					if(nStatusInitCount == nUseHeadCount)
					{
						for(int i = 0; i < NOZZLE_MAX; i++)
						{
							//Status Reset
							TrayReset(i);
						}
					}
				}
			}
		}			
		break;

	case TIMER_DOOR_INTERLOCK:
		{
			if(g_prcMain.m_bEQ_Running == TRUE) //설비가 구동 중일때만 해당//정지시에는 device parts door interlcok 함수에서 알람//
			{
				if(g_pDevice_Part->CheckDoorInterlock() == FALSE) //SW Mtion Stop // Dispensing Off
				{
					//g_pDevice_Motion->MoveStop_All(); //E-Stop -> Stop 변경//

					//g_pDevice_Part->Dispensing_All_Stop();

					g_pDevice_Motion->MoveStop_Emg(); //E-Stop -> Stop ->E-Stop
					g_pDevice_Part->Dispensing_All_Stop();

					g_prcMain.m_bEQ_Running = FALSE;
					g_prcMain.m_bStopBtnClicked = TRUE;

					//g_pDevice_Part->TowerLampControl(LAMP_ERROR,HEAD_A);
					g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);

					//220608 smkang Door Open 후 Home 동작 추가 (6/8일 검수중 요청사항 김우호 프로)
					for(int iAxisNo = 0; iAxisNo < 6; iAxisNo++)
					{
						g_bflagProcessOrg[iAxisNo] = FALSE;
					}

					//((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Door Open Error!. / All Axis Emergency Stop!!!"));

					CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
					Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error!. / All Axis Emergency Stop!!!"), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
					Dlg_MSG_Alarm.DoModal();
				}
			}
			else
			{
				if(g_pDevice_Dio->Dio_OutBitRead(OUT_SW_OP_START) == TRUE)
				{
					//Auto Run Mode 중에 Door Open 시 Door Alarm 발생(23.04.10 / 환경안전 검수 적용)
					if(g_pDevice_Part->CheckDoorInterlock() == FALSE)
					{
						g_prcMain.m_bEQ_Running = FALSE;
						g_prcMain.m_bStopBtnClicked = TRUE;

						//g_pDevice_Part->TowerLampControl(LAMP_ERROR,HEAD_A);
						g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);

						ThreadData[Thread_DISP].nJobStep = STEP_ERROR;

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error!"), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
						Dlg_MSG_Alarm.DoModal();
					}
				}
			}
		}			
		break;

	case TIMER_SW_LED_SYNC:
		{
			if(g_pDevice_Dio->Dio_OutBitRead(OUT_SW_OP_START) == TRUE)
			{
				if(((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_START_A))->GetBackColor() != LIGHTGREEN)
				{
					((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_START_A))->SetBackColor(LIGHTGREEN);
				}
			}
			else
			{
				if(((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_START_A))->GetBackColor() != LIGHTGRAY)
				{
					((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_START_A))->SetBackColor(LIGHTGRAY);
				}
			}

			if(g_pDevice_Dio->Dio_OutBitRead(OUT_SW_STOP) == TRUE)
			{
				if(((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_STOP_A))->GetBackColor() != TOMATO)
				{
					((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_STOP_A))->SetBackColor(TOMATO);
				}
			}
			else
			{
				if(((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_STOP_A))->GetBackColor() != LIGHTGRAY)
				{
					((CBtnEnh*)GetDlgItem(IDC_EBTN_VIEW_STOP_A))->SetBackColor(LIGHTGRAY);
				}
			}
		}			
		break;

	default:

		break;
	}

	CFormView::OnTimer(nIDEvent);
}

BOOL COctaPadDispenserView::Timer_Area_Check()
{
	CString strLog = _T("");

	if(g_prcMain.m_bEQ_Running == TRUE) // && (ThreadData[Thread_DISP].nJobStep != STEP_IDLE))
	{
		if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR))
		{
			//Motion E-Stop or Stop
			g_pDevice_Motion->MoveStop_All(); //E-Stop -> Stop ->E-Stop

			//Dispensing ALL off // <- auto run 중 area sensor 감지에 의한 step 정지등 기능 추가시 고려해야 함.//
			//g_pDevice_Part->Dispensing_All_Stop();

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

void COctaPadDispenserView::Func_MC_ResultDisplay(long lTxtAlign, unsigned long color, CString str)
{	
	// 결과표시
	//((COctaPadDispenserView *)g_ptrView)->m_ctrlELblViewResultDisplay.SetTextCaptionAlignment(lTxtAlign);

	//((COctaPadDispenserView *)g_ptrView)->m_ctrlELblViewResultDisplay.SetBackColor(color);
	//((COctaPadDispenserView *)g_ptrView)->m_ctrlELblViewResultDisplay.SetWindowText(str);	
	//
}

void COctaPadDispenserView::ClickDipping()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Move to Nozzle Clean position ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{	return;	}

	// Error 상태 체크
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Step is Error"));
		return;
	}

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head X/Y/Z Move to NZL Clean Position Start"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		return;
	}

	g_prcMain.m_bEQ_Running = TRUE;

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(HEAD_A, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Nzl_Clean_Pos(HEAD_A, 0, TRUE) == TRUE)
		{
			if (! g_pDevice_Part->Head_Z_Move_Nzl_Clean_Pos(HEAD_A, TRUE))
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

	return;
}

void COctaPadDispenserView::ClickHome()
{
	if(g_pDevice_Dio->Dio_OutBitRead(OUT_SW_OP_START) == TRUE) return;

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH,STEP_TEMP, _T("IDD_OctaPadDispenser_FORM"), _T("Handler Initial"));

	g_prcMain.m_bAutoDlg = FALSE;
	g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);

	CDlg_HandlerINIT Dlg_HandlerINIT;
	Dlg_HandlerINIT.DoModal();
}


void COctaPadDispenserView::ShortMsgDisplay(CString strMsg)
{
	CString strTmp = _T("");
	CTime tTime;
	int nMsgNo = 0;

	// Msg Log
	nMsgNo = m_ctrlLstMsgLog.GetCount();

	tTime = CTime::GetCurrentTime();
	strTmp.Format("%s%s", tTime.Format("[%H:%M:%S] > "), strMsg);
	m_ctrlLstMsgLog.InsertString(nMsgNo, strTmp);
	m_ctrlLstMsgLog.SetCurSel(nMsgNo);

	if(500 < nMsgNo)
	{
		m_ctrlLstMsgLog.DeleteString(0);
	}
}

void COctaPadDispenserView::Func_MC_Error()
{
	//CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	ThreadData[Thread_DISP].nJobStep = STEP_ERROR;

	// 상태표시
	Func_MC_ResultDisplay(ALIGNCENTER, MIDRED, _T("ERROR"));
}


void COctaPadDispenserView::Func_MC_ErrorClear()
{
	//CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();	

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, BTN_START, _T("MANUAL : Error clear process Started by User"));

	//	m_bEMG_ON = FALSE;

	//g_pDevice_UserData->m_bStopInput = FALSE;	

	//	theApp.m_pAutoManualDlg->m_ctrlTestStart.EnableWindow(TRUE);

	// 수정내용 : 설비 구동시 중복동작 못하게 인터락 추가
	//g_pDevice_UserData->m_bAllMotorAlarm = FALSE;


	Func_MC_ResultDisplay(ALIGNCENTER, LIGHTGRAY, "IDLE");

	ThreadData[Thread_DISP].nJobStep = STEP_IDLE;
	ThreadData[Thread_EXTN].nJobStep = STEP_IDLE;

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, "Error clear process End");
}

void COctaPadDispenserView::Display_RecipeTitle_Change(int iHeadNo, CString strTitle)
{
	//CString strtemp = "";
	//strtemp.Format(_T("Model Name : %s"), strTitle);

	//m_ctrlTitleRecipe[HEAD_A].SetWindowText(strtemp);
	m_ctrlTitleRecipe[HEAD_A].SetWindowText(strTitle);

	return;
}


void COctaPadDispenserView::ClickEbtnRecipeChange()
{

// 동시에 메세지 전송 시 Down됨....

// 	CString *pstrContents = new CString;
// 	pstrContents->Format("Msg Test");
// 	HWND hWnd;
// 	hWnd = GetSafeHwnd();
// 	::PostMessage(hWnd, WM_POPUP_MSG_ALARM, NULL, (LPARAM)(pstrContents));

// 	CString *pstrContents = new CString;
// 	pstrContents->Format("Msg Test");
// 	HWND hWnd;
// 	hWnd = GetSafeHwnd();
// 	::PostMessage(hWnd, WM_POPUP_MSG_NORMAL, NULL, (LPARAM)(pstrContents));

	// 키보드 test
// 	CDlg_Keyboard dlg;
// 	dlg.m_strOldData = _T("");
// 	if(dlg.DoModal() == IDOK) 
// 	{
// 		AfxMessageBox(dlg.m_strNewData);
// 	}

	// 텐키 test
// 	CDlg_TenKey m_Dlg_TenKey;
// 	m_Dlg_TenKey.m_strOldData = _T("98");
// 	if(m_Dlg_TenKey.DoModal() == IDOK) 
// 	{
// 		;
// 	}

	if(g_pDevice_Dio->Dio_OutBitRead(OUT_SW_OP_START) == TRUE) return;


	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_OctaPadDispenser_FORM"),_T("Data Select"));

	g_prcMain.m_bAutoDlg = FALSE;
	g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);

	CDlg_FileDataSelect Dlg_FileDataSelect;
	Dlg_FileDataSelect.DoModal();
}

void COctaPadDispenserView::ClickEbtnIoDlg()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_OctaPadDispenser_FORM"),_T("I/O Select"));

	g_prcMain.m_bAutoDlg = FALSE;
	//g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);

	CDlg_FileIOSelect Dlg_FileIOSelect;
	Dlg_FileIOSelect.DoModal();

// 	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH,STEP_TEMP, _T("IDD_OctaPadDispenser_FORM"), _T("Handler Easy DIO Control"));
// 
// 	CDlg_HandlerDIOControl Dlg_HandlerDIOControl;
// 	Dlg_HandlerDIOControl.DoModal();
}

void COctaPadDispenserView::ClickEbtnTeach()
{
	if(g_pDevice_Dio->Dio_OutBitRead(OUT_SW_OP_START) == TRUE) return;

	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_OctaPadDispenser_FORM"),_T("Teach"));

	g_prcMain.m_bAutoDlg = FALSE;
	g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);

	CDlg_Teach Dlg_Teach;
	Dlg_Teach.DoModal();
}

void COctaPadDispenserView::ClickEbtnTrayResetA()
{
	if(AfxMessageBox(_T("Do you want to Dispensing Status Reset ?"), MB_OKCANCEL) == IDCANCEL)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	g_prcMain.m_bDispensingComplete = FALSE;

	UpdateTrayStatus(HEAD_A);

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
		{
			g_prcMain.m_bUseHeadSelect[i] = TRUE;
			g_prcMain.m_bAutoAlarm[i] = FALSE;

			if(g_prcMain.m_bUse_or_Not[i] == FALSE)
			{
				g_prcMain.nJigStatus[i] = JIG_DISABLE;
			}
			else
			{
				int iInJigDetect = IN_JIG_DETECT_1 + i;

				// Jig 감지센서 중, 센서 1로 Head1,2 대응, 센서 3으로 Head3,4 대응할 경우.
				if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13 == TRUE) 
				{
					if(iInJigDetect == IN_JIG_DETECT_2)
					{	iInJigDetect = IN_JIG_DETECT_1;			}
					else if(iInJigDetect == IN_JIG_DETECT_4)
					{	iInJigDetect = IN_JIG_DETECT_3;			}
				}

				if(g_pDevice_Dio->Dio_InBitRead(iInJigDetect) == FALSE) //Unclamp
				{
					g_prcMain.nJigStatus[i] = JIG_READY_UNCLAMP;
				}
				else //Clamp
				{
					g_prcMain.nJigStatus[i] = JIG_READY_CLAMP;
				}
			}
		}
		else
		{
			g_prcMain.m_bUseHeadSelect[i] = FALSE;
			g_prcMain.m_bAutoAlarm[i] = TRUE;

			g_prcMain.nJigStatus[i] = JIG_DISABLE;
		}
	}
}

void COctaPadDispenserView::UpdateTrayStatus(int iHeadNo)
{
	if(g_prcMain.m_bTrayReadyPosi == TRUE)
	{
		g_pDevice_Part->TowerLampControl(LAMP_INITIALIZE);

		g_pDevice_UserData->Get_Position_Table_of_Tray();
	}
}

void COctaPadDispenserView::Display_DispDoneStatus()
{
	for(int iHeadNo = NOZZLE_1; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		if(		(g_prcMain.nJigStatus[iHeadNo] != JIG_DISABLE)
			&&	(g_prcMain.nJigStatus[iHeadNo] != JIG_READY_UNCLAMP) )
		{
			for(int i=0; i<16; i++)	// 표시 객체 8개 // 16개 변경
			{
				if(i < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo)
				{
					//221011 smkang
					if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bPatternDisable[i] == FALSE)
					{
						// 도포 리페어를 위한, 도포 작업 완료 정보 저장 변수
						if(g_prcMain.bDispDone[iHeadNo][i] == TRUE)
						{
							if(m_ctrlElblView_DispDone[iHeadNo][i].GetForeColor() != BLACK)
							{	m_ctrlElblView_DispDone[iHeadNo][i].SetForeColor(BLACK);	}
							if(m_ctrlElblView_DispDone[iHeadNo][i].GetBackColor() != GREEN)
							{	m_ctrlElblView_DispDone[iHeadNo][i].SetBackColor(GREEN);	}
						}
						else
						{
							if(m_ctrlElblView_DispDone[iHeadNo][i].GetForeColor() != GRAY)
							{	m_ctrlElblView_DispDone[iHeadNo][i].SetForeColor(GRAY);	}
							if(m_ctrlElblView_DispDone[iHeadNo][i].GetBackColor() != WHITE)
							{	m_ctrlElblView_DispDone[iHeadNo][i].SetBackColor(WHITE);	}
						}
					}
					else
					{
						if(m_ctrlElblView_DispDone[iHeadNo][i].GetForeColor() != WHITE)
						{	m_ctrlElblView_DispDone[iHeadNo][i].SetForeColor(WHITE);	}
						if(m_ctrlElblView_DispDone[iHeadNo][i].GetBackColor() != MIDBLUE)
						{	m_ctrlElblView_DispDone[iHeadNo][i].SetBackColor(MIDBLUE);	}
					}
				}
				// 도표 갯수 초과 객체 숨김
				else
				{
					if(m_ctrlElblView_DispDone[iHeadNo][i].GetForeColor() != WHITE)
					{	m_ctrlElblView_DispDone[iHeadNo][i].SetForeColor(WHITE);	}
					if(m_ctrlElblView_DispDone[iHeadNo][i].GetBackColor() != WHITE)
					{	m_ctrlElblView_DispDone[iHeadNo][i].SetBackColor(WHITE);	}
				}
			}
		}
		else
		{
			for(int i=0; i<16; i++)
			{
				if(m_ctrlElblView_DispDone[iHeadNo][i].GetForeColor() != WHITE)
				{	m_ctrlElblView_DispDone[iHeadNo][i].SetForeColor(WHITE);	}
				if(m_ctrlElblView_DispDone[iHeadNo][i].GetBackColor() != WHITE)
				{	m_ctrlElblView_DispDone[iHeadNo][i].SetBackColor(WHITE);	}

				if(i < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo)
				{
					m_nDispPattenNo[iHeadNo] = i;
					m_nDispStatus[iHeadNo][i] = RETURN_END+1;
				}
			}			
		}
	}
}

void COctaPadDispenserView::Display_DispensingTime(int iHeadNo, int iPatternNo, int nResult, CString strTime)
{
	//nResult => -1: ERROR, 0; ReturnContinue, 1: Return End
	m_ctrlDispensingTime[iHeadNo][iPatternNo].SetCaption(strTime);

	if(nResult == RETURN_ERROR)
	{
		if(m_ctrlDispensingTime[iHeadNo][iPatternNo].GetBackColor() != LIGHTRED)
		{	m_ctrlDispensingTime[iHeadNo][iPatternNo].SetBackColor(LIGHTRED);	}
	}
	else if(nResult == RETURN_CONTINUE)
	{
		if(m_ctrlDispensingTime[iHeadNo][iPatternNo].GetBackColor() != YELLOW)
		{	m_ctrlDispensingTime[iHeadNo][iPatternNo].SetBackColor(YELLOW);	}
	}
	else if(nResult == RETURN_END)
	{
		if(m_ctrlDispensingTime[iHeadNo][iPatternNo].GetBackColor() != LIGHTGREEN)
		{	m_ctrlDispensingTime[iHeadNo][iPatternNo].SetBackColor(LIGHTGREEN);	}
	}
	else
	{
		if(m_ctrlDispensingTime[iHeadNo][iPatternNo].GetBackColor() != WHITE)
		{	m_ctrlDispensingTime[iHeadNo][iPatternNo].SetBackColor(WHITE);	}
	}
}

void COctaPadDispenserView::Display_DropData( int iMode, int iHeadNo, double dData )
{
	if(iHeadNo < 0 || iHeadNo >= NOZZLE_MAX)
	{		return;		}

	CString strVal = "";
	strVal.Format(_T("%.1f mg"), dData);
	switch(iMode)
	{
	case 0:
		{
			//Target Value
			m_ctrlElblView_TargetDrop[iHeadNo].SetWindowText(strVal);
		}
		break;
	case 1:
		{
			//Current Value
			m_ctrlElblView_CurrentDrop[iHeadNo].SetWindowText(strVal);
		}
		break;
	default:
		break;
	}
}

BOOL COctaPadDispenserView::SaveCountData(BOOL bHead, int nCount, int nTotalCount)
{
	CFileFind FileFind;
	CFile File;

	CTime t = CTime::GetCurrentTime();

	CString str = _T("");
	CString strPath = _T("");
	CString strPath1 = _T("");

	CString strCount = _T("");
	CString strTotalCount = _T("");

	int i = 0;	

	strPath.Format(PATH_LOG_LOG_COUNTDATA);

	/////////////////////////////////////////////////////////////////////////////////////////////////	

	try
	{
		if(!( FileFind.FindFile((LPCTSTR)strPath)))	
		{
			CreateDirectory(strPath,NULL);
		}
		FileFind.Close();
	}
	catch(...)
	{
		str.Format("[Try_Catch] Count Data");
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

		// 상태표시
		Func_MC_ResultDisplay(ALIGNCENTER, MIDRED, "ERROR");

		return FALSE;
	}

	strPath1.Format("\\%d-%02d-%02d", t.GetYear(), t.GetMonth(), t.GetDay());
	if(!( FileFind.FindFile((LPCTSTR)(strPath + strPath1))))	
	{
		CreateDirectory((strPath + strPath1),NULL);
	}
	FileFind.Close();
	if (bHead == NOZZLE_1)
		strPath += strPath1 + "\\Head_A_Count_Data.ini";
	else if (bHead == NOZZLE_2)
		strPath += strPath1 + "\\Head_B_Count_Data.ini";
	else if (bHead == NOZZLE_3)
		strPath += strPath1 + "\\Head_C_Count_Data.ini";
	else if (bHead == NOZZLE_4)
		strPath += strPath1 + "\\Head_D_Count_Data.ini";

	if(m_INIManager.SetINIPath(strPath) == FALSE)
	{
		if(File.Open(strPath,CFile::modeCreate | CFile::modeWrite)) File.Close();

		m_INIManager.SetINIPath(strPath);
	}


	CString strSection = _T("");


	if (atoi(t.Format("%H")) != nOldTime[bHead])
	{
		nOldTime[bHead] = atoi(t.Format("%H"));
		nCount = 1;
		strCount.Format("%d",nCount);
//		m_ctrlEdtCount[bHead].SetWindowText(strCount);

		//by shin//2017.11.16//날짜가 바뀌면 total count는 "0" Reset -> 탑인터큐브 강현모 과장 요청//
		if(nOldTime[bHead] == 0) //24시...
		{
			nTotalCount = nCount;
			strTotalCount.Format("%d",nTotalCount);
//			m_ctrlEdtCountTotal[bHead].SetWindowText(strTotalCount);
		}
	}

	//strSection.Format(_T("%02d"), t.GetHour());
	strSection = t.Format("%H");
	m_INIManager.SetValue(strSection, _T("DispDropCount"), nCount);

	m_INIManager.SetValue(strSection, _T("DispDropCountTotal"), nTotalCount);


	m_INIManager.Release(); //파일 닫기

	return TRUE;
}



//void COctaPadDispenserView::OnBnClickedBtnCountReset()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	CCountDisplay Dlg;
//	Dlg.DoModal();
//}

void COctaPadDispenserView::OnCommMscomm1() //Balance
{
	short			evNum ;
	VARIANT			var;
	int				cnt;
	unsigned char HUGEP	*pData;
	unsigned char	rcvdData;

	evNum = m_CommCtrl1.GetCommEvent() ;

	switch( evNum ) //switch 00 start //GetCommEvent();
	{
		case 2:	// comEvReceive	
			Sleep(100);
		
			cnt = m_CommCtrl1.GetInBufferCount();

			var = m_CommCtrl1.GetInput();

			SafeArrayAccessData( var.parray,(void HUGEP* FAR*)&pData );
			
			for(int i=0; i < cnt; i++)
			{
				rcvdData = (unsigned char)*(pData+i);
				m_strRxDataBuf1 += rcvdData;
			}

			SendMessage(WM_MSGARRIVAL,0,BALANCE1_PORT); //1
			SafeArrayUnaccessData(var.parray);
			break;
	}
}

void COctaPadDispenserView::OnCommMscomm2() //Balance
{
	short			evNum ;
	VARIANT			var;
	int				cnt;
	unsigned char HUGEP	*pData;
	unsigned char	rcvdData;

	evNum = m_CommCtrl2.GetCommEvent() ;

	switch( evNum ) //switch 00 start //GetCommEvent();
	{
		case 2:	// comEvReceive	
			Sleep(100);
		
			cnt = m_CommCtrl2.GetInBufferCount();

			var = m_CommCtrl2.GetInput();

			SafeArrayAccessData( var.parray,(void HUGEP* FAR*)&pData );
			
			for(int i=0; i < cnt; i++)
			{
				rcvdData = (unsigned char)*(pData+i);
				m_strRxDataBuf2 += rcvdData;
			}

			SendMessage(WM_MSGARRIVAL,0,BALANCE2_PORT); 
			SafeArrayUnaccessData(var.parray);
			break;
	}
}

void COctaPadDispenserView::OnCommMscomm3() //SCREW3
{
	short			evNum ;
	VARIANT			var;
	int				cnt;
	unsigned char HUGEP	*pData;
	unsigned char	rcvdData;

	evNum = m_CommCtrl3.GetCommEvent() ;

	switch( evNum ) //switch 00 start //GetCommEvent();
	{
		case 2:	// comEvReceive	
			Sleep(100);
		
			cnt = m_CommCtrl3.GetInBufferCount();

			var = m_CommCtrl3.GetInput();

			SafeArrayAccessData( var.parray,(void HUGEP* FAR*)&pData );
			
			for(int i=0; i < cnt; i++)
			{
				rcvdData = (unsigned char)*(pData+i);
				m_strRxDataBuf3 += rcvdData;
			}

			SendMessage(WM_MSGARRIVAL,0,SCREW2_PORT); 
			SafeArrayUnaccessData(var.parray);
			break;
	}
}

void COctaPadDispenserView::Init_WorkTotalInfoDataGridView()
{	
	int nIndexRow = 0;
	
	int nInputIOMaxRows = 6;
	int nInputIOMaxCols = 2;

	CString strTemp;

	m_WorkTotalInfoData.Clear();
	m_WorkTotalInfoData.put_Rows(nInputIOMaxRows);
	m_WorkTotalInfoData.put_Cols(nInputIOMaxCols);

    for(int i = 0; i < nInputIOMaxRows; i++)
	{
		m_WorkTotalInfoData.SetTextMatrix(0, 0, "               Work Total");
		m_WorkTotalInfoData.SetTextMatrix(1, 0, "                    OK");
		m_WorkTotalInfoData.SetTextMatrix(2, 0, "                    NG");
		m_WorkTotalInfoData.SetTextMatrix(3, 0, "               NG Rate (%)");
		m_WorkTotalInfoData.SetTextMatrix(4, 0, "             T/T (Previous)");
		m_WorkTotalInfoData.SetTextMatrix(5, 0, "     T/T (Average)(per One)");

		m_WorkTotalInfoData.put_ColWidth(0, 3000);
		m_WorkTotalInfoData.put_ColWidth(1, 1980);
		m_WorkTotalInfoData.put_RowHeight(i, 580);

		m_WorkTotalInfoData.put_Row(i);
		m_WorkTotalInfoData.put_Col(0);
		m_WorkTotalInfoData.put_FontSize(12);
		m_WorkTotalInfoData.put_CellBackColor(LIGHTGRAY);
	}

	WorkTotalInfoResultData();
}

void COctaPadDispenserView::WorkTotalInfoResultData()
{
	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

	CString str = "0";
	int i = 0 , j = 0;
	
	m_WorkTotalInfoData.SetRedraw(FALSE);

	//Work Info Data 

	//1.Total Work Count
	//2.OK Count
	//3.NG Count
	//4.Rate
	//5.Prvious T/T
	//6.Average T/T

	int nWorkCountTotal = 0;
	int nOkCountTotal = 0;
	int nNgCountTotal = 0;
	double dRateTotal = 0.0;
	double dPreTactTimeTotal = 0.0;
	double dAverageTactTimeTotal = 0.0;

	int PreTactTimeCount = 0;

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		nWorkCountTotal += g_pDevice_UserData->m_WorkDataInfo[i].m_nWorkCount;
		nOkCountTotal += g_pDevice_UserData->m_WorkDataInfo[i].m_nOkCount;
		nNgCountTotal += g_pDevice_UserData->m_WorkDataInfo[i].m_nNgCount;

		if(g_pDevice_UserData->m_WorkDataInfo[i].m_dPreTactTime != 0.0)
		{	
			PreTactTimeCount++;
			dPreTactTimeTotal += g_pDevice_UserData->m_WorkDataInfo[i].m_dPreTactTime;
		}

		dAverageTactTimeTotal += g_pDevice_UserData->m_WorkDataInfo[i].m_dAverageTactTime * g_pDevice_UserData->m_WorkDataInfo[i].m_nOkCount;
	}

	if(nOkCountTotal == 0)
	{	
		dRateTotal = 0.0;
		dPreTactTimeTotal = 0.0;
		dAverageTactTimeTotal = 0.0;
	}
	else
	{	
		dRateTotal = ((double)nNgCountTotal/ (double)nWorkCountTotal) * 100.0;	//(dRateTotal/NOZZLE_MAX);

		if(	PreTactTimeCount == 0)
		{	dPreTactTimeTotal = 0.0;	}
		else
		{	
			dPreTactTimeTotal = (dPreTactTimeTotal/(double)PreTactTimeCount/NOZZLE_MAX)
								/ (double)g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nModuleCountForOneWork;
		}

		dAverageTactTimeTotal = (dAverageTactTimeTotal/(double)nOkCountTotal/NOZZLE_MAX)
								/ (double)g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nModuleCountForOneWork;
	}


	//1.Total Work Count
	str.Format("%d", nWorkCountTotal);
	m_WorkTotalInfoData.SetTextMatrix(0, 1 ,(LPCSTR)str);
	m_WorkTotalInfoData.put_Row(0);
	m_WorkTotalInfoData.put_Col(1);
	m_WorkTotalInfoData.put_FontSize(12);

	//2.OK Count
	str.Format("%d", nOkCountTotal);
	m_WorkTotalInfoData.SetTextMatrix(1, 1 ,(LPCSTR)str);
	m_WorkTotalInfoData.put_Row(1);
	m_WorkTotalInfoData.put_Col(1);
	m_WorkTotalInfoData.put_FontSize(12);

	//3.NG Count
	str.Format("%d", nNgCountTotal);
	m_WorkTotalInfoData.SetTextMatrix(2, 1 ,(LPCSTR)str);
	m_WorkTotalInfoData.put_Row(2);
	m_WorkTotalInfoData.put_Col(1);
	m_WorkTotalInfoData.put_FontSize(12);

	//4.Rate
	str.Format("%.2f", dRateTotal);
	m_WorkTotalInfoData.SetTextMatrix(3, 1 ,(LPCSTR)str);
	m_WorkTotalInfoData.put_Row(3);
	m_WorkTotalInfoData.put_Col(1);
	m_WorkTotalInfoData.put_FontSize(12);

	//5.Prvious T/T
	str.Format("%.2f", dPreTactTimeTotal);
	m_WorkTotalInfoData.SetTextMatrix(4, 1 ,(LPCSTR)str);
	m_WorkTotalInfoData.put_Row(4);
	m_WorkTotalInfoData.put_Col(1);
	m_WorkTotalInfoData.put_FontSize(12);

	//6.Average T/T
	str.Format("%.2f", dAverageTactTimeTotal);
	m_WorkTotalInfoData.SetTextMatrix(5, 1 ,(LPCSTR)str);
	m_WorkTotalInfoData.put_Row(5);
	m_WorkTotalInfoData.put_Col(1);
	m_WorkTotalInfoData.put_FontSize(12);

	m_WorkTotalInfoData.SetRedraw(TRUE);//다시 그리기 허용 
	m_WorkTotalInfoData.Refresh();//전체 Refresh 
}

void COctaPadDispenserView::Init_WorkNozzleInfoDataGridView()
{	
	int nIndexRow = 0;
	
	int nInputIOMaxRows = 7;
	int nInputIOMaxCols = NOZZLE_MAX + 1;

	int i = 0;

	CString strTemp;

	m_WorkTotalInfoData.Clear();
	m_WorkTotalInfoData.put_Rows(nInputIOMaxRows);
	m_WorkTotalInfoData.put_Cols(nInputIOMaxCols);

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		strTemp.Format("%d Port", i+1);
		m_WorkTotalInfoData.SetTextMatrix(0, i + 1, (LPCSTR)strTemp);
		m_WorkTotalInfoData.put_ColWidth(i+1, 840);
	}
	m_WorkTotalInfoData.put_ColWidth(0, 1600);


    for(i = 0; i < nInputIOMaxRows; i++)
	{
		m_WorkTotalInfoData.SetTextMatrix(1, 0, "   Work Total");
		m_WorkTotalInfoData.SetTextMatrix(2, 0, "         OK");
		m_WorkTotalInfoData.SetTextMatrix(3, 0, "         NG");
		m_WorkTotalInfoData.SetTextMatrix(4, 0, "     Rate (%)");
		m_WorkTotalInfoData.SetTextMatrix(5, 0, " T/T (Previous)");
		m_WorkTotalInfoData.SetTextMatrix(6, 0, " T/T (Average)");

		m_WorkTotalInfoData.put_RowHeight(i, 500);

		m_WorkTotalInfoData.put_Row(i);
		m_WorkTotalInfoData.put_Col(0);
		m_WorkTotalInfoData.put_FontSize(11);
		m_WorkTotalInfoData.put_CellBackColor(LIGHTGRAY);
	}

	for(i = 0; i < NOZZLE_MAX; i++)
	{
		m_WorkTotalInfoData.put_Row(0);
		m_WorkTotalInfoData.put_Col(i+1);
		m_WorkTotalInfoData.put_FontSize(11);
		m_WorkTotalInfoData.put_CellBackColor(LIGHTGRAY);
	}
		
	WorkNozzleInfoResultData();
}

void COctaPadDispenserView::WorkNozzleInfoResultData()
{
	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

	CString str = "0";
	int i = 0 , j = 0;
	
	m_WorkTotalInfoData.SetRedraw(FALSE);

	//1.Work Count
	for(i = 0; i < NOZZLE_MAX; i++)
	{
		str.Format("%d", g_pDevice_UserData->m_WorkDataInfo[i].m_nWorkCount);
		m_WorkTotalInfoData.SetTextMatrix(1,i+1 ,(LPCSTR)str);
		m_WorkTotalInfoData.put_Row(1);
		m_WorkTotalInfoData.put_Col(i+1);
		m_WorkTotalInfoData.put_FontSize(11);
	}

	//2.OK Count
	for(i = 0; i < NOZZLE_MAX; i++)
	{
		str.Format("%d", g_pDevice_UserData->m_WorkDataInfo[i].m_nOkCount);
		m_WorkTotalInfoData.SetTextMatrix(2,i+1 ,(LPCSTR)str);
		m_WorkTotalInfoData.put_Row(2);
		m_WorkTotalInfoData.put_Col(i+1);
		m_WorkTotalInfoData.put_FontSize(11);
	}

	//3.NG Count
	for(i = 0; i < NOZZLE_MAX; i++)
	{
		str.Format("%d", g_pDevice_UserData->m_WorkDataInfo[i].m_nNgCount);
		m_WorkTotalInfoData.SetTextMatrix(3,i+1 ,(LPCSTR)str);
		m_WorkTotalInfoData.put_Row(3);
		m_WorkTotalInfoData.put_Col(i+1);
		m_WorkTotalInfoData.put_FontSize(11);
	}

	//4.Rate
	for(i = 0; i < NOZZLE_MAX; i++)
	{
		str.Format("%.2f", g_pDevice_UserData->m_WorkDataInfo[i].m_dNgRate);
		m_WorkTotalInfoData.SetTextMatrix(4,i+1 ,(LPCSTR)str);
		m_WorkTotalInfoData.put_Row(4);
		m_WorkTotalInfoData.put_Col(i+1);
		m_WorkTotalInfoData.put_FontSize(11);
	}

	//5.Prvious T/T
	for(i = 0; i < NOZZLE_MAX; i++)
	{
		str.Format("%.2f", g_pDevice_UserData->m_WorkDataInfo[i].m_dPreTactTime);
		m_WorkTotalInfoData.SetTextMatrix(5,i+1 ,(LPCSTR)str);
		m_WorkTotalInfoData.put_Row(5);
		m_WorkTotalInfoData.put_Col(i+1);
		m_WorkTotalInfoData.put_FontSize(11);
	}

	//6.Average T/T
	for(i = 0; i < NOZZLE_MAX; i++)
	{
		str.Format("%.2f", g_pDevice_UserData->m_WorkDataInfo[i].m_dAverageTactTime);
		m_WorkTotalInfoData.SetTextMatrix(6,i+1 ,(LPCSTR)str);
		m_WorkTotalInfoData.put_Row(6);
		m_WorkTotalInfoData.put_Col(i+1);
		m_WorkTotalInfoData.put_FontSize(11);
	}

	m_WorkTotalInfoData.SetRedraw(TRUE);//다시 그리기 허용 
	m_WorkTotalInfoData.Refresh();//전체 Refresh 
}

void COctaPadDispenserView::ClickEbtnViewExit()
{
	OnAppExit();
}

void COctaPadDispenserView::ClickEbtnDummyDisp()
{
	CString strTemp = _T("");

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("IDLE Purge Button Clicked by User"));

	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bEnableIdlePurge != TRUE)
	{
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("IDLE Purge Mode is Disable"), FALSE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();
		return;
	}
	
	//strTemp.Format("");
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to start IDLE Purge Mode ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Dummy Dispensing motion is Canceled by User"));
		return;	
	}

	//장비 Run 상태 체크
	if(		(ThreadData[Thread_DISP].nJobStep != STEP_IDLE)
		&&	(ThreadData[Thread_DISP].nJobStep != DISP_TRAY_CHANGE_PROCESS_DONE_WAIT_START)	)
	{
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Check Process Running Status."), FALSE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();
		return;
	}

	//Start 상태 일때만 Idle Purge 사용하게 할것
	if(g_pDevice_Dio->Dio_OutBitRead(OUT_SW_OP_START) != TRUE || g_pDevice_Dio->Dio_OutBitRead(OUT_SW_STOP) == TRUE)
	{
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Check START Status."), FALSE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();
		return;
	}

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

	BOOL bOk = TRUE;
	for(int iHeadNozzleNo = 0; iHeadNozzleNo < NOZZLE_MAX; iHeadNozzleNo++)
	{
		if(g_pDevice_Part->Check_SPD_PumpDetect(iHeadNozzleNo) && g_pDevice_Part->Check_SPD_SyringeAir(iHeadNozzleNo))
		{	g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] = TRUE;	}
		else
		{	g_prcMain.m_bUseHeadSelect[iHeadNozzleNo] = FALSE;	}
	}

	//////////////////////////////////////////////////////////////////////////
	g_pDevice_Dio->Dio_OutBitWrite(OUT_TOPCON_VAC_SOL, FALSE);

	g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G1_PURGE_ON, FALSE);
	g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G2_PURGE_ON, FALSE);
	g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G3_PURGE_ON, FALSE);
	g_pDeviceFAS_PR->Dio_OutBitWrite(OUT_SPD_G4_PURGE_ON, FALSE);
	//////////////////////////////////////////////////////////////////////////
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	double dDropEpoxyAmount[4] = {0.0, };

	//Lamp Run 상태 변경
	g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_RUN);

	//Purge 위치 이동 (X,Y)
	if(!g_pDevice_Part->Head_Z_Move_Up_Pos(HEAD_A, TRUE))
	{
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Z Up Error"), FALSE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();
		return;
	}

	if(!g_pDevice_Part->Head_XY_Move_Epoxy_Purge_Pos(HEAD_A, TRUE))
	{
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Head X,Y Purge Move Error"), FALSE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();
		return;
	}

	if(!g_pDevice_Part->Head_Z_Move_Epoxy_Purge_Pos(HEAD_A, TRUE))
	{
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Head Z Down Error"), FALSE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();
		return;
	}

	//Interlock Check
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

	if(bInterlockCheck != TRUE)
	{
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("SPD Pump Interlock Error"), FALSE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();
		return;
	}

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

	//Dispensing 위치가 아닌 Head가 하나라도 있으면 Dispensing Start
	if(bDIspensingStatus != TRUE)
	{
		//Dispensing Shot
		g_pDevice_Part->Dispensing_Start_SPD(TRUE, TRUE, FALSE);
		Sleep(100);

		//Dispensing Shot 한 경우에만 
		for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
		{
			if(g_prcMain.m_bUseHeadSelect[iHeadNo] != TRUE)
			{		continue;		}

			dDropEpoxyAmount[iHeadNo] = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMoldSpecTarget;
		}
		
	}

	//실린지 양 변경 (나중에 실린지 양 줄이는거 하기 넣을것)
	double dBubbleDropAmt[4] = {0.0, };

	for(int i = 0; i < 4; i++)
	{
		dBubbleDropAmt[i] = (g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[i].SPD_P_Teach.dDropBasePosition - g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[i].SPD_P_Teach.dRemoveBubblePos)
							* (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMoldSpecTarget)
							/ (g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[i].SPD_P_Teach.dDropBasePosition - g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[i].SPD_P_Teach.dSuctionPosition);
	}

	// Bubble 위치 상승
	g_pDevice_Part->Suction_Start_SPD(TRUE, TRUE);	

	//IDLE PURGE 시작
	g_prcMain.m_dwIdleTimeStart = GetTickCount();

	g_prcMain.m_nIdleCount = 0;
	//Dialog 화면 띄우기
	Dlg_IDLEPurgeMode->SetInitDlg();

	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		Dlg_IDLEPurgeMode->DisplayTotalUsedAmount(iHeadNo, dDropEpoxyAmount[iHeadNo]);
	}

	double dTimeSpan = 0.0;
	BOOL bEpoxyAmountCheck = TRUE;
	while(TRUE)
	{
		g_prcMain.m_dIdleTimeCur = ( 0.001 * (GetTickCount() - g_prcMain.m_dwIdleTimeStart) );

		if(g_prcMain.m_dIdleTimeCur > g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dIdlePurgeCycleTime*60.0)
		{
			//Purge 시작 (기포 위치 -> Dispensing -> 다시 기포 위치)
			g_pDevice_Part->Dispensing_Start_SPD(TRUE, TRUE, FALSE);
			pFrame->XSleep(100);
			
			//동작 다한 뒤 시간 갱신
			g_prcMain.m_dwIdleTimeStart = GetTickCount();
			g_prcMain.m_nIdleCount++;

			//실린지 양 변경 (나중에 실린지 양 줄이는거 하기 넣을것)
			for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNo] != TRUE)
				{	continue;	}

				dDropEpoxyAmount[iHeadNo] = dDropEpoxyAmount[iHeadNo] + dBubbleDropAmt[iHeadNo];

				Dlg_IDLEPurgeMode->DisplayTotalUsedAmount(iHeadNo, dDropEpoxyAmount[iHeadNo]);
			}
			
			g_pDevice_Part->Suction_Start_SPD(TRUE, TRUE);
		}

		if(fabs(g_prcMain.m_dIdleTimeCur - dTimeSpan) > 1.0)
		{
			dTimeSpan = g_prcMain.m_dIdleTimeCur;
			Dlg_IDLEPurgeMode->DisplayTimeCount();
		}

		//Epoxy 잔량 감지
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedEpoxyDetect == TRUE)
		{
			for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
			{
				if(g_prcMain.m_bUseHeadSelect[iHeadNo] != TRUE)
				{		continue;		}

				if(g_pDevice_Part->Check_SPD_SyringeDetect(iHeadNo) != TRUE )
				{
					bEpoxyAmountCheck = FALSE;
					strTemp.Format(_T("AUTO : Head[%d] Epoxy Detect Sensor Check Error"), iHeadNo+1);
					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, BTN_START, strTemp);
					ShortMsgDisplay(strTemp);
				}
			}
		}
		

		//Stop 버튼이 눌리면
		if(		(g_pDevice_Dio->Dio_OutBitRead(OUT_SW_STOP) == TRUE)
			||	(bEpoxyAmountCheck != TRUE)	)
		{
			Dlg_IDLEPurgeMode->ClickEbtnStopClose();
		}

		//Dialog Stop 버튼이 눌리면 break
		if(Dlg_IDLEPurgeMode->m_bShowDlg != TRUE)
		{
			break;
		}
		pFrame->XSleep(5);
	}
	
	//마지막 Dispensing Shot
	g_pDevice_Part->Dispensing_Start_SPD(TRUE, TRUE, FALSE);
	pFrame->XSleep(100);

	//////////////////////////////////////////////////////////////////////////
	// 마지막 버블 양 계산
	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[iHeadNo] != TRUE)
		{	continue;	}

		dDropEpoxyAmount[iHeadNo] = dDropEpoxyAmount[iHeadNo] + dBubbleDropAmt[iHeadNo];

		Dlg_IDLEPurgeMode->DisplayTotalUsedAmount(iHeadNo, dDropEpoxyAmount[iHeadNo]);

		//실린지 카운트 양 적용
		CString strAmount = _T("");
		double dCurAmount = 0.0;
		m_ctrlElblView_SealantAmount[iHeadNo].GetWindowText(strAmount);		dCurAmount = atof(strAmount);

		strAmount.Format(_T("%.3f"), dCurAmount - (dDropEpoxyAmount[iHeadNo]/1000.0));
		m_ctrlElblView_SealantAmount[iHeadNo].SetWindowText(strAmount);
	}

	//////////////////////////////////////////////////////////////////////////
	//Suction 위치 (Pump 충전)
	g_pDevice_Part->Suction_Start_SPD(TRUE);

	//Head Z All Up
	g_pDevice_Part->Head_Z_Move_Up_Pos(HEAD_A, TRUE);

	//Head X,Y Maint 위치 이동후 종료
	g_pDevice_Part->Head_XYZ_Move_Ready_Pos(HEAD_A, TRUE, TRUE);

	//Lamp Working Ready 상태 변경
	g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_WORKING_READY);

	//Dialog 화면 지우기
	Dlg_IDLEPurgeMode->SetCloseDlg();

	if(bEpoxyAmountCheck != TRUE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Sealant Amount Warning Check Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Sealant Warning Amount Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
	}
	
	// Error 상태 체크
// 	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
// 	{
// 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Step is Error"));
// 		return;
// 	}
// 
// 	//for(int i = 0; i < NOZZLE_MAX; i++)
// 	//{
// 	//	g_prcMain.m_bDisp_On_Off[i] = TRUE;
// 	//}
// 	
// 
// 	Sleep(300);
// 
// 	if(g_prcMain.Func_MC_Dummy_Disp_BtnClicked() == TRUE)
// 	{
// 		g_prcMain.bStepMode = TRUE; //스텝운전
// 	}
// 
// 	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Dummy Dispensing motion is Done"));

}

void COctaPadDispenserView::ButtonActivation(BOOL bActvation)
{
	//Motion Board Init 상태체크
	if(g_pDevice_Motion->m_bBDInitStatus != TRUE)
	{
		m_ctrlBTNTeach.SetEnabled(FALSE);
		m_ctrlBTNModeChange.SetEnabled(FALSE);
		m_ctrlBTN_Home.SetEnabled(FALSE);
		m_ctrlBTN_NDL_Change.SetEnabled(FALSE);
		m_ctrlBTN_DummyDispensing.SetEnabled(FALSE);
	}
	else
	{
		if(m_ctrlBTNTeach.GetEnabled() != bActvation)
			m_ctrlBTNTeach.SetEnabled(bActvation);
		if(m_ctrlBTNModeChange.GetEnabled() != bActvation)
			m_ctrlBTNModeChange.SetEnabled(bActvation);
		if(m_ctrlBTN_Home.GetEnabled() != bActvation)
			m_ctrlBTN_Home.SetEnabled(bActvation);
		if(m_ctrlBTN_NDL_Change.GetEnabled() != bActvation)
			m_ctrlBTN_NDL_Change.SetEnabled(bActvation);
		if(m_ctrlBTN_DummyDispensing.GetEnabled() != bActvation)
			m_ctrlBTN_DummyDispensing.SetEnabled(bActvation);
	}
	if(m_ctrlBTN_AutoMode.GetEnabled() != bActvation)
		m_ctrlBTN_AutoMode.SetEnabled(bActvation);
// 	if(m_ctrlBTN_IOControl.GetEnabled() != bActvation)
// 		m_ctrlBTN_IOControl.SetEnabled(bActvation);
	
	if(m_ctrlBTNRecipe.GetEnabled() != bActvation)
		m_ctrlBTNRecipe.SetEnabled(bActvation);

	if(m_ctrlBTN_StatusReset.GetEnabled() != bActvation)
		m_ctrlBTN_StatusReset.SetEnabled(bActvation);
	if(m_ctrlBTN_Ready.GetEnabled() != bActvation)
		m_ctrlBTN_Ready.SetEnabled(bActvation);
	if(m_ctrlBTN_Start.GetEnabled() != bActvation)
		m_ctrlBTN_Start.SetEnabled(bActvation);

	if(m_ctrlBTN_Exit.GetEnabled() != bActvation)
		m_ctrlBTN_Exit.SetEnabled(bActvation);

	

	if(m_ctrlBTNLogView.GetEnabled() != bActvation)
		m_ctrlBTNLogView.SetEnabled(bActvation);

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(m_ctrlElblView_Use_or_Not[i].GetEnabled() != bActvation)
			m_ctrlElblView_Use_or_Not[i].SetEnabled(bActvation);
// 		if(m_ctrlElblView_Air_Pressure[i].GetEnabled() != bActvation)
// 			m_ctrlElblView_Air_Pressure[i].SetEnabled(bActvation);
		if(m_ctrlElblView_SealantAmount[i].GetEnabled() != bActvation)
			m_ctrlElblView_SealantAmount[i].SetEnabled(bActvation);
	}
}

void COctaPadDispenserView::ClickElblViewAirPressure1()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	//COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

// 	CString str = _T("");
// 
// 	CString strAirPressureDisplay = _T("");
// 	double dTempAIR[NOZZLE_MAX] = {0.0, };
// 
// 
// 	//Recipe에 설정된 Head에 대해서만 ON/OFF 변경 가능하도록 변경//
// 	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_1] == FALSE)
// 	{
// 		return;
// 	}
// 
// 	m_ctrlElblView_Air_Pressure[NOZZLE_1].GetWindowTextA(str);
// 
// 	if(str == "OFF")
// 	{
// 		/*/현재 TOPCON 압력값 Display
// 		dTempAIR[NOZZLE_1] = g_TopCon3.GetTopPressure(NOZZLE_1);
// 		dTempAIR[NOZZLE_1] = dTempAIR[NOZZLE_1] / 1000.0; //kPa		
// 
// 		strAirPressureDisplay.Format(_T("%d kPa"), (int)(dTempAIR[NOZZLE_1]));
// 		*/
// 
// 		strAirPressureDisplay.Format("%d kPa", pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_1]);
// 		m_ctrlElblView_Air_Pressure[NOZZLE_1].SetWindowText(strAirPressureDisplay);
// 		g_prcMain.m_bDisp_On_Off[NOZZLE_1] = TRUE;
// 		pDoc->m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_1] = TRUE;
// 		pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE);
// 
// 	}
// 	else
// 	{
// 		strAirPressureDisplay = _T("OFF");
// 		m_ctrlElblView_Air_Pressure[NOZZLE_1].SetWindowText(strAirPressureDisplay);
// 		g_prcMain.m_bDisp_On_Off[NOZZLE_1] = FALSE;
// 		pDoc->m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_1] = FALSE;
// 		pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE);
// 
// 	}
}

void COctaPadDispenserView::ClickElblViewAirPressure2()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	//COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

// 	CString str = _T("");
// 
// 	CString strAirPressureDisplay = _T("");
// 	double dTempAIR[NOZZLE_MAX] = {0.0, };
// 
// 
// 	//Recipe에 설정된 Head에 대해서만 ON/OFF 변경 가능하도록 변경//
// 	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_2] == FALSE)
// 	{
// 		return;
// 	}
// 
// 	m_ctrlElblView_Air_Pressure[NOZZLE_2].GetWindowTextA(str);
// 
// 	if(str == "OFF")
// 	{
// 		/*/현재 TOPCON 압력값 Display
// #if _PC_TYPE
// 		dTempAIR[NOZZLE_2] = g_TopCon3.GetTopPressure(NOZZLE_2);
// 		dTempAIR[NOZZLE_2] = dTempAIR[NOZZLE_2] / 1000.0; //kPa		
// 
// 		strAirPressureDisplay.Format(_T("%d kPa"), (int)(dTempAIR[NOZZLE_2]));
// #endif
// 		*/
// 
// 		strAirPressureDisplay.Format("%d kPa", pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_2]);
// 		m_ctrlElblView_Air_Pressure[NOZZLE_2].SetWindowText(strAirPressureDisplay);
// 		g_prcMain.m_bDisp_On_Off[NOZZLE_2] = TRUE;
// 
// 		pDoc->m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_2] = TRUE;
// 		pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE);
// 
// 	}
// 	else
// 	{
// 		strAirPressureDisplay = _T("OFF");
// 		m_ctrlElblView_Air_Pressure[NOZZLE_2].SetWindowText(strAirPressureDisplay);
// 		g_prcMain.m_bDisp_On_Off[NOZZLE_2] = FALSE;
// 		pDoc->m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_2] = FALSE;
// 		pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE);
// 	}
}

void COctaPadDispenserView::ClickElblViewAirPressure3()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	//COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

// 	CString str = _T("");
// 
// 	CString strAirPressureDisplay = _T("");
// 	double dTempAIR[NOZZLE_MAX] = {0.0, };
// 
// 
// 	//Recipe에 설정된 Head에 대해서만 ON/OFF 변경 가능하도록 변경//
// 	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_3] == FALSE)
// 	{
// 		return;
// 	}
// 
// 	m_ctrlElblView_Air_Pressure[NOZZLE_3].GetWindowTextA(str);
// 
// 	if(str == "OFF")
// 	{
// 		/*/현재 TOPCON 압력값 Display
// 		dTempAIR[NOZZLE_3] = g_TopCon3.GetTopPressure(NOZZLE_3);
// 		dTempAIR[NOZZLE_3] = dTempAIR[NOZZLE_3] / 1000.0; //kPa		
// 
// 		strAirPressureDisplay.Format(_T("%d kPa"), (int)(dTempAIR[NOZZLE_3]));
// 		*/
// 
// 		strAirPressureDisplay.Format("%d kPa", pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_3]);
// 		m_ctrlElblView_Air_Pressure[NOZZLE_3].SetWindowText(strAirPressureDisplay);
// 		g_prcMain.m_bDisp_On_Off[NOZZLE_3] = TRUE;
// 		pDoc->m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_3] = TRUE;
// 		pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE);
// 
// 	}
// 	else
// 	{
// 		strAirPressureDisplay = _T("OFF");
// 		m_ctrlElblView_Air_Pressure[NOZZLE_3].SetWindowText(strAirPressureDisplay);
// 		g_prcMain.m_bDisp_On_Off[NOZZLE_3] = FALSE;
// 		pDoc->m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_3] = FALSE;
// 		pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE);
// 
// 	}
}

void COctaPadDispenserView::ClickElblViewAirPressure4()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	//COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

// 	CString str = _T("");
// 
// 	CString strAirPressureDisplay = _T("");
// 	double dTempAIR[NOZZLE_MAX] = {0.0, };
// 
// 
// 	//Recipe에 설정된 Head에 대해서만 ON/OFF 변경 가능하도록 변경//
// 	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_4] == FALSE)
// 	{
// 		return;
// 	}
// 
// 	m_ctrlElblView_Air_Pressure[NOZZLE_4].GetWindowTextA(str);
// 
// 	if(str == "OFF")
// 	{
// 		/*/현재 TOPCON 압력값 Display
// 		dTempAIR[NOZZLE_4] = g_TopCon3.GetTopPressure(NOZZLE_4);
// 		dTempAIR[NOZZLE_4] = dTempAIR[NOZZLE_4] / 1000.0; //kPa		
// 
// 		strAirPressureDisplay.Format(_T("%d kPa"), (int)(dTempAIR[NOZZLE_4]));
// 		*/
// 
// 		strAirPressureDisplay.Format("%d kPa", pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_4]);
// 		m_ctrlElblView_Air_Pressure[NOZZLE_4].SetWindowText(strAirPressureDisplay);
// 		g_prcMain.m_bDisp_On_Off[NOZZLE_4] = TRUE;
// 		pDoc->m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_4] = TRUE;
// 		pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE);
// 
// 	}
// 	else
// 	{
// 		strAirPressureDisplay = _T("OFF");
// 		m_ctrlElblView_Air_Pressure[NOZZLE_4].SetWindowText(strAirPressureDisplay);
// 		g_prcMain.m_bDisp_On_Off[NOZZLE_4] = FALSE;
// 		pDoc->m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_4] = FALSE;
// 		pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE);
// 
// 	}
}

void COctaPadDispenserView::ClickElblViewSealantAmount1()
{
	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

	CDlg_TenKey m_Dlg_TenKey;
	m_Dlg_TenKey.m_strOldData = m_ctrlElblView_SealantAmount[NOZZLE_1].GetCaption();
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		m_strDataIn = m_Dlg_TenKey.m_strNewData;
	}
	else
	{
		return;
	}

	if(m_strDataIn == "") return;

	if((atoi(m_strDataIn) > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount) || (atoi(m_strDataIn) < 0)) return;

	m_ctrlElblView_SealantAmount[NOZZLE_1].SetCaption(m_strDataIn);   

	double dAmountPercentage = 0.0;
	double dAmount = 0.0;

	dAmount = atof(m_strDataIn);

	dAmountPercentage = 100 * (dAmount / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount); 

	if(dAmountPercentage > 100.0) dAmountPercentage = 100.0;

	m_ctrlProgressSealantAmount2[NOZZLE_1].SetProgressBarMax(100);
	m_ctrlProgressSealantAmount2[NOZZLE_1].SetProgressBarMin(0);
	m_ctrlProgressSealantAmount2[NOZZLE_1].SetProgressBarValue((int)(dAmountPercentage)); ///10));

	pDoc->SaveLastData(TRUE);

	UpdateData();
}

void COctaPadDispenserView::ClickElblViewSealantAmount2()
{
	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

	CDlg_TenKey m_Dlg_TenKey;
	m_Dlg_TenKey.m_strOldData = m_ctrlElblView_SealantAmount[NOZZLE_2].GetCaption();
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		m_strDataIn = m_Dlg_TenKey.m_strNewData;
	}
	else
	{
		return;
	}

	if(m_strDataIn == "") return;

	if((atoi(m_strDataIn) > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount) || (atoi(m_strDataIn) < 0)) return;

	m_ctrlElblView_SealantAmount[NOZZLE_2].SetCaption(m_strDataIn);    

	double dAmountPercentage = 0.0;
	double dAmount = 0.0;

	dAmount = atof(m_strDataIn);

	dAmountPercentage = 100 * (dAmount / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount); 

	if(dAmountPercentage > 100.0) dAmountPercentage = 100.0;

	m_ctrlProgressSealantAmount2[NOZZLE_2].SetProgressBarMax(100);
	m_ctrlProgressSealantAmount2[NOZZLE_2].SetProgressBarMin(0);
	m_ctrlProgressSealantAmount2[NOZZLE_2].SetProgressBarValue((int)(dAmountPercentage)); ///10));

	pDoc->SaveLastData(TRUE);

	UpdateData();
}

void COctaPadDispenserView::ClickElblViewSealantAmount3()
{
	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

	CDlg_TenKey m_Dlg_TenKey;
	m_Dlg_TenKey.m_strOldData = m_ctrlElblView_SealantAmount[NOZZLE_3].GetCaption();
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		m_strDataIn = m_Dlg_TenKey.m_strNewData;
	}
	else
	{
		return;
	}

	if(m_strDataIn == "") return;

	if((atoi(m_strDataIn) > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount) || (atoi(m_strDataIn) < 0)) return;

	m_ctrlElblView_SealantAmount[NOZZLE_3].SetCaption(m_strDataIn);    

	double dAmountPercentage = 0.0;
	double dAmount = 0.0;

	dAmount = atof(m_strDataIn);

	dAmountPercentage = 100 * (dAmount / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount); 

	if(dAmountPercentage > 100.0) dAmountPercentage = 100.0;

	m_ctrlProgressSealantAmount2[NOZZLE_3].SetProgressBarMax(100);
	m_ctrlProgressSealantAmount2[NOZZLE_3].SetProgressBarMin(0);
	m_ctrlProgressSealantAmount2[NOZZLE_3].SetProgressBarValue((int)(dAmountPercentage)); ///10));

	pDoc->SaveLastData(TRUE);

	UpdateData();
}

void COctaPadDispenserView::ClickElblViewSealantAmount4()
{
	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

	CDlg_TenKey m_Dlg_TenKey;
	m_Dlg_TenKey.m_strOldData = m_ctrlElblView_SealantAmount[NOZZLE_4].GetCaption();
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		m_strDataIn = m_Dlg_TenKey.m_strNewData;
	}
	else
	{
		return;
	}

	if(m_strDataIn == "") return;

	if((atoi(m_strDataIn) > g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount) || (atoi(m_strDataIn) < 0)) return;

	m_ctrlElblView_SealantAmount[NOZZLE_4].SetCaption(m_strDataIn);    

	double dAmountPercentage = 0.0;
	double dAmount = 0.0;

	dAmount = atof(m_strDataIn);

	dAmountPercentage = 100 * (dAmount / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount); 

	if(dAmountPercentage > 100.0) dAmountPercentage = 100.0;

	m_ctrlProgressSealantAmount2[NOZZLE_4].SetProgressBarMax(100);
	m_ctrlProgressSealantAmount2[NOZZLE_4].SetProgressBarMin(0);
	m_ctrlProgressSealantAmount2[NOZZLE_4].SetProgressBarValue((int)(dAmountPercentage)); ///10));

	pDoc->SaveLastData(TRUE);

	UpdateData();
}

void COctaPadDispenserView::ClickEbtnViewSealantAmountReset()
{
	//Sealant amount 초기화//
	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

	CDlg_MessageBox Dlg_MessageBox;
	Dlg_MessageBox.strMessage = _T("Do you want to Rest the Sealant Amount ?");
	Dlg_MessageBox.DoModal();


	if(Dlg_MessageBox.bMessageOK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}


	CString str = _T("0.0");

	double dAmount = 0.0;
	double dAmountPercentage = 0.0;

	for(int i = 0; i < NOZZLE_MAX; i++)
	{	
		str.Format("%.2f",  g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount);
		m_ctrlElblView_SealantAmount[i].SetCaption(str);    	
	}

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		dAmount = g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount;
		dAmountPercentage = 100 * (dAmount / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount); 

		if(dAmountPercentage > 100.0) dAmountPercentage = 100.0;

		m_ctrlProgressSealantAmount2[i].SetProgressBarMax(100);
		m_ctrlProgressSealantAmount2[i].SetProgressBarMin(0);
		m_ctrlProgressSealantAmount2[i].SetProgressBarValue((int)(dAmountPercentage)); ///10));
	}

	pDoc->SaveLastData(TRUE);
}

void COctaPadDispenserView::ClickElblAutoReset2()
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void COctaPadDispenserView::SaveWorkInfoDataFile()
{
	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

	pDoc->SaveWorkInfoData();

	if(g_prcMain.bGridView == TRUE)
	{
		WorkTotalInfoResultData();
	}
	else
	{
		WorkNozzleInfoResultData();
	}	
}

void COctaPadDispenserView::SaveWorkInfoDataLog()
{
	int nWorkCountTotal = 0;
	int nOkCountTotal = 0;
	int nNgCountTotal = 0;
	double dRateTotal = 0.0;
	double dAverageTactTimeTotal = 0.0;

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		nWorkCountTotal += g_pDevice_UserData->m_WorkDataInfo[i].m_nWorkCount;
		nOkCountTotal += g_pDevice_UserData->m_WorkDataInfo[i].m_nOkCount;
		nNgCountTotal += g_pDevice_UserData->m_WorkDataInfo[i].m_nNgCount;

		dAverageTactTimeTotal += g_pDevice_UserData->m_WorkDataInfo[i].m_dAverageTactTime * g_pDevice_UserData->m_WorkDataInfo[i].m_nOkCount;
	}

	if(nOkCountTotal == 0)
	{	
		dRateTotal = 0.0;
		dAverageTactTimeTotal = 0.0;
	}
	else
	{	
		dRateTotal = ((double)nNgCountTotal/ (double)nWorkCountTotal) * 100.0;	//(dRateTotal/NOZZLE_MAX);

		dAverageTactTimeTotal = (dAverageTactTimeTotal/(double)nOkCountTotal/NOZZLE_MAX)
								/ (double)g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nModuleCountForOneWork;
	}


	CString strTemp = _T("=================== Work Count Saving ====================");
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);

	strTemp.Format(_T("Total   : [Work count] %d, [OK count] %d, [NG count] %d, [NG rate] %.2f %%, [Avr TT] %.2f sec"),
		nWorkCountTotal,
		nOkCountTotal,
		nNgCountTotal,
		dRateTotal,
		dAverageTactTimeTotal
		);
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		strTemp.Format(_T("Head%d : [Work count] %d, [OK count] %d, [NG count] %d, [NG rate] %.2f %%, [Avr TT] %.2f sec"),
			i+1,
			g_pDevice_UserData->m_WorkDataInfo[i].m_nWorkCount,
			g_pDevice_UserData->m_WorkDataInfo[i].m_nOkCount,
			g_pDevice_UserData->m_WorkDataInfo[i].m_nNgCount,
			g_pDevice_UserData->m_WorkDataInfo[i].m_dNgRate,
			g_pDevice_UserData->m_WorkDataInfo[i].m_dAverageTactTime
			);
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
	}
}

void COctaPadDispenserView::TrayReset(int iHeadNo)
{
	g_prcMain.m_bDispensingComplete = FALSE;

	UpdateTrayStatus(HEAD_A);

	//for(int i = 0; i < NOZZLE_MAX; i++)
	int i = iHeadNo;
	{
		g_prcMain.m_bStatusInit[i] = FALSE;

		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
		{
			g_prcMain.m_bUseHeadSelect[i] = TRUE;
			g_prcMain.m_bAutoAlarm[i] = FALSE;

			if(g_prcMain.m_bUse_or_Not[i] == FALSE)
			{
				//g_prcMain.nJigStatus[i] = JIG_DISABLE;
			}
			else
			{
				int iInJigDetect = IN_JIG_DETECT_1 + i;

				// Jig 감지센서 중, 센서 1로 Head1,2 대응, 센서 3으로 Head3,4 대응할 경우.
				if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13 == TRUE) 
				{
					if(iInJigDetect == IN_JIG_DETECT_2)
					{	iInJigDetect = IN_JIG_DETECT_1;			}
					else if(iInJigDetect == IN_JIG_DETECT_4)
					{	iInJigDetect = IN_JIG_DETECT_3;			}
				}

// 				if(g_pDevice_Dio->Dio_InBitRead(iInJigDetect) == FALSE) //Unclamp
// 				{
// 					//g_prcMain.nJigStatus[i] = JIG_READY_UNCLAMP;
// 				}
// 				else //Clamp
// 				{
// 					//g_prcMain.nJigStatus[i] = JIG_READY_CLAMP;
// 				}
			}
		}
		else
		{
			g_prcMain.m_bUseHeadSelect[i] = FALSE;
			g_prcMain.m_bAutoAlarm[i] = TRUE;

			//g_prcMain.nJigStatus[i] = JIG_DISABLE;
		}
	}
}

void COctaPadDispenserView::ClickElblViewJigUsedA()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	

	//220608 smkang 설비 구동중에는 상태 바꿀수 없도록 요청 
	if(!g_prcMain.m_bEQ_Running)
	{

		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_1] == TRUE)
		{
			if(g_prcMain.m_bUse_or_Not[NOZZLE_1] == TRUE)
			{
				m_ctrlElblView_Use_or_Not[NOZZLE_1].SetWindowText("NOT USE");
				g_prcMain.m_bUse_or_Not[NOZZLE_1] = FALSE;
				g_prcMain.nJigStatus[NOZZLE_1] = JIG_DISABLE;
// #if _PC_TYPE
// 				//220609 smkang 사용하지 않는 헤드 0번 채널로 변경 및 Zero set			
// 				g_TopCon3.LoadChannel(NOZZLE_1, 0);
// 				Sleep(50);
// 				g_TopCon3.TopZeroSet(NOZZLE_1);
// #endif	
			}
			
			else
			{
				m_ctrlElblView_Use_or_Not[NOZZLE_1].SetWindowText("USE");
				g_prcMain.m_bUse_or_Not[NOZZLE_1] = TRUE;
// #if _PC_TYPE
// 				//220609 smkang Head 사용시 채널 로드
// 				g_TopCon3.LoadChannel(NOZZLE_1, pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_1]);
// #endif

				if(g_pDevice_Dio->Dio_InBitRead(IN_JIG_DETECT_1 + NOZZLE_1) == FALSE) //Unclamp
				{
					g_prcMain.nJigStatus[NOZZLE_1] = JIG_READY_UNCLAMP;
				}
				else //Clamp
				{
					g_prcMain.nJigStatus[NOZZLE_1] = JIG_READY_CLAMP;
				}
			}
			//Status Reset
			TrayReset(NOZZLE_1);
		}
	}
}

void COctaPadDispenserView::ClickElblViewJigUsedB()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	

	//220608 smkang 설비 구동중에는 상태 바꿀수 없도록 요청 
	if(!g_prcMain.m_bEQ_Running)
	{
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_2] == TRUE)
		{
			if(g_prcMain.m_bUse_or_Not[NOZZLE_2] == TRUE)
			{
				m_ctrlElblView_Use_or_Not[NOZZLE_2].SetWindowText("NOT USE");
				g_prcMain.m_bUse_or_Not[NOZZLE_2] = FALSE;
				g_prcMain.nJigStatus[NOZZLE_2] = JIG_DISABLE;
// #if _PC_TYPE
// 				//220609 smkang 사용하지 않는 헤드 0번 채널로 변경 및 Zero set			
// 				g_TopCon3.LoadChannel(NOZZLE_2, 0);
// 				Sleep(50);
// 				g_TopCon3.TopZeroSet(NOZZLE_2);
// #endif
			}

			else
			{
				m_ctrlElblView_Use_or_Not[NOZZLE_2].SetWindowText("USE");
				g_prcMain.m_bUse_or_Not[NOZZLE_2] = TRUE;
// #if _PC_TYPE				
// 				//220609 smkang Head 사용시 채널 로드
// 				g_TopCon3.LoadChannel(NOZZLE_2, pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_2]);
// #endif				
				int iInJigDetect = IN_JIG_DETECT_1 + NOZZLE_2;

				// Jig 감지센서 중, 센서 1로 Head1,2 대응, 센서 3으로 Head3,4 대응할 경우.
				if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13 == TRUE) 
				{
					iInJigDetect = IN_JIG_DETECT_1;
				}

				if(g_pDevice_Dio->Dio_InBitRead(iInJigDetect) == FALSE) //Unclamp
				{
					g_prcMain.nJigStatus[NOZZLE_2] = JIG_READY_UNCLAMP;
				}
				else //Clamp
				{
					g_prcMain.nJigStatus[NOZZLE_2] = JIG_READY_CLAMP;
				}
			}
			//Status Reset
			TrayReset(NOZZLE_2);
		}
	}
}

void COctaPadDispenserView::ClickElblViewJigUsedC()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	

	//220608 smkang 설비 구동중에는 상태 바꿀수 없도록 요청 
	if(!g_prcMain.m_bEQ_Running)
	{
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_3] == TRUE)
		{
			if(g_prcMain.m_bUse_or_Not[NOZZLE_3] == TRUE)
			{
				m_ctrlElblView_Use_or_Not[NOZZLE_3].SetWindowText("NOT USE");
				g_prcMain.m_bUse_or_Not[NOZZLE_3] = FALSE;
				g_prcMain.nJigStatus[NOZZLE_3] = JIG_DISABLE;
// #if _PC_TYPE
// 				//220609 smkang 사용하지 않는 헤드 0번 채널로 변경 및 Zero set			
// 				g_TopCon3.LoadChannel(NOZZLE_3, 0);
// 				Sleep(50);
// 				g_TopCon3.TopZeroSet(NOZZLE_3);
// #endif

			}
			else
			{
				m_ctrlElblView_Use_or_Not[NOZZLE_3].SetWindowText("USE");
				g_prcMain.m_bUse_or_Not[NOZZLE_3] = TRUE;
// #if _PC_TYPE
// 				//220609 smkang Head 사용시 채널 로드
// 				g_TopCon3.LoadChannel(NOZZLE_3, pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_3]);
// #endif

				if(g_pDevice_Dio->Dio_InBitRead(IN_JIG_DETECT_1 + NOZZLE_3) == FALSE) //Unclamp
				{
					g_prcMain.nJigStatus[NOZZLE_3] = JIG_READY_UNCLAMP;
				}
				else //Clamp
				{
					g_prcMain.nJigStatus[NOZZLE_3] = JIG_READY_CLAMP;
				}
			}
			//Status Reset
			TrayReset(NOZZLE_3);
		}
	}
}

void COctaPadDispenserView::ClickElblViewJigUsedD()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	

	//220608 smkang 설비 구동중에는 상태 바꿀수 없도록 요청 
	if(!g_prcMain.m_bEQ_Running)
	{
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_4] == TRUE)
		{
			if(g_prcMain.m_bUse_or_Not[NOZZLE_4] == TRUE)
			{
				m_ctrlElblView_Use_or_Not[NOZZLE_4].SetWindowText("NOT USE");
				g_prcMain.m_bUse_or_Not[NOZZLE_4] = FALSE;
				g_prcMain.nJigStatus[NOZZLE_4] = JIG_DISABLE;
// #if _PC_TYPE
// 				//220609 smkang 사용하지 않는 헤드 0번 채널로 변경 및 Zero set			
// 				g_TopCon3.LoadChannel(NOZZLE_4, 0);
// 				Sleep(50);
// 				g_TopCon3.TopZeroSet(NOZZLE_4);
// #endif

			}
			else
			{
				m_ctrlElblView_Use_or_Not[NOZZLE_4].SetWindowText("USE");
				g_prcMain.m_bUse_or_Not[NOZZLE_4] = TRUE;
// #if _PC_TYPE
// 				//220609 smkang Head 사용시 채널 로드
// 				g_TopCon3.LoadChannel(NOZZLE_4, pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_4]);
// #endif
				int iInJigDetect = IN_JIG_DETECT_1 + NOZZLE_4;

				// Jig 감지센서 중, 센서 1로 Head1,2 대응, 센서 3으로 Head3,4 대응할 경우.
				if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13 == TRUE) 
				{
					iInJigDetect = IN_JIG_DETECT_3;
				}

				if(g_pDevice_Dio->Dio_InBitRead(iInJigDetect) == FALSE) //Unclamp
				{
					g_prcMain.nJigStatus[NOZZLE_4] = JIG_READY_UNCLAMP;
				}
				else //Clamp
				{
					g_prcMain.nJigStatus[NOZZLE_4] = JIG_READY_CLAMP;
				}
			}
			//Status Reset
			TrayReset(NOZZLE_4);
		}
	}
}

void COctaPadDispenserView::ClickEbtnManualAuto()
{
	if(g_pDevice_Dio->Dio_OutBitRead(OUT_SW_OP_START) == TRUE) return;

	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_OctaPadDispenser_FORM"),_T("Manual Motion"));
	
	g_prcMain.m_bAutoDlg = FALSE;
	g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);

	CDlg_HandlerManualMotion Dlg_HandlerManualMotion;
	Dlg_HandlerManualMotion.DoModal();
}

void COctaPadDispenserView::ClickEbtnViewAutoMode()
{
	if(g_pDevice_Dio->Dio_OutBitRead(OUT_SW_OP_START) == TRUE) return;

	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_OctaPadDispenser_FORM"),_T("Run Mode Select"));

	g_prcMain.m_bAutoDlg = FALSE;
	g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);

	CDlg_FileRunModeSelect Dlg_FileRunModeSelect;
	Dlg_FileRunModeSelect.DoModal();
}

int COctaPadDispenserView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFormView::OnCreate(lpCreateStruct) == -1)
		return -1;


	return 0;
}


void COctaPadDispenserView::Save_Gap_Result_Log(CString strName)
{
	CFileFind filefind;
	FILE *fp;
	CFileException e;

	if(strName == "") return;

	CTime t = CTime::GetCurrentTime();

	// Glass ID Directory 생성

	CString strFileName, strDirName, str;
	BOOL bIsDir = FALSE;
	BOOL bContinue = TRUE;

	// 디렉토리 탐색
	filefind.FindFile("D:\\*.*");
	bIsDir = FALSE;
	bContinue = TRUE;
	while(bContinue)
	{
		bContinue = filefind.FindNextFile();
		if(filefind.IsDirectory())
		{
			strDirName = filefind.GetFileName();
			if(strDirName == "LOG_LASER_RESULT")
			{
				bIsDir = TRUE;
				break;
			}
		}
	}

	filefind.Close();

	if(!bIsDir)	_mkdir("D:\\TOP\\WATCH_MOLDING_LOG\\LOG_LASER_RESULT");
	// 날짜 Directory 생성 완료

	strFileName.Format("D:\\TOP\\WATCH_MOLDING_LOG\\LOG_LASER_RESULT\\%d-%02d-%02d.log", t.GetYear(), t.GetMonth(), t.GetDay());
	// 화일 열기
	fp = fopen((char *)(LPCSTR)strFileName, "at");
	if(!fp)
	{
		return;
	}
	str.Format("%02d:%02d:%02d - ", t.GetHour(), t.GetMinute(), t.GetSecond());
	str += strName;
	str += "\n";
	fprintf(fp, str);
	fclose(fp);

	// 한달 이전 Log file은 지워버린다...
	// 디렉토리 탐색
	filefind.FindFile("D:\\TOP\\WATCH_MOLDING_LOG\\LOG_LASER_RESULT\\*.*");
	bIsDir = FALSE;
	bContinue = TRUE;
	while(bContinue)
	{
		bContinue = filefind.FindNextFile();
		if(!filefind.IsDirectory())
		{
			strFileName = filefind.GetFileName();
			str = strFileName;
			int nYear, nMonth, nDay;
			int nYear1, nMonth1, nDay1;
			nYear = t.GetYear();
			nMonth = t.GetMonth();
			nDay = t.GetDay();

			nYear1 = atoi(str.Mid(0, 4));
			nMonth1 = atoi(str.Mid(5, 2));
			nDay1 = atoi(str.Mid(8, 2));

			if(nYear1 < nYear) 
			{
				::DeleteFile("D:\\TOP\\WATCH_MOLDING_LOG\\LOG_LASER_RESULT\\"+strFileName);
			}
			if((nMonth1*30+nDay1) < (nMonth*30+nDay-30))
			{
				::DeleteFile("D:\\TOP\\WATCH_MOLDING_LOG\\LOG_LASER_RESULT\\"+strFileName);
			}
		}
	}

}

void COctaPadDispenserView::UpdateResetTime()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	CString strTemp;
	int m_iResetTime_Hour = pDoc->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour;
	int m_iResetTime_Minute = pDoc->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute;

	if(m_iResetTime_Hour == 99 || m_iResetTime_Minute == 99)
	{
		strTemp.Format(_T("Manual Reset"));
	}
	else
	{
		strTemp.Format("%02d:%02d %s", m_iResetTime_Hour%12, m_iResetTime_Minute, 
			((m_iResetTime_Hour/12)>0 ? _T("PM") : _T("AM")) );
	}

	m_ctrlAutoCountReset.SetCaption(strTemp);
}

LRESULT COctaPadDispenserView::PopupMsgBoxNormal(WPARAM wParam, LPARAM lParam)
//(CString strMsg, BOOL bOK, BOOL bCancel, BOOL bReset, BOOL bClose, double dTime_Buzzer_sec, double dTime_Flicker_sec)
{

	CString strMsg;
	CString *pstrContents2;
	pstrContents2 = (CString *)lParam;
	strMsg = *pstrContents2;
	delete pstrContents2;	// 반드시 제거해야 함.

	CDlg_MessageBox_Normal Dlg_MSG_Normal;
	Dlg_MSG_Normal.Set_MB_Param(strMsg, TRUE, TRUE, 0.0, 0.0);
	Dlg_MSG_Normal.DoModal();

	return 0;
}

LRESULT COctaPadDispenserView::PopupMsgBoxAlarm(WPARAM wParam, LPARAM lParam)
//(CString strMsg, BOOL bOK, BOOL bCancel, BOOL bReset, BOOL bClose, double dTime_Buzzer_sec, double dTime_Flicker_sec)
{
	CString strMsg;
	CString *pstrContents2;
	pstrContents2 = (CString *)lParam;
	strMsg = *pstrContents2;
	delete pstrContents2;	// 반드시 제거해야 함.

	CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
	//Dlg_MSG_Alarm.Set_MB_Param(*pstrContents2, bOK2, bCancel2, bReset2, bClose2, dTime_Buzzer_sec2, dTime_Flicker_sec2);
	Dlg_MSG_Alarm.Set_MB_Param(strMsg, FALSE, FALSE, TRUE, FALSE, 0.0, 0.0);
	Dlg_MSG_Alarm.DoModal();

	return 0;
}

void COctaPadDispenserView::ClickEbtnLog()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_OctaPadDispenser_FORM"),_T("Log Dialog is Opened"));

	CDlg_Log Dlg_Log;
	Dlg_Log.DoModal();
}


void COctaPadDispenserView::ClickProgressSealAmount2A()
{
	//Sealant amount 초기화//
	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

	CDlg_MessageBox_Normal Dlg_MSG_Normal;
	Dlg_MSG_Normal.Set_MB_Param(_T("Do you want to Rest the Head 1 Sealant Amount ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MSG_Normal.DoModal();

	if(Dlg_MSG_Normal.m_bClicked_OK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	CString str = _T("0.0");
	double dAmount = 0.0;
	double dAmountPercentage = 0.0;

	str.Format("%.2f",  g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount);
	m_ctrlElblView_SealantAmount[NOZZLE_1].SetCaption(str);    	

	dAmount = g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount;
	dAmountPercentage = 100 * (dAmount / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount); 

	if(dAmountPercentage > 100.0) dAmountPercentage = 100.0;

	m_ctrlProgressSealantAmount2[NOZZLE_1].SetProgressBarMax(100);
	m_ctrlProgressSealantAmount2[NOZZLE_1].SetProgressBarMin(0);
	m_ctrlProgressSealantAmount2[NOZZLE_1].SetProgressBarValue((int)(dAmountPercentage)); ///10));

	//////////////////////////////////////////////////////////////////////////
	// Syringe expire time 누적시간 초기화
	CTime t = CTime::GetCurrentTime();
	CString strTime;
	strTime.Format("%04d%02d%02d%02d%02d%02d", t.GetYear(), t.GetMonth(), t.GetDay(), t.GetHour(), t.GetMinute(), t.GetSecond());

	g_pDevice_UserData->strLastSyringeChangeTime[NOZZLE_1] = strTime;	// yyyymmddhhmmss // 실린지 교체 시간 저장 (교체 후 누적시간 측정을 위함)


	// 작업자 인식성을 위해 색상 변화
	m_ctrlProgressSealantAmount2[NOZZLE_1].SetBackColor(STEELBLUE);
	((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_SYRINGE_TIME_H1))->SetBackColor(WHITE);

	//////////////////////////////////////////////////////////////////////////

	pDoc->SaveLastData(TRUE);
}

void COctaPadDispenserView::ClickProgressSealAmount2B()
{
	//Sealant amount 초기화//
	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

	CDlg_MessageBox_Normal Dlg_MSG_Normal;
	Dlg_MSG_Normal.Set_MB_Param(_T("Do you want to Rest the Head 2 Sealant Amount ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MSG_Normal.DoModal();

	if(Dlg_MSG_Normal.m_bClicked_OK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	CString str = _T("0.0");
	double dAmount = 0.0;
	double dAmountPercentage = 0.0;

	str.Format("%.2f",  g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount);
	m_ctrlElblView_SealantAmount[NOZZLE_2].SetCaption(str);    	

	dAmount = g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount;
	dAmountPercentage = 100 * (dAmount / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount); 

	if(dAmountPercentage > 100.0) dAmountPercentage = 100.0;

	m_ctrlProgressSealantAmount2[NOZZLE_2].SetProgressBarMax(100);
	m_ctrlProgressSealantAmount2[NOZZLE_2].SetProgressBarMin(0);
	m_ctrlProgressSealantAmount2[NOZZLE_2].SetProgressBarValue((int)(dAmountPercentage)); ///10));

	//////////////////////////////////////////////////////////////////////////
	// Syringe expire time 누적시간 초기화
	CTime t = CTime::GetCurrentTime();
	CString strTime;
	strTime.Format("%04d%02d%02d%02d%02d%02d", t.GetYear(), t.GetMonth(), t.GetDay(), t.GetHour(), t.GetMinute(), t.GetSecond());

	g_pDevice_UserData->strLastSyringeChangeTime[NOZZLE_2] = strTime;	// yyyymmddhhmmss // 실린지 교체 시간 저장 (교체 후 누적시간 측정을 위함)


	// 작업자 인식성을 위해 색상 변화
	m_ctrlProgressSealantAmount2[NOZZLE_2].SetBackColor(STEELBLUE);
	((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_SYRINGE_TIME_H2))->SetBackColor(WHITE);

	//////////////////////////////////////////////////////////////////////////

	pDoc->SaveLastData(TRUE);
}

void COctaPadDispenserView::ClickProgressSealAmount2C()
{
	//Sealant amount 초기화//
	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

	CDlg_MessageBox_Normal Dlg_MSG_Normal;
	Dlg_MSG_Normal.Set_MB_Param(_T("Do you want to Rest the Head 3 Sealant Amount ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MSG_Normal.DoModal();

	if(Dlg_MSG_Normal.m_bClicked_OK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	CString str = _T("0.0");
	double dAmount = 0.0;
	double dAmountPercentage = 0.0;

	str.Format("%.2f",  g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount);
	m_ctrlElblView_SealantAmount[NOZZLE_3].SetCaption(str);    	

	dAmount = g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount;
	dAmountPercentage = 100 * (dAmount / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount); 

	if(dAmountPercentage > 100.0) dAmountPercentage = 100.0;

	m_ctrlProgressSealantAmount2[NOZZLE_3].SetProgressBarMax(100);
	m_ctrlProgressSealantAmount2[NOZZLE_3].SetProgressBarMin(0);
	m_ctrlProgressSealantAmount2[NOZZLE_3].SetProgressBarValue((int)(dAmountPercentage)); ///10));

	//////////////////////////////////////////////////////////////////////////
	// Syringe expire time 누적시간 초기화
	CTime t = CTime::GetCurrentTime();
	CString strTime;
	strTime.Format("%04d%02d%02d%02d%02d%02d", t.GetYear(), t.GetMonth(), t.GetDay(), t.GetHour(), t.GetMinute(), t.GetSecond());

	g_pDevice_UserData->strLastSyringeChangeTime[NOZZLE_3] = strTime;	// yyyymmddhhmmss // 실린지 교체 시간 저장 (교체 후 누적시간 측정을 위함)


	// 작업자 인식성을 위해 색상 변화
	m_ctrlProgressSealantAmount2[NOZZLE_3].SetBackColor(STEELBLUE);
	((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_SYRINGE_TIME_H3))->SetBackColor(WHITE);

	//////////////////////////////////////////////////////////////////////////

	pDoc->SaveLastData(TRUE);
}

void COctaPadDispenserView::ClickProgressSealAmount2D()
{
	//Sealant amount 초기화//
	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

	CDlg_MessageBox_Normal Dlg_MSG_Normal;
	Dlg_MSG_Normal.Set_MB_Param(_T("Do you want to Rest the Head 4 Sealant Amount ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MSG_Normal.DoModal();

	if(Dlg_MSG_Normal.m_bClicked_OK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	CString str = _T("0.0");
	double dAmount = 0.0;
	double dAmountPercentage = 0.0;

	str.Format("%.2f",  g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount);
	m_ctrlElblView_SealantAmount[NOZZLE_4].SetCaption(str);    	

	dAmount = g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount;
	dAmountPercentage = 100 * (dAmount / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount); 

	if(dAmountPercentage > 100.0) dAmountPercentage = 100.0;

	m_ctrlProgressSealantAmount2[NOZZLE_4].SetProgressBarMax(100);
	m_ctrlProgressSealantAmount2[NOZZLE_4].SetProgressBarMin(0);
	m_ctrlProgressSealantAmount2[NOZZLE_4].SetProgressBarValue((int)(dAmountPercentage));

	//////////////////////////////////////////////////////////////////////////
	// Syringe expire time 누적시간 초기화
	CTime t = CTime::GetCurrentTime();
	CString strTime;
	strTime.Format("%04d%02d%02d%02d%02d%02d", t.GetYear(), t.GetMonth(), t.GetDay(), t.GetHour(), t.GetMinute(), t.GetSecond());

	g_pDevice_UserData->strLastSyringeChangeTime[NOZZLE_4] = strTime;	// yyyymmddhhmmss // 실린지 교체 시간 저장 (교체 후 누적시간 측정을 위함)


	// 작업자 인식성을 위해 색상 변화
	m_ctrlProgressSealantAmount2[NOZZLE_4].SetBackColor(STEELBLUE);
	((CBtnEnh*)GetDlgItem(IDC_ELBL_VIEW_SYRINGE_TIME_H4))->SetBackColor(WHITE);

	//////////////////////////////////////////////////////////////////////////

	pDoc->SaveLastData(TRUE);
}

// 더블클릭 안됨....
// void COctaPadDispenserView::DblClickProgressSealAmount2A()
// {
// 	//Sealant amount 초기화//
// 	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();
// 
// 	CDlg_MessageBox_Normal Dlg_MSG_Normal;
// 	Dlg_MSG_Normal.Set_MB_Param(_T("Do you want to Rest the All Sealant Amount ?"), TRUE, TRUE, 0.0, 0.0);
// 	Dlg_MSG_Normal.DoModal();
// 
// 	if(Dlg_MSG_Normal.m_bClicked_OK == FALSE) 
// 	{
// 		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
// 		return;
// 	}
// 
// 	CString str = _T("0.0");
// 
// 	double dAmount = 0.0;
// 	double dAmountPercentage = 0.0;
// 
// 	for(int i = 0; i < NOZZLE_MAX; i++)
// 	{	
// 		str.Format("%.2f",  g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount);
// 		m_ctrlElblView_SealantAmount[i].SetCaption(str);    	
// 	}
// 
// 	for(int i = 0; i < NOZZLE_MAX; i++)
// 	{
// 		dAmount = g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount;
// 		dAmountPercentage = 100 * (dAmount / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount); 
// 
// 		if(dAmountPercentage > 100.0) dAmountPercentage = 100.0;
// 
// 		m_ctrlProgressSealantAmount2[i].SetProgressBarMax(100);
// 		m_ctrlProgressSealantAmount2[i].SetProgressBarMin(0);
// 		m_ctrlProgressSealantAmount2[i].SetProgressBarValue((int)(dAmountPercentage));
// 	}
// 
// 	pDoc->SaveLastData(TRUE);
// }

void COctaPadDispenserView::DblClickEbtnViewSealantAmountReset()
{
	//Sealant amount 초기화//
	COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

	CDlg_MessageBox_Normal Dlg_MSG_Normal;
	Dlg_MSG_Normal.Set_MB_Param(_T("Do you want to Reset the All Sealant Amount ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MSG_Normal.DoModal();

	if(Dlg_MSG_Normal.m_bClicked_OK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	CString str = _T("0.0");

	double dAmount = 0.0;
	double dAmountPercentage = 0.0;

	for(int i = 0; i < NOZZLE_MAX; i++)
	{	
		str.Format("%.2f",  g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount);
		m_ctrlElblView_SealantAmount[i].SetCaption(str);    	
	}

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		dAmount = g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount;
		dAmountPercentage = 100 * (dAmount / g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount); 

		if(dAmountPercentage > 100.0) dAmountPercentage = 100.0;

		m_ctrlProgressSealantAmount2[i].SetProgressBarMax(100);
		m_ctrlProgressSealantAmount2[i].SetProgressBarMin(0);
		m_ctrlProgressSealantAmount2[i].SetProgressBarValue((int)(dAmountPercentage));
	}

	pDoc->SaveLastData(TRUE);
}

void COctaPadDispenserView::ClickEbtnNdlChange()
{
	CString strTemp = _T("");
	strTemp.Format("Do you want to start Moving to Maint position ?");

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
	{	
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Moving to Maint position is Canceled by User"));
		return;	
	}

	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("MANUAL : Moving to Maint position is Started by User"));

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));	

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return;
	}

// 	g_prcMain.m_bEQ_Running = TRUE;

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Maint Position Start"));

	if (g_pDevice_Part->Head_Z_Move_Up_Pos(0, TRUE))
	{
		if (g_pDevice_Part->Head_XYZ_Move_Ready_Pos(0, TRUE, FALSE) == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Head XYZ Moving to Maint Position End"));

			//Jig Unclamp 추가
			g_pDevice_Part->JigClamp_On(0, FALSE, FALSE);
			g_pDevice_Part->JigClamp_On(1, FALSE, FALSE);
			g_pDevice_Part->JigClamp_On(2, FALSE, FALSE);
			g_pDevice_Part->JigClamp_On(3, FALSE, FALSE);
		}
		else
		{
// 			g_prcMain.m_bEQ_Running = FALSE;

			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head XY Moving to Maint Position is Error"));
		}
	}
	else
	{	
// 		g_prcMain.m_bEQ_Running = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Head Z Moving Up Error"));
	}

// 	g_prcMain.m_bEQ_Running = FALSE;
}

void COctaPadDispenserView::DblClickWorkTotalInfoFlexgrid()
{
	// 더블클릭 시, 화면 전환
	if(g_prcMain.bGridView == TRUE)
	{
		g_prcMain.bGridView = FALSE;

		Init_WorkNozzleInfoDataGridView();
	}
	else
	{
		g_prcMain.bGridView = TRUE;

		Init_WorkTotalInfoDataGridView();
	}
}

void COctaPadDispenserView::MouseDownWorkTotalInfoFlexgrid(short Button, short Shift, long x, long y)
{
	// Mouse down 시, 시간 저장
	m_StartTime_MouseDown_WorkInfo = CTime::GetCurrentTime();
}

void COctaPadDispenserView::MouseUpWorkTotalInfoFlexgrid(short Button, short Shift, long x, long y)
{
	int WaitTimeSec = 1;
	CTime CurrentTime;
	CurrentTime = CTime::GetCurrentTime();

	// Mouse down 상태로, WaitTimeSec 이상 유지 시, 
	if((CurrentTime - m_StartTime_MouseDown_WorkInfo) >= WaitTimeSec)
	{
		COctaPadDispenserDoc *pDoc =	(COctaPadDispenserDoc*) GetDocument();

		// Total count 초기화
		if(g_prcMain.bGridView == TRUE)
		{
			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to Rest All work count ?"), TRUE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();

			if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
				return;
			}

			// 리셋 전, 기존 수율정보 로그에 저장
			SaveWorkInfoDataLog();

			for(int i = 0; i < NOZZLE_MAX; i++)
			{
				g_pDevice_UserData->m_WorkDataInfo[i].m_nWorkCount = 0;
				g_pDevice_UserData->m_WorkDataInfo[i].m_nOkCount = 0;
				g_pDevice_UserData->m_WorkDataInfo[i].m_nNgCount = 0;
				g_pDevice_UserData->m_WorkDataInfo[i].m_dNgRate = 0.0;
				g_pDevice_UserData->m_WorkDataInfo[i].m_dPreTactTime = 0.0;
				g_pDevice_UserData->m_WorkDataInfo[i].m_dAverageTactTime = 0.0;
				g_pDevice_UserData->m_WorkDataInfo[i].m_dCurrentTactTime = 0.0;
			}

			// 갱신된 수율정보 파일에 저장
			SaveWorkInfoDataFile();

			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Manual Reset all head Work count is done."));

			// 리셋 후, 변경된 수율정보 로그에 저장
			SaveWorkInfoDataLog();
		}
		// Needle별 count 초기화
		else
		{
			long lRow = m_WorkTotalInfoData.get_RowSel();
			// 	CString strTemp = _T("");
			// 	strTemp.Format("%d", lRow);
			// 	AfxMessageBox(strTemp);

			// Laser, Needle 에러만 초기화
			if(lRow == 3)
			{
				long lCol = m_WorkTotalInfoData.get_ColSel();
				
				// 4head Laser, Needle 에러 초기화
				if(lCol == 0)
				{
					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(_T("Reset All Laser NG count ?"), TRUE, TRUE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();

					if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
					{	
						return;	
					}

					// 리셋 전, 기존 수율정보 로그에 저장
					SaveWorkInfoDataLog();

					for(int i = 0; i < NOZZLE_MAX; i++)
					{
						g_pDevice_UserData->m_WorkDataInfo[i].m_nNgCount = 0;
					}
					SaveWorkInfoDataFile();
					g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("All Laser NG count are Reseted by User"));

					// 리셋 후, 변경된 수율정보 로그에 저장
					SaveWorkInfoDataLog();
				}
				else if(lCol== 1)
				{
					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(_T("Reset Head 1 Laser NG count ?"), TRUE, TRUE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();

					if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
					{	return;	}

					// 리셋 전, 기존 수율정보 로그에 저장
					SaveWorkInfoDataLog();

					g_pDevice_UserData->m_WorkDataInfo[NOZZLE_1].m_nNgCount = 0;
					SaveWorkInfoDataFile();
					g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Head 1 Laser NG count is Reseted by User"));

					// 리셋 후, 변경된 수율정보 로그에 저장
					SaveWorkInfoDataLog();
				}
				else if(lCol== 2)
				{
					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(_T("Reset Head 2 Laser NG count ?"), TRUE, TRUE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();

					if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
					{	return;	}

					// 리셋 전, 기존 수율정보 로그에 저장
					SaveWorkInfoDataLog();

					g_pDevice_UserData->m_WorkDataInfo[NOZZLE_2].m_nNgCount = 0;
					SaveWorkInfoDataFile();
					g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Head 2 Laser NG count is Reseted by User"));

					// 리셋 후, 변경된 수율정보 로그에 저장
					SaveWorkInfoDataLog();
				}
				else if(lCol== 3)
				{
					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(_T("Reset Head 3 Laser NG count ?"), TRUE, TRUE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();

					if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
					{	return;	}

					// 리셋 전, 기존 수율정보 로그에 저장
					SaveWorkInfoDataLog();

					g_pDevice_UserData->m_WorkDataInfo[NOZZLE_3].m_nNgCount = 0;
					SaveWorkInfoDataFile();
					g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Head 3 Laser NG count is Reseted by User"));

					// 리셋 후, 변경된 수율정보 로그에 저장
					SaveWorkInfoDataLog();
				}
				else if(lCol== 4)
				{
					CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
					Dlg_MessageBox_Normal.Set_MB_Param(_T("Reset Head 4 Laser NG count ?"), TRUE, TRUE, 0.0, 0.0);
					Dlg_MessageBox_Normal.DoModal();

					if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
					{	return;	}

					// 리셋 전, 기존 수율정보 로그에 저장
					SaveWorkInfoDataLog();

					g_pDevice_UserData->m_WorkDataInfo[NOZZLE_4].m_nNgCount = 0;
					SaveWorkInfoDataFile();
					g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Head 4 Laser NG count is Reseted by User"));

					// 리셋 후, 변경된 수율정보 로그에 저장
					SaveWorkInfoDataLog();
				}
			}
		}
	}
	return;
}

void COctaPadDispenserView::MouseDownEbtnViewStartA(short Button, short Shift, long x, long y)
{
// 	g_prcMain.m_bStartBtnClicked = TRUE;
// 	g_prcMain.m_bStopBtnClicked = FALSE;
}

void COctaPadDispenserView::MouseUpEbtnViewStartA(short Button, short Shift, long x, long y)
{
	g_prcMain.m_bStartBtnClicked = TRUE;
	g_prcMain.m_bStopBtnClicked = FALSE;
}

void COctaPadDispenserView::ClickEbtnViewStopA()
{
	g_prcMain.m_bStopBtnClicked = TRUE;
}


void COctaPadDispenserView::ClickEbtnViewHiddenSelect()
{
	CDlg_HiddenSelect Dlg_HiddenSelect;
	Dlg_HiddenSelect.DoModal();

	if(Dlg_HiddenSelect.m_iHiddenSelectNo == 1)
	{
		//Hidden
		m_WorkTotalInfoData.ShowWindow(SW_HIDE);
	}
	else
	{
		//Detail Info
		m_WorkTotalInfoData.ShowWindow(SW_SHOW);
	}
}

void COctaPadDispenserView::ClickEbtnViewDispDoneBit()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	int iHeadNo = 0;	int nPatternNo = 0;

	switch(nIDEvent)
	{
	case IDC_ELBL_VIEW_JIG_LASER_A1:	{	iHeadNo = NOZZLE_1;		nPatternNo = 0;		}	break;
	case IDC_ELBL_VIEW_JIG_LASER_A2:	{	iHeadNo = NOZZLE_1;		nPatternNo = 1;		}	break;
	case IDC_ELBL_VIEW_JIG_LASER_A3:	{	iHeadNo = NOZZLE_1;		nPatternNo = 2;		}	break;
	case IDC_ELBL_VIEW_JIG_LASER_A4:	{	iHeadNo = NOZZLE_1;		nPatternNo = 3;		}	break;

	case IDC_ELBL_VIEW_JIG_LASER_B1:	{	iHeadNo = NOZZLE_2;		nPatternNo = 0;		}	break;
	case IDC_ELBL_VIEW_JIG_LASER_B2:	{	iHeadNo = NOZZLE_2;		nPatternNo = 1;		}	break;
	case IDC_ELBL_VIEW_JIG_LASER_B3:	{	iHeadNo = NOZZLE_2;		nPatternNo = 2;		}	break;
	case IDC_ELBL_VIEW_JIG_LASER_B4:	{	iHeadNo = NOZZLE_2;		nPatternNo = 3;		}	break;

	case IDC_ELBL_VIEW_JIG_LASER_C1:	{	iHeadNo = NOZZLE_3;		nPatternNo = 0;		}	break;
	case IDC_ELBL_VIEW_JIG_LASER_C2:	{	iHeadNo = NOZZLE_3;		nPatternNo = 1;		}	break;
	case IDC_ELBL_VIEW_JIG_LASER_C3:	{	iHeadNo = NOZZLE_3;		nPatternNo = 2;		}	break;
	case IDC_ELBL_VIEW_JIG_LASER_C4:	{	iHeadNo = NOZZLE_3;		nPatternNo = 3;		}	break;

	case IDC_ELBL_VIEW_JIG_LASER_D1:	{	iHeadNo = NOZZLE_4;		nPatternNo = 0;		}	break;
	case IDC_ELBL_VIEW_JIG_LASER_D2:	{	iHeadNo = NOZZLE_4;		nPatternNo = 1;		}	break;
	case IDC_ELBL_VIEW_JIG_LASER_D3:	{	iHeadNo = NOZZLE_4;		nPatternNo = 2;		}	break;
	case IDC_ELBL_VIEW_JIG_LASER_D4:	{	iHeadNo = NOZZLE_4;		nPatternNo = 3;		}	break;
	default:	
		{	return;		}
	}

	CString strTemp;
	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[iHeadNo] == TRUE)
	{
		if(g_prcMain.m_bUse_or_Not[iHeadNo] == TRUE)
		{
			if(g_prcMain.nJigStatus[iHeadNo] == JIG_READY_CLAMP)
			{
				CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
				strTemp.Format(_T("Change Head_%d / Display_%d Dispensing done bit ?"), iHeadNo+1, nPatternNo+1);
				Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, TRUE, 0.0, 0.0);
				Dlg_MessageBox_Normal.DoModal();

				if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
				{		return;			}

				if(g_prcMain.bDispDone[iHeadNo][nPatternNo] != TRUE)
				{					
					m_nDispPattenNo[iHeadNo] = nPatternNo;
					m_nDispStatus[iHeadNo][nPatternNo] = RETURN_END;

					g_prcMain.bDispDone[iHeadNo][nPatternNo] = TRUE;


					strTemp.Format("Head%d DIsplay%d Dispensing Done Bit ON.", iHeadNo+1, nPatternNo+1);
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
				}
				else
				{
					m_nDispPattenNo[iHeadNo] = nPatternNo;
					m_nDispStatus[iHeadNo][nPatternNo] = RETURN_END+1;

					g_prcMain.bDispDone[iHeadNo][nPatternNo] = FALSE;

					strTemp.Format("Head%d DIsplay%d Dispensing Done Bit Off.", iHeadNo+1, nPatternNo+1);
					g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strTemp);
				}
			}
		}
	}

}

void COctaPadDispenserView::DisplayBarcodeResult( int iHeadNo, CString strData )
{
	if(strData == _T(""))
	{
		strData = _T("---");
		m_ctrlElblBarcodeResult[iHeadNo].SetBackColor(WHITE);
	}
	else if(strData == _T("Disable"))
	{	m_ctrlElblBarcodeResult[iHeadNo].SetBackColor(DARKGRAY);	}
	else if(strData == _T("N/A"))
	{	m_ctrlElblBarcodeResult[iHeadNo].SetBackColor(LIGHTRED);	}
	else
	{	m_ctrlElblBarcodeResult[iHeadNo].SetBackColor(LIGHTGREEN_1);	}

	m_ctrlElblBarcodeResult[iHeadNo].SetWindowText(strData);
}

void COctaPadDispenserView::ClickEbtnViewBarcodeTest()
{
// 	ThreadData[Thread_DISP].nJobStep = DISP_PROCESS_START;
// 	return;

	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bEnableBarcodeSaveCSV == TRUE)
	{
		int nResult[4] = {RETURN_END,RETURN_END,RETURN_END,RETURN_END};
		CTime tCurTime = CTime::GetCurrentTime();

		g_prcDisp.CommFunc_BarcodeResultData(tCurTime, nResult);
	}
	return;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	BOOL bEnableHead[NOZZLE_MAX] = {FALSE, FALSE, FALSE, FALSE};

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
		{
			if(g_prcMain.m_bUse_or_Not[i] == TRUE)
			{
				bEnableHead[i] = TRUE;
			}
			else
			{
				bEnableHead[i] = FALSE;
			}
		}
	}
	//////////////////////////////////////////////////////////////////////////
	int nRetryMax = 5;
	UINT nID[4] = {IDC_ELBL_VIEW_BARCODE_H1, IDC_ELBL_VIEW_BARCODE_H2, IDC_ELBL_VIEW_BARCODE_H3, IDC_ELBL_VIEW_BARCODE_H4};
	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		if(bEnableHead[iHeadNo] == TRUE)
		{
			CString strData = _T("N/A");
			CString strTemp = _T("");


			g_pDevice_CommBarcode[iHeadNo].SetStartData();

			//--------------------------------------------
			CTime StartTime = CTime::GetCurrentTime();
			int iRetryCnt = 0;
			while(1)
			{
				CTimeSpan CurSecond = CTime::GetCurrentTime() - StartTime;
				if(CurSecond.GetTotalSeconds() > 2)			//Delay 10sec
				{		break;		}	//Fail

// 				if(iRetryCnt > nRetryMax)
// 				{		break;		}	//Fail
				

				strTemp = g_pDevice_CommBarcode[iHeadNo].GetBarcodeData();

				if(strTemp != _T("N/A"))	//OK
				{
					strData = strTemp;
					break;
				}

				iRetryCnt++;
				pFrame->XSleep(300);
			}
			
			if(strData == _T("N/A"))
			{	((CBtnEnh *)GetDlgItem(nID[iHeadNo]))->SetBackColor(LIGHTRED);	}
			else
			{	((CBtnEnh *)GetDlgItem(nID[iHeadNo]))->SetBackColor(LIGHTGREEN_1);	}

			((CBtnEnh *)GetDlgItem(nID[iHeadNo]))->SetWindowText(strData);
		}
		else
		{
			((CBtnEnh *)GetDlgItem(nID[iHeadNo]))->SetWindowText(_T("Disable"));
			((CBtnEnh *)GetDlgItem(nID[iHeadNo]))->SetBackColor(DARKGRAY);
		}
	}
	//////////////////////////////////////////////////////////////////////////

}

void COctaPadDispenserView::Update_TextOf_UseHead_and_Presure()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	//COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

	CString strAirPressureDisplay = _T("");

	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		if(	g_prcMain.m_bUse_or_Not[iHeadNo] == TRUE)
		{
			m_ctrlElblView_Use_or_Not[iHeadNo].SetWindowText("USE");

			int iInJigDetect = IN_JIG_DETECT_1 + iHeadNo;

			// Jig 감지센서 중, 센서 1로 Head1,2 대응, 센서 3으로 Head3,4 대응할 경우.
			if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13 == TRUE) 
			{
				if(iInJigDetect == IN_JIG_DETECT_2)
				{	iInJigDetect = IN_JIG_DETECT_1;			}
				else if(iInJigDetect == IN_JIG_DETECT_4)
				{	iInJigDetect = IN_JIG_DETECT_3;			}
			}

			if(g_pDevice_Dio->Dio_InBitRead(iInJigDetect) == FALSE) //Unclamp
			{
				g_prcMain.nJigStatus[iHeadNo] = JIG_READY_UNCLAMP;
			}
			else //Clamp
			{
				g_prcMain.nJigStatus[iHeadNo] = JIG_READY_CLAMP;
			}
		}
		else
		{
			m_ctrlElblView_Use_or_Not[iHeadNo].SetWindowText("NOT USE");
			g_prcMain.nJigStatus[iHeadNo] = JIG_DISABLE;
		}

// 		strAirPressureDisplay.Format("%d kPa", pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[iHeadNo]);
// 		m_ctrlElblView_Air_Pressure[iHeadNo].SetWindowText(strAirPressureDisplay);

	}
}
void COctaPadDispenserView::SendData(short port_num, CString str)
{
	switch(port_num)
	{
		case BALANCE1_PORT : 
			if(m_CommCtrl1.GetCommPort())
			{
				CString strBal;

				if(BALANCE_MAKER)
				{
					//strBal.Format("S%c%c", 0x0d, 0x0a); //메틀러
					strBal.Format("%c%c", 0x0d, 0x0a); //메틀러
					strBal = str + strBal;
				}
				else
				{
					CString strBal_Prefix;
					//strBal.Format("%cP%c%c", 0x1b, 0x0d, 0x0a); //사토리우스
					strBal_Prefix.Format("%c", 0x1b);	//ESC
					strBal.Format("%c%c", 0x0d, 0x0a);	//CR LF
					strBal = strBal_Prefix + str + strBal;

				}

//				str = str + CString(CR) + CString(LF) ; //메틀러
//				str = CString(0x1B) + str + CString(CR) + CString(LF) ;//사토리우스

				m_CommCtrl1.SendStr(strBal);
			}
			break;

		case BALANCE2_PORT : 
			if(m_CommCtrl2.GetCommPort())
			{
				CString strBal;

				if(BALANCE_MAKER)
				{
					//strBal.Format("S%c%c", 0x0d, 0x0a); //메틀러
					strBal.Format("%c%c", 0x0d, 0x0a); //메틀러
					strBal = str + strBal;
				}
				else
				{
					CString strBal_Prefix;
					//strBal.Format("%cP%c%c", 0x1b, 0x0d, 0x0a); //사토리우스
					strBal_Prefix.Format("%c", 0x1b);	//ESC
					strBal.Format("%c%c", 0x0d, 0x0a);	//CR LF
					strBal = strBal_Prefix + str + strBal;

				}

//				str = str + CString(CR) + CString(LF) ; //메틀러
//				str = CString(0x1B) + str + CString(CR) + CString(LF) ;//사토리우스

				m_CommCtrl2.SendStr(strBal);			}
			break;

		case SCREW2_PORT : 
			if(m_CommCtrl3.GetCommPort())
			{
				CString strScrew;
				strScrew.Format("ENQ");

//				strScrew.Format("%c05LH0456E%c", 0x02, 0x03);
		
				m_CommCtrl3.SendStr(strScrew);
			}
			break;
	}
}
LONG COctaPadDispenserView::OnGetData( WPARAM wParam, LPARAM lParam )
{
	CString str;
	switch(lParam)
	{
	case BALANCE1_PORT : 
	case BALANCE2_PORT :

			if(BALANCE_MAKER)
			{
				//메틀러
				if(strncmp((m_strRxDataBuf1), "S S", 3)==0)
				{
					CString str;
					str = m_strRxDataBuf1.Mid(3,11) ;
					if(g_prcMain.nBalanceStableCnt == 0)
					{
	//					g_prcMain.m_dFirstData = atof(str)*1000;
						g_prcMain.m_dFirstData = atof(str);
						g_prcMain.m_bBalanceStableFirstflag = TRUE;
					}
					else if(g_prcMain.nBalanceStableCnt == 1)
					{
	//					g_prcMain.m_dSecondData = atof(str)*1000;	
						g_prcMain.m_dSecondData = atof(str);	

						if(g_prcMain.m_dFirstData == g_prcMain.m_dSecondData) g_prcMain.nBalanceStableCnt = 2;
						else g_prcMain.nBalanceStableCnt = 99;
						g_prcMain.m_bBalanceStableSecondflag = TRUE;
					}

					if(lParam == BALANCE1_PORT)
					{
						g_prcMain.m_dCurrentData[BALANCE1] = atof(str);	
					}			
					else
					{
						g_prcMain.m_dCurrentData[BALANCE2] = atof(str);	
					}			
				}
			}
			else
			{
				//사토리우스
				if(strncmp((m_strRxDataBuf1), "N", 1)==0)
				{
					CString str;
					str = m_strRxDataBuf1.Mid(7,10) ;
					if(g_prcMain.nBalanceStableCnt == 0)
					{
						g_prcMain.m_dFirstData = atof(str)*1000;		
						g_prcMain.m_bBalanceStableFirstflag = TRUE;
					}
					else if(g_prcMain.nBalanceStableCnt == 1)
					{
						g_prcMain.m_dSecondData = atof(str)*1000;	

						if(g_prcMain.m_dFirstData == g_prcMain.m_dSecondData) g_prcMain.nBalanceStableCnt = 2;
						else g_prcMain.nBalanceStableCnt = 99;
						g_prcMain.m_bBalanceStableSecondflag = TRUE;
					}

					if(lParam == BALANCE1_PORT)
					{
						g_prcMain.m_dCurrentData[BALANCE1] = atof(str);	
					}			
					else
					{
						g_prcMain.m_dCurrentData[BALANCE2] = atof(str);	
					}			
				}
			}

			UpdateData(false);
			m_strRxDataBuf1.Empty();
			break;

		default :
			break;
	}
	return 0L;
}
LONG COctaPadDispenserView::OnMeasuredDataSave( WPARAM wParam, LPARAM lParam ) 
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	

// 	int i=0;
// 	CString str,strTime, strAdjust;
// 	strTime += CTime::GetCurrentTime().Format("%y%m%d%H%M%S");
// 
// 	for(i = (MAX_MEASURED_DATA-1) ; i > 0 ; i--)
// 	{
// 		g_pDevice_UserData->m_BalMeasured[wParam].m_dMeasuredData[i] = g_pDevice_UserData->m_BalMeasured[wParam].m_dMeasuredData[i-1];
// 		g_pDevice_UserData->m_BalMeasured[wParam].m_dMeasuredDataDate[i] = g_pDevice_UserData->m_BalMeasured[wParam].m_dMeasuredDataDate[i-1];
// 	}

//	g_pDevice_UserData->m_BalMeasured[wParam].m_dMeasuredData[0] = (float)((g_prcMain.m_dSecondData-g_prcMain.m_dRecentData)/g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nDispensingTime);
// 	if(g_prcMain.bAdjust) strAdjust = "A";
// 	else strAdjust = "M";
// 
// 	g_pDevice_UserData->m_BalMeasured[wParam].m_dMeasuredData[0] = g_pDevice_UserData->m_BalMeasured[wParam].m_dMeasuredData[0]*1000;
// 	
// 	g_pDevice_UserData->m_BalMeasured[wParam].m_dMeasuredDataDate[0].Format("%s%s",strTime,strAdjust);
// 
// 
// 	str.Format("%.3f",g_pDevice_UserData->m_BalMeasured[wParam].m_dMeasuredData[0]);
//	SaveMeasureData(wParam, strTime);

//    MeasureResultData(wParam);

//	pDoc->SaveMeasuredData();

	g_prcMain.m_bMesuredDataSaveCompleted = TRUE;
	g_prcMain.m_bMesuredDataDisplayEnable = TRUE; 
	return 1L;
}
