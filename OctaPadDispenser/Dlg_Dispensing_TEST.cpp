// Dlg_Dispensing_TEST.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_Dispensing_TEST.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Dlg_MessageBox_Alarm.h"
#include "Dlg_MessageBox_Normal.h"



// CDlg_Dispensing_TEST 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_Dispensing_TEST, CDialog)

CDlg_Dispensing_TEST::CDlg_Dispensing_TEST(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_Dispensing_TEST::IDD, pParent)
{

}

CDlg_Dispensing_TEST::~CDlg_Dispensing_TEST()
{
}

void CDlg_Dispensing_TEST::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDT_BAL_CURRENT_WEIGHT, m_ctrlEdtBalCurrentWeight);
	DDX_Control(pDX, IDC_EDT_BAL_CURRENT_WEIGHT2, m_ctrlEdtBalCurrentWeight1);
}


BEGIN_MESSAGE_MAP(CDlg_Dispensing_TEST, CDialog)
END_MESSAGE_MAP()


// CDlg_Dispensing_TEST 메시지 처리기입니다.
BEGIN_EVENTSINK_MAP(CDlg_Dispensing_TEST, CDialog)
//	ON_EVENT(CDlg_Dispensing_TEST, IDC_EBTN_MEASURE_CLOSE, DISPID_CLICK, CDlg_Dispensing_TEST::ClickEbtnMeasureClose, VTS_NONE)
	ON_EVENT(CDlg_Dispensing_TEST, IDC_EBTN_VIEW_BALANCE_ZERO, DISPID_CLICK, CDlg_Dispensing_TEST::ClickEbtnViewBalanceZero, VTS_NONE)
	ON_EVENT(CDlg_Dispensing_TEST, IDC_EBTN_VIEW_BALANCE_MEASURE, DISPID_CLICK, CDlg_Dispensing_TEST::ClickEbtnViewBalanceMeasure, VTS_NONE)
	ON_EVENT(CDlg_Dispensing_TEST, IDC_EBTN_VIEW_BALANCE_MEASURE2, DISPID_CLICK, CDlg_Dispensing_TEST::ClickEbtnViewBalanceMeasure2, VTS_NONE)
	ON_EVENT(CDlg_Dispensing_TEST, IDC_EBTN_VIEW_BALANCE_ZERO2, DISPID_CLICK, CDlg_Dispensing_TEST::ClickEbtnViewBalanceZero2, VTS_NONE)
END_EVENTSINK_MAP()


BOOL CDlg_Dispensing_TEST::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_Dispensing_TEST::OnInitDialog()
{
	CDialog::OnInitDialog();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_OPEN,STEP_TEMP,_T("IDD_TEACH_DISPENSING_TEST"),_T("Dispensing Test"));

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
		m_dlgJog.m_iHeadNo = 0; //m_iHeadNo;		// 현재 설정 중인 Head 번호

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


	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_Dispensing_TEST::DestroyWindow()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_CLOSE,STEP_TEMP,_T("IDD_TEACH_DISPENSING_TEST"),_T("Dispensing Test"));

// 	if(g_pDevice_UserData->m_TesterSystemOption.bSafetyBypassEnable == FALSE) 
// 	{
// 		g_pDevice_Dio->Dio_OutBitWrite(OUT_DOOR_BY_PASS, FALSE); //DOOR BY PASS
// 	}
	if(_JOG_TYPE == 0)
		m_dlgJog.DestroyWindow();
	else
		m_dlgJog2.DestroyWindow();

	return CDialog::DestroyWindow();
}


