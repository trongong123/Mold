// Dlg_FileRecipePathGragh.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_FileRecipePathGragh.h"
#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "Dlg_FileRecipeDraw.h"

// CDlg_FileRecipePathGragh 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_FileRecipePathGragh, CDialog)

CDlg_FileRecipePathGragh::CDlg_FileRecipePathGragh(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_FileRecipePathGragh::IDD, pParent)
	, m_CResize(0)
	, m_CShift_X(0)
	, m_CShift_Y(0)
{

}

CDlg_FileRecipePathGragh::~CDlg_FileRecipePathGragh()
{
}

void CDlg_FileRecipePathGragh::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_FileRecipePathGragh, CDialog)
	ON_WM_PAINT()

END_MESSAGE_MAP()


// CDlg_FileRecipePathGragh 메시지 처리기입니다.

BOOL CDlg_FileRecipePathGragh::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	m_CResize = ((CDlg_FileRecipeDraw*)GetParent())->m_Resize;
	m_CShift_X = ((CDlg_FileRecipeDraw*)GetParent())->m_Shift_X;
	m_CShift_Y = ((CDlg_FileRecipeDraw*)GetParent())->m_Shift_Y;

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CDlg_FileRecipePathGragh::OnPaint()	//Path Graph, dsjung
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	CPaintDC path(this); // device context for painting
	CPen pen_Path(PS_SOLID, 2, RGB(0,0,0));	//Black
	CPen pen_Gap(PS_SOLID, 2, RGB(237,24,64));	//TOP
	CPen pen_Vision(PS_SOLID, 2, RGB(0,125,195));	//Blue

	CBrush brush_Path(RGB(0,0,0));
	CBrush brush_Gap(RGB(237,24,64));
	CBrush brush_Vision(RGB(0,125,195));


	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.
	int nPatternNum = 0;
	float nXMin = 0;
	float nXMax = 0;
	float nYMin = 0;
	float nYMax = 0;

	float Y_Start_Pos = 0;
	int nCurrentPatternNum = ((CDlg_FileRecipeDraw*)GetParent())->m_nCurrentPatternNo;

	m_CResize = ((CDlg_FileRecipeDraw*)GetParent())->m_Resize;
	m_CShift_X = ((CDlg_FileRecipeDraw*)GetParent())->m_Shift_X;
	m_CShift_Y = ((CDlg_FileRecipeDraw*)GetParent())->m_Shift_Y;

	for(nPatternNum=0; nPatternNum < pDoc->m_TesterRecipe.Recipe_Information.nTotalPatternNo; nPatternNum++)
	{
		for (int nLineCount = 0; nLineCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount; nLineCount++)
		{
			if(nPatternNum == nCurrentPatternNum)	//실시간 업데이트
			{
				if(atof(((CDlg_FileRecipeDraw*)GetParent())->m_ctrlListTeach.GetItemText(nLineCount, 2)) <= nXMin)
					nXMin = atof(((CDlg_FileRecipeDraw*)GetParent())->m_ctrlListTeach.GetItemText(nLineCount, 2));
				if(atof(((CDlg_FileRecipeDraw*)GetParent())->m_ctrlListTeach.GetItemText(nLineCount, 2)) >= nXMax)
					nXMax = atof(((CDlg_FileRecipeDraw*)GetParent())->m_ctrlListTeach.GetItemText(nLineCount, 2));
				if(atof(((CDlg_FileRecipeDraw*)GetParent())->m_ctrlListTeach.GetItemText(nLineCount, 3)) <= nYMin)
					nYMin = atof(((CDlg_FileRecipeDraw*)GetParent())->m_ctrlListTeach.GetItemText(nLineCount, 3));
				if(atof(((CDlg_FileRecipeDraw*)GetParent())->m_ctrlListTeach.GetItemText(nLineCount, 3)) >= nYMax)
					nYMax = atof(((CDlg_FileRecipeDraw*)GetParent())->m_ctrlListTeach.GetItemText(nLineCount, 3));
			}
			else
			{
				if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nLineCount] <= nXMin)
					nXMin = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nLineCount];
				if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nLineCount] >= nXMax)
					nXMax = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nLineCount];
				if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nLineCount] <= nYMin)
					nYMin = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nLineCount];
				if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nLineCount] >= nYMax)
					nYMax = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nLineCount];
			}
		}
	}
	//Offset
	if(nXMin<0)
		nXMin -= 10;
	else
		nXMin -= nXMin-10;

	if(nYMin<0)
		nYMin -= 20;
	else
		nYMin -= nYMin-20;

	Y_Start_Pos = (abs(nYMax) + abs(nYMin))*m_CResize + 20;


	path.MoveTo((g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[0] - nXMin + m_CShift_X)*m_CResize, Y_Start_Pos - (g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[0] - nYMin + m_CShift_Y)*m_CResize);	//Default 1st POS Move

	for(nPatternNum=0; nPatternNum < pDoc->m_TesterRecipe.Recipe_Information.nTotalPatternNo; nPatternNum++)
	{
		for (int nLineCount = 0; nLineCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount; nLineCount++)
		{
			//DATA Calcuate
			double dDisplay_Pos_X = 0.0;
			double dDisplay_Pos_Y = 0.0;
			int nVision_Flag = 0;
			int nGap_Flag = 0;
			if(nPatternNum == nCurrentPatternNum)//실시간 업데이트
			{
				dDisplay_Pos_X = (atof(((CDlg_FileRecipeDraw*)GetParent())->m_ctrlListTeach.GetItemText(nLineCount, 2)) - nXMin + m_CShift_X)*m_CResize;
				dDisplay_Pos_Y = Y_Start_Pos - (atof(((CDlg_FileRecipeDraw*)GetParent())->m_ctrlListTeach.GetItemText(nLineCount, 3)) - nYMin + m_CShift_Y)*m_CResize;
				nVision_Flag = atoi(((CDlg_FileRecipeDraw*)GetParent())->m_ctrlListTeach.GetItemText(nLineCount, 12));
				nGap_Flag = atoi(((CDlg_FileRecipeDraw*)GetParent())->m_ctrlListTeach.GetItemText(nLineCount, 11));
			}
			else
			{
				dDisplay_Pos_X = (g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nLineCount] - nXMin + m_CShift_X)*m_CResize;
				dDisplay_Pos_Y = Y_Start_Pos - (g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nLineCount] - nYMin + m_CShift_Y)*m_CResize;	
				nVision_Flag = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nVisionPoint[nLineCount];
				nGap_Flag = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nGapPoint[nLineCount];
			}

			//Path
			path.SelectObject(&pen_Path);
			path.SelectObject(&brush_Path);
			if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bShot[nLineCount])
				path.LineTo(dDisplay_Pos_X, dDisplay_Pos_Y);
			else
				path.MoveTo(dDisplay_Pos_X, dDisplay_Pos_Y);

			//Vision
			path.SelectObject(&pen_Vision);
			path.SelectObject(&brush_Vision);			
			if(nVision_Flag)
				path.Rectangle(dDisplay_Pos_X-5,dDisplay_Pos_Y-5,dDisplay_Pos_X+5,dDisplay_Pos_Y+5);

			//Gap
			path.SelectObject(&pen_Gap);
			path.SelectObject(&brush_Gap);			
			if(nGap_Flag)
				path.Ellipse(dDisplay_Pos_X-3,dDisplay_Pos_Y-3,dDisplay_Pos_X+3,dDisplay_Pos_Y+3);
		}
	}
}