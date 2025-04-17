// Dlg_FileRunModeSelect.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Dlg_FileRunModeSelect.h"


// CDlg_FileRunModeSelect 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_FileRunModeSelect, CDialog)

CDlg_FileRunModeSelect::CDlg_FileRunModeSelect(CWnd* pParent /*=NULL*/)
: CDialog(CDlg_FileRunModeSelect::IDD, pParent)
{

}

CDlg_FileRunModeSelect::~CDlg_FileRunModeSelect()
{
}

void CDlg_FileRunModeSelect::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_FileRunModeSelect, CDialog)
END_MESSAGE_MAP()


// CDlg_FileRunModeSelect 메시지 처리기입니다.
BEGIN_EVENTSINK_MAP(CDlg_FileRunModeSelect, CDialog)
	ON_EVENT(CDlg_FileRunModeSelect, IDC_EBTN_MENU_RUN_MODE_AUTO, DISPID_CLICK, CDlg_FileRunModeSelect::ClickEbtnMenuRunMode, VTS_NONE)
	ON_EVENT(CDlg_FileRunModeSelect, IDC_EBTN_MENU_RUN_MODE_PASS_1, DISPID_CLICK, CDlg_FileRunModeSelect::ClickEbtnMenuRunMode, VTS_NONE)
	ON_EVENT(CDlg_FileRunModeSelect, IDC_EBTN_MENU_RUN_MODE_PASS_2, DISPID_CLICK, CDlg_FileRunModeSelect::ClickEbtnMenuRunMode, VTS_NONE)
	ON_EVENT(CDlg_FileRunModeSelect, IDC_EBTN_MENU_RUN_MODE_DRY, DISPID_CLICK, CDlg_FileRunModeSelect::ClickEbtnMenuRunMode, VTS_NONE)
	ON_EVENT(CDlg_FileRunModeSelect, IDC_EBTN_MENU_RUN_MODE_DISP_TEST, DISPID_CLICK, CDlg_FileRunModeSelect::ClickEbtnMenuRunMode, VTS_NONE)
	ON_EVENT(CDlg_FileRunModeSelect, IDC_EBTN_MENU_RUN_MODE_SELECT_CLOSE, DISPID_CLICK, CDlg_FileRunModeSelect::ClickEbtnMenuRunModeSelectClose, VTS_NONE)
END_EVENTSINK_MAP()

void CDlg_FileRunModeSelect::ClickEbtnMenuRunModeSelectClose()
{
	g_prcMain.m_bAutoDlg = TRUE;

	OnCancel();
}

BOOL CDlg_FileRunModeSelect::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rectClient;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());
	if (pView != NULL)
	{	
		((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);
		SetWindowPos(NULL, rectClient.left+200, rectClient.top+150, 0, 0, SWP_NOSIZE);
	}

	//GetDlgItem(IDC_EBTN_MENU_RUN_MODE_AUTO)->


	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_FileRunModeSelect::PreTranslateMessage(MSG* pMsg)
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

void CDlg_FileRunModeSelect::ClickEbtnMenuRunMode()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_EBTN_MENU_RUN_MODE_AUTO:	
		{	
			g_prcMain.m_nRunMode = RUN_AUTO;
			pView->GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE)->SetWindowText(_T("Auto Run"));

			g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Mode Select : Auto Run. is started by User"));
		}	
		break;
	case IDC_EBTN_MENU_RUN_MODE_PASS_1:	// Set 투입, 설정 시간 이후 무조건 양품 배출.
		{	
			g_prcMain.m_nRunMode = RUN_PASS_WITH_LASER;
			pView->GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE)->SetWindowText(_T("Pass Run (with Laser)"));

			g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Mode Select : Pass Run (with Laser). is started by User"));
		}	
		break;
	case IDC_EBTN_MENU_RUN_MODE_PASS_2:
		{	
			g_prcMain.m_nRunMode = RUN_PASS_NO_LASER;
			pView->GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE)->SetWindowText(_T("Pass Run (No Laser)"));

			g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Mode Select : Pass Run (No Laser). is started by User"));
		}	
		break;
	case IDC_EBTN_MENU_RUN_MODE_DRY:	// Set 없는 상태로 Sinulation 동작 진행	
		{	
			g_prcMain.m_nRunMode = RUN_DRY;
			pView->GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE)->SetWindowText(_T("Dry Run"));

			g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Mode Select : Dry Run. is started by User"));
		}	
		break;
	case IDC_EBTN_MENU_RUN_MODE_DISP_TEST:
		{	
			g_prcMain.m_nRunMode = RUN_DISP_TEST;
			pView->GetDlgItem(IDC_EBTN_VIEW_AUTO_MODE)->SetWindowText(_T("Disp Run (Weight)"));
		
			g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("Mode Select : Disp Run (Weight). is started by User"));
		}	
		break;

	default:
		return;
	}
}