void CDlg_Dispensing_TEST::ClickEbtnViewBalanceZero()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());


	CString strTemp = _T("");

	CDlg_MessageBox Dlg_MessageBox;
	Dlg_MessageBox.strMessage = _T("Do you want to initialize the weight of the scale?      Please remove the cup and proceed.");
	Dlg_MessageBox.DoModal();


	if(Dlg_MessageBox.bMessageOK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

#if _PC_TYPE
	//Balance 현재 무게 display
	g_prcMain.nBalanceStableCnt = 0;
	g_prcMain.m_bBalanceStableFirstflag = FALSE;

	if(BALANCE_MAKER)
	{
		pView->SendData(BALANCE1_PORT,"Z"); //메틀러 "Z"
	}
	else
	{
		pView->SendData(BALANCE1_PORT,"T"); //사토리우스"T"
	}

	g_prcMain.m_dCurrentData[BALANCE1] = 0.0;

	strTemp.Format(_T("%.4f"), g_prcMain.m_dCurrentData[BALANCE1]);
	m_ctrlEdtBalCurrentWeight.SetWindowText(strTemp);	
#endif
}

void CDlg_Dispensing_TEST::ClickEbtnViewBalanceMeasure()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)pFrame->GetActiveView();

	CString strWeightDisplay = _T("");

	//Balance 현재 무게 display
	g_prcMain.nBalanceStableCnt = 0;
	g_prcMain.m_bBalanceStableFirstflag = FALSE;

	if(BALANCE_MAKER)
	{
		pView->SendData(BALANCE1_PORT,"S"); //사토리우스"P", 메틀러 "S"
	}
	else
	{
		pView->SendData(BALANCE1_PORT,"P"); //사토리우스"P", 메틀러 "S"
	}

	if(g_prcMain.m_dPreviousData[BALANCE1] != g_prcMain.m_dCurrentData[BALANCE1])
	{
		strWeightDisplay.Format(_T("%.4f"), g_prcMain.m_dCurrentData);
		m_ctrlEdtBalCurrentWeight.SetWindowText(strWeightDisplay);

		g_prcMain.m_dPreviousData[BALANCE1] = g_prcMain.m_dCurrentData[BALANCE1];
	}

}

void CDlg_Dispensing_TEST::ClickEbtnViewBalanceMeasure2()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)pFrame->GetActiveView();

	CString strWeightDisplay = _T("");

	//Balance 현재 무게 display
	g_prcMain.nBalanceStableCnt = 0;
	g_prcMain.m_bBalanceStableFirstflag = FALSE;

	if(BALANCE_MAKER)
	{
		pView->SendData(BALANCE2_PORT,"S"); //사토리우스"P", 메틀러 "S"
	}
	else
	{
		pView->SendData(BALANCE2_PORT,"P"); //사토리우스"P", 메틀러 "S"
	}

	if(g_prcMain.m_dPreviousData[BALANCE2] != g_prcMain.m_dCurrentData[BALANCE2])
	{
		strWeightDisplay.Format(_T("%.4f"), g_prcMain.m_dCurrentData);
		m_ctrlEdtBalCurrentWeight1.SetWindowText(strWeightDisplay);

		g_prcMain.m_dPreviousData[BALANCE2] = g_prcMain.m_dCurrentData[BALANCE2];
	}
}

void CDlg_Dispensing_TEST::ClickEbtnViewBalanceZero2()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());


	CString strTemp = _T("");

	CDlg_MessageBox Dlg_MessageBox;
	Dlg_MessageBox.strMessage = _T("Do you want to initialize the weight of the scale?      Please remove the cup and proceed.");
	Dlg_MessageBox.DoModal();


	if(Dlg_MessageBox.bMessageOK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

#if _PC_TYPE
	//Balance 현재 무게 display
	g_prcMain.nBalanceStableCnt = 0;
	g_prcMain.m_bBalanceStableFirstflag = FALSE;

	if(BALANCE_MAKER)
	{
		pView->SendData(BALANCE2_PORT,"Z"); //메틀러 "Z"
	}
	else
	{
		pView->SendData(BALANCE2_PORT,"T"); //사토리우스"T"
	}

	g_prcMain.m_dCurrentData[BALANCE2] = 0.0;

	strTemp.Format(_T("%.4f"), g_prcMain.m_dCurrentData[BALANCE2]);
	m_ctrlEdtBalCurrentWeight1.SetWindowText(strTemp);	
#endif
}