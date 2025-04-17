// Dlg_FileIOSelect.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_FileIOSelect.h"
#include "MainFrm.h"
#include "OctaPadDispenserView.h"

#include "Dlg_HandlerDIOControl.h"
#include "Dlg_HandlerSPDDIOControl.h"


// CDlg_FileIOSelect 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_FileIOSelect, CDialog)

CDlg_FileIOSelect::CDlg_FileIOSelect(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_FileIOSelect::IDD, pParent)
{

}

CDlg_FileIOSelect::~CDlg_FileIOSelect()
{
}

void CDlg_FileIOSelect::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_FileIOSelect, CDialog)
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CDlg_FileIOSelect, CDialog)
	ON_EVENT(CDlg_FileIOSelect, IDC_EBTN_MENU_IO_SELECT_CLOSE, DISPID_CLICK, CDlg_FileIOSelect::ClickEbtnIOSelectClose, VTS_NONE)

	ON_EVENT(CDlg_FileIOSelect, IDC_EBTN_MENU_IO_SELECT_MACHINE, DISPID_CLICK, CDlg_FileIOSelect::ClickEbtnSelectMenu, VTS_NONE)
	ON_EVENT(CDlg_FileIOSelect, IDC_EBTN_MENU_IO_SELECT_SPD, DISPID_CLICK, CDlg_FileIOSelect::ClickEbtnSelectMenu, VTS_NONE)

END_EVENTSINK_MAP()

// CDlg_FileIOSelect 메시지 처리기입니다.

BOOL CDlg_FileIOSelect::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_FileIOSelect::OnInitDialog()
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


	return TRUE;
}

BOOL CDlg_FileIOSelect::DestroyWindow()
{
	return CDialog::DestroyWindow();
}

void CDlg_FileIOSelect::ClickEbtnIOSelectClose()
{
	g_prcMain.m_bAutoDlg = TRUE;

	OnCancel();
}

void CDlg_FileIOSelect::ClickEbtnSelectMenu()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_MENU_IO_SELECT_MACHINE:
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH,STEP_TEMP, _T("CDlg_FileIOSelect"), _T("CDlg_HandlerDIOControl"));

			CDlg_HandlerDIOControl Dlg_HandlerDIOControl;
			Dlg_HandlerDIOControl.DoModal();
		}
		break;
	case IDC_EBTN_MENU_IO_SELECT_SPD:
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH,STEP_TEMP, _T("CDlg_FileIOSelect"), _T("CDlg_HandlerDIOControl"));

			CDlg_HandlerSPDDIOControl Dlg_HandlerSPDDIOControl;
			Dlg_HandlerSPDDIOControl.DoModal();
		}
		break;
	default:
		break;
	}
}