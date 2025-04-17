// Dlg_FileRecipeChange.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_FileRecipeChange.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Dlg_FileRecipeDraw.h"
#include "Dlg_FileLaserInfo.h"
#include "Dlg_FileRecipeNew.h"

#include "Dlg_TenKey.h"

// CDlg_FileRecipeChange 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_FileRecipeChange, CDialog)

CDlg_FileRecipeChange::CDlg_FileRecipeChange(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_FileRecipeChange::IDD, pParent)
{
	m_iHeadNo = NOZZLE_1;		// 현재 설정 중인 Head 번호

	m_nChangePressure[NOZZLE_1] = 20;
	m_nChangePressure[NOZZLE_2] = 20;
	m_nChangePressure[NOZZLE_3] = 20;
	m_nChangePressure[NOZZLE_4] = 20;
}

CDlg_FileRecipeChange::~CDlg_FileRecipeChange()
{
}

void CDlg_FileRecipeChange::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_RECIPE_LIST_FLEXGRID, m_fGridRecipeList);
	//DDX_Control(pDX, IDC_TAB_HEAD_RECIPE_CHANGE, m_TabHead);
}

BEGIN_MESSAGE_MAP(CDlg_FileRecipeChange, CDialog)
//	ON_CBN_SELCHANGE(IDC_COMBO_RECIPE_LIST, &CDlg_FileRecipeChange::OnCbnSelchangeComboRecipeList)
	//ON_BN_CLICKED(IDC_BTN_INSP_LIST_REFRESH, &CDlg_FileRecipeChange::OnBnClickedBtnInspListRefresh)
	ON_BN_CLICKED(IDCANCEL, &CDlg_FileRecipeChange::OnBnClickedCancel)
//	ON_BN_CLICKED(IDC_BTN_RECIPE_LOAD, &CDlg_FileRecipeChange::OnBnClickedBtnRecipeLoad)

	ON_BN_CLICKED(IDC_BTN_DOTING_INFO, &CDlg_FileRecipeChange::OnBnClickedBtnDotingInfo)
//	ON_CBN_SELCHANGE(IDC_COMBO_DISP_SHAPE_LIST, &CDlg_FileRecipeChange::OnCbnSelchangeComboDispShapeList)
END_MESSAGE_MAP()


// CDlg_FileRecipeChange 메시지 처리기입니다.

//void CDlg_FileRecipeChange::OnCbnSelchangeComboRecipeList()
//{
//}

void CDlg_FileRecipeChange::Init_RecipeList()
{
	g_pDevice_UserData->ReadRecipeName();

	int nMaxRows = g_pDevice_UserData->m_TesterRecipe.nCameraModuleNum;
	int nMaxCols = 1;

	CString strTemp;

	m_fGridRecipeList.SetRedraw(FALSE);

	//m_fGridRecipeList.Clear();
	m_fGridRecipeList.put_Rows(nMaxRows);
	m_fGridRecipeList.put_Cols(nMaxCols);

	for(int i = 0; i < nMaxRows; i++)
	{
		m_fGridRecipeList.SetTextMatrix(i, 0, g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[i]);

		m_fGridRecipeList.put_ColWidth(0, 6500); // 3000);
		m_fGridRecipeList.put_RowHeight(i, 400);

		m_fGridRecipeList.put_Row(i);
		m_fGridRecipeList.put_Col(0);
		m_fGridRecipeList.put_FontSize(11);
		//m_fGridRecipeList.put_CellBackColor(LIGHTGRAY);
	}

	int iRecipeRow = 0;
	for(int i=0; i<m_fGridRecipeList.get_Rows(); i++)
	{
		if(m_fGridRecipeList.get_TextMatrix(i, 0) == g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName)
		{	
			m_fGridRecipeList.put_Row(i);
			m_fGridRecipeList.put_Col(0);
			m_fGridRecipeList.put_CellBackColor(LIGHTBLUE);
			iRecipeRow = i;
		}
		else
		{
			m_fGridRecipeList.put_Row(i);
			m_fGridRecipeList.put_Col(0);
			m_fGridRecipeList.put_CellBackColor(LIGHTGRAY);	
		}
	}

	// 현재 recipe 선택
	m_fGridRecipeList.put_Row(iRecipeRow);

	m_fGridRecipeList.SetRedraw(TRUE);//다시 그리기 허용 
	m_fGridRecipeList.Refresh();//전체 Refresh 
}

