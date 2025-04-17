// Dlg_DataSystemManager.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_DataSystemManager.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Dlg_MessageBox_Normal.h"

// CDlg_DataSystemManager 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_DataSystemManager, CDialog)

CDlg_DataSystemManager::CDlg_DataSystemManager(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_DataSystemManager::IDD, pParent)
{

}

CDlg_DataSystemManager::~CDlg_DataSystemManager()
{
}

void CDlg_DataSystemManager::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_DataSystemManager, CDialog)
END_MESSAGE_MAP()


// CDlg_DataSystemManager 메시지 처리기입니다.

BOOL CDlg_DataSystemManager::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_DataSystemManager::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rectClient;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());

	((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);

	if (pView != NULL)
	{	
		SetWindowPos(NULL, rectClient.left+3, rectClient.top+50, 1018, 718, NULL);
	}

	Dlg_DataSystemManager_DispData = NULL;
	Dlg_DataSystemManager_DispData = (CDlg_DataSystemManager_DispData *)new CDlg_DataSystemManager_DispData;
	Dlg_DataSystemManager_DispData->Create(IDD_DATA_SYSTEM_MANAGER_DISP_DATA, this);
	Dlg_DataSystemManager_DispData->MoveWindow(rectClient.left+3, rectClient.top+50, 1018, 610);
	Dlg_DataSystemManager_DispData->ShowWindow(SW_SHOW);

	Dlg_DataSystemManager_SysData = NULL;
	Dlg_DataSystemManager_SysData = (CDlg_DataSystemManager_SysData *)new CDlg_DataSystemManager_SysData;
	Dlg_DataSystemManager_SysData->Create(IDD_DATA_SYSTEM_MANAGER_SYS_DATA, this);
	Dlg_DataSystemManager_SysData->MoveWindow(rectClient.left+3, rectClient.top+50, 1018, 610);
	Dlg_DataSystemManager_SysData->ShowWindow(SW_HIDE);

	Dlg_DataSystemManager_Option = NULL;
	Dlg_DataSystemManager_Option = (CDlg_DataSystemManager_Option *)new CDlg_DataSystemManager_Option;
	Dlg_DataSystemManager_Option->Create(IDD_DATA_SYSTEM_MANAGER_OPTION, this);
	Dlg_DataSystemManager_Option->MoveWindow(rectClient.left+3, rectClient.top+50, 1018, 610);
	Dlg_DataSystemManager_Option->ShowWindow(SW_HIDE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_DataSystemManager::DestroyWindow()
{
	if(Dlg_DataSystemManager_DispData != NULL)		
	{	
		Dlg_DataSystemManager_DispData->DestroyWindow();		
		Sleep(10);	
		delete Dlg_DataSystemManager_DispData;		
		Dlg_DataSystemManager_DispData	= NULL;	
	}

	if(Dlg_DataSystemManager_SysData != NULL)		
	{	
		Dlg_DataSystemManager_SysData->DestroyWindow();		
		Sleep(10);	
		delete Dlg_DataSystemManager_SysData;		
		Dlg_DataSystemManager_SysData	= NULL;	
	}

	if(Dlg_DataSystemManager_Option != NULL)		
	{	
		Dlg_DataSystemManager_Option->DestroyWindow();		
		Sleep(10);	
		delete Dlg_DataSystemManager_Option;		
		Dlg_DataSystemManager_Option	= NULL;	
	}

	return CDialog::DestroyWindow();
}


BEGIN_EVENTSINK_MAP(CDlg_DataSystemManager, CDialog)
	ON_EVENT(CDlg_DataSystemManager, IDC_EBTN_DATA_CLOSE, DISPID_CLICK, CDlg_DataSystemManager::ClickEbtnDataClose, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager, IDC_EBTN_DATA_SYSTEM_MNG_SYS_DATA, DISPID_CLICK, CDlg_DataSystemManager::ClickEbtnDataSystemMngSysData, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager, IDC_EBTN_DATA_SYSTEM_MNG_DISP_DATA, DISPID_CLICK, CDlg_DataSystemManager::ClickEbtnDataSystemMngDispData, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager, IDC_EBTN_DATA_SYSTEM_MNG_OPTION, DISPID_CLICK, CDlg_DataSystemManager::ClickEbtnDataSystemMngOption, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager, IDC_EBTN_DATA_SAVE, DISPID_CLICK, CDlg_DataSystemManager::ClickEbtnDataSave, VTS_NONE)
END_EVENTSINK_MAP()

void CDlg_DataSystemManager::ClickEbtnDataClose()
{
// #if _PC_TYPE
// 	for(int iHead = 0; iHead < NOZZLE_MAX; iHead++)
// 	{
// 		//TopCon Setting
// 		if(g_TopCon3.TopZeroSet(iHead) == false)    //zeroset
// 		{
// 			AfxMessageBox("Air Controller Zero Set Fail. Please Restart.");
// 		}
// 		Sleep(50);
// 	}
// #endif

	OnCancel();
}

void CDlg_DataSystemManager::ClickEbtnDataSystemMngDispData()
{
	Dlg_DataSystemManager_DispData->ShowWindow(SW_SHOW);
	Dlg_DataSystemManager_SysData->ShowWindow(SW_HIDE);
	Dlg_DataSystemManager_Option->ShowWindow(SW_HIDE);

	((CBtnEnh*)GetDlgItem(IDC_EBTN_DATA_SYSTEM_MNG_DISP_DATA))->SetBackColorInterior(CORNFLOWERBLUE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_DATA_SYSTEM_MNG_SYS_DATA))->SetBackColorInterior(LIGHTBLUE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_DATA_SYSTEM_MNG_OPTION))->SetBackColorInterior(LIGHTBLUE);
}

