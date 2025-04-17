// Dlg_Teach.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_Teach.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

// CDlg_Teach 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_Teach, CDialog)

CDlg_Teach::CDlg_Teach(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_Teach::IDD, pParent)
{

}

CDlg_Teach::~CDlg_Teach()
{
}

void CDlg_Teach::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_Teach, CDialog)
END_MESSAGE_MAP()


// CDlg_Teach 메시지 처리기입니다.

BOOL CDlg_Teach::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_Teach::OnInitDialog()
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

	Dlg_HandlerHandlerEasySetting = NULL;
	Dlg_HandlerHandlerEasySetting = (CDlg_HandlerHandlerEasySetting *)new CDlg_HandlerHandlerEasySetting;
	Dlg_HandlerHandlerEasySetting->Create(IDD_TEACH_EASY_SETTING, this);
	Dlg_HandlerHandlerEasySetting->MoveWindow(rectClient.left+3, rectClient.top+50, 1018, 615);
	Dlg_HandlerHandlerEasySetting->ShowWindow(SW_SHOW);

	Dlg_HandlerHandlerDispSetting = NULL;
	Dlg_HandlerHandlerDispSetting = (CDlg_HandlerHandlerDispSetting *)new CDlg_HandlerHandlerDispSetting;
	Dlg_HandlerHandlerDispSetting->Create(IDD_TEACH_DISP_SETTING, this);
	Dlg_HandlerHandlerDispSetting->MoveWindow(rectClient.left+3, rectClient.top+50, 1018, 630);
	Dlg_HandlerHandlerDispSetting->ShowWindow(SW_HIDE);

	Dlg_FileMechTeaching = NULL;
	Dlg_FileMechTeaching = (CDlg_FileMechTeaching *)new CDlg_FileMechTeaching;
	Dlg_FileMechTeaching->Create(IDD_MENU_FILE_MECH_TEACHING, this);
	Dlg_FileMechTeaching->MoveWindow(rectClient.left+3, rectClient.top+50, 1018, 630);
	Dlg_FileMechTeaching->ShowWindow(SW_HIDE);

	Dlg_Dispensing_TEST = NULL;
	Dlg_Dispensing_TEST = (CDlg_Dispensing_TEST *)new CDlg_Dispensing_TEST;
	Dlg_Dispensing_TEST->Create(IDD_DISPENSING_TEST, this);
	Dlg_Dispensing_TEST->MoveWindow(rectClient.left+3, rectClient.top+50, 1018, 630);
	Dlg_Dispensing_TEST->ShowWindow(SW_HIDE);

	Dlg_HandlerHandlerSPDSetting = NULL;
	Dlg_HandlerHandlerSPDSetting = (CDlg_HandlerHandlerSPDSetting *)new CDlg_HandlerHandlerSPDSetting;
	Dlg_HandlerHandlerSPDSetting->Create(IDD_TEACH_SPD_SETTING, this);
	Dlg_HandlerHandlerSPDSetting->MoveWindow(rectClient.left+3, rectClient.top+50, 1018, 630);
	Dlg_HandlerHandlerSPDSetting->ShowWindow(SW_HIDE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_Teach::DestroyWindow()
{
	if(Dlg_HandlerHandlerEasySetting != NULL)		
	{	
		Dlg_HandlerHandlerEasySetting->DestroyWindow();		
		Sleep(10);	
		delete Dlg_HandlerHandlerEasySetting;		
		Dlg_HandlerHandlerEasySetting	= NULL;	
	}

	if(Dlg_HandlerHandlerDispSetting != NULL)		
	{	
		Dlg_HandlerHandlerDispSetting->DestroyWindow();		
		Sleep(10);	
		delete Dlg_HandlerHandlerDispSetting;		
		Dlg_HandlerHandlerDispSetting	= NULL;	
	}

	if(Dlg_FileMechTeaching != NULL)		
	{	
		Dlg_FileMechTeaching->DestroyWindow();		
		Sleep(10);	
		delete Dlg_FileMechTeaching;		
		Dlg_FileMechTeaching	= NULL;	
	}

	if(Dlg_Dispensing_TEST != NULL)		
	{	
		Dlg_Dispensing_TEST->DestroyWindow();		
		Sleep(10);	
		delete Dlg_Dispensing_TEST;		
		Dlg_Dispensing_TEST	= NULL;	
	}

	if(Dlg_HandlerHandlerSPDSetting != NULL)		
	{	
		Dlg_HandlerHandlerSPDSetting->DestroyWindow();		
		Sleep(10);	
		delete Dlg_HandlerHandlerSPDSetting;		
		Dlg_HandlerHandlerSPDSetting	= NULL;	
	}

	return CDialog::DestroyWindow();
}
BEGIN_EVENTSINK_MAP(CDlg_Teach, CDialog)
	ON_EVENT(CDlg_Teach, IDC_EBTN_TEACH_POSI_SETTING, DISPID_CLICK, CDlg_Teach::ClickEbtnTeachPosiSetting, VTS_NONE)
	ON_EVENT(CDlg_Teach, IDC_EBTN_TEACH_DISP_CAL, DISPID_CLICK, CDlg_Teach::ClickEbtnTeachDispCal, VTS_NONE)
	ON_EVENT(CDlg_Teach, IDC_EBTN_TEACH_PARAM_SETTING, DISPID_CLICK, CDlg_Teach::ClickEbtnTeachParamSetting, VTS_NONE)
	ON_EVENT(CDlg_Teach, IDC_EBTN_TEACH_CLOSE, DISPID_CLICK, CDlg_Teach::ClickEbtnTeachClose, VTS_NONE)
	ON_EVENT(CDlg_Teach, IDC_EBTN_TEACH_DISP_WEIGHT, DISPID_CLICK, CDlg_Teach::ClickEbtnTeachDispWeight, VTS_NONE)
	ON_EVENT(CDlg_Teach, IDC_EBTN_TEACH_SPD_SETTING, DISPID_CLICK, CDlg_Teach::ClickEbtnTeachSPDSetting, VTS_NONE)
END_EVENTSINK_MAP()

void CDlg_Teach::ClickEbtnTeachPosiSetting()
{
	//HEAD Select 표시//
	if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE)
	{	
		//g_prcMain.m_bUseHeadSelect[NOZZLE_1] = TRUE;
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_1].SetBackColor(LIGHTGREEN);
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_1].SetForeColor(BLACK);
	}
	else
	{
		//g_prcMain.m_bUseHeadSelect[NOZZLE_1] = FALSE;
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_1].SetBackColor(DARKGRAY);
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_1].SetForeColor(LIGHTGRAY);
	}
	if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE)
	{
		//g_prcMain.m_bUseHeadSelect[NOZZLE_2] = TRUE;
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_2].SetBackColor(LIGHTGREEN);
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_2].SetForeColor(BLACK);
	}
	else
	{
		//g_prcMain.m_bUseHeadSelect[NOZZLE_2] = FALSE;
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_2].SetBackColor(DARKGRAY);
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_2].SetForeColor(LIGHTGRAY);
	}
	if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
	{
		//g_prcMain.m_bUseHeadSelect[NOZZLE_3] = TRUE;
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_3].SetBackColor(LIGHTGREEN);
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_3].SetForeColor(BLACK);
	}
	else
	{
		//g_prcMain.m_bUseHeadSelect[NOZZLE_3] = FALSE;
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_3].SetBackColor(DARKGRAY);
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_3].SetForeColor(LIGHTGRAY);
	}
	if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)
	{
		//g_prcMain.m_bUseHeadSelect[NOZZLE_4] = TRUE;
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_4].SetBackColor(LIGHTGREEN);
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_4].SetForeColor(BLACK);
	}
	else
	{	
		//g_prcMain.m_bUseHeadSelect[NOZZLE_4] = FALSE;
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_4].SetBackColor(DARKGRAY);
		Dlg_HandlerHandlerEasySetting->m_ctrlELblHeadSelect[NOZZLE_4].SetForeColor(LIGHTGRAY);
	}

	UpdateDisplayPage(GetFocus()->GetDlgCtrlID());
}