BOOL CDlg_FileRecipeChange::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rectClient;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());
	if (pView != NULL)
	{	
		((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);
		SetWindowPos(NULL, rectClient.left+3, rectClient.top+50, 1018, 718, NULL);
	}

	m_iHeadNo = HEAD_A;

	//m_TabHead.InsertItem(0, _T("Recipe Edit"), 0);

	//m_TabHead.SetCurSel(m_iHeadNo);

	int nRecipeSelNum = 0;
	CString strTemp = _T("");






	//recipe list////////////////////////////////////////////////////////////////////////
	// Recipe 목록 갱신..
// 	g_pDevice_UserData->ReadRecipeName();
// 
// 	for (int i = 0; i < g_pDevice_UserData->m_TesterRecipe.nCameraModuleNum; i++)
// 	{
// 		m_cbRecipeList.AddString((LPCTSTR)(g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[i]));
// 
// 		if (g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[i] == g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName)
// 		{
// 			nRecipeSelNum = i;
// 		}
// 	}
// 	m_cbRecipeList.SetCurSel(nRecipeSelNum);

	// fGrid 사용
	Init_RecipeList();


	//CIPG 임시//
	//g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode = DispShapeMode_Point;

	//////////////////////////////////////////////////////////////////////////////////////

	UpdateData(TRUE);

	UpdateRecipeData();


	//  [10/18/2016 TOP_CM]
//	OnBnClickedBtnInspListRefresh();
	ClickEbtnViewRecipeListRefresh();


	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

//void CDlg_FileRecipeChange::OnBnClickedOk()
//{
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("----------------------------------------------------------"));
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Dispensing Recipe 적용 Started by User"));
//
//	if(AfxMessageBox(_T("Dispensing Recipe 값을 현재 값으로 수정하시겠습니까?"), MB_OKCANCEL) == IDCANCEL)
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
//		return;
//	}
//
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//	COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();
//
//
//	//////////////////////////////////////////////////////////////////////
//	pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;
//
//	CString str = _T("");
//	CString strTemp = _T("");
//
//	g_critical_Changing_data.Lock();
//
//
//	//  [10/29/2016 Administrator]
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_1_ENABLE) )->GetCheck() == TRUE )
// 	{	pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_1] = TRUE;    }
// 	else
// 	{	pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_1] = FALSE;   }
// 
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_2_ENABLE) )->GetCheck() == TRUE )
// 	{	pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_2] = TRUE;    }
// 	else
// 	{	pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_2] = FALSE;   }
// 
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_3_ENABLE) )->GetCheck() == TRUE )
// 	{	pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_3] = TRUE;    }
// 	else
// 	{	pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_3] = FALSE;   }
// 
// 	if( ( (CButton*)GetDlgItem(IDC_CHECK_HEAD_4_ENABLE) )->GetCheck() == TRUE )
// 	{	pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_4] = TRUE;    }
// 	else
// 	{	pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_4] = FALSE;   }
//
//
//	if( ( (CButton*)GetDlgItem(IDC_CHECK_DUMMY_DISP_IDLE) )->GetCheck() == TRUE )
//	{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispIdle = TRUE;		} 
//	else
//	{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispIdle = FALSE;		} 
//
//
//	if( ( (CButton*)GetDlgItem(IDC_CHECK_DUMMY_DISP_BF_START) )->GetCheck() == TRUE )
//	{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispBeforeStart = TRUE;		} 
//	else
//	{	pDoc->m_TesterRecipe.Recipe_Information.bDummyDispBeforeStart = FALSE;		} 
//
//
//	//by shin//2017.11.16//niddle depth recipe
//	GetDlgItemText(IDC_EDIT_NOZZLE_DEPTH, str);
//	pDoc->m_TesterRecipe.Recipe_Information.dNiddleDepth_Z = (-1)*atof(str);
//	pDoc->m_TesterRecipe.Recipe_Information.dNiddleDepth_Z = atof(str);
//	pDoc->m_TesterRecipe.Recipe_Information.dNiddleDepth_Z = 0.0;
//
//
//	//Total Pattern No.
// 	GetDlgItem(IDC_ELBL_PATTERN_COUNT)->GetWindowText(str);
// 	pDoc->m_TesterRecipe.Recipe_Information.nTotalPatternNo = atoi(str);
//
//	GetDlgItemText(IDC_EDIT_IDLE_TIME, str);
//	pDoc->m_TesterRecipe.Recipe_Information.dDummyDispWaitTime_Idle = atof(str);
//
//	GetDlgItemText(IDC_EDIT_IDLE_DUMMY_TIME, str);
//	pDoc->m_TesterRecipe.Recipe_Information.dDummyDispTime_Idle = atof(str);
//
//	GetDlgItemText(IDC_EDIT_IDLE_DUMMY_TIME_BF_START, str);
//	pDoc->m_TesterRecipe.Recipe_Information.dDummyDispTime_BeforeStart = atof(str);
//
// 	GetDlgItemText(IDC_EDIT_PRESSURE_A, str);
// 	pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_1] = atoi(str);
// 
// 	GetDlgItemText(IDC_EDIT_PRESSURE_B, str);
// 	pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_2] = atoi(str);
// 
// 	GetDlgItemText(IDC_EDIT_PRESSURE_C, str);
// 	pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_3] = atoi(str);
// 
// 	GetDlgItemText(IDC_EDIT_PRESSURE_D, str);
// 	pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_4] = atoi(str);
//
//	
//	//  [9/5/2016 Administrator]
//	pDoc->m_TesterRecipe.Recipe_Information.nLaser_Check_Method = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nLaser_Check_Method;
//
//	//System_Option.ini 파일 저장 추가  [8/29/2016 Administrator]
//	if( pDoc->Save_SystemOptionData() == FALSE )
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("SystemOptionData save error"));
//		AfxMessageBox(_T("SystemOptionData save error"));
//		return;
//	}
//
//	if( pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE) == false )
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file save error"));
//		AfxMessageBox(_T("Recipe file save error"));
//		return;
//	}
//	if( pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, TRAY_INFORMATION_FILE) == false )
//	{
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Tray information file save error"));
//		AfxMessageBox(_T("Tray information file save error"));
//		return;
//	}
//
//	if(!pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
//	{
//		g_critical_Changing_data.Unlock();
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file read Error"));
//		AfxMessageBox(_T("Recipe file read Error"));
//	}
//	if( !pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, TRAY_INFORMATION_FILE) ) 
//	{
//		g_critical_Changing_data.Unlock();
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Tray file read Error"));
//		AfxMessageBox(_T("Tray file read Error"));
//	}
//
//
//	g_pDevice_UserData->Get_Position_Table_of_Tray();
//
//	g_critical_Changing_data.Unlock();
//	//////////////////////////////////////////////////////////////////////////
//
//	//////////////////////////////////////////////////////////////////////////
//	pView->m_ctrlTitleRecipe[0].GetWindowText(str);
//
//	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName != str)
//	{
//		pDoc->SaveLastData(FALSE);
//	}
//	pView->Display_RecipeTitle_Change(HEAD_A, g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName);
//	//////////////////////////////////////////////////////////////////////////
//	pView->SaveCountData(0,0,0);
//	pDoc->ReadCountData(0, TRUE,"");
//
//	pView->Invalidate(FALSE);	//dsjung, Screw Graph Update
//}

