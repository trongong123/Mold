// Dlg_FileRecipeDraw.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MainFrm.h"
#include "OctaPadDispenser.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Dlg_FileRecipeDraw.h"
#include "Dlg_FileRecipePathGragh.h"

#include "Dlg_MessageBox_Normal.h"
#include "Dlg_MessageBox_Alarm.h"
#include "Dlg_TenKey.h"

// CDlg_FileRecipeDraw 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_FileRecipeDraw, CDialog)

CDlg_FileRecipeDraw::CDlg_FileRecipeDraw(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_FileRecipeDraw::IDD, pParent)
{
	m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
	m_SelRawNo = -1;
	m_nCurrentPatternNo = 0;
	m_nPatternCopyStart = 0;
	m_nPatternCopyEnd = 0;
	m_dXshift = 0.0;
	m_dYshift = 0.0;
	m_dZshift = 0.0;
}

CDlg_FileRecipeDraw::~CDlg_FileRecipeDraw()
{
}

void CDlg_FileRecipeDraw::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_RECIPE_DRAW_LIST_TEACH, m_ctrlListTeach);
// 	DDX_Control(pDX, IDC_GAP_POINT_LIST_TEACH, m_ctrlGapListTeach);
	DDX_Control(pDX, IDC_COMBO_PATTERN_NO, m_comboPatternNo);
}

BEGIN_MESSAGE_MAP(CDlg_FileRecipeDraw, CDialog)
	ON_NOTIFY(NM_DBLCLK, IDC_RECIPE_DRAW_LIST_TEACH, &CDlg_FileRecipeDraw::OnNMDblclkRecipeDrawListTeach)
//	ON_BN_CLICKED(IDOK, &CDlg_FileRecipeDraw::OnBnClickedOk)
	ON_NOTIFY(NM_CLICK, IDC_RECIPE_DRAW_LIST_TEACH, &CDlg_FileRecipeDraw::OnNMClickRecipeDrawListTeach)
	ON_CBN_SELCHANGE(IDC_COMBO_PATTERN_NO, &CDlg_FileRecipeDraw::OnCbnSelchangeComboPatternNo)
//	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PATTERN_NUM, &CDlg_FileRecipeDraw::OnDeltaposSpinPatternNum)
	ON_NOTIFY(UDN_DELTAPOS, IDC_Resize, &CDlg_FileRecipeDraw::OnDeltaposResize)
	ON_BN_CLICKED(IDC_Shift_Y_P, &CDlg_FileRecipeDraw::OnBnClickedShiftYP)
	ON_BN_CLICKED(IDC_Shift_Y_N, &CDlg_FileRecipeDraw::OnBnClickedShiftYN)
	ON_BN_CLICKED(IDC_Shift_X_N, &CDlg_FileRecipeDraw::OnBnClickedShiftXN)
	ON_BN_CLICKED(IDC_Shift_X_P, &CDlg_FileRecipeDraw::OnBnClickedShiftXP)	
	ON_WM_CREATE()
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CDlg_FileRecipeDraw 메시지 처리기입니다.



BOOL CDlg_FileRecipeDraw::OnInitDialog()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	

	CDialog::OnInitDialog();

	CRect rectClient;

	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());
	if (pView != NULL)
	{	
		((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);
		SetWindowPos(NULL, rectClient.left+3, rectClient.top+50, 1018, 718, NULL);
	}

	CString str;
	m_nCurrentPatternNo = 0;

	for(int i = 0; i < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; i++)
	{
		str.Format("%d", m_nCurrentPatternNo + i + 1);
		m_comboPatternNo.AddString((LPCTSTR)(str));
	}

	m_comboPatternNo.SetCurSel(m_nCurrentPatternNo);

//	g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode = DispShapeMode_Point;

	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
	{
		DataUpdate_Recipe_Point(m_nCurrentPatternNo);
// 		DataUpdate_Gap_Point_Dot();
	}
	else if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
	{
		DataUpdate_Recipe_Line(m_nCurrentPatternNo);
	}

	CString strTemp = _T("");
	strTemp.Format(_T("%d"), m_nPatternCopyStart + 1);
	SetDlgItemText(IDC_ELBL_PATTERN_COPY_FROM, strTemp);

	strTemp.Format(_T("%d"), m_nPatternCopyEnd + 1);
	SetDlgItemText(IDC_ELBL_PATTERN_COPY_TO, strTemp);

// 	strTemp.Format(_T("%d"), m_nPatternCopyStart + 1);
// 	SetDlgItemText(IDC_EDIT_DISP_TEST_COPY_FROM, strTemp);
// 
// 	strTemp.Format(_T("%d"), m_nPatternCopyEnd + 1);
// 	SetDlgItemText(IDC_EDIT_DISP_TEST_COPY_TO, strTemp);

	strTemp.Format(_T("%.3f"), m_dXshift);
	SetDlgItemText(IDC_ELBL_XSHIFT, strTemp);

	strTemp.Format(_T("%.3f"), m_dYshift);
	SetDlgItemText(IDC_ELBL_YSHIFT, strTemp);

	strTemp.Format(_T("%.3f"), m_dZshift);
	SetDlgItemText(IDC_ELBL_ZSHIFT, strTemp);

// 	strTemp.Format(_T("%.3f"), m_dXshift);
// 	SetDlgItemText(IDC_EDIT_XSHIFT, strTemp);
// 
// 	strTemp.Format(_T("%.3f"), m_dYshift);
// 	SetDlgItemText(IDC_EDIT_YSHIFT, strTemp);
// 
// 	strTemp.Format(_T("%.3f"), m_dZshift);
// 	SetDlgItemText(IDC_EDIT_ZSHIFT, strTemp);



	////////////////////////////////////////////////////////////////////////
	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dPathWeight[m_nCurrentPatternNo]);
	SetDlgItemText(IDC_ELBL_PATH_WEIGHT, strTemp);

	//CIPG 본딩 GAP POS//
	//strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dGapPos_X[m_nCurrentPatternNo]);
	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nCurrentPatternNo].Gap_Data_Dot.dPos_X[0]);
	SetDlgItemText(IDC_ELBL_LASER_POSI_X, strTemp);

	//strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dGapPos_Y[m_nCurrentPatternNo]);
	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nCurrentPatternNo].Gap_Data_Dot.dPos_Y[0]);
	SetDlgItemText(IDC_ELBL_LASER_POSI_Y, strTemp);

	//strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dGapPos_Z[m_nCurrentPatternNo]);
	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nCurrentPatternNo].Gap_Data_Dot.dPos_Z[0]);
	SetDlgItemText(IDC_ELBL_LASER_POSI_Z, strTemp);


	// 현재 패턴의 사용 유무
	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bPatternDisable[m_nCurrentPatternNo] == FALSE)
	{	
		SetDlgItemText(IDC_EBTN_PATTERN_USE_ENABLE, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_EBTN_PATTERN_USE_ENABLE))->SetBackColor(LIGHTSTEELBLUE);
	}
	else
	{	
		SetDlgItemText(IDC_EBTN_PATTERN_USE_ENABLE, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_EBTN_PATTERN_USE_ENABLE))->SetBackColor(ORANGERED);
	}

	// 현재 패턴의 레이져 사용 유무
	if(g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nCurrentPatternNo].Gap_Data_Dot.bGapDisable[0] == FALSE)
	{	
		SetDlgItemText(IDC_EBTN_LASER_USE_ENABLE, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_EBTN_LASER_USE_ENABLE))->SetBackColor(LIGHTSTEELBLUE);
	}
	else
	{	
		SetDlgItemText(IDC_EBTN_LASER_USE_ENABLE, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_EBTN_LASER_USE_ENABLE))->SetBackColor(ORANGERED);
	}

	//dsjung, Path Graph
	m_Resize = 3.5;
	m_Shift_X = 0.0;
	m_Shift_Y = 0.0;

	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

//void CDlg_FileRecipeDraw::OnBnClickedOk()
//{
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_CLOSE, _T("Dlg_FileRecipeDraw"), _T(""));
//
//	if(m_bTeachChanged == TRUE)
//	{
//		CDlg_MessageBox Dlg_MessageBox;
//		Dlg_MessageBox.strMessage = _T("데이타가 변경되었습니다.\n\n 변경내용을 저장 하시겠습니까 ?");
//		Dlg_MessageBox.DoModal();
//
//
//		if(Dlg_MessageBox.bMessageOK == TRUE) 
//		{
//			m_bTeachChanged = FALSE;
//			ClickEbtnViewREditSave();
//		}
//
//		else
//		{
//			m_bTeachChanged = FALSE;
//		}
//	}
//
//	OnOK();
//}