void CDlg_DataSystemManager::ClickEbtnDataSystemMngSysData()
{
	Dlg_DataSystemManager_DispData->ShowWindow(SW_HIDE);
	Dlg_DataSystemManager_SysData->ShowWindow(SW_SHOW);
	Dlg_DataSystemManager_Option->ShowWindow(SW_HIDE);

	((CBtnEnh*)GetDlgItem(IDC_EBTN_DATA_SYSTEM_MNG_DISP_DATA))->SetBackColorInterior(LIGHTBLUE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_DATA_SYSTEM_MNG_SYS_DATA))->SetBackColorInterior(CORNFLOWERBLUE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_DATA_SYSTEM_MNG_OPTION))->SetBackColorInterior(LIGHTBLUE);
}


void CDlg_DataSystemManager::ClickEbtnDataSystemMngOption()
{
	Dlg_DataSystemManager_DispData->ShowWindow(SW_HIDE);
	Dlg_DataSystemManager_SysData->ShowWindow(SW_HIDE);
	Dlg_DataSystemManager_Option->ShowWindow(SW_SHOW);

	((CBtnEnh*)GetDlgItem(IDC_EBTN_DATA_SYSTEM_MNG_DISP_DATA))->SetBackColorInterior(LIGHTBLUE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_DATA_SYSTEM_MNG_SYS_DATA))->SetBackColorInterior(LIGHTBLUE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_DATA_SYSTEM_MNG_OPTION))->SetBackColorInterior(CORNFLOWERBLUE);
}

void CDlg_DataSystemManager::ClickEbtnDataSave()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

