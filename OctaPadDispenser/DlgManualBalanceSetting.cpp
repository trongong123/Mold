// DlgManualBalanceSetting.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "DlgManualBalanceSetting.h"

#include "OctaPadDispenserView.h"
#include "OctaPadDispenserDoc.h"


// CDlgManualBalanceSetting 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlgManualBalanceSetting, CDialog)

CDlgManualBalanceSetting::CDlgManualBalanceSetting(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgManualBalanceSetting::IDD, pParent)
{

}

CDlgManualBalanceSetting::~CDlgManualBalanceSetting()
{
}

void CDlgManualBalanceSetting::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgManualBalanceSetting, CDialog)
END_MESSAGE_MAP()



BEGIN_EVENTSINK_MAP(CDlgManualBalanceSetting, CDialog)
	ON_EVENT(CDlgManualBalanceSetting, IDC_EBTN_MANUAL_BALANCE_SAVE, DISPID_CLICK, CDlgManualBalanceSetting::ClickEbtnSave, VTS_NONE)
	ON_EVENT(CDlgManualBalanceSetting, IDC_EBTN_MANUAL_BALANCE_CLOSE, DISPID_CLICK, CDlgManualBalanceSetting::ClickEbtnClose, VTS_NONE)

END_EVENTSINK_MAP()

BOOL CDlgManualBalanceSetting::PreTranslateMessage(MSG* pMsg)
{

	// Enter & ESC 키보드 입력 방지 (2015.11.26) - 김범수S
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)
		{
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CDlgManualBalanceSetting::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_bSpecIn = FALSE;

	UpdateDisplayData();
	CalculatorBalanceData(m_dCurrentMeausredata);


	return TRUE;
}

BOOL CDlgManualBalanceSetting::DestroyWindow()
{

	return CDialog::DestroyWindow();
}

void CDlgManualBalanceSetting::UpdateDisplayData()
{
	CString strTemp = _T("");

	strTemp.Format(_T("H%d"), m_iHeadNo+1);
	((CBtnEnh *)GetDlgItem(IDC_EBLB_MANUAL_BALANCE_HEAD_NAME))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dTargetWeight);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_MANUAL_BALANCE_TARGET_DATA))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), m_dCurrentMeausredata);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_MANUAL_BALANCE_MEASURE_DATA))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.dTargetShotTime);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_MANUAL_BALANCE_TARGET_TIME))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dSuctionPosition);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_MANUAL_BALANCE_OLD_DATA1))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.dShotSpeed);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_MANUAL_BALANCE_OLD_DATA2))->SetWindowText(strTemp);
}

void CDlgManualBalanceSetting::CalculatorBalanceData( double dCurData )
{
	double dDropPos	= g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dDropBasePosition;
	double dSuctionPos	= g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dSuctionPosition;
	double dTargetWeight = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dTargetWeight;
	double dTargetTime = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.dTargetShotTime;

	double dNewSuctionPos = 0.0;
	dNewSuctionPos = dDropPos - ((dDropPos-dSuctionPos)*dTargetWeight/dCurData);

	double dNewTargetTimeSpped = 0.0;
	dNewTargetTimeSpped = (dDropPos-dNewSuctionPos)/dTargetTime; 

	CString strTemp = _T("");

	strTemp.Format(_T("%.1f"), dNewSuctionPos);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_MANUAL_BALANCE_NEW_DATA1))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), dNewTargetTimeSpped);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_MANUAL_BALANCE_NEW_DATA2))->SetWindowText(strTemp);

	//SpecIn Check

	double dTargetSpecIn = dTargetWeight * g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dTargetError*0.01;

	if(fabs(dTargetWeight - dCurData) < dTargetSpecIn)
	{	((CBtnEnh *)GetDlgItem(IDC_ELBL_MANUAL_BALANCE_MEASURE_DATA))->SetBackColor(LIGHTGREEN_1);	m_bSpecIn = TRUE; }
	else
	{	((CBtnEnh *)GetDlgItem(IDC_ELBL_MANUAL_BALANCE_MEASURE_DATA))->SetBackColor(LIGHTRED);	m_bSpecIn = FALSE;	}
}

void CDlgManualBalanceSetting::ClickEbtnSave()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	CString strTemp = _T("");

	((CBtnEnh *)GetDlgItem(IDC_ELBL_MANUAL_BALANCE_NEW_DATA1))->GetWindowText(strTemp);
	pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dSuctionPosition = atof(strTemp);

	((CBtnEnh *)GetDlgItem(IDC_ELBL_MANUAL_BALANCE_NEW_DATA2))->GetWindowText(strTemp);
	pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.dShotSpeed = atof(strTemp);


	if(!pDoc->SaveRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_SPD_FILE))
	{		
		AfxMessageBox(_T("Recipe SPD Save Data Error!"));
		return;
	}

	AfxMessageBox(_T("SPD Data Save Success!!"));
}

void CDlgManualBalanceSetting::ClickEbtnClose()
{
	OnOK();
}