void CDlg_FileRecipeChange::OnBnClickedCancel()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

	g_prcMain.bGridView = TRUE;

	pView->Init_WorkTotalInfoDataGridView();

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(pDoc->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
		{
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
			g_prcMain.nJigStatus[i] = JIG_DISABLE;
		}
	}


// #if _PC_TYPE
// 	for(int iHead = 0; iHead < NOZZLE_MAX; iHead++)
// 	{
// 		if(m_nChangePressure[iHead] != pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[iHead])
// 		{
// 			//TopCon Setting
// 			g_TopCon3.TopZeroSet(iHead);    //zeroset
// 			g_TopCon3.LoadChannel(iHead, pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[iHead]);
// 
// 			//2019.05.24//파라미터 초기화 삭제//topcon 저장된 파라미터 그대로 사용//
// 			//g_TopCon3.OnSetCondition(iHead);    //초기화 저장
// 		}
// 	}	
// #endif

	OnCancel();
}

BOOL CDlg_FileRecipeChange::UpdateRecipeData()
{
	CMainFrame *pFrame		= (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();
	//////////////////////////////////////////////////////////////////////////////////////

	SetDlgItemText(IDC_ELBD_INSP_TITLE_RECIPE, g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName);
	
	UpdateData(FALSE);
	pView->Invalidate(FALSE);	//dsjung, Screw Graph Update
	
	return TRUE;
}

void CDlg_FileRecipeChange::OnBnClickedBtnDotingInfo()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_RECIPE_CHANGE"),_T("Recipe Doting Info"));

	CDlg_FileRecipeDraw Dlg_FileRecipeDraw;
	Dlg_FileRecipeDraw.m_iHeadNo = HEAD_A;
 	Dlg_FileRecipeDraw.DoModal();

	return;
}

BOOL CDlg_FileRecipeChange::PreTranslateMessage(MSG* pMsg)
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

BEGIN_EVENTSINK_MAP(CDlg_FileRecipeChange, CDialog)
	ON_EVENT(CDlg_FileRecipeChange, IDC_EBTN_RECIPE_CLOSE, DISPID_CLICK, CDlg_FileRecipeChange::OnBnClickedCancel, VTS_NONE)
//	ON_EVENT(CDlg_FileRecipeChange, IDC_EBTN_RECIPE_SAVE, DISPID_CLICK, CDlg_FileRecipeChange::OnBnClickedOk, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeChange, IDC_EBTN_VIEW_RECIPE_LIST_REFRESH, DISPID_CLICK, CDlg_FileRecipeChange::ClickEbtnViewRecipeListRefresh, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeChange, IDC_EBTN_VIEW_RECIPE_LOAD, DISPID_CLICK, CDlg_FileRecipeChange::ClickEbtnViewRecipeLoad, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeChange, IDC_EBTN_VIEW_RECIPE_NEW, DISPID_CLICK, CDlg_FileRecipeChange::ClickEbtnViewRecipeNew, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeChange, IDC_EBTN_VIEW_RECIPE_DELETE, DISPID_CLICK, CDlg_FileRecipeChange::ClickEbtnViewRecipeDelete, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeChange, IDC_EBTN_VIEW_RECIPE_COPY, DISPID_CLICK, CDlg_FileRecipeChange::ClickEbtnViewRecipeCopy, VTS_NONE)
//	ON_EVENT(CDlg_FileRecipeChange, IDC_ELBL_PATTERN_COUNT, DISPID_CLICK, CDlg_FileRecipeChange::ClickElblPatternCount, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeChange, IDC_EBTN_VIEW_RECIPE_RENAME, DISPID_CLICK, CDlg_FileRecipeChange::ClickEbtnViewRecipeRename, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeChange, IDC_RECIPE_LIST_FLEXGRID, DISPID_CLICK, CDlg_FileRecipeChange::ClickRecipeListFlexgrid, VTS_NONE)
END_EVENTSINK_MAP()