//  Dispensing Data ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// 	if(((CBtnEnh*)GetDlgItem(IDC_EBTN_DATA_SYSTEM_MNG_DISP_DATA))->GetBackColorInterior() == CORNFLOWERBLUE)
 	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Dispensing recipe data saving is Started by User"));

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Recipe and Teaching data to this Value?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}


		//pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;

		CString str = _T("");
		CString strTemp = _T("");

		g_critical_Changing_data.Lock();

		// Recipe Data 업데이트 시작 ////////////////////////////////////////////////////////////////////
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_HEAD_USE_1)->GetWindowText(str);
		if( str == _T("Use") )
		{	
			pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_1] = TRUE;
			g_prcMain.m_bUse_or_Not[NOZZLE_1] = TRUE;
			//pView->m_ctrlElblView_Use_or_Not[NOZZLE_1].SetWindowText("USE");

			//Status Reset
			//TrayReset(NOZZLE_1);
		}
		else
		{
			pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_1] = FALSE;
			g_prcMain.m_bUse_or_Not[NOZZLE_1] = FALSE;
			//pView->m_ctrlElblView_Use_or_Not[NOZZLE_1].SetWindowText("NOT USE");
		}

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_HEAD_USE_2)->GetWindowText(str);
		if( str == _T("Use") )
		{	
			pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_2] = TRUE;
			g_prcMain.m_bUse_or_Not[NOZZLE_2] = TRUE;
			//pView->m_ctrlElblView_Use_or_Not[NOZZLE_2].SetWindowText("USE");
		}
		else
		{	
			pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_2] = FALSE;
			g_prcMain.m_bUse_or_Not[NOZZLE_2] = FALSE;
			//pView->m_ctrlElblView_Use_or_Not[NOZZLE_2].SetWindowText("NOT USE");
		}

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_HEAD_USE_3)->GetWindowText(str);
		if( str == _T("Use") )
		{	
			pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_3] = TRUE;
			g_prcMain.m_bUse_or_Not[NOZZLE_3] = TRUE;
			//pView->m_ctrlElblView_Use_or_Not[NOZZLE_3].SetWindowText("USE");
		}
		else
		{	
			pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_3] = FALSE;
			g_prcMain.m_bUse_or_Not[NOZZLE_3] = FALSE;
			//pView->m_ctrlElblView_Use_or_Not[NOZZLE_3].SetWindowText("NOT USE");
		}

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_HEAD_USE_4)->GetWindowText(str);
		if( str == _T("Use") )
		{	
			pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_4] = TRUE;
			g_prcMain.m_bUse_or_Not[NOZZLE_4] = TRUE;
			//pView->m_ctrlElblView_Use_or_Not[NOZZLE_4].SetWindowText("USE");
		}
		else
		{	
			pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_4] = FALSE;
			g_prcMain.m_bUse_or_Not[NOZZLE_4] = FALSE;
			//pView->m_ctrlElblView_Use_or_Not[NOZZLE_4].SetWindowText("NOT USE");
		}

		// Disp Pressure //
		int nChangePressure[NOZZLE_MAX];

		nChangePressure[NOZZLE_1] = pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_1];
		nChangePressure[NOZZLE_2] = pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_2];
		nChangePressure[NOZZLE_3] = pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_3];
		nChangePressure[NOZZLE_4] = pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_4];

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_DISP_PRESS1)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_1] = atoi(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_DISP_PRESS2)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_2] = atoi(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_DISP_PRESS3)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_3] = atoi(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_DISP_PRESS4)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_4] = atoi(str);

		//220608 smkang
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_LOW_VAC1)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_1] = atof(str);


		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_LOW_VAC2)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_2] = atof(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_LOW_VAC3)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_3] = atof(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_LOW_VAC4)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_4] = atof(str);

		//220609 smkang
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_SUCK_BACK1)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_1] = atof(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_SUCK_BACK2)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_2] = atof(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_SUCK_BACK3)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_3] = atof(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_SUCK_BACK4)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_4] = atof(str);
	
		// 메인화면 UI Text 갱신
		pView->Update_TextOf_UseHead_and_Presure();

		// 한번 작업 할 때 생산되는 모듈 갯수 //한꺼번에 2개 이상의 모듈을 생산할 때 사용
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_MODULE_COUNT_FOR_ONE)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.nModuleCountForOneWork = atoi(str);

		//Total Pattern No.
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_PATTERN_NO)->GetWindowText(str);

		int nOldTotalPatternNo = pDoc->m_TesterRecipe.Recipe_Information.nTotalPatternNo;
		int nNewTotalPatternNo = atoi(str);
		pDoc->m_TesterRecipe.Recipe_Information.nTotalPatternNo = nNewTotalPatternNo;

		// 추가된 포인트에 대해 초기화
		if( nOldTotalPatternNo < nNewTotalPatternNo)
		{
			for(int nPat = nOldTotalPatternNo; nPat <= nNewTotalPatternNo; nPat++)
			{
				// Line //
				pDoc->m_TesterRecipe.Recipe_Information.dPathWeight[nPat]					= 10.0;
				pDoc->m_TesterRecipe.Recipe_Information.dRealPathSpeed[nPat]				= 1.0;
// 				pDoc->m_TesterRecipe.Recipe_Information.dGapPos_X[nPat]						= 0.0;
// 				pDoc->m_TesterRecipe.Recipe_Information.dGapPos_Y[nPat]						= 0.0;
// 				pDoc->m_TesterRecipe.Recipe_Information.dGapPos_Z[nPat]						= 0.0;

				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.nLineCount			= 1;

				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Z_First[0]		= 0.0;					
				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.dSpeed_Z[0]			= 1.0;

				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_X[0]				= 0.0;
				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Y[0]				= 0.0;
				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.dSpeed_Line[0]		= 1.0;

				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.bShot[0]				= 0.0;

				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Cir_Center_X[0]	= 0.0;
				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Cir_Center_Y[0]	= 0.0;
				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Cir_Angle[0]		= 0.0;

				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.nCirInter[0]			= 1;

				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.nGapPoint[0]			= 0;
				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.nVisionPoint[0]		= 0;
				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.nInspectDir[0]		= 0;		

				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.bZ_Ctrl[0]			= 0;
				pDoc->m_TesterRecipe.Head_Information[nPat].Line_Data.dWeight_Ratio[0]		= 0.0;					
				///////////////////////////////////////////


				//일단 Dotting 만 Line 시 추가 수정 필요 220624

				if(pDoc->m_TesterRecipe.Head_Information[nPat].Point_Data.nDottingCount == 1)
				{
					// Point //
					pDoc->m_TesterRecipe.Head_Information[nPat].Point_Data.nDottingCount = 1;

					//for (int nDottingCount = 0; nDottingCount < pDoc->m_TesterRecipe.Head_Information[nPat].Point_Data.nDottingCount; nDottingCount++)
					//{
						pDoc->m_TesterRecipe.Head_Information[nPat].Point_Data.bDispEnablePoint[0] = FALSE;

						pDoc->m_TesterRecipe.Head_Information[nPat].Point_Data.dPos_X[0] = 0.0;
						pDoc->m_TesterRecipe.Head_Information[nPat].Point_Data.dPos_Y[0] = 0.0;
						pDoc->m_TesterRecipe.Head_Information[nPat].Point_Data.dPos_Z[0] = 0.0;

						pDoc->m_TesterRecipe.Head_Information[nPat].Point_Data.dSpeed_X[0] = 10.0;
						pDoc->m_TesterRecipe.Head_Information[nPat].Point_Data.dSpeed_Y[0] = 10.0;
						pDoc->m_TesterRecipe.Head_Information[nPat].Point_Data.dSpeed_Z[0] = 1.0;

						pDoc->m_TesterRecipe.Head_Information[nPat].Point_Data.Delay_Time[0] = 0.0;					
					//}
				}
				else
				{

				}
			}
		}
		// 초기화 완료

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_PATTERN_TYPE)->GetWindowText(str);
		if(str == _T("Point"))
		{
			pDoc->m_TesterRecipe.Recipe_Information.iDispShapeMode = DispShapeMode_Point;
		}
		else
		{
			pDoc->m_TesterRecipe.Recipe_Information.iDispShapeMode = DispShapeMode_Line;
		}
		//221003 smkang