void CDlg_Teach::ClickEbtnTeachDispCal()
{
	//HEAD Select 표시//
	if(g_prcMain.m_bUseHeadSelect[NOZZLE_1] == TRUE)
	{	
		//g_prcMain.m_bUseHeadSelect[NOZZLE_1] = TRUE;
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_1].SetBackColor(LIGHTGREEN);
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_1].SetForeColor(BLACK);
	}
	else
	{
		//g_prcMain.m_bUseHeadSelect[NOZZLE_1] = FALSE;
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_1].SetBackColor(DARKGRAY);
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_1].SetForeColor(LIGHTGRAY);
	}
	if(g_prcMain.m_bUseHeadSelect[NOZZLE_2] == TRUE)
	{
		//g_prcMain.m_bUseHeadSelect[NOZZLE_2] = TRUE;
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_2].SetBackColor(LIGHTGREEN);
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_2].SetForeColor(BLACK);
	}
	else
	{
		//g_prcMain.m_bUseHeadSelect[NOZZLE_2] = FALSE;
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_2].SetBackColor(DARKGRAY);
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_2].SetForeColor(LIGHTGRAY);
	}
	if(g_prcMain.m_bUseHeadSelect[NOZZLE_3] == TRUE)
	{
		//g_prcMain.m_bUseHeadSelect[NOZZLE_3] = TRUE;
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_3].SetBackColor(LIGHTGREEN);
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_3].SetForeColor(BLACK);
	}
	else
	{
		//g_prcMain.m_bUseHeadSelect[NOZZLE_3] = FALSE;
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_3].SetBackColor(DARKGRAY);
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_3].SetForeColor(LIGHTGRAY);
	}
	if(g_prcMain.m_bUseHeadSelect[NOZZLE_4] == TRUE)
	{
		//g_prcMain.m_bUseHeadSelect[NOZZLE_4] = TRUE;
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_4].SetBackColor(LIGHTGREEN);
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_4].SetForeColor(BLACK);
	}
	else
	{	
		//g_prcMain.m_bUseHeadSelect[NOZZLE_4] = FALSE;
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_4].SetBackColor(DARKGRAY);
		Dlg_HandlerHandlerDispSetting->m_ctrlELblHeadSelect[NOZZLE_4].SetForeColor(LIGHTGRAY);
	}

	UpdateDisplayPage(GetFocus()->GetDlgCtrlID());
}