void CDlg_FileRecipeChange::ClickEbtnViewRecipeListRefresh()
{
	// ReFresh 안되는거 수정 [8/29/2016 Administrator]
	int nRecipeSelNum = -1;
	CString str="";
	// Recipe 목록l  갱신..
// 	g_pDevice_UserData->ReadRecipeName();
// 
// 	m_cbRecipeList.ResetContent();
// 
// 	for (int i = 0; i < g_pDevice_UserData->m_TesterRecipe.nCameraModuleNum; i++)
// 	{
// 		m_cbRecipeList.AddString((LPCTSTR)(g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[i]));
// 
// 		if (g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[i] == g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName)
// 		{
// 			nRecipeSelNum = i;
// 		}
// 	}
// 	if(nRecipeSelNum == -1) nRecipeSelNum = g_pDevice_UserData->m_TesterRecipe.nCameraModuleNum-1;
// 	m_cbRecipeList.SetCurSel(nRecipeSelNum);
// 	UpdateData(TRUE);

	// fGrid 사용
	Init_RecipeList();
}

void CDlg_FileRecipeChange::ClickEbtnViewRecipeLoad()
{
	CString strRecipeName = _T("Default");
	CString strTemp = _T("");

	//int nCurSel = m_cbRecipeList.GetCurSel();
	int nCurSel = m_fGridRecipeList.get_RowSel();

	strRecipeName = g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[nCurSel];
	strTemp.Format("Do you want to Change to selected Model ?"); //, strRecipeName);

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
	{
		CMainFrame *pFrame		= (CMainFrame *)AfxGetMainWnd();
		COctaPadDispenserDoc *pDoc		= (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
		COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

// 		CString strRecipeName = _T("Default");
// 		CString strTemp = _T("");
// 
// 		int nCurSel = m_cbRecipeList.GetCurSel();
// 
// 		strRecipeName = g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[nCurSel];

		g_critical_Changing_data.Lock();
		if( !pDoc->ReadRecipeData(strRecipeName, RECIPE_FILE)) 
		{
			g_critical_Changing_data.Unlock();
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file read Error"));
			AfxMessageBox(_T("Recipe File Read Error"));
			return;
		}
// 		if( !pDoc->ReadRecipeData(strRecipeName, TRAY_INFORMATION_FILE) ) 
// 		{
// 			g_critical_Changing_data.Unlock();
// 			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Tray File Read Error"));
// 			AfxMessageBox("Tray File Read Error");
// 			return;
// 		}

		if( !pDoc->ReadRecipeData(strRecipeName, RECIPE_SPD_FILE) ) 
		{
			g_critical_Changing_data.Unlock();
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("SPD Parameter Read Error"));
			AfxMessageBox("SPD Parameter Read Error");
			return;
		}
		g_critical_Changing_data.Unlock();

		//g_pDevice_UserData->ResetTrayData();
		//g_pDevice_UserData->Get_Position_Table_of_Tray();

		UpdateRecipeData();

// TOP Con. 압력값 갱신
// #if _PC_TYPE
// 		if(g_TopCon3.MakeTCPSocket(0) == false)
// 		{
// 			AfxMessageBox("Air Controller is not Connected. Please Restart.");
// 		}
// 
// 		Sleep(50);
// 
// 		for(int iHead = 0; iHead < NOZZLE_MAX; iHead++)
// 		{
// 			//TopCon Setting
// 			if(g_TopCon3.TopZeroSet(iHead) == false)    //zeroset
// 			{
// 				AfxMessageBox("Air Controller Zero Set Fail. Please Restart.");
// 			}
// 			Sleep(50);
// 
// 
// 			if(g_TopCon3.LoadChannel(iHead, pDoc->m_TesterRecipe.Recipe_Information.nDispPressure[iHead]) == 0)
// 			{
// 				AfxMessageBox("Air Controller Channel Load Fail. Please Restart.");
// 			}
// 
// 			Sleep(50);
// 
// 		}	
// #endif

		//Recipe 변경 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
		for(int i = 0; i < 5; i++)
		{
			for(int j = 0; j < NOZZLE_MAX; j++)
			{
				if(i == 0)
				{
					g_prcMain.bCalibrationComplete[j][i] =  TRUE;
				}
				else
				{
					g_prcMain.bCalibrationComplete[j][i] =  FALSE;
				}
				
			}
		}

		for(int iHead = 0; iHead < NOZZLE_MAX; iHead++)
		{
			m_nChangePressure[iHead] = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nDispPressure[iHead];
		}

		// 도포 리페어를 위한, 도포 작업 완료 정보 저장 변수 리셋
		for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
		{
			for(int k=0; k<100; k++)
			{
				g_prcMain.bDispDone[iHeadNo][k] = FALSE;		
			}
		}
		///////////////////////////////////////////////////////////////

		// 메인화면 UI Text 갱신
		//pView->Update_TextOf_UseHead_and_Presure();
		for(int iHeadNo = NOZZLE_1; iHeadNo < NOZZLE_MAX; iHeadNo++)
		{
			pView->Display_DropData(0, iHeadNo, g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetWeight);
			pView->Display_DropData(1, iHeadNo, 0.0);
		}



		// New 레시피 선택 ////////////////////////////////
// 		nCurSel = m_cbRecipeList.FindString(0, strRecipeName);
// 		m_cbRecipeList.SetCurSel(nCurSel);

		ClickEbtnViewRecipeListRefresh();
		////////////////////////////////////////////////////////


		//CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
		//COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
		//COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

		//////////////////////////////////////////////////////////////////////////
		pView->m_ctrlTitleRecipe[0].GetWindowText(strTemp);

		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName != strTemp)
		{
			pDoc->SaveLastData(FALSE);
		}
		pView->Display_RecipeTitle_Change(HEAD_A, g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName);
		//////////////////////////////////////////////////////////////////////////

		pView->Invalidate(FALSE);	//dsjung, Screw Graph Update
	}
}