// 		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_LASER_MEASURE_DIRECTION)->GetWindowText(str);
// 		if( str == _T("Reverse") )
// 		{	pDoc->m_TesterRecipe.Recipe_Information.bLaserMeasurementDirection = TRUE;		} 
// 		else
// 		{	pDoc->m_TesterRecipe.Recipe_Information.bLaserMeasurementDirection = FALSE;		} 

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_MOLDING_SPEC_TARGET)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dMoldSpecTarget = atof(str);
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_MOLDING_SPEC_GAP)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dMoldSpecGap = atof(str);
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_MOLDING_SPEC_TIME)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dMoldSpecTime = atof(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_NZL_PITCH_DIST)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dNiddlePitchDistance = atof(str);

		//220608 smkang Dipping Offset
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_DIPPING_OFFSET_COL)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.nDipping_Offset_Col = atoi(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_DIPPING_OFFSET_INTERVAL)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.nDipping_Offset_Interval = atoi(str);

		//220623 smkang Dispensing VAC 사용 유무
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_DISPENSING_VAC_ENABLE)->GetWindowText(str);
		if( str == _T("Enable") )
		{	pDoc->m_TesterRecipe.Recipe_Information.bDispensingVac = TRUE;		} 
		else
		{	pDoc->m_TesterRecipe.Recipe_Information.bDispensingVac = FALSE;		} 

		//Manual Purge
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_MANUAL_PURGE_TIME)->GetWindowText(str);
		pDoc->m_TesterTeach.Process_Teach[HEAD_A].Dummy_Disp_Time = atof(str);

		//Auto Start Purge
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_ENABLE)->GetWindowText(str);
		if( str == _T("Enable") )
		{	pDoc->m_TesterRecipe.Recipe_Information.bAirPurgeEnable = TRUE;		} 
		else
		{	pDoc->m_TesterRecipe.Recipe_Information.bAirPurgeEnable = FALSE;		} 

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_CYCLE)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.nAirPurgeCycleCount = atoi(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_PURGE_TIME)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dAirPurgeTime = atof(str);

		//////////////////////////////////////////////////////////////////////////
		//Niddle Clean
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_ENABLE)->GetWindowText(str);
		if( str == _T("Enable") )
		{	pDoc->m_TesterRecipe.Recipe_Information.bNiddleCleanEnable = TRUE;		} 
		else
		{	pDoc->m_TesterRecipe.Recipe_Information.bNiddleCleanEnable = FALSE;		} 

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_CYCLE)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.nNiddleCleanCycleCount = atoi(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_SHIFT_DIST)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dNiddleCleanShiftDist = atof(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_AUTO_START_NZL_CLEAN_SHIFT_COUNT)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.nNiddleCleanShiftCount = atoi(str);


		//////////////////////////////////////////////////////////////////////////
		//IDLE Purge
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_IDLE_PURGE)->GetWindowText(str);
		if( str == _T("Enable") )
		{	pDoc->m_TesterRecipe.Recipe_Information.bEnableIdlePurge = TRUE;		} 
		else
		{	pDoc->m_TesterRecipe.Recipe_Information.bEnableIdlePurge = FALSE;		} 

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_COUNT)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.nIdlePurgeCount = atoi(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_CYCLE_TIME)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.dIdlePurgeCycleTime = atof(str);


		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_ENABLE_VAC_AIR_CHECK)->GetWindowText(str);
		if( str == _T("Enable") )
		{	pDoc->m_TesterRecipe.Recipe_Information.bEnableVacAirCheck = TRUE;		} 
		else
		{	pDoc->m_TesterRecipe.Recipe_Information.bEnableVacAirCheck = FALSE;		} 


