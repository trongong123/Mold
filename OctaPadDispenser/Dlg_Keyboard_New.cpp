// Dlg_Keyboard_New.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MainFrm.h"
#include "OctaPadDispenser.h"
#include "OctaPadDispenserView.h"
#include "Dlg_Keyboard_New.h"


// CDlg_Keyboard_New 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_Keyboard_New, CDialog)

CDlg_Keyboard_New::CDlg_Keyboard_New(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_Keyboard_New::IDD, pParent)
{

}

CDlg_Keyboard_New::~CDlg_Keyboard_New()
{
}

void CDlg_Keyboard_New::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_Keyboard_New, CDialog)
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CDlg_Keyboard_New, CDialog)

END_EVENTSINK_MAP()


BOOL CDlg_Keyboard_New::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_Keyboard_New::OnInitDialog()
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

	return TRUE;
}

BOOL CDlg_Keyboard_New::DestroyWindow()
{
	

	return CDialog::DestroyWindow();
}