void CDlg_FileRecipeChange::ClickEbtnViewRecipeNew()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	
	//COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	CString strRecipeName = _T("Default");
	CString strTemp = _T("");

// 	int nCurSel = m_cbRecipeList.GetCurSel();
// 	ClickEbtnViewRecipeListRefresh();

// 	CDlg_FileRecipeNew Dlg_FileRecipeNew;
// 	Dlg_FileRecipeNew.m_strRecipeName = _T("Default");
// 	Dlg_FileRecipeNew.DoModal();

	CDlg_Keyboard m_Dlg_Keyboard;
	m_Dlg_Keyboard.m_strOldData = _T("NewName");

// 	if(Dlg_FileRecipeNew.m_bClicked_OK == TRUE)
// 	{
	if(m_Dlg_Keyboard.DoModal() == IDOK) 
	{
		if(m_Dlg_Keyboard.m_strNewData != _T("") && m_Dlg_Keyboard.m_strNewData != g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName)
		{
			g_critical_Changing_data.Lock();

			// 폴더 생성 //////////////////////////////
			CString m_strRootFolderName = PATH_FILE_RECIPE;
			CString strFolderNewRoot = _T(""), strFolderOldRoot = _T("");
			CString strFileTmp = _T("");

			strFolderNewRoot.Format("%s\\%s", m_strRootFolderName, m_Dlg_Keyboard.m_strNewData);
			strFolderOldRoot.Format("%s\\%s", m_strRootFolderName, g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName);

			if(g_pDevice_UserData->IsExistFolder(strFolderNewRoot) != TRUE)
			{
				//새로운 경로 폴더가 없을 경우 현재 Recipe 폴더를 복사하여 새로 생성
				if(g_pDevice_UserData->CopyToCreateFolder(strFolderOldRoot, strFolderNewRoot) != TRUE)
				{
					g_critical_Changing_data.Unlock();
					AfxMessageBox(_T("[Error] Create Recipe Folder can not be Copy Data"));
					return;
				}				
			}
			else
			{	
				g_critical_Changing_data.Unlock();
				AfxMessageBox(_T("[Error] Recipe Folder Name is Exist. Can not Create Folder"));
				return;
			}

			//생성 완료

			g_critical_Changing_data.Unlock();
			ClickEbtnViewRecipeListRefresh();
			AfxMessageBox(_T(" Create Folder Success"));
		}
	}
		

// 		strFolderTmp.Format("%s\\%s", m_strRootFolderName, Dlg_FileRecipeNew.m_strRecipeName);
		

// 		if (g_pDevice_LogCtrl->OnCreateFolder(strFolderTmp) == FALSE)
// 		{
// 			CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
// 			Dlg_MessageBox_Alarm.Set_MB_Param(_T("Recipe Folder Making Error!"), FALSE, FALSE, TRUE, FALSE, 0.0, 0.0);
// 			Dlg_MessageBox_Alarm.DoModal();
// 			return;
// 		}
		///////////////////////////////////////////

		

		// Default 레시피 복사 ////////////////////////////////
// 		strRecipeName = Dlg_FileRecipeNew.m_strRecipeName;
// 		strRecipeName = m_Dlg_Keyboard.m_strNewData;
// 
// 		// 폴더 내의 모든 파일을 지정하여 복사하여야 함.......
// 		CString szFrom = _T(""), szFrom2 = _T("");
// 		CString szTo = _T(""), szTo = _T("");
// 
// 		szFrom.Format("%s\\%s\\Recipe_Data.ini", PATH_FILE_RECIPE, _T("Default"));
// 		szFrom2.Format(_T("%s\\%s\\"))
// 		
// 		szTo.Format("%s\\%s", PATH_FILE_RECIPE, strRecipeName);
// 
// 		if(CopyFile(szFrom, szTo) == TRUE)
// 		{
// 			g_critical_Changing_data.Unlock();
// 			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file Copy Error"));
// 			AfxMessageBox(_T("Recipe file Copy Error"));
// 			return;
// 		}
		////////////////////////////////////////////////////////

		

		// 신규 레시피 파일 로딩 ///////////////////////////////
// 		if(!pDoc->ReadRecipeData(strRecipeName, RECIPE_FILE)) 
// 		{
// 			g_critical_Changing_data.Unlock();
// 			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file read Error"));
// 			AfxMessageBox(_T("Recipe file read Error"));
// 			return;
// 		}
// 		if( !pDoc->ReadRecipeData(strRecipeName, TRAY_INFORMATION_FILE) ) 
// 		{
// 			g_critical_Changing_data.Unlock();
// 			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Tray file read Error"));
// 			AfxMessageBox(_T("Tray file read Error"));
// 			return;
// 		}
// 		g_critical_Changing_data.Unlock();
// 
// 		g_pDevice_UserData->Get_Position_Table_of_Tray();
// 
// 		UpdateRecipeData();
// 
// 		//Recipe 변경 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
// 		for(int i = 0; i < 4; i++)
// 		{
// 			for(int j = 0; j < NOZZLE_MAX; j++)
// 			{
// 				g_prcMain.bCalibrationComplete[j][i] =  FALSE;
// 			}
// 		}
// 
// 		for(int iHead = 0; iHead < HEAD_MAX; iHead++)
// 		{
// 			m_nChangePressure[iHead] = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nDispPressure[iHead];
// 		}
// 
// 		// New 레시피 선택 ////////////////////////////////
// 		nCurSel = m_cbRecipeList.FindString(0, strRecipeName);
// 		m_cbRecipeList.SetCurSel(nCurSel);
// 
// 		ClickEbtnViewRecipeListRefresh();
// 		////////////////////////////////////////////////////////
// 
// 
//  		//CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//  		//COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//  		COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		pView->m_ctrlTitleRecipe[0].GetWindowText(strTemp);
// 
// 		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName != strTemp)
// 		{
// 			pDoc->SaveLastData(FALSE);
// 		}
// 		pView->Display_RecipeTitle_Change(HEAD_A, g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName);
// 		//////////////////////////////////////////////////////////////////////////
// 
// 		pView->Invalidate(FALSE);	//dsjung, Screw Graph Update
}

void CDlg_FileRecipeChange::ClickEbtnViewRecipeCopy()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	
	//COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	CString strRecipeName = _T("Default");
	CString strTemp = _T("");

// 	int nCurSel = m_cbRecipeList.GetCurSel();
	int nCurSel = m_fGridRecipeList.get_RowSel();

// 	CDlg_FileRecipeNew Dlg_FileRecipeNew;
// 	Dlg_FileRecipeNew.m_strRecipeName = g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[nCurSel];
// 	Dlg_FileRecipeNew.DoModal();

	CDlg_Keyboard m_Dlg_Keyboard;
	m_Dlg_Keyboard.m_strOldData = g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[nCurSel];


// 	if(Dlg_FileRecipeNew.m_bClicked_OK == TRUE)
// 	{
	if(m_Dlg_Keyboard.DoModal() == IDOK) 
	{
		// 폴더 생성 //////////////////////////////
		CString m_strRootFolderName = PATH_FILE_RECIPE;
		CString strFolderTmp = _T("");
		CString strFileTmp = _T("");

//		strFolderTmp.Format("%s\\%s", m_strRootFolderName, Dlg_FileRecipeNew.m_strRecipeName);
		strFolderTmp.Format("%s\\%s", m_strRootFolderName, m_Dlg_Keyboard.m_strNewData);

		if (g_pDevice_LogCtrl->OnCreateFolder(strFolderTmp) == FALSE)
		{
			CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
			Dlg_MessageBox_Alarm.Set_MB_Param(_T("Recipe Folder Making Error!"), FALSE, FALSE, TRUE, FALSE, 0.0, 0.0);
			Dlg_MessageBox_Alarm.DoModal();
			return;
		}
		///////////////////////////////////////////

		g_critical_Changing_data.Lock();

		ClickEbtnViewRecipeListRefresh();

		// 선택한 레시피 파일 복사 ////////////////////////////////		
		// 복사할 원본 파일 이름 미리 저장
		CString szFrom = _T(""), szFrom2 = _T("");
		strRecipeName = g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[nCurSel];
		szFrom.Format("%s\\%s\\Recipe_Data.ini", m_strRootFolderName, strRecipeName);
		szFrom2.Format(_T("%s\\%s\\SPD_Setting_Param.ini"), m_strRootFolderName, strRecipeName);

		// 폴더 내의 모든 파일을 지정하여 복사하여야 함.......
		CString szTo = _T("");
		strRecipeName = m_Dlg_Keyboard.m_strNewData;
		szTo.Format("%s\\%s", m_strRootFolderName, strRecipeName);

		if(CopyFile(szFrom, szTo) == TRUE)
		{
			g_critical_Changing_data.Unlock();
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file Copy Error"));
			AfxMessageBox(_T("Recipe file Copy Error"));
			return;
		}

		if(CopyFile(szFrom2, szTo) == TRUE)
		{
			g_critical_Changing_data.Unlock();
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file Copy Error"));
			AfxMessageBox(_T("Recipe file Copy Error"));
			return;
		}
		////////////////////////////////////////////////////////

		//ClickEbtnViewRecipeListRefresh();
	}


// 		if( pDoc->SaveRecipeData(strRecipeName, RECIPE_FILE) == false )
// 		{
// 			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file save error"));
// 			AfxMessageBox(_T("Recipe file save error"));
// 			return;
// 		}
// 		if( pDoc->SaveRecipeData(strRecipeName, TRAY_INFORMATION_FILE) == false )
// 		{
// 			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Tray information file save error"));
// 			AfxMessageBox(_T("Tray information file save error"));
// 			return;
// 		}
// 
// 		if(!pDoc->ReadRecipeData(strRecipeName, RECIPE_FILE)) 
// 		{
// 			g_critical_Changing_data.Unlock();
// 			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file read Error"));
// 			AfxMessageBox(_T("Recipe file read Error"));
// 		}
// 		if( !pDoc->ReadRecipeData(strRecipeName, TRAY_INFORMATION_FILE) ) 
// 		{
// 			g_critical_Changing_data.Unlock();
// 			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Tray file read Error"));
// 			AfxMessageBox(_T("Tray file read Error"));
// 		}
// 		g_critical_Changing_data.Unlock();
// 
// 		g_pDevice_UserData->Get_Position_Table_of_Tray();
// 
// 		UpdateRecipeData();
// 
// 		//Recipe 변경 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
// 		for(int i = 0; i < 4; i++)
// 		{
// 			for(int j = 0; j < NOZZLE_MAX; j++)
// 			{
// 				g_prcMain.bCalibrationComplete[j][i] =  FALSE;
// 			}
// 		}
// 
// 		for(int iHead = 0; iHead < HEAD_MAX; iHead++)
// 		{
// 			m_nChangePressure[iHead] = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nDispPressure[iHead];
// 		}
// 	}
// 
// 
// 
// 	//CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
// 	//COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
// 	COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();
// 
// 	//////////////////////////////////////////////////////////////////////////
// 	pView->m_ctrlTitleRecipe[0].GetWindowText(strTemp);
// 
// 	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName != strTemp)
// 	{
// 		pDoc->SaveLastData(FALSE);
// 	}
// 	pView->Display_RecipeTitle_Change(HEAD_A, g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName);
// 	//////////////////////////////////////////////////////////////////////////
// 
// 	pView->Invalidate(FALSE);	//dsjung, Screw Graph Update
}

void CDlg_FileRecipeChange::ClickEbtnViewRecipeDelete()
{
	CString strRecipeName = _T("Default");
	CString strTemp = _T("");

// 	int nCurSel = m_cbRecipeList.GetCurSel();
	int nCurSel = m_fGridRecipeList.get_RowSel();

	strRecipeName = g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[nCurSel];
	strTemp.Format("[%s] Do you want to Delete ?", strRecipeName);

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
	{
		if(strRecipeName == _T("Default"))
		{
			CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
			Dlg_MessageBox_Alarm.Set_MB_Param(_T("Can't delete Default Recipe data!"), FALSE, FALSE, TRUE, FALSE, 0.0, 0.0);
			Dlg_MessageBox_Alarm.DoModal();
			return;
		}

		if(strRecipeName == g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName)
		{
			CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
			Dlg_MessageBox_Alarm.Set_MB_Param(_T("Can't delete loaded Recipe data!"), FALSE, FALSE, TRUE, FALSE, 0.0, 0.0);
			Dlg_MessageBox_Alarm.DoModal();
			return;
		}

		CString m_strRootFolderName = _T("D:\\TOP\\WATCH_MOLDING\\FILE\\Recipe");
		CString strFolderTmp = _T("");
		CString strFileTmp = _T("");

		strFolderTmp.Format(_T("%s\\%s"), m_strRootFolderName, strRecipeName);
		if (g_pDevice_LogCtrl->IsExistFolder(strFolderTmp) == TRUE)
		{
			// 폴더 지우기 ////////////////////////////////////////////////////////////////
			SHFILEOPSTRUCT FileOp = {0};

			char szTemp[MAX_PATH];
			strcpy(szTemp, strFolderTmp);
			szTemp[strFolderTmp.GetLength() + 1] = NULL;    

			FileOp.hwnd = NULL;
			FileOp.wFunc = FO_DELETE;
			FileOp.pFrom = szTemp;
			FileOp.pTo = NULL;
			FileOp.fFlags = FOF_NOCONFIRMATION | FOF_NOERRORUI;
			FileOp.fAnyOperationsAborted = false;
			FileOp.hNameMappings = NULL;
			FileOp.lpszProgressTitle = NULL;

			SHFileOperation(&FileOp);
			////////////////////////////////////////////////////////////////////////////////

			strTemp.Format("Recipe : %s is Deleted by User", strRecipeName);
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strTemp);
		}

		ClickEbtnViewRecipeListRefresh();
	}
}

//void CDlg_FileRecipeChange::ClickElblPatternCount()
//{
//	//CString strTemp = _T("");
//	CDlg_TenKey m_Dlg_TenKey;
//	GetDlgItemText(IDC_ELBL_PATTERN_COUNT, m_Dlg_TenKey.m_strOldData); // _T("");
//	if(m_Dlg_TenKey.DoModal() == IDOK) 
//	{
//		SetDlgItemText(IDC_ELBL_PATTERN_COUNT, m_Dlg_TenKey.m_strNewData);
//	}
//}

void CDlg_FileRecipeChange::ClickEbtnViewRecipeRename()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	
	//COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	CString strRecipeName = _T("Default");
	CString strTemp = _T("");

	// 	int nCurSel = m_cbRecipeList.GetCurSel();
	int nCurSel = m_fGridRecipeList.get_RowSel();