// 		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_ENABLE)->GetWindowText(str);
// 		if( str == _T("Enable") )
// 		{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispIdle = TRUE;		} 
// 		else
// 		{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispIdle = FALSE;		} 
// 
// 		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_IDLE_TIME)->GetWindowText(str);
// 		pDoc->m_TesterRecipe.Recipe_Information.dDummyDispWaitTime_Idle = atof(str);
// 
// 		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_IDLE_PURGE_TIME)->GetWindowText(str);
// 		pDoc->m_TesterRecipe.Recipe_Information.dDummyDispTime_Idle = atof(str);
		//////////////////////////////////////////////////////////////////////////

		//Auto Start Purge
// 		if( ((CButton*)( Dlg_DataSystemManager_DispData->GetDlgItem(IDC_CHECK_DUMMY_DISP_BF_START)))->GetCheck() == TRUE )
// 		{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispBeforeStart = TRUE;		} 
// 		else
// 		{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispBeforeStart = FALSE;		} 

// 		Dlg_DataSystemManager_DispData->GetDlgItemText(IDC_EDIT_IDLE_DUMMY_TIME_BF_START, str);
// 		pDoc->m_TesterRecipe.Recipe_Information.dDummyDispTime_BeforeStart = atof(str);

		//IDLE Purge
// 		if( ((CButton*)(Dlg_DataSystemManager_DispData->GetDlgItem(IDC_CHECK_DUMMY_DISP_IDLE)))->GetCheck() == TRUE )
// 		{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispIdle = TRUE;		} 
// 		else
// 		{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispIdle = FALSE;		} 

// 		Dlg_DataSystemManager_DispData->GetDlgItemText(IDC_EDIT_IDLE_TIME, str);
// 		pDoc->m_TesterRecipe.Recipe_Information.dDummyDispWaitTime_Idle = atof(str);
// 
// 		Dlg_DataSystemManager_DispData->GetDlgItemText(IDC_EDIT_IDLE_DUMMY_TIME, str);
// 		pDoc->m_TesterRecipe.Recipe_Information.dDummyDispTime_Idle = atof(str);


		//  [9/5/2016 Administrator]
		pDoc->m_TesterRecipe.Recipe_Information.nLaser_Check_Method = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nLaser_Check_Method;

		//by shin//2017.11.16//niddle depth recipe
		//	GetDlgItemText(IDC_EDIT_NOZZLE_DEPTH, str);
		//	pDoc->m_TesterRecipe.Recipe_Information.dNiddleDepth_Z = (-1)*atof(str);
		//	pDoc->m_TesterRecipe.Recipe_Information.dNiddleDepth_Z = atof(str);
		pDoc->m_TesterRecipe.Recipe_Information.dNiddleDepth_Z = 0.0;
		// Recipe Data 업데이트 완료 ////////////////////////////////////////////////////////////////////////


		// Teaching Data 업데이트 시작 ////////////////////////////////////////////////////////////////////////
		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_SYRINGE_AMOUNT)->GetWindowText(str);
		pDoc->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount = atof(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_SYRINGE_WARNING_AMOUNT)->GetWindowText(str);
		pDoc->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Warning_Amount = atof(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_SYRINGE_LIMIT_TIME)->GetWindowText(str);
		pDoc->m_TesterTeach.Process_Teach[HEAD_A].Sealant_LifeTime = atoi(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_DATA_SYRINGE_WARNING_TIME)->GetWindowText(str);
		pDoc->m_TesterTeach.Process_Teach[HEAD_A].Sealant_WariningTime = atoi(str);

		Dlg_DataSystemManager_DispData->GetDlgItem(IDC_ELBL_DISP_ENABLE_SYRINGE_WARNING_AMOUNT)->GetWindowText(str);
		if( str == _T("Enable") )
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].bEnableWarningAmount = TRUE;		} 
		else
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].bEnableWarningAmount = FALSE;		} 
		// Teaching Data 업데이트 완료 ////////////////////////////////////////////////////////////////////////
	}


//  System Data ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	else if(((CBtnEnh*)GetDlgItem(IDC_EBTN_DATA_SYSTEM_MNG_SYS_DATA))->GetBackColorInterior() == CORNFLOWERBLUE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("System data saving is Started by User"));