void CDlg_FileRecipeDraw::OnNMDblclkRecipeDrawListTeach(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	*pResult = 0;

	long selRow = pNMItemActivate->iItem;
	long selCol = pNMItemActivate->iSubItem;

	CString str = _T("");

	CDlg_TenKey m_Dlg_TenKey;

	if( selCol ==  9 && selRow < m_ctrlListTeach.GetItemCount() -1 )
	{
		return;
	}
	// Dispensing On/Off
	if( selRow > -1 && (selCol == 7) )
	{
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Do you want to Change Dispensing On/Off bit?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			if(m_ctrlListTeach.GetItemText(selRow, selCol) == _T("ON"))
			{	m_ctrlListTeach.SetItemText(selRow, selCol, _T("OFF"));	}
			else
			{	m_ctrlListTeach.SetItemText(selRow, selCol, _T("ON"));	}

			/*if(m_ctrlListTeach.GetItemText(selRow, selCol) == _T("ON"))
			{	m_Dlg_TenKey.m_strOldData = _T("1");	}
			else
			{	m_Dlg_TenKey.m_strOldData = _T("0");	}

			if(m_Dlg_TenKey.DoModal() == IDOK) 
			{
				m_strDataIn = m_Dlg_TenKey.m_strNewData;

				if((m_strDataIn == _T("")) || ((atof(m_strDataIn) != 0.0) && (atof(m_strDataIn) != 1.0)))
					return;
			}
			else
			{
				return;
			}

			if(m_strDataIn == _T("1"))
			{	m_ctrlListTeach.SetItemText(selRow, selCol, _T("ON"));	}
			else
			{	m_ctrlListTeach.SetItemText(selRow, selCol, _T("OFF"));	}
			*/

			UpdateData();
			Invalidate(FALSE);	//Path Graph Update
			m_bTeachChanged = TRUE;
		}
	}

	if( selRow > -1 && (selCol == 1 || selCol == 2 || selCol == 3 || selCol == 4 || selCol == 5 || selCol == 6 || selCol == 8 || selCol == 9 || selCol == 10 || selCol == 11 || selCol == 12 || selCol == 13|| selCol == 14 || selCol == 15 || selCol == 16) )
	{
		m_Dlg_TenKey.m_strOldData = m_ctrlListTeach.GetItemText(selRow, selCol);

		if(m_Dlg_TenKey.DoModal() == IDOK) 
		{
			m_strDataIn = m_Dlg_TenKey.m_strNewData;

			if(m_strDataIn == _T(""))
				return;

			double dDataIn = atof(m_strDataIn);

			if(	((selCol == 1) || (selCol == 2))	// X, Y Speed
				&&	((dDataIn < 1.0) /*|| (50.0 < dDataIn)*/)	)
			{
				CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
				Dlg_MSG_Alarm.Set_MB_Param(_T("Speed limit over. (1.0 ~ )"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MSG_Alarm.DoModal();
				return;
			}
			else if(	(selCol == 3)	// Z Speed
					&&	((dDataIn < 1.0) /*|| (15.0 < dDataIn)*/)	)
			{
				CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
				Dlg_MSG_Alarm.Set_MB_Param(_T("Speed limit over. (1.0 ~ )"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MSG_Alarm.DoModal();
				return;
			}
			else if(	(selCol == 9)	//after pull up
					&&	((dDataIn < -20.0) || (dDataIn > 20.0))	)
			{
				CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
				Dlg_MSG_Alarm.Set_MB_Param(_T("After pull up limit over. (-20.0 ~ 0.0)"), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
				Dlg_MSG_Alarm.DoModal();
				return;
			}
			
			if(	(selCol == 9))	//after pull up
			{
				if(dDataIn == 0.0)	// after pull up 사용 안함.
				{
					m_strDataIn = _T("MAX");
				}
				//smkang 220624 배일섭 프로 요청
				if(dDataIn > 0)
				{
					dDataIn = dDataIn * -1.0;
					m_strDataIn = '-' + m_strDataIn;
				}
			}
		}
		else
		{
			return;
		}

 		m_ctrlListTeach.SetItemText(selRow, selCol, m_strDataIn);

		UpdateData();
		Invalidate(FALSE);	//Path Graph Update
		m_bTeachChanged = TRUE;
	}
	return;
}

void CDlg_FileRecipeDraw::DisplayGapList_Line(int nGapMax, CString *strDataPos_X, CString *strDataPos_Y)
{
// 	m_ctrlGapListTeach.SetColumnHeader (_T("No, 30; X Pos, 70; Y Pos, 70;"));
// 
// 	// 리스트 스타일 설정
// 	m_ctrlGapListTeach.SetExtendedStyle(LVS_EX_DOUBLEBUFFER | LVS_EX_GRIDLINES);
// 
// 
// 	for(int nGapCount = 0; nGapCount < nGapMax; nGapCount++)
// 	{
// 		const int IDX = m_ctrlGapListTeach.InsertItem(nGapCount, _T(""));
// 
// 		// Gap Count
// 		m_ctrlGapListTeach.SetItemText(IDX, 0, nGapCount + 1);
// 
// 		// X  Posi
// 		m_ctrlGapListTeach.SetItemText(IDX, 1, strDataPos_X[nGapCount]);
// 		// Y  Posi
// 		m_ctrlGapListTeach.SetItemText(IDX, 2, strDataPos_Y[nGapCount]);
// 	}
}

void CDlg_FileRecipeDraw::DisplayGapList_Dot(int nGapMax, CString *strDataPos_X, CString *strDataPos_Y, CString *strDataPos_Z)
{
// 	m_ctrlGapListTeach.SetColumnHeader (_T("No, 40; X Pos, 80; Y Pos, 80; Z Pos, 80;"));
// 
// 	// 리스트 스타일 설정
// 	m_ctrlGapListTeach.SetExtendedStyle(LVS_EX_DOUBLEBUFFER | LVS_EX_GRIDLINES);
// 
// 	for(int nGapCount = 0; nGapCount < nGapMax; nGapCount++)
// 	{
// 		const int IDX = m_ctrlGapListTeach.InsertItem(nGapCount, _T(""));
// 
// 		if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nGapCount].Gap_Data_Dot.bGapDisable[0])
// 		{
// 			m_ctrlGapListTeach.SetItemTextColor(IDX, 0, LIGHTGRAY, 1);
// 			m_ctrlGapListTeach.SetItemTextColor(IDX, 1, LIGHTGRAY, 1);
// 			m_ctrlGapListTeach.SetItemTextColor(IDX, 2, LIGHTGRAY, 1);
// 			m_ctrlGapListTeach.SetItemTextColor(IDX, 3, LIGHTGRAY, 1);
// 		}
// 		else
// 		{
// 			m_ctrlGapListTeach.SetItemTextColor(IDX, 0, BLACK, 1);
// 			m_ctrlGapListTeach.SetItemTextColor(IDX, 1, BLACK, 1);
// 			m_ctrlGapListTeach.SetItemTextColor(IDX, 2, BLACK, 1);
// 			m_ctrlGapListTeach.SetItemTextColor(IDX, 3, BLACK, 1);
// 		}
// 
// 		// Gap Count
// 		m_ctrlGapListTeach.SetItemText(IDX, 0, nGapCount + 1);
// 		// X  Posi
// 		m_ctrlGapListTeach.SetItemText(IDX, 1, strDataPos_X[nGapCount]);
// 		// Y  Posi
// 		m_ctrlGapListTeach.SetItemText(IDX, 2, strDataPos_Y[nGapCount]);
// 		// Z  Posi
// 		m_ctrlGapListTeach.SetItemText(IDX, 3, strDataPos_Z[nGapCount]);
// 		
// 	}
}


void CDlg_FileRecipeDraw::DisplayList_Line(int nLineMax, CString *strDataPos_Z_First, CString *strDataPos_X, CString *strDataPos_Y, CString *strDataPos_Cir_Center_X, CString *strDataPos_Cir_Center_Y,  CString *strData_Cir_Angle, CString *strDataSpeed_Line, CString *strDataSpeed_Z, 
										   CString *strDataShot, CString *strDataCirInter, CString *strDataGapPoint, CString *strDataVisionPoint, CString *strDataInspectDir, CString *strDataZ_Ctrl, CString *strDataWeight_Ratio)
{
	m_ctrlListTeach.SetColumnHeader (_T("No, 40; Z Pos, 50; X Pos, 60; Y Pos, 60; Center X, 60; Center Y, 60; Angle, 60; L Speed, 60; Z Speed, 60; Shot, 40; CirCle, 45; Gap, 35; Vision, 45; Ins Dir, 50; Z Ctrl, 50; Weight(%), 70"));

	// 리스트 스타일 설정
	m_ctrlListTeach.SetExtendedStyle(LVS_EX_DOUBLEBUFFER | LVS_EX_GRIDLINES);

	// 	int RowMax = nDataCount + 1;
	// 	int ColMax = 6;

	for(int nLineCount = 0; nLineCount < nLineMax; nLineCount++)
	{
		const int IDX = m_ctrlListTeach.InsertItem(nLineCount, _T(""));

		// Line Count
		m_ctrlListTeach.SetItemText(IDX, 0, nLineCount + 1);

		// Z_First  Posi
		m_ctrlListTeach.SetItemText(IDX, 1, strDataPos_Z_First[nLineCount]);
		// X  Posi
		m_ctrlListTeach.SetItemText(IDX, 2, strDataPos_X[nLineCount]);
		// Y  Posi
		m_ctrlListTeach.SetItemText(IDX, 3, strDataPos_Y[nLineCount]);
		// CirCle_Intepolation_MId  Posi
		m_ctrlListTeach.SetItemText(IDX, 4, strDataPos_Cir_Center_X[nLineCount]);
		m_ctrlListTeach.SetItemText(IDX, 5, strDataPos_Cir_Center_Y[nLineCount]);

		// CirCle_Intepolation_End  Posi
		m_ctrlListTeach.SetItemText(IDX, 6, strData_Cir_Angle[nLineCount]);

		// Line Speed
		m_ctrlListTeach.SetItemText(IDX, 7, strDataSpeed_Line[nLineCount]);
		// Z Speed
		m_ctrlListTeach.SetItemText(IDX, 8, strDataSpeed_Z[nLineCount]);

		// Dispenser Shot
		m_ctrlListTeach.SetItemText(IDX, 9, strDataShot[nLineCount]);
	
		// Circle Interpolation
		m_ctrlListTeach.SetItemText(IDX, 10, strDataCirInter[nLineCount]);

		// Gap Measure Point
		m_ctrlListTeach.SetItemText(IDX, 11, strDataGapPoint[nLineCount]);
		// Vision Measure Point
		m_ctrlListTeach.SetItemText(IDX, 12, strDataVisionPoint[nLineCount]);
		// line width insection dir
		m_ctrlListTeach.SetItemText(IDX, 13, strDataInspectDir[nLineCount]);
		//Z Ctrl//Gap 측정 시 움직일지 여부//
		m_ctrlListTeach.SetItemText(IDX, 14, strDataZ_Ctrl[nLineCount]);
		//Weight//노드별 screw ratio//
		m_ctrlListTeach.SetItemText(IDX, 15, strDataWeight_Ratio[nLineCount]);
	}
}

void CDlg_FileRecipeDraw::DataUpdate_Gap_Point_Line()
{
	//CString strtemp;

	//CString strPos_X[GAP_MAX], strPos_Y[GAP_MAX];
	//int GapData_Count_Max = 0;
	//int nCount = 0;

	//for(int iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
	//{	
	//	for (int nGapDataCount = 0; nGapDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.nGapCount; nGapDataCount++)
	//	{
	//		strPos_X[nGapDataCount+nCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.dPos_X[nGapDataCount]);
	//		strPos_Y[nGapDataCount+nCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.dPos_Y[nGapDataCount]);

	//		GapData_Count_Max++;
	//	}	
	//	nCount = GapData_Count_Max;
	//}

	//DisplayGapList_Line(GapData_Count_Max, &(strPos_X[0]), &(strPos_Y[0]));
	
	Sleep(100);
}

void CDlg_FileRecipeDraw::DataUpdate_Gap_Point_Dot()
{
// 	CString strTemp;
// 
// 	//CIPG 본딩 GAP POS//
// 	//strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dGapPos_X[m_nCurrentPatternNo]);
// 	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nCurrentPatternNo].Gap_Data_Dot.dPos_X[0]);
// 	SetDlgItemText(IDC_ELBL_LASER_POSI_X, strTemp);
// 
// 	//strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dGapPos_Y[m_nCurrentPatternNo]);
// 	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nCurrentPatternNo].Gap_Data_Dot.dPos_Y[0]);
// 	SetDlgItemText(IDC_ELBL_LASER_POSI_Y, strTemp);
// 
// 	//strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dGapPos_Z[m_nCurrentPatternNo]);
// 	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nCurrentPatternNo].Gap_Data_Dot.dPos_Z[0]);
// 	SetDlgItemText(IDC_ELBL_LASER_POSI_Z, strTemp);
// 
// 	if(g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nCurrentPatternNo].Gap_Data_Dot.bGapDisable[0] == FALSE)
// 	{	
// 		SetDlgItemText(IDC_EBTN_LASER_USE_ENABLE, _T("Enable"));
// 		((CBtnEnh*)GetDlgItem(IDC_EBTN_LASER_USE_ENABLE))->SetBackColor(LIGHTSTEELBLUE);
// 
// 		((CBtnEnh*)GetDlgItem(IDC_ELBL_LASER_POSI_X))->SetEnabled(TRUE);
// 		((CBtnEnh*)GetDlgItem(IDC_ELBL_LASER_POSI_Y))->SetEnabled(TRUE);
// 		((CBtnEnh*)GetDlgItem(IDC_ELBL_LASER_POSI_Z))->SetEnabled(TRUE);
// 	}
// 	else
// 	{	
// 		SetDlgItemText(IDC_EBTN_LASER_USE_ENABLE, _T("Disable"));
// 		((CBtnEnh*)GetDlgItem(IDC_EBTN_LASER_USE_ENABLE))->SetBackColor(ORANGERED);
// 
// 		((CBtnEnh*)GetDlgItem(IDC_ELBL_LASER_POSI_X))->SetEnabled(FALSE);
// 		((CBtnEnh*)GetDlgItem(IDC_ELBL_LASER_POSI_Y))->SetEnabled(FALSE);
// 		((CBtnEnh*)GetDlgItem(IDC_ELBL_LASER_POSI_Z))->SetEnabled(FALSE);
// 	}
// 
// 	CString strPos_X[GAP_MAX], strPos_Y[GAP_MAX], strPos_Z[GAP_MAX];
// 	int GapData_Count_Max = 0;
// 	int nAccumulatedCount = 0;
// 
// 	for(int iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
// 	{	
// 		for (int nGapDataCount = 0; nGapDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.nGapCount; nGapDataCount++)
// 		{
// 			strPos_X[nGapDataCount+nAccumulatedCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.dPos_X[nGapDataCount]);
// 			strPos_Y[nGapDataCount+nAccumulatedCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.dPos_Y[nGapDataCount]);
// 			strPos_Z[nGapDataCount+nAccumulatedCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.dPos_Z[nGapDataCount]);
// 
// 			GapData_Count_Max++;
// 		}
// 
// 		nAccumulatedCount = GapData_Count_Max;
// 	}
// 
// 	DisplayGapList_Dot(GapData_Count_Max, &(strPos_X[0]), &(strPos_Y[0]), &(strPos_Z[0]));
	
	Sleep(100);
}

void CDlg_FileRecipeDraw::DataSorting_Gap_Point_Line()
{
	//Recipe 좌표로 부터 Gap 측정 포인트 정보를 추출한다.//
	//int nGapDataCount = 0;
	//
	//for(int iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
	//{
	//	nGapDataCount = 0;
	//	for (int nDataCount = 0; nDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nLineCount; nDataCount++)
	//	{
	//		if(g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nGapPoint[nDataCount] == 1)
	//		{
	//			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.dPos_X[nGapDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_X[nDataCount];
	//			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.dPos_Y[nGapDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_Y[nDataCount];

	//			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.nGapMatchIndex[nGapDataCount] = nDataCount;

	//			nGapDataCount++;
	//		}
	//	}
	//	g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.nGapCount = nGapDataCount;
	//}

	DataUpdate_Gap_Point_Line();
}


void CDlg_FileRecipeDraw::DataCount_Gap_Point_Dot()
{
	// Data 계산을 위해, 임시 변수인 UserData 내의 값을 변경해 준다.

	// nGapCountTotal 계산하여 입력
	int GapData_Count_Max = 0;
	int nGapDataCount = 0;

	for(int iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
	{
		nGapDataCount = 0;

		nGapDataCount++;

		g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.nGapCount = nGapDataCount;

		GapData_Count_Max += nGapDataCount;
	}

	g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nGapCountTotal = GapData_Count_Max;
}

void CDlg_FileRecipeDraw::DataUpdate_Recipe_Line(int nPatternNum)
{
	CString strtemp;

	CString strPos_Z_First[LINE_MAX], strPos_Cir_Center_X[LINE_MAX], strPos_Cir_Center_Y[LINE_MAX], 
		strPos_Cir_Angle[LINE_MAX], strSpeed_Z[LINE_MAX],
		strPos_X[LINE_MAX], strPos_Y[LINE_MAX], strSpeed_Line[LINE_MAX],
		strShot[LINE_MAX], strCirInter[LINE_MAX], strGapPoint[LINE_MAX], strVisionPoint[LINE_MAX], strInspectDir[LINE_MAX], strZ_Ctrl[LINE_MAX], strWeight_Ratio[LINE_MAX];

	if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount == 0) //초기 recipe 생성 시 data가 없음으로...//
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount = 1;
	}

	for (int nDataCount = 0; nDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount; nDataCount++)
	{
		strPos_Z_First[nDataCount].Format(_T("%.2f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Z_First[nDataCount]);		
		strPos_Cir_Center_X[nDataCount].Format(_T("%.3f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_X[nDataCount]);
		strPos_Cir_Center_Y[nDataCount].Format(_T("%.3f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_Y[nDataCount]);
		strPos_Cir_Angle[nDataCount].Format(_T("%.1f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Angle[nDataCount]);		
		strSpeed_Z[nDataCount].Format(_T("%.0f"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Z[nDataCount]);

		strPos_X[nDataCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nDataCount]);
		strPos_Y[nDataCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nDataCount]);
		strSpeed_Line[nDataCount].Format(_T("%.3f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Line[nDataCount]);

		strShot[nDataCount].Format(_T("%d"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bShot[nDataCount]);	
		strCirInter[nDataCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nCirInter[nDataCount]);

		strGapPoint[nDataCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nGapPoint[nDataCount]);		
		strVisionPoint[nDataCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nVisionPoint[nDataCount]);		
		strInspectDir[nDataCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nInspectDir[nDataCount]);

		strZ_Ctrl[nDataCount].Format(_T("%d"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bZ_Ctrl[nDataCount]);	
		strWeight_Ratio[nDataCount].Format(_T("%.3f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dWeight_Ratio[nDataCount]);		
	}

	DisplayList_Line(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount, 
		&(strPos_Z_First[0]), &(strPos_X[0]), &(strPos_Y[0]), &(strPos_Cir_Center_X[0]), &(strPos_Cir_Center_Y[0]),  &(strPos_Cir_Angle[0]), &(strSpeed_Line[0]), &(strSpeed_Z[0])
		, &(strShot[0]), &(strCirInter[0]), &(strGapPoint[0]), &(strVisionPoint[0]), &(strInspectDir[0]), &(strZ_Ctrl[0]), &(strWeight_Ratio[0]));

	Sleep(100);

	Set_LineDrawRefresh();

	DataSorting_Gap_Point_Line();
}


void CDlg_FileRecipeDraw::OnNMClickRecipeDrawListTeach(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	*pResult = 0;

	long selRow = pNMItemActivate->iItem;

	if( selRow > -1 && m_ctrlListTeach.GetItemCount() )
	{
		m_SelRawNo = selRow;
	}
	else
	{
		m_SelRawNo = -1;
	}

	return;
}

BOOL CDlg_FileRecipeDraw::DestroyWindow()
{

	return CDialog::DestroyWindow();
}

void CDlg_FileRecipeDraw::Set_LineDrawRefresh()
{
	return;
	// 	// 도포경로를 그려주는 기능 추가. 2015.08.31. junhyo
	// 	typedef struct _tagCMTAlign_LineDottingPathDrawParam
	// 	{
	// 		COLORREF dwLineColor;		// Dotting선 color
	// 		double dLineThick_RealBase;	// Dotting선 두께
	// 		int iTransparency;			// Dotting선 투명도
	// 
	// 		// Dotting 포인트 데이터
	// 		typedef struct _tagLineParam
	// 		{
	// 			int iPointIndex;			// Dotting 인덱스
	// 			double dXPoint_RealBase;	// Dotting포인트 X좌표(중심으로부터 mm단위)
	// 			double dYPoint_RealBase;	// Dotting포인트 Y좌표(중심으로부터 mm단위)
	// 			BOOL bShot;					// Shot 여부(Shot되는 지점에 점 표시 예정)
	// 			double dDelay;
	// 		}LineParam;
	// 
	// 		LineParam *pLineElement;
	// 	}CMTAlign_LineDottingPathDrawParam;

// 	CMTAlign_LineDottingPathDrawParam LineDottingPathDrawParam;
// 	int iArrCnt = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_iHeadNo].Line_Data.nLineCount;
// 
// 	LineDottingPathDrawParam.dwLineColor = MIDRED;
// 	LineDottingPathDrawParam.dLineThick_RealBase = 0.420;			// Nozzle Size (27G : 외경 0.420 mm)
// 	LineDottingPathDrawParam.iTransparency = 200;					// 0 ~ 255  (값이 높을 수록 불 투명함)
// 
// 	LineDottingPathDrawParam.pLineElement = new CMTAlign_LineDottingPathDrawParam::LineParam[iArrCnt];
// 
// 	for (int i = 0; i < iArrCnt; i++)
// 	{
// 		LineDottingPathDrawParam.pLineElement[i].iPointIndex = i + 1;
// 
// 		LineDottingPathDrawParam.pLineElement[i].dXPoint_RealBase
// 			= g_pDevice_UserData->m_TesterRecipe.Head_Information[m_iHeadNo].Line_Data.dPos_X[i];
// 		LineDottingPathDrawParam.pLineElement[i].dYPoint_RealBase
// 			= g_pDevice_UserData->m_TesterRecipe.Head_Information[m_iHeadNo].Line_Data.dPos_Y[i];
// 		LineDottingPathDrawParam.pLineElement[i].bShot
// 			= g_pDevice_UserData->m_TesterRecipe.Head_Information[m_iHeadNo].Line_Data.bShot[i];
// 		LineDottingPathDrawParam.pLineElement[i].dDelay
// 			= g_pDevice_UserData->m_TesterRecipe.Head_Information[m_iHeadNo].Line_Data.dShotDelay[i];
// 	}
// 
// 	CMTAlign_SetLineDottingPathDrawPoint(m_iHeadNo, iArrCnt, &LineDottingPathDrawParam);
// 
// 	if (LineDottingPathDrawParam.pLineElement != NULL)
// 	{
// 		delete[] LineDottingPathDrawParam.pLineElement;
// 		LineDottingPathDrawParam.pLineElement = NULL;
// 	}

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	//vision data init
	//for(int j = 0; j < 50; j++)
	//{
		//m_pShareMem->m_pShareData->bSetDraw[HEAD_A][j] = false;
	//}

	//m_pShareMem->m_pShareData->iRecipeType[HEAD_A] = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode;
	//m_pShareMem->m_pShareData->iNozzleType[HEAD_A] = pDoc->m_TesterRecipe.Recipe_Information.iNozzleModelNo;


	int nPatternNum = m_nCurrentPatternNo;

	int iArrCnt = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount;

	//for (int i = 0; i < iArrCnt; i++)
	//{
		//m_pShareMem->m_pShareData->Line_X_Pos[HEAD_A][i] = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[i];
		//m_pShareMem->m_pShareData->Line_Y_Pos[HEAD_A][i] = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[i];

		//m_pShareMem->m_pShareData->bSetDraw[HEAD_A][i] = true;
	//}
}

void CDlg_FileRecipeDraw::OnCbnSelchangeComboPatternNo()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_nCurrentPatternNo = m_comboPatternNo.GetCurSel();

	CString strTemp = "";

	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dPathWeight[m_nCurrentPatternNo]);
	SetDlgItemText(IDC_ELBL_PATH_WEIGHT, strTemp);

	//CIPG 본딩 GAP POS//
	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
	{
		DataUpdate_Recipe_Point(m_nCurrentPatternNo);
		// UserData 내의 Count 변수 갱신 필요
		//DataCount_Gap_Point_Dot();
		DataUpdate_Gap_Point_Dot();
	}
	else if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
	{
		DataUpdate_Recipe_Line(m_nCurrentPatternNo);
	}
}

//void CDlg_FileRecipeDraw::OnDeltaposSpinPatternNum(NMHDR *pNMHDR, LRESULT *pResult)
//{
//	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//
//	// Pattern 순서대로 Spin 을 정렬한다.
//	int nSpinDelta = pNMUpDown->iDelta;
//
//	if(nSpinDelta == -1) //위로 진행할 경우 -1 발생한다
//	{
//		if(m_nCurrentPatternNo != 0)
//		m_nCurrentPatternNo = m_nCurrentPatternNo -1;
//	}
//	else // +1이 발생한다
//	{
//		if(m_nCurrentPatternNo != g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo-1) //이거 이상..현재 head의 pattern no로 대체 필요...//
//		m_nCurrentPatternNo = m_nCurrentPatternNo +1;
//	}
//		
//	m_comboPatternNo.SetCurSel(m_nCurrentPatternNo);
//
//	CString strTemp = "";
//
//	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dPathWeight[m_nCurrentPatternNo]);
//	SetDlgItemText(IDC_ELBL_PATH_WEIGHT, strTemp);
//
//	//CIPG 본딩 GAP POS//
//	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dGapPos_X[m_nCurrentPatternNo]);
//	SetDlgItemText(IDC_ELBL_LASER_POSI_X, strTemp);
//
//	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dGapPos_Y[m_nCurrentPatternNo]);
//	SetDlgItemText(IDC_ELBL_LASER_POSI_Y, strTemp);
//	
//	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dGapPos_Z[m_nCurrentPatternNo]);
//	SetDlgItemText(IDC_ELBL_LASER_POSI_Z, strTemp);
//
//	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
//	{
//		DataUpdate_Recipe_Point(m_nCurrentPatternNo);
//	}
//	else if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
//	{
//		DataUpdate_Recipe_Line(m_nCurrentPatternNo);
//	}
//
//	*pResult = 0;
//}


//void CDlg_FileRecipeDraw::OnEnChangeEditDispTestCopyFrom()
//{
//	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
//	// CDialog::OnInitDialog() 함수를 재지정 
//	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
//	// 이 알림 메시지를 보내지 않습니다.
//
//	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	UpdateData(TRUE);
//
//	m_dbPatternCopyStart = m_dbPatternCopyStart - 1;
//}

//void CDlg_FileRecipeDraw::OnEnChangeEditDispTestCopyTo()
//{
//	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
//	// CDialog::OnInitDialog() 함수를 재지정 
//	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
//	// 이 알림 메시지를 보내지 않습니다.
//
//	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	UpdateData(TRUE);
//
//	m_dbPatternCopyEnd = m_dbPatternCopyEnd;
//}


BEGIN_EVENTSINK_MAP(CDlg_FileRecipeDraw, CDialog)

	ON_EVENT(CDlg_FileRecipeDraw, IDC_EBTN_VIEW_R_EDIT_COPY, DISPID_CLICK, CDlg_FileRecipeDraw::ClickEbtnViewREditCopy, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_EBTN_VIEW_R_EDIT_SHIFT, DISPID_CLICK, CDlg_FileRecipeDraw::ClickEbtnViewREditShift, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_EBTN_RECIPE_EDIT_CLOSE, DISPID_CLICK, CDlg_FileRecipeDraw::OnBnClickedCancel, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_EBTN_VIEW_R_EDIT_INSERT, DISPID_CLICK, CDlg_FileRecipeDraw::ClickEbtnViewREditInsert, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_EBTN_VIEW_R_EDIT_DELETE, DISPID_CLICK, CDlg_FileRecipeDraw::ClickEbtnViewREditDelete, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_EBTN_VIEW_R_EDIT_LOAD, DISPID_CLICK, CDlg_FileRecipeDraw::ClickEbtnViewREditLoad, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_EBTN_VIEW_R_EDIT_SAVE, DISPID_CLICK, CDlg_FileRecipeDraw::ClickEbtnViewREditSave, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_ELBL_ZSHIFT, DISPID_CLICK, CDlg_FileRecipeDraw::ClickElblZshift, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_ELBL_XSHIFT, DISPID_CLICK, CDlg_FileRecipeDraw::ClickElblXshift, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_ELBL_YSHIFT, DISPID_CLICK, CDlg_FileRecipeDraw::ClickElblYshift, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_ELBL_PATTERN_COPY_FROM, DISPID_CLICK, CDlg_FileRecipeDraw::ClickElblPatternCopyFrom, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_ELBL_PATTERN_COPY_TO, DISPID_CLICK, CDlg_FileRecipeDraw::ClickElblPatternCopyTo, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_ELBL_LASER_POSI_X, DISPID_CLICK, CDlg_FileRecipeDraw::ClickElblLaserPosiX, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_ELBL_LASER_POSI_Y, DISPID_CLICK, CDlg_FileRecipeDraw::ClickElblLaserPosiY, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_ELBL_LASER_POSI_Z, DISPID_CLICK, CDlg_FileRecipeDraw::ClickElblLaserPosiZ, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_EBTN_PATTERN_NUM_UP, DISPID_CLICK, CDlg_FileRecipeDraw::ClickEbtnPatternNumUp, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_EBTN_PATTERN_NUM_DOWN, DISPID_CLICK, CDlg_FileRecipeDraw::ClickEbtnPatternNumDown, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_ELBL_PATH_WEIGHT, DISPID_CLICK, CDlg_FileRecipeDraw::ClickElblPathWeight, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_EBTN_LASER_USE_ENABLE, DISPID_CLICK, CDlg_FileRecipeDraw::ClickEbtnLaserUseEnable, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeDraw, IDC_EBTN_PATTERN_USE_ENABLE, DISPID_CLICK, CDlg_FileRecipeDraw::ClickEbtnPatternUseEnable, VTS_NONE)
END_EVENTSINK_MAP()

double CDlg_FileRecipeDraw::PatternLength(int nPatternNum)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	double dPathLength = 0.0;
	double dTempX_Diff[DOTTING_MAX] = {0.0,};
	double dTempY_Diff[DOTTING_MAX] = {0.0,};

	for (int nLineCount = 1; nLineCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount; nLineCount++)
	{
		if(pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bShot[nLineCount] == 1) //실제 토출하는 path에 대해서만 계산한다.//
		{
			dTempX_Diff[nLineCount] =  fabs(pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nLineCount]
											- pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nLineCount-1]);

			
			dTempY_Diff[nLineCount] =  fabs(pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nLineCount]
										- pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nLineCount-1]);
		}
	}

	for (int nLineCount = 0; nLineCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount; nLineCount++)
	{
		double dTempLength = 0.0;
		dTempLength = sqrt(dTempX_Diff[nLineCount]*dTempX_Diff[nLineCount] + dTempY_Diff[nLineCount]*dTempY_Diff[nLineCount]);


		dPathLength += dTempLength;
	}

	return dPathLength;
}

int CDlg_FileRecipeDraw::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

// 	PathGragh.Create(IDD_MENU_FILE_RECIPE_PATH_GRAGH,this);
// 	PathGragh.SetWindowPos(NULL,720,130 ,NULL,NULL,SWP_NOSIZE); //900, 10
// 	PathGragh.ShowWindow(SW_SHOW);

	return 0;
}

void CDlg_FileRecipeDraw::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
// 	PathGragh.DestroyWindow();
}

void CDlg_FileRecipeDraw::OnDeltaposResize(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	if(pNMUpDown->iDelta == -1) //위로 진행할 경우 -1 발생한다
	{
		if(m_Resize < 20)
		m_Resize += 0.5;
	}
	else // +1이 발생한다
	{
		if(m_Resize > 1)
		m_Resize -= 0.5;
	}

	Invalidate(FALSE);

	*pResult = 0;
}

void CDlg_FileRecipeDraw::OnBnClickedShiftYP()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_Shift_Y -= 10;
	Invalidate(FALSE);
}

void CDlg_FileRecipeDraw::OnBnClickedShiftYN()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_Shift_Y += 10;
	Invalidate(FALSE);
}

void CDlg_FileRecipeDraw::OnBnClickedShiftXN()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_Shift_X += 10;
	Invalidate(FALSE);
}

void CDlg_FileRecipeDraw::OnBnClickedShiftXP()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_Shift_X -= 10 ;
	Invalidate(FALSE); 
}

void CDlg_FileRecipeDraw::DataUpdate_Recipe_Point(int nPatternNum)
{
	CString strtemp;

	CString  strDisp_X_Pos[DOTTING_MAX], strDisp_Y_Pos[DOTTING_MAX], strDisp_Z_Pos[DOTTING_MAX] 
			,strDisp_X_Speed[DOTTING_MAX], strDisp_Y_Speed[DOTTING_MAX], strDisp_Z_Speed[DOTTING_MAX], strDispEnablePoint[DOTTING_MAX], strDisp_Delay_Time[DOTTING_MAX],strDisp_AfterPullUpZ;

	if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount == 0) //초기 recipe 생성 시 data가 없음으로...//
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount = 1;
	}

	for (int nDataCount = 0; nDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount; nDataCount++)
	{
		strDisp_X_Speed[nDataCount].Format(_T("%.1f"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_X[nDataCount]);
		strDisp_Y_Speed[nDataCount].Format(_T("%.1f"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Y[nDataCount]);
		strDisp_Z_Speed[nDataCount].Format(_T("%.1f"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Z[nDataCount]);

		strDisp_X_Pos[nDataCount].Format(_T("%.3f"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_X[nDataCount]);
		strDisp_Y_Pos[nDataCount].Format(_T("%.3f"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Y[nDataCount]);
		strDisp_Z_Pos[nDataCount].Format(_T("%.3f"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Z[nDataCount]);

		if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[nDataCount] == TRUE)
		{	strDispEnablePoint[nDataCount].Format(_T("ON"));	}
		else
		{	strDispEnablePoint[nDataCount].Format(_T("OFF"));	}

		strDisp_Delay_Time[nDataCount].Format(_T("%.3f"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.Delay_Time[nDataCount]);
	}

	if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_ZAfterPullUp == 0.0)
	{
		strDisp_AfterPullUpZ = _T("MAX");
	}
	else
	{
		strDisp_AfterPullUpZ.Format(_T("%.1f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_ZAfterPullUp)	;
	}

	DisplayList_Point(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount, 
		&(strDisp_X_Pos[0]), &(strDisp_Y_Pos[0]), &(strDisp_Z_Pos[0]) , &(strDisp_X_Speed[0]) , &(strDisp_Y_Speed[0])
		, &(strDisp_Z_Speed[0]), &(strDispEnablePoint[0]), &(strDisp_Delay_Time[0]), strDisp_AfterPullUpZ);


	// 현재 패턴의 사용 유무
	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bPatternDisable[m_nCurrentPatternNo] == FALSE)
	{	
		SetDlgItemText(IDC_EBTN_PATTERN_USE_ENABLE, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_EBTN_PATTERN_USE_ENABLE))->SetBackColor(LIGHTSTEELBLUE);

	}
	else
	{	
		SetDlgItemText(IDC_EBTN_PATTERN_USE_ENABLE, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_EBTN_PATTERN_USE_ENABLE))->SetBackColor(ORANGERED);

	}

	Sleep(100);
}

void CDlg_FileRecipeDraw::DisplayList_Point(int nDataCount, CString *strDisp_X_Pos, CString *strDisp_Y_Pos, CString *strDisp_Z_Pos,
							 CString *strDisp_X_Speed, CString *strDisp_Y_Speed, CString *strDisp_Z_Speed, CString *strDispEnablePoint, CString *strDisp_Delay_Time, CString strDisp_AfterPullUpZ)
{
	m_ctrlListTeach.SetColumnHeader (_T("No, 30; X_Speed, 90; Y_Speed, 90; Z_Speed, 90; X_Pos, 80; Y_Pos, 80; Z_Pos, 80; After Disp, 100; After Delay, 100; After Pull Up, 150;"));

	// 리스트 스타일 설정
	m_ctrlListTeach.SetExtendedStyle(LVS_EX_DOUBLEBUFFER | LVS_EX_GRIDLINES);


	for(int nDottingCount = 0; nDottingCount < nDataCount; nDottingCount++)
	{
		const int IDX = m_ctrlListTeach.InsertItem(nDottingCount, _T(""));

		// Dotting Count
		m_ctrlListTeach.SetItemText(IDX, 0, nDottingCount + 1);

		m_ctrlListTeach.SetItemText(IDX, 1, strDisp_X_Speed[nDottingCount]);
		m_ctrlListTeach.SetItemText(IDX, 2, strDisp_Y_Speed[nDottingCount]);
		m_ctrlListTeach.SetItemText(IDX, 3, strDisp_Z_Speed[nDottingCount]);

		m_ctrlListTeach.SetItemText(IDX, 4, strDisp_X_Pos[nDottingCount]);
		m_ctrlListTeach.SetItemText(IDX, 5, strDisp_Y_Pos[nDottingCount]);
		m_ctrlListTeach.SetItemText(IDX, 6, strDisp_Z_Pos[nDottingCount]);

		m_ctrlListTeach.SetItemText(IDX, 7, strDispEnablePoint[nDottingCount]);

		m_ctrlListTeach.SetItemText(IDX, 8, strDisp_Delay_Time[nDottingCount]);

		if(nDottingCount == nDataCount - 1)
			m_ctrlListTeach.SetItemText(IDX, 9, strDisp_AfterPullUpZ);
		else
			m_ctrlListTeach.SetItemText(IDX, 9, _T(""));
	}
}

BOOL CDlg_FileRecipeDraw::PreTranslateMessage(MSG* pMsg)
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

void CDlg_FileRecipeDraw::ClickEbtnViewREditCopy()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Copy pattern data ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		return;
	}

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	CString strTemp = _T("");

	GetDlgItemText(IDC_ELBL_PATTERN_COPY_FROM, strTemp);
	m_nPatternCopyStart = atoi(strTemp) - 1;

	GetDlgItemText(IDC_ELBL_PATTERN_COPY_TO, strTemp);
	m_nPatternCopyEnd = atoi(strTemp) - 1;

//	int nPatternNum = m_nCurrentPatternNo;

	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
	{
		int iArrCnt = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Point_Data.nDottingCount;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Point_Data.nDottingCount = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Point_Data.nDottingCount;

		for (int j = 0; j < iArrCnt; j++)
		{
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Point_Data.bDispEnablePoint[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Point_Data.bDispEnablePoint[j];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Point_Data.dPos_X[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Point_Data.dPos_X[j] ;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Point_Data.dPos_Y[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Point_Data.dPos_Y[j] ;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Point_Data.dPos_Z[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Point_Data.dPos_Z[j];
		
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Point_Data.dSpeed_X[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Point_Data.dSpeed_X[j];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Point_Data.dSpeed_Y[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Point_Data.dSpeed_Y[j];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Point_Data.dSpeed_Z[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Point_Data.dSpeed_Z[j];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Point_Data.Delay_Time[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Point_Data.Delay_Time[j];

//smkang after Z up도 복사
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Point_Data.dPos_ZAfterPullUp = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Point_Data.dPos_ZAfterPullUp;

		}

		// Laser 측정 정보도 복사
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Gap_Data_Dot.nGapCount = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Gap_Data_Dot.nGapCount;

		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Gap_Data_Dot.dPos_X[0] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Gap_Data_Dot.dPos_X[0] ;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Gap_Data_Dot.dPos_Y[0] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Gap_Data_Dot.dPos_Y[0] ;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Gap_Data_Dot.dPos_Z[0] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Gap_Data_Dot.dPos_Z[0] ;

		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Gap_Data_Dot.bGapDisable[0] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Gap_Data_Dot.bGapDisable[0] ;

		//pDoc->m_TesterRecipe.Head_Information[m_nPatternCopyEnd] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd];		
	}
	else
	{
		int iArrCnt = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.nLineCount;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.nLineCount = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.nLineCount;

		for (int j = 0; j < iArrCnt; j++)
		{
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.dPos_Z_First[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.dPos_Z_First[j];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.dPos_X[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.dPos_X[j] ;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.dPos_Y[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.dPos_Y[j] ;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.dSpeed_Line[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.dSpeed_Line[j];
		
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.dSpeed_Z[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.dSpeed_Z[j];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.dPos_Cir_Center_X[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.dPos_Cir_Center_X[j];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.dPos_Cir_Center_Y[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.dPos_Cir_Center_Y[j];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.dPos_Cir_Angle[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.dPos_Cir_Angle[j];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.bShot[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.bShot[j];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.nCirInter[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.nCirInter[j];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.nGapPoint[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.nGapPoint[j];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.nVisionPoint[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.nVisionPoint[j];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.nInspectDir[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.nInspectDir[j];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.bZ_Ctrl[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.bZ_Ctrl[j];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd].Line_Data.dWeight_Ratio[j] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyStart].Line_Data.dWeight_Ratio[j];


			//m_pShareMem->m_pShareData->bSetDraw[HEAD_A][m_nPatternCopyEnd] = true;
		}

		//pDoc->m_TesterRecipe.Head_Information[m_nPatternCopyEnd] = g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nPatternCopyEnd];		
	}

	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
	{
		DataUpdate_Recipe_Point(m_nCurrentPatternNo);
		// UserData 내의 Count 변수 갱신 필요
		DataCount_Gap_Point_Dot();
		DataUpdate_Gap_Point_Dot();
	}
	else if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
	{
		DataUpdate_Recipe_Line(m_nCurrentPatternNo);
	}

	m_bTeachChanged = TRUE;
}

void CDlg_FileRecipeDraw::ClickEbtnViewREditShift()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Shift position data ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		return;
	}

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	CString strTemp = _T("");


	GetDlgItemText(IDC_ELBL_XSHIFT, strTemp);
	m_dXshift = atof(strTemp);

	GetDlgItemText(IDC_ELBL_YSHIFT, strTemp);
	m_dYshift = atof(strTemp);

	GetDlgItemText(IDC_ELBL_ZSHIFT, strTemp);
	m_dZshift = atof(strTemp);

// 	GetDlgItemText(IDC_EDIT_XSHIFT, strTemp);
// 	m_dXshift = atof(strTemp);
// 
// 	GetDlgItemText(IDC_EDIT_YSHIFT, strTemp);
// 	m_dYshift = atof(strTemp);
// 
// 	GetDlgItemText(IDC_EDIT_ZSHIFT, strTemp);
// 	m_dZshift = atof(strTemp);

	int nPatternNum = m_nCurrentPatternNo;

	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount;

		for (int nDataCount = 0; nDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount; nDataCount++)
		{
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_X[nDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_X[nDataCount] + m_dXshift;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Y[nDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Y[nDataCount] + m_dYshift;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Z[nDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Z[nDataCount] + m_dZshift;
		}
	}
	else
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount;

		for (int nDataCount = 0; nDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount; nDataCount++)
		{
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nDataCount] + m_dXshift;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nDataCount] + m_dYshift;

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_X[nDataCount] = 	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_X[nDataCount] + m_dXshift;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_Y[nDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_Y[nDataCount] + m_dYshift;
		}
	}

	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
	{
		DataUpdate_Recipe_Point(nPatternNum);
		// UserData 내의 Count 변수 갱신 필요
		//DataCount_Gap_Point_Dot();
		//DataUpdate_Gap_Point_Dot();
	}
	else if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
	{
		DataUpdate_Recipe_Line(nPatternNum);
	}

	m_bTeachChanged = TRUE;
}

void CDlg_FileRecipeDraw::OnBnClickedCancel()
{
	g_pDevice_LogCtrl->SaveLog(HEAD_A, LOG_USER, DLG_CLOSE, _T("Dlg_FileRecipeDraw"), _T(""));

	if(m_bTeachChanged == TRUE)
	{
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Data was changed, Save Data ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			SaveRecipeData();
			m_bTeachChanged = FALSE;
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Recipe Data was changed by User"));
		}
		else
		{
			m_bTeachChanged = FALSE;

			// 수정된 User Data 초기화
			CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
			COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

			if( !pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE) ) 
			{
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe File Read Error"));
				return;
			}
		}
	}

	OnOK();
}




void CDlg_FileRecipeDraw::ClickEbtnViewREditInsert()
{
	if (m_SelRawNo == -1)
		return;

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Insert new line ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		return;
	}

	m_bTeachChanged = TRUE;

	int nPatternNum = m_nCurrentPatternNo;

	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
	{
		int nLineMax = 0;
		nLineMax = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount = nLineMax + 1;

		if(m_SelRawNo == nLineMax-1)	//Add End Line,
		{
			for (int i = 0; i < nLineMax ; i++)
			{
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Z_First[i]
						= atof(m_ctrlListTeach.GetItemText(i, 1));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Z[i]
						= atof(m_ctrlListTeach.GetItemText(i, 8));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[i]
						= atof(m_ctrlListTeach.GetItemText(i, 2));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[i]
						= atof(m_ctrlListTeach.GetItemText(i, 3));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Line[i]
						= atof(m_ctrlListTeach.GetItemText(i, 7));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bShot[i]
						= atoi(m_ctrlListTeach.GetItemText(i, 9));
								
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_X[i]
						= atof(m_ctrlListTeach.GetItemText(i, 4));
						g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_Y[i]
						= atof(m_ctrlListTeach.GetItemText(i, 5));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Angle[i]
						= atof(m_ctrlListTeach.GetItemText(i, 6));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nCirInter[i]
						= atoi(m_ctrlListTeach.GetItemText(i, 10));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nGapPoint[i]
						= atoi(m_ctrlListTeach.GetItemText(i, 11));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nVisionPoint[i]
						= atoi(m_ctrlListTeach.GetItemText(i, 12));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nInspectDir[i + 1]
						= atoi(m_ctrlListTeach.GetItemText(i, 13));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bZ_Ctrl[i]
						= atoi(m_ctrlListTeach.GetItemText(i, 14));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dWeight_Ratio[i]
						= atof(m_ctrlListTeach.GetItemText(i, 15));
			}

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Z_First[nLineMax + 1] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Z[nLineMax + 1] = 0.0;

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nLineMax + 1] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nLineMax + 1] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Line[nLineMax + 1] = 0.0;

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bShot[nLineMax + 1] = 0;
							
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_X[nLineMax + 1] = 0.0;
					g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_Y[nLineMax + 1] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Angle[nLineMax + 1] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nCirInter[nLineMax + 1] = 0.0;

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nGapPoint[nLineMax + 1] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nVisionPoint[nLineMax + 1] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nInspectDir[nLineMax + 1] = 0.0;

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bZ_Ctrl[nLineMax + 1] = 0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dWeight_Ratio[nLineMax + 1] = 0.0;
		}
		else	//Add Middle Line
		{
			for (int i = 0; i < m_SelRawNo ; i++)
			{
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Z_First[i]
						= atof(m_ctrlListTeach.GetItemText(i, 1));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Z[i]
						= atof(m_ctrlListTeach.GetItemText(i, 8));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[i]
						= atof(m_ctrlListTeach.GetItemText(i, 2));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[i]
						= atof(m_ctrlListTeach.GetItemText(i, 3));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Line[i]
						= atof(m_ctrlListTeach.GetItemText(i, 7));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bShot[i]
						= atoi(m_ctrlListTeach.GetItemText(i, 9));
								
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_X[i]
						= atof(m_ctrlListTeach.GetItemText(i, 4));
						g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_Y[i]
						= atof(m_ctrlListTeach.GetItemText(i, 5));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Angle[i]
						= atof(m_ctrlListTeach.GetItemText(i, 6));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nCirInter[i]
						= atoi(m_ctrlListTeach.GetItemText(i, 10));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nGapPoint[i]
						= atoi(m_ctrlListTeach.GetItemText(i, 11));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nVisionPoint[i]
						= atoi(m_ctrlListTeach.GetItemText(i, 12));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nInspectDir[i + 1]
						= atoi(m_ctrlListTeach.GetItemText(i, 13));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bZ_Ctrl[i]
						= atoi(m_ctrlListTeach.GetItemText(i, 14));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dWeight_Ratio[i]
						= atof(m_ctrlListTeach.GetItemText(i, 15));
			}


			for (int i = nLineMax; i > m_SelRawNo - 1; i--)
			{
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Z_First[i + 1]
						= atof(m_ctrlListTeach.GetItemText(i, 1));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Z[i + 1]
						= atof(m_ctrlListTeach.GetItemText(i, 8));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[i + 1]
						= atof(m_ctrlListTeach.GetItemText(i, 2));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[i + 1]
						= atof(m_ctrlListTeach.GetItemText(i, 3));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Line[i + 1]
						= atof(m_ctrlListTeach.GetItemText(i, 7));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bShot[i + 1]
						= atoi(m_ctrlListTeach.GetItemText(i, 9));
								
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_X[i + 1]
						= atof(m_ctrlListTeach.GetItemText(i, 4));
						g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_Y[i + 1]
						= atof(m_ctrlListTeach.GetItemText(i, 5));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Angle[i + 1]
						= atof(m_ctrlListTeach.GetItemText(i, 6));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nCirInter[i + 1]
						= atoi(m_ctrlListTeach.GetItemText(i, 10));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nGapPoint[i + 1]
						= atoi(m_ctrlListTeach.GetItemText(i, 11));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nVisionPoint[i + 1]
						= atoi(m_ctrlListTeach.GetItemText(i, 12));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nInspectDir[i + 1]
						= atoi(m_ctrlListTeach.GetItemText(i, 13));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bZ_Ctrl[i + 1]
						= atoi(m_ctrlListTeach.GetItemText(i, 14));
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dWeight_Ratio[i + 1]
						= atof(m_ctrlListTeach.GetItemText(i, 15));
			}


			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Z_First[m_SelRawNo] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Z[m_SelRawNo] = 0.0;

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[m_SelRawNo] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[m_SelRawNo] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Line[m_SelRawNo] = 0.0;

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bShot[m_SelRawNo] = 0;
			
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_X[m_SelRawNo] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_Y[m_SelRawNo] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Angle[m_SelRawNo] = 0.0;	
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nCirInter[m_SelRawNo] = 0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nGapPoint[m_SelRawNo] = 0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nVisionPoint[m_SelRawNo] = 0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nInspectDir[m_SelRawNo] = 0;

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bZ_Ctrl[m_SelRawNo] = 0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dWeight_Ratio[m_SelRawNo] = 0.0;
		}
		DataUpdate_Recipe_Line(nPatternNum);
	}
	else if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
	{
		int nRawNoMax = 0;
		nRawNoMax = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount - 1;

		/*
		if(m_SelRawNo == nRawNoMax)	//Plus End Line, dsjung
		{
			for (int i = 0; i <= nRawNoMax ; i++)
			{
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[i]
						= atoi(m_ctrlListTeach.GetItemText(i, 1));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_X[i]
						= atof(m_ctrlListTeach.GetItemText(i, 2));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Y[i]
						= atof(m_ctrlListTeach.GetItemText(i, 3));


				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Z[i]
						= atof(m_ctrlListTeach.GetItemText(i, 4));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_X[i]
						= atof(m_ctrlListTeach.GetItemText(i, 5));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Y[i]
						= atof(m_ctrlListTeach.GetItemText(i, 6));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Z[i]
						= atof(m_ctrlListTeach.GetItemText(i, 7));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.Delay_Time[i]
						= atof(m_ctrlListTeach.GetItemText(i, 8));
			}

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[nRawNoMax + 1] = FALSE;

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_X[nRawNoMax + 1] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Y[nRawNoMax + 1] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Z[nRawNoMax + 1] = 0.0;

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_X[nRawNoMax + 1] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Y[nRawNoMax + 1] = 0.0;
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Z[nRawNoMax + 1] = 0.0;

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.Delay_Time[nRawNoMax + 1] = 0.0;
		}
		else
		*/
		{
			// 선택 라인 이전 Data 처리
			for (int i = 0; i <= m_SelRawNo ; i++)
			{
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_X[i]
						= atof(m_ctrlListTeach.GetItemText(i, 1));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Y[i]
						= atof(m_ctrlListTeach.GetItemText(i, 2));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Z[i]
						= atof(m_ctrlListTeach.GetItemText(i, 3));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_X[i]
						= atof(m_ctrlListTeach.GetItemText(i, 4));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Y[i]
						= atof(m_ctrlListTeach.GetItemText(i, 5));


				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Z[i]
						= atof(m_ctrlListTeach.GetItemText(i, 6));

				if(m_ctrlListTeach.GetItemText(i, 7) == _T("ON"))
				{	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[i]	= TRUE;	}
				else
				{	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[i]	= FALSE;}

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.Delay_Time[i]
						= atof(m_ctrlListTeach.GetItemText(i, 8));
			}

			// 선택 라인 Data 추가, 이전 라인 data로 입력
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[m_SelRawNo+1] 
				= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[m_SelRawNo];

			      g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_X[m_SelRawNo+1] 
				= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_X[m_SelRawNo];;
			      g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Y[m_SelRawNo+1] 
				= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Y[m_SelRawNo];
			      g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Z[m_SelRawNo+1] 
				= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Z[m_SelRawNo];

			      g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_ZAfterPullUp 
				= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_ZAfterPullUp;


			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_X[m_SelRawNo+1] 
				= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_X[m_SelRawNo];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Y[m_SelRawNo+1] 
				= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Y[m_SelRawNo];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Z[m_SelRawNo+1] 
				= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Z[m_SelRawNo];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.Delay_Time[m_SelRawNo+1] 
				= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.Delay_Time[m_SelRawNo];

			// 선택 라인 이후 Data 처리
			for (int i = m_SelRawNo+1; i <= nRawNoMax+1; i++)
			{
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_X[i+1]
				= atof(m_ctrlListTeach.GetItemText(i, 1));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Y[i+1]
				= atof(m_ctrlListTeach.GetItemText(i, 2));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Z[i+1]
				= atof(m_ctrlListTeach.GetItemText(i, 3));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_X[i+1]
				= atof(m_ctrlListTeach.GetItemText(i, 4));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Y[i+1]
				= atof(m_ctrlListTeach.GetItemText(i, 5));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Z[i+1]
				= atof(m_ctrlListTeach.GetItemText(i, 6));

				if(m_ctrlListTeach.GetItemText(i, 7) == _T("ON"))
				{	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[i+1]	= TRUE;	}
				else
				{	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[i+1]	= FALSE;}

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.Delay_Time[i+1]
				= atof(m_ctrlListTeach.GetItemText(i, 8));
			}

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount 
				= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount +1;
		}

		DataUpdate_Recipe_Point(nPatternNum);
		// UserData 내의 Count 변수 갱신 필요
		//DataCount_Gap_Point_Dot();
		//DataUpdate_Gap_Point_Dot();
	}

	m_SelRawNo = -1;

	return;
}

void CDlg_FileRecipeDraw::ClickEbtnViewREditDelete()
{
	if (m_SelRawNo == -1)
		return;

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Delete selected line ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		return;
	}

	m_bTeachChanged = TRUE;

	int nPatternNum = m_nCurrentPatternNo;


	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
	{
		if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount == 1)
		{
			return;
		}

		int nSelRawNoMax = 0;
		nSelRawNoMax = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount - 1;

		for (int i = m_SelRawNo; i < nSelRawNoMax; i++)
		{
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Z_First[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Z_First[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Z[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Z[i + 1];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Line[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Line[i + 1];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bShot[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bShot[i + 1];
					
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_X[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_X[i + 1];
					g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_Y[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_Y[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Angle[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Angle[i + 1];					
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nCirInter[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nCirInter[i + 1];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nGapPoint[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nGapPoint[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nVisionPoint[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nVisionPoint[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nInspectDir[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nInspectDir[i + 1];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bZ_Ctrl[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bZ_Ctrl[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dWeight_Ratio[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dWeight_Ratio[i + 1];
		}

		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount 
			= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount - 1;

		DataUpdate_Recipe_Line(nPatternNum);
	}
	else if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
	{
		if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount == 1)
		{
			return;
		}

		int nSelRawNoMax = 0;
		nSelRawNoMax = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount - 1;

		{
			for (int i = 0; i < m_SelRawNo ; i++)
			{
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_X[i]
						= atof(m_ctrlListTeach.GetItemText(i, 1));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Y[i]
						= atof(m_ctrlListTeach.GetItemText(i, 2));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Z[i]
						= atof(m_ctrlListTeach.GetItemText(i, 3));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_X[i]
						= atof(m_ctrlListTeach.GetItemText(i, 4));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Y[i]
						= atof(m_ctrlListTeach.GetItemText(i, 5));


				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Z[i]
						= atof(m_ctrlListTeach.GetItemText(i, 6));

				if(m_ctrlListTeach.GetItemText(i, 7) == _T("ON"))
				{	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[i]	= TRUE;	}
				else
				{	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[i]	= FALSE;}

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.Delay_Time[i]
						= atof(m_ctrlListTeach.GetItemText(i, 8));
			}

			for (int i = m_SelRawNo; i <= nSelRawNoMax-1; i++)
			{
				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_X[i]
				= atof(m_ctrlListTeach.GetItemText(i+1, 1));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Y[i]
				= atof(m_ctrlListTeach.GetItemText(i+1, 2));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Z[i]
				= atof(m_ctrlListTeach.GetItemText(i+1, 3));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_X[i]
				= atof(m_ctrlListTeach.GetItemText(i+1, 4));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Y[i]
				= atof(m_ctrlListTeach.GetItemText(i+1, 5));

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Z[i]
				= atof(m_ctrlListTeach.GetItemText(i+1, 6));

				if(m_ctrlListTeach.GetItemText(i+1, 7) == _T("ON"))
				{	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[i]	= TRUE;	}
				else
				{	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[i]	= FALSE;}

				g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.Delay_Time[i]
				= atof(m_ctrlListTeach.GetItemText(i+1, 8));
			}

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount 
				= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount -1;
		}

		DataUpdate_Recipe_Point(nPatternNum);
		// UserData 내의 Count 변수 갱신 필요
		//DataCount_Gap_Point_Dot();
		//DataUpdate_Gap_Point_Dot();
	}

	m_SelRawNo = -1;

	return;
}

//void CDlg_FileRecipeDraw::ClickEbtnViewREditRefresh()
//{
//	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
//	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
//	{	/*Set_PointDrawRefresh();*/		}
//	else if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
//	{	Set_LineDrawRefresh();		}
//}

void CDlg_FileRecipeDraw::ClickEbtnViewREditLoad()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Load Recipe Data ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
		return;
	}

	g_pDevice_LogCtrl->SaveLog(HEAD_A, LOG_USER, BTN_START, _T("Dlg_FileRecipeDraw"), _T("Load Recipe"));

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	if( !pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE) ) 
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe File Read Error"));

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = _T("Recipe File Read Error");
		Dlg_MessageBox.DoModal();

		return;
	}
	m_ctrlListTeach.DeleteAllItems();


	int nPatternNum = m_nCurrentPatternNo;

	CString strTemp = "";

	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dPathWeight[m_nCurrentPatternNo]);
	SetDlgItemText(IDC_ELBL_PATH_WEIGHT, strTemp);

	//CIPG 본딩 GAP POS//
	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
	{
		DataUpdate_Recipe_Point(m_nCurrentPatternNo);
		// UserData 내의 Count 변수 갱신 필요
		DataCount_Gap_Point_Dot();
		DataUpdate_Gap_Point_Dot();
	}
	else if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
	{
		DataUpdate_Recipe_Line(m_nCurrentPatternNo);
	}


	m_bTeachChanged = TRUE;
	g_pDevice_LogCtrl->SaveLog(HEAD_A, LOG_USER, BTN_END, _T("Dlg_FileRecipeDraw"), _T("Load Recipe"));
}

void CDlg_FileRecipeDraw::ClickEbtnViewREditSave()
{
	g_pDevice_LogCtrl->SaveLog(HEAD_A, LOG_USER, BTN_START, _T("Dlg_FileRecipeDraw"), _T("Save Pattern"));

	//무조건 하자//
	m_bTeachChanged = TRUE;

	if(m_bTeachChanged == TRUE)
	{
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Save Changed Recipe data ?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
		{
			return;
		}
	}
	else
	{
		return;
	}

	SaveRecipeData();
}

void CDlg_FileRecipeDraw::ClickElblPatternCopyFrom()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_PATTERN_COPY_FROM, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
		COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

		if(pDoc->m_TesterRecipe.Recipe_Information.nTotalPatternNo < atoi(m_Dlg_TenKey.m_strNewData))
		{
			return;
		}

		CString str = _T("");
		str.Format("%d", atoi(m_Dlg_TenKey.m_strNewData));
		SetDlgItemText(IDC_ELBL_PATTERN_COPY_FROM, str);
	}
}

void CDlg_FileRecipeDraw::ClickElblPatternCopyTo()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_PATTERN_COPY_TO, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
		COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

		if(pDoc->m_TesterRecipe.Recipe_Information.nTotalPatternNo < atoi(m_Dlg_TenKey.m_strNewData))
		{
			return;
		}

		CString str = _T("");
		str.Format("%d", atoi(m_Dlg_TenKey.m_strNewData));
		SetDlgItemText(IDC_ELBL_PATTERN_COPY_TO, str);
	}
}

void CDlg_FileRecipeDraw::ClickElblXshift()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_XSHIFT, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		CString str = _T("");
		str.Format("%.3f", atof(m_Dlg_TenKey.m_strNewData));
		SetDlgItemText(IDC_ELBL_XSHIFT, str);
	}
}

void CDlg_FileRecipeDraw::ClickElblYshift()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_YSHIFT, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		CString str = _T("");
		str.Format("%.3f", atof(m_Dlg_TenKey.m_strNewData));
		SetDlgItemText(IDC_ELBL_YSHIFT, str);
	}
}

void CDlg_FileRecipeDraw::ClickElblZshift()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_ZSHIFT, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		CString str = _T("");
		str.Format("%.3f", atof(m_Dlg_TenKey.m_strNewData));
		SetDlgItemText(IDC_ELBL_ZSHIFT, str);
	}
}


void CDlg_FileRecipeDraw::ClickElblLaserPosiX()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_LASER_POSI_X, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		CString str = _T("");
		str.Format("%.3f", atof(m_Dlg_TenKey.m_strNewData));
		SetDlgItemText(IDC_ELBL_LASER_POSI_X, str);
	}
}

void CDlg_FileRecipeDraw::ClickElblLaserPosiY()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_LASER_POSI_Y, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		CString str = _T("");
		str.Format("%.3f", atof(m_Dlg_TenKey.m_strNewData));
		SetDlgItemText(IDC_ELBL_LASER_POSI_Y, str);
	}
}

void CDlg_FileRecipeDraw::ClickElblLaserPosiZ()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_LASER_POSI_Z, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		CString str = _T("");
		str.Format("%.3f", atof(m_Dlg_TenKey.m_strNewData));
		SetDlgItemText(IDC_ELBL_LASER_POSI_Z, str);
	}
}

void CDlg_FileRecipeDraw::ClickElblPathWeight()
{
	CDlg_TenKey m_Dlg_TenKey;
	GetDlgItemText(IDC_ELBL_PATH_WEIGHT, m_Dlg_TenKey.m_strOldData); // _T("");
	if(m_Dlg_TenKey.DoModal() == IDOK) 
	{
		CString str = _T("");
		str.Format("%.3f", atof(m_Dlg_TenKey.m_strNewData));
		SetDlgItemText(IDC_ELBL_PATH_WEIGHT, str);
	}
}

void CDlg_FileRecipeDraw::ClickEbtnPatternNumUp()
{
	//위로 진행
	{
		if(m_nCurrentPatternNo != 0)
			m_nCurrentPatternNo = m_nCurrentPatternNo -1;
	}

	m_comboPatternNo.SetCurSel(m_nCurrentPatternNo);

	CString strTemp = "";

	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dPathWeight[m_nCurrentPatternNo]);
	SetDlgItemText(IDC_ELBL_PATH_WEIGHT, strTemp);

	//CIPG 본딩 GAP POS//
	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
	{
		DataUpdate_Recipe_Point(m_nCurrentPatternNo);
		// UserData 내의 Count 변수 갱신 필요
		//DataCount_Gap_Point_Dot();
		DataUpdate_Gap_Point_Dot();
	}
	else if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
	{
		DataUpdate_Recipe_Line(m_nCurrentPatternNo);
	}
}

void CDlg_FileRecipeDraw::ClickEbtnPatternNumDown()
{
	//아래로 진행
	{
		if(m_nCurrentPatternNo != g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo-1) //이거 이상..현재 head의 pattern no로 대체 필요...//
			m_nCurrentPatternNo = m_nCurrentPatternNo +1;
	}

	m_comboPatternNo.SetCurSel(m_nCurrentPatternNo);

	CString strTemp = "";

	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dPathWeight[m_nCurrentPatternNo]);
	SetDlgItemText(IDC_ELBL_PATH_WEIGHT, strTemp);

	//CIPG 본딩 GAP POS//
	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
	{
		DataUpdate_Recipe_Point(m_nCurrentPatternNo);
		// UserData 내의 Count 변수 갱신 필요
		//DataCount_Gap_Point_Dot();
		DataUpdate_Gap_Point_Dot();
	}
	else if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
	{
		DataUpdate_Recipe_Line(m_nCurrentPatternNo);
	}
}

void CDlg_FileRecipeDraw::SaveRecipeData()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	int nPatternNum = m_nCurrentPatternNo;

	pDoc->m_TesterRecipe.Recipe_Information = g_pDevice_UserData->m_TesterRecipe.Recipe_Information;

	pDoc->m_TesterRecipe.Head_Information[nPatternNum] = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum];


	for (int nDottingCount = 0; nDottingCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount; nDottingCount++)
	{
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_X[nDottingCount]		= atof(m_ctrlListTeach.GetItemText(nDottingCount, 1));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Y[nDottingCount]		= atof(m_ctrlListTeach.GetItemText(nDottingCount, 2));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dSpeed_Z[nDottingCount]		= atof(m_ctrlListTeach.GetItemText(nDottingCount, 3));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_X[nDottingCount]		= atof(m_ctrlListTeach.GetItemText(nDottingCount, 4));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Y[nDottingCount]		= atof(m_ctrlListTeach.GetItemText(nDottingCount, 5));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_Z[nDottingCount]		= atof(m_ctrlListTeach.GetItemText(nDottingCount, 6));

		if(m_ctrlListTeach.GetItemText(nDottingCount, 7) == _T("ON"))
		{	pDoc->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[nDottingCount]	= TRUE;	}
		else
		{	pDoc->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.bDispEnablePoint[nDottingCount]	= FALSE;	}
		
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.Delay_Time[nDottingCount]		= atof(m_ctrlListTeach.GetItemText(nDottingCount, 8));
	}
//smkang 220711 해당 패턴만 저장되도록 수정
//	for (int nPatternCount = 0; nPatternCount <g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.nDottingCount; nPatternCount++)
//	{
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Point_Data.dPos_ZAfterPullUp = atof(m_ctrlListTeach.GetItemText(m_ctrlListTeach.GetItemCount()-1, 9));
//	}

	for (int nLineCount = 0; nLineCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount; nLineCount++)
	{
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Z_First[nLineCount]	= atof(m_ctrlListTeach.GetItemText(nLineCount, 1));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Z[nLineCount]		= atof(m_ctrlListTeach.GetItemText(nLineCount, 8));

		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nLineCount]		= atof(m_ctrlListTeach.GetItemText(nLineCount, 2));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nLineCount]		= atof(m_ctrlListTeach.GetItemText(nLineCount, 3));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Line[nLineCount]	= atof(m_ctrlListTeach.GetItemText(nLineCount, 7));

		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bShot[nLineCount]		= atoi(m_ctrlListTeach.GetItemText(nLineCount, 9));

		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_X[nLineCount]		= atof(m_ctrlListTeach.GetItemText(nLineCount, 4));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_Y[nLineCount]		= atof(m_ctrlListTeach.GetItemText(nLineCount, 5));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Angle[nLineCount]		= atof(m_ctrlListTeach.GetItemText(nLineCount, 6));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nCirInter[nLineCount]			= atoi(m_ctrlListTeach.GetItemText(nLineCount, 10));

		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nGapPoint[nLineCount]			= atoi(m_ctrlListTeach.GetItemText(nLineCount, 11));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nVisionPoint[nLineCount]			= atoi(m_ctrlListTeach.GetItemText(nLineCount, 12));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nInspectDir[nLineCount]			= atoi(m_ctrlListTeach.GetItemText(nLineCount, 13));	

		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bZ_Ctrl[nLineCount]		= atoi(m_ctrlListTeach.GetItemText(nLineCount, 14));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dWeight_Ratio[nLineCount]	= atof(m_ctrlListTeach.GetItemText(nLineCount, 15));

	}

	CString str;
	double dPatternLength = 0.0;

	dPatternLength = PatternLength(m_nCurrentPatternNo);

	GetDlgItemText(IDC_ELBL_PATH_WEIGHT, str);
	pDoc->m_TesterRecipe.Recipe_Information.dPathWeight[nPatternNum] = atof(str);

	double dTempPathTime = 0.0;
	double dTempPathSpeed = 0.0;

	//CIPG 본딩 GAP POS//
	GetDlgItemText(IDC_ELBL_LASER_POSI_X, str);
	//pDoc->m_TesterRecipe.Recipe_Information.dGapPos_X[nPatternNum] = atof(str);
	pDoc->m_TesterRecipe.Head_Information[nPatternNum].Gap_Data_Dot.dPos_X[0] = atof(str);

	GetDlgItemText(IDC_ELBL_LASER_POSI_Y, str);
	//pDoc->m_TesterRecipe.Recipe_Information.dGapPos_Y[nPatternNum] = atof(str);
	pDoc->m_TesterRecipe.Head_Information[nPatternNum].Gap_Data_Dot.dPos_Y[0] = atof(str);

	GetDlgItemText(IDC_ELBL_LASER_POSI_Z, str);
	//pDoc->m_TesterRecipe.Recipe_Information.dGapPos_Z[nPatternNum] = atof(str);
	pDoc->m_TesterRecipe.Head_Information[nPatternNum].Gap_Data_Dot.dPos_Z[0] = atof(str);

	// 현재 패턴의 레이져 사용 유무
	GetDlgItemText(IDC_EBTN_LASER_USE_ENABLE, str);
	if(str == _T("Disable"))
	{	pDoc->m_TesterRecipe.Head_Information[nPatternNum].Gap_Data_Dot.bGapDisable[0] = TRUE;	}
	else
	{	pDoc->m_TesterRecipe.Head_Information[nPatternNum].Gap_Data_Dot.bGapDisable[0] = FALSE;	}

	// 현재 패턴의 사용 유무
	GetDlgItemText(IDC_EBTN_PATTERN_USE_ENABLE, str);
	if(str == _T("Disable"))
	{	pDoc->m_TesterRecipe.Recipe_Information.bPatternDisable[nPatternNum] = TRUE;	}
	else
	{	pDoc->m_TesterRecipe.Recipe_Information.bPatternDisable[nPatternNum] = FALSE;	}



	if( !pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE))
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file save error"));

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = _T("Recipe file save error");
		Dlg_MessageBox.DoModal();

		return;
	}

	if( !pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
	{
		g_critical_Changing_data.Unlock();
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Recipe file read Error"));

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = _T("Recipe file read Error");
		Dlg_MessageBox.DoModal();

	}
	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Point)
	{
		DataUpdate_Recipe_Point(m_nCurrentPatternNo);
		// UserData 내의 Count 변수 갱신 필요
		DataCount_Gap_Point_Dot();
		DataUpdate_Gap_Point_Dot();
	}
	else if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
	{
		DataUpdate_Recipe_Line(m_nCurrentPatternNo);
	}

	g_pDevice_UserData->Get_Position_Table_of_Tray();

	m_bTeachChanged = FALSE;
	g_pDevice_LogCtrl->SaveLog(HEAD_A, LOG_USER, BTN_END, _T("Dlg_FileRecipeDraw"), _T("Save Recipe"));
}
void CDlg_FileRecipeDraw::ClickEbtnLaserUseEnable()
{
	CString str = _T("");

	GetDlgItemText(IDC_EBTN_LASER_USE_ENABLE, str);
	if(str == _T("Disable"))
	{	
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nCurrentPatternNo].Gap_Data_Dot.bGapDisable[0] = FALSE;
		SetDlgItemText(IDC_EBTN_LASER_USE_ENABLE, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_EBTN_LASER_USE_ENABLE))->SetBackColor(LIGHTSTEELBLUE);

		((CBtnEnh*)GetDlgItem(IDC_ELBL_LASER_POSI_X))->SetEnabled(TRUE);
		((CBtnEnh*)GetDlgItem(IDC_ELBL_LASER_POSI_Y))->SetEnabled(TRUE);
		((CBtnEnh*)GetDlgItem(IDC_ELBL_LASER_POSI_Z))->SetEnabled(TRUE);
	}
	else
	{	
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nCurrentPatternNo].Gap_Data_Dot.bGapDisable[0] = TRUE;
		SetDlgItemText(IDC_EBTN_LASER_USE_ENABLE, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_EBTN_LASER_USE_ENABLE))->SetBackColor(ORANGERED);

		((CBtnEnh*)GetDlgItem(IDC_ELBL_LASER_POSI_X))->SetEnabled(FALSE);
		((CBtnEnh*)GetDlgItem(IDC_ELBL_LASER_POSI_Y))->SetEnabled(FALSE);
		((CBtnEnh*)GetDlgItem(IDC_ELBL_LASER_POSI_Z))->SetEnabled(FALSE);
	}

	m_bTeachChanged = TRUE;
}

void CDlg_FileRecipeDraw::ClickEbtnPatternUseEnable()
{
	CString str = _T("");

	GetDlgItemText(IDC_EBTN_PATTERN_USE_ENABLE, str);
	if(str == _T("Disable"))
	{	
		g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bPatternDisable[m_nCurrentPatternNo] = FALSE;
		SetDlgItemText(IDC_EBTN_PATTERN_USE_ENABLE, _T("Enable"));
		((CBtnEnh*)GetDlgItem(IDC_EBTN_PATTERN_USE_ENABLE))->SetBackColor(LIGHTSTEELBLUE);
	}
	else
	{	
		g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bPatternDisable[m_nCurrentPatternNo] = TRUE;
		SetDlgItemText(IDC_EBTN_PATTERN_USE_ENABLE, _T("Disable"));
		((CBtnEnh*)GetDlgItem(IDC_EBTN_PATTERN_USE_ENABLE))->SetBackColor(ORANGERED);
	}

	m_bTeachChanged = TRUE;
}