// 	CDlg_FileRecipeNew Dlg_FileRecipeNew;
// 	Dlg_FileRecipeNew.m_strRecipeName = g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[nCurSel];
// 	Dlg_FileRecipeNew.DoModal();

	CDlg_Keyboard m_Dlg_Keyboard;
	m_Dlg_Keyboard.m_strOldData = g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[nCurSel];


// 	if(Dlg_FileRecipeNew.m_bClicked_OK == TRUE)
// 	{
	if(m_Dlg_Keyboard.DoModal() == IDOK) 
	{
		// 선택한 레시피 폴더 이름 확인 ////////////////////////////////
		CString szFrom = _T("");
		strRecipeName = g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[nCurSel];
		szFrom.Format("%s\\%s", PATH_FILE_RECIPE, strRecipeName);

		if(strRecipeName == g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName)
		{
			CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
			Dlg_MessageBox_Alarm.Set_MB_Param(_T("Can't Rename of loaded Recipe data!"), FALSE, FALSE, TRUE, FALSE, 0.0, 0.0);
			Dlg_MessageBox_Alarm.DoModal();
			return;
		}

		CString szTo = _T("");
		strRecipeName = m_Dlg_Keyboard.m_strNewData;
		szTo.Format("%s\\%s", PATH_FILE_RECIPE, strRecipeName);

		if(RenameFile(szFrom, szTo) == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file Copy Error"));
			AfxMessageBox(_T("Recipe file Copy Error"));
			return;
		}
		////////////////////////////////////////////////////////

		ClickEbtnViewRecipeListRefresh();
	}
}

// 파일/폴더 복사/이동
BOOL CDlg_FileRecipeChange::CopyFile(CString szFrom, CString szTo)
{
	{
		SHFILEOPSTRUCT    FileOp;
		WORD        wfunc;
		TCHAR        pszTo[1024] = {0};
		TCHAR        pszFrom[1024] = {0};
		TCHAR        pszTitle[MAX_PATH] = {0};
		wfunc = FO_COPY; // FO_MOVE;   // FO_COPY // 복사
		memset(pszTo, 0, sizeof(pszTo));   // 중요
		memset(pszFrom, 0, sizeof(pszFrom));
		//strcpy(pszTitle, "파일복사");  // "파일이동");
		strcpy(pszTo, szTo);
		strcpy(pszFrom , szFrom);
		ZeroMemory(&FileOp, sizeof(FileOp));
		FileOp.hwnd = AfxGetMainWnd()->m_hWnd;
		FileOp.wFunc = wfunc;
		FileOp.lpszProgressTitle = NULL; //pszTitle;
		FileOp.pTo=pszTo;
		FileOp.pFrom=pszFrom;
		FileOp.fFlags = FOF_NOCONFIRMATION | FOF_NOERRORUI | FOF_SILENT | FOF_NOCONFIRMMKDIR;
		int ret = SHFileOperation(&FileOp);
		return FileOp.fAnyOperationsAborted;
	}
}

// 파일/폴더 이름 바꾸기
BOOL CDlg_FileRecipeChange::RenameFile(CString szFrom, CString szTo)
{
// 	CString strPathFrom,  strPathTo;
// 	strPathFrom.Format("D:\\a");
// 	strPathTo.Format("D:\\b");

	SHFILEOPSTRUCT FileOp = {0};

	char szTemp1[MAX_PATH];
	strcpy(szTemp1, szFrom);
	szTemp1[szFrom.GetLength() + 1] = NULL; 	//종료가 더블-널(double-null). 널이 두개. 
	//sprintf(buf, "abc.c%c%c", '\0', '\0'); 이런식의 구조

	char szTemp2[MAX_PATH];
	strcpy(szTemp2, szTo);
	szTemp2[szTo.GetLength() + 1] = NULL;  

	FileOp.hwnd = NULL;
	FileOp.wFunc = FO_RENAME;
	FileOp.pFrom	= szTemp1;
	FileOp.pTo		= szTemp2;
	FileOp.fAnyOperationsAborted = false;
	FileOp.hNameMappings = NULL;
	FileOp.lpszProgressTitle = NULL;
	FileOp.fFlags = FOF_NOCONFIRMATION | FOF_NOERRORUI | FOF_SILENT | FOF_NOCONFIRMMKDIR;
	int ret = SHFileOperation(&FileOp);
	return FileOp.fAnyOperationsAborted;
}

void CDlg_FileRecipeChange::ClickRecipeListFlexgrid()
{
	long lRow = m_fGridRecipeList.get_RowSel();
// 	CString strTemp = _T("");
// 	strTemp.Format("%d", lRow);
// 	AfxMessageBox(strTemp);

	int iRecipeRow = 0;
	m_fGridRecipeList.put_Col(0);
	for(int i=0; i<m_fGridRecipeList.get_Rows(); i++)
	{
		if(i == lRow)
		{	
			m_fGridRecipeList.put_Row(i);
			m_fGridRecipeList.put_CellBackColor(LIGHTBLUE);
			iRecipeRow = i;
		}
		else
		{	
			m_fGridRecipeList.put_Row(i);
			m_fGridRecipeList.put_CellBackColor(LIGHTGRAY);
		}
	}

	// 클릭한 recipe 선택
	m_fGridRecipeList.put_Row(iRecipeRow);
}