// 		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
// 		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save system data to this Value?"), TRUE, TRUE, 0.0, 0.0);
// 		Dlg_MessageBox_Normal.DoModal();
// 
// 		if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
// 		{
// 			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
// 			return;
// 		}

		//////////////////////////////////////////////////////////////////////
		//pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;

		CString str = _T("");
		CString strTemp = _T("");

		g_critical_Changing_data.Lock();

		// Recipe Data 업데이트 시작 ////////////////////////////////////////////////////////////////////////
		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_JIG_SENSOR_USE)->GetWindowText(str);
		if( str == _T("Use") )
		{	pDoc->m_TesterRecipe.Recipe_Information.bUsedJigDetect = TRUE;    }
		else
		{	pDoc->m_TesterRecipe.Recipe_Information.bUsedJigDetect = FALSE;   }
		
		// Jig 감지센서 중, 센서 1로 Head1,2 대응, 센서 3으로 Head3,4 대응함.
		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_JIG_SENSOR_USE_ONLY_1_3)->GetWindowText(str);
		if( str == _T("On") )
		{	pDoc->m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13 = TRUE;    }
		else
		{	pDoc->m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13 = FALSE;   }

		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_EPOXY_SENSOR_USE)->GetWindowText(str);
		if( str == _T("Use") )
		{	pDoc->m_TesterRecipe.Recipe_Information.bUsedEpoxyDetect = TRUE;    }
		else
		{	pDoc->m_TesterRecipe.Recipe_Information.bUsedEpoxyDetect = FALSE;   }

		//////////////////////////////////////////////////////////////////////////
		// Barcode
		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_BARCODE_ENABLE)->GetWindowText(str);
		if( str == _T("Enable") )
		{	pDoc->m_TesterRecipe.Recipe_Information.bEnableBarcode = TRUE;    }
		else
		{	pDoc->m_TesterRecipe.Recipe_Information.bEnableBarcode = FALSE;   }

		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_BARCODE_SAVE_CSV_ENABLE)->GetWindowText(str);
		if( str == _T("Enable") )
		{	pDoc->m_TesterRecipe.Recipe_Information.bEnableBarcodeSaveCSV = TRUE;    }
		else
		{	pDoc->m_TesterRecipe.Recipe_Information.bEnableBarcodeSaveCSV = FALSE;   }

		//Comport
		for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
		{
			int nPortNo = Dlg_DataSystemManager_SysData->m_ctrlCmbComport[iHeadNo].GetCurSel();
			pDoc->m_TesterTeach.Device_Setting.COMPORT_BARCODE[iHeadNo] = nPortNo;
		}

		//////////////////////////////////////////////////////////////////////////
		//Buzzer
		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_ENABLE)->GetWindowText(str);
		if( str == _T("Enable") )
		{	pDoc->m_TesterRecipe.Recipe_Information.bEnableSeqDoneBuzzer = TRUE;    }
		else
		{	pDoc->m_TesterRecipe.Recipe_Information.bEnableSeqDoneBuzzer = FALSE;   }

		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TIME)->GetWindowText(str);
		pDoc->m_TesterRecipe.Recipe_Information.nSeqDoneBuzzerTime = atoi(str);

		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_SEQ_DONE_BUZZER_TYPE)->GetWindowText(str);
		if(str == _T("Type_1"))
		{	pDoc->m_TesterRecipe.Recipe_Information.nSeqDoneBuzzerType = 1;		}
		else if(str == _T("Type_2"))
		{	pDoc->m_TesterRecipe.Recipe_Information.nSeqDoneBuzzerType = 2;		}
		else
		{	pDoc->m_TesterRecipe.Recipe_Information.nSeqDoneBuzzerType = 3;		}

		// Recipe Data 업데이트 완료 ////////////////////////////////////////////////////////////////////////
		
		//smkang
		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_AREA_SENSOR_TYPE)->GetWindowText(str);

		if( str == _T("NPN") )
		{	pDoc->m_TesterTeach.System_Setting.bAreaSensor_Type = TRUE;    }
		else
		{	pDoc->m_TesterTeach.System_Setting.bAreaSensor_Type = FALSE;   }

		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_AREA_SENSOR_CHECKCOUNT)->GetWindowText(str);
		pDoc->m_TesterTeach.System_Setting.nAreaSensor_CheckCount = atoi(str);

		// Teaching Data 업데이트 시작 ////////////////////////////////////////////////////////////////////////
		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_LASER_SPEC_MIN)->GetWindowText(str);
		pDoc->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin = atof(str);

		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_LASER_SPEC_MAX)->GetWindowText(str);
		pDoc->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax = atof(str);

		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_NDL_SPEC_MIN)->GetWindowText(str);
		pDoc->m_TesterTeach.Process_Teach[HEAD_A].dNiddleSpecMin = atof(str);

		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_NDL_SPEC_MAX)->GetWindowText(str);
		pDoc->m_TesterTeach.Process_Teach[HEAD_A].dNiddleSpecMax = atof(str);

		//count reset time//
		Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_RESET)->GetWindowText(str);
		if( str == _T("Manual") )
		{	
			pDoc->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour = 99;
			pDoc->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute = 99;
		}
		else
		{	  
			Dlg_DataSystemManager_SysData->GetDlgItem(IDC_ELBL_SYS_DATA_AUTO_RESET_TIME)->GetWindowText(str);

			pDoc->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour = atoi(str.Mid(0, 2));
			pDoc->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute = atoi(str.Mid(3, 2));
			if(str.Mid(6, 2) == _T("PM"))
			{
				pDoc->m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour += 12;
			}
		}
		((COctaPadDispenserView*)g_ptrView)->UpdateResetTime();	// View의 시간표시 변경
	}

//  Option Data ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	else if(((CBtnEnh*)GetDlgItem(IDC_EBTN_DATA_SYSTEM_MNG_OPTION))->GetBackColorInterior() == CORNFLOWERBLUE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
		g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Option data saving is Started by User"));

		CString str = _T("");
		CString strTemp = _T("");

		g_critical_Changing_data.Lock();

		// Recipe Data 업데이트 시작 ////////////////////////////////////////////////////////////////////////
		// Recipe Data 업데이트 완료 ////////////////////////////////////////////////////////////////////////

		// Teaching Data 업데이트 시작 ////////////////////////////////////////////////////////////////////////
		// Dlg_DataSystemManager_Option->GetDlgItem(IDC_ELBL_OPTION_INOUT_TYPE)->GetWindowText(str);
		// if( str == _T("Manual") )
		// {	pDoc->m_TesterTeach.System_Setting.Auto_Transfer_Mode = 0;	}
		// else
		// {	pDoc->m_TesterTeach.System_Setting.Auto_Transfer_Mode = 1;	} //by shin//20210528// 사용자 선택 사항으로 ui에 표시하지 말것.//

		Dlg_DataSystemManager_Option->GetDlgItem(IDC_ELBL_OPTION_START_TYPE)->GetWindowText(str);
		if( str == _T("Manual") )
		{	pDoc->m_TesterTeach.System_Setting.Auto_Start_Mode = 0;	}
		else
		{	pDoc->m_TesterTeach.System_Setting.Auto_Start_Mode = 1;	}

		// Teaching Data 업데이트 완료 ////////////////////////////////////////////////////////////////////////
	}