void CDlg_Teach::ClickEbtnTeachParamSetting()
{
	UpdateDisplayPage(GetFocus()->GetDlgCtrlID());
}

void CDlg_Teach::ClickEbtnTeachDispWeight()
{
	UpdateDisplayPage(GetFocus()->GetDlgCtrlID());
}

void CDlg_Teach::ClickEbtnTeachSPDSetting()
{
	UpdateDisplayPage(GetFocus()->GetDlgCtrlID());
}

void CDlg_Teach::UpdateDisplayPage(UINT nIDEvent)
{
	Dlg_HandlerHandlerEasySetting->ShowWindow(SW_HIDE);
	Dlg_HandlerHandlerDispSetting->ShowWindow(SW_HIDE);
	Dlg_FileMechTeaching->ShowWindow(SW_HIDE);
	Dlg_Dispensing_TEST->ShowWindow(SW_HIDE);
	Dlg_HandlerHandlerSPDSetting->ShowWindow(SW_HIDE);

	((CBtnEnh*)GetDlgItem(IDC_EBTN_TEACH_POSI_SETTING))->SetBackColorInterior(LIGHTBLUE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_TEACH_DISP_CAL))->SetBackColorInterior(LIGHTBLUE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_TEACH_PARAM_SETTING))->SetBackColorInterior(LIGHTBLUE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_TEACH_DISP_WEIGHT))->SetBackColorInterior(LIGHTBLUE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_TEACH_SPD_SETTING))->SetBackColorInterior(LIGHTBLUE);

	//////////////////////////////////////////////////////////////////////////
	switch(nIDEvent)
	{
	case IDC_EBTN_TEACH_POSI_SETTING:
		{
			Dlg_HandlerHandlerEasySetting->ShowWindow(SW_SHOW);
			((CBtnEnh*)GetDlgItem(IDC_EBTN_TEACH_POSI_SETTING))->SetBackColorInterior(CORNFLOWERBLUE);
		}
		break;
	case IDC_EBTN_TEACH_DISP_CAL:
		{
			Dlg_HandlerHandlerDispSetting->ShowWindow(SW_SHOW);
			((CBtnEnh*)GetDlgItem(IDC_EBTN_TEACH_DISP_CAL))->SetBackColorInterior(CORNFLOWERBLUE);
		}
		break;
	case IDC_EBTN_TEACH_PARAM_SETTING:
		{
			Dlg_FileMechTeaching->ShowWindow(SW_SHOW);
			((CBtnEnh*)GetDlgItem(IDC_EBTN_TEACH_PARAM_SETTING))->SetBackColorInterior(CORNFLOWERBLUE);
		}
		break;
	case IDC_EBTN_TEACH_DISP_WEIGHT:
		{
			Dlg_Dispensing_TEST->ShowWindow(SW_SHOW);
			((CBtnEnh*)GetDlgItem(IDC_EBTN_TEACH_DISP_WEIGHT))->SetBackColorInterior(CORNFLOWERBLUE);
		}
		break;
	case IDC_EBTN_TEACH_SPD_SETTING:
		{
			Dlg_HandlerHandlerSPDSetting->ShowWindow(SW_SHOW);
			((CBtnEnh*)GetDlgItem(IDC_EBTN_TEACH_SPD_SETTING))->SetBackColorInterior(CORNFLOWERBLUE);
		}
		break;
	default:
		break;
	}
}


void CDlg_Teach::ClickEbtnTeachClose()
{
	g_prcMain.m_bAutoDlg = TRUE;

	OnCancel();
}