// Recipe 파일 저장 시작 ////////////////////////////////////////////////////////////////////////
	if( pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE) == false )
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file save error"));
		AfxMessageBox(_T("Recipe file save error"));
		return;
	}

	if(!pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
	{
		g_critical_Changing_data.Unlock();
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file read Error"));
		AfxMessageBox(_T("Recipe file read Error"));
	}

	//SPD Load
	if(!pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_SPD_FILE)) 
	{
		g_critical_Changing_data.Unlock();
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("SPD Recipe file read Error"));
		AfxMessageBox(_T("SPD Recipe file read Error"));
	}
// Recipe 파일 저장 완료 ////////////////////////////////////////////////////////////////////////

// Teaching 파일 저장 시작 ////////////////////////////////////////////////////////////////////////
	for(int iHeadNo = HEAD_A; iHeadNo < HEAD_MAX; iHeadNo++)
	{
		// Process_Teach.ini 파일은 호기 전개 시, 복사함.
		if( !pDoc->SaveTeachData(iHeadNo, PROCESS_FILE) )	
		{
			g_critical_Changing_data.Unlock();
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("PROCESS file saving Error"));
			AfxMessageBox(_T("Head[%d] PROCESS_FILE.INI file saving error"), iHeadNo);
			return;
		}

		if( !pDoc->SaveTeachData(iHeadNo, DEVICE_SETTING_FILE) )	
		{
			g_critical_Changing_data.Unlock();
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("PROCESS file saving Error"));
			AfxMessageBox(_T("Head[%d] DEVICE_SETTING_FILE.INI file saving error"), iHeadNo);
			return;
		}
	}

	// System_Setting.ini 파일은 호기 전개 시, 복사하지 않음.
	if( !pDoc->SaveTeachData(HEAD_A, SYSTEM_SETTING_FILE))	
	{
		g_critical_Changing_data.Unlock();
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("SYSTEM_SETTING file saveing Error"));
		AfxMessageBox(_T("SYSTEM_SETTING_FILE file saving error"));
		return;
	}	
// Teaching 파일 저장 완료 ////////////////////////////////////////////////////////////////////////

	/////
	EnterCriticalSection(critical_Changing_teach_data);
	if ( !pDoc->ReadTeachDataAll() )
	{
		LeaveCriticalSection(critical_Changing_teach_data);
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Teach Data Read Error"));
		AfxMessageBox(_T("Teach Data Read Error"));	 
		return;	
	}
	LeaveCriticalSection(critical_Changing_teach_data);
	/////

	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Save Teach Complete"));
	g_pDevice_LogCtrl->SaveLog(HEAD_A, LOG_USER, BTN_END, _T("IDD_DATA_SYSTEM_MANAGER"), _T("Save Teach"));
// Teaching 파일 로딩 완료 ////////////////////////////////////////////////////////////////////////

	pDoc->SaveLastData(FALSE);
	
// #if _PC_TYPE
// 
// 		if(g_TopCon3.MakeTCPSocket(0) == false)
// 		{
// 			AfxMessageBox("Air Controller is not Connected. Please Restart.");
// 		}
// 
// 		Sleep(50);
// 		for(int iHead = 0; iHead < NOZZLE_MAX; iHead++)
// 		{
// //			if(nChangePressure[iHead] != pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[iHead])
// //			{
// 				////TopCon Setting
// 				if(g_TopCon3.TopZeroSet(iHead) == false)    //zeroset
// 				{
// 					AfxMessageBox("Air Controller Zero Set Fail. Please Restart.");
// 				}
// 				Sleep(50);
// 
// 				if(g_TopCon3.LoadChannel(iHead, pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[iHead]) == 0)
//			{
// 					AfxMessageBox("Air Controller Channel Load Fail. Please Restart.");
// 				}
// 				
// //			}
// 
// 			Sleep(50);
// 		
//			}
// 
// #endif

	Dlg_DataSystemManager_DispData->ButtonActivation();

	Dlg_DataSystemManager_DispData->ButtonActivation();

	g_critical_Changing_data.Unlock();
	//////////////////////////////////////////////////////////////////////////

// 메인화면 갱신

}
