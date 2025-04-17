// Dlg_FileDataSelect.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Dlg_FileDataSelect.h"

#include "Dlg_FileRecipeChange.h"
#include "Dlg_FileRecipeDraw.h"
#include "Dlg_DataSystemManager.h"
#include "Dlg_DataMotorVel.h"
#include "Dlg_DataJogVel.h"

// CDlg_FileDataSelect 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_FileDataSelect, CDialog)

CDlg_FileDataSelect::CDlg_FileDataSelect(CWnd* pParent /*=NULL*/)
: CDialog(CDlg_FileDataSelect::IDD, pParent)
{

}

CDlg_FileDataSelect::~CDlg_FileDataSelect()
{
}

void CDlg_FileDataSelect::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_FileDataSelect, CDialog)
END_MESSAGE_MAP()


// CDlg_FileDataSelect 메시지 처리기입니다.
BEGIN_EVENTSINK_MAP(CDlg_FileDataSelect, CDialog)
	ON_EVENT(CDlg_FileDataSelect, IDC_EBTN_MENU_DATA_SELECT_MODEL, DISPID_CLICK, CDlg_FileDataSelect::ClickEbtnMenuDataSelectModel, VTS_NONE)
	ON_EVENT(CDlg_FileDataSelect, IDC_EBTN_MENU_DATA_SELECT_MODELDATA, DISPID_CLICK, CDlg_FileDataSelect::ClickEbtnMenuDataSelectModeldata, VTS_NONE)
	ON_EVENT(CDlg_FileDataSelect, IDC_EBTN_MENU_MODEL_SELECT_CLOSE, DISPID_CLICK, CDlg_FileDataSelect::ClickEbtnMenuModelSelectClose, VTS_NONE)
	ON_EVENT(CDlg_FileDataSelect, IDC_EBTN_MENU_DATA_SELECT_SYSTEM_MANAGER, DISPID_CLICK, CDlg_FileDataSelect::ClickEbtnMenuDataSelectSystemManager, VTS_NONE)
	ON_EVENT(CDlg_FileDataSelect, IDC_EBTN_MENU_DATA_SELECT_MOTOR_VEL, DISPID_CLICK, CDlg_FileDataSelect::ClickEbtnMenuDataSelectMotorVel, VTS_NONE)
	ON_EVENT(CDlg_FileDataSelect, IDC_EBTN_MENU_DATA_SELECT_JOG_VEL, DISPID_CLICK, CDlg_FileDataSelect::ClickEbtnMenuDataSelectJogVel, VTS_NONE)
END_EVENTSINK_MAP()


BOOL CDlg_FileDataSelect::OnInitDialog()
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

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_FileDataSelect::PreTranslateMessage(MSG* pMsg)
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

void CDlg_FileDataSelect::ClickEbtnMenuModelSelectClose()
{
	g_prcMain.m_bAutoDlg = TRUE;

	OnCancel();
}

void CDlg_FileDataSelect::ClickEbtnMenuDataSelectModel()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_DATA_SELECT"),_T("Recipe Change"));

	CDlg_FileRecipeChange Dlg_FileRecipeChange;
	Dlg_FileRecipeChange.DoModal();
}

void CDlg_FileDataSelect::ClickEbtnMenuDataSelectModeldata()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_DATA_SELECT"),_T("Recipe Doting Info"));

	CDlg_FileRecipeDraw Dlg_FileRecipeDraw;
	Dlg_FileRecipeDraw.m_iHeadNo = HEAD_A;
	Dlg_FileRecipeDraw.DoModal();
}

void CDlg_FileDataSelect::ClickEbtnMenuDataSelectSystemManager()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_DATA_SELECT"),_T("System Manager"));

	CDlg_DataSystemManager Dlg_DataSystemManager;
	Dlg_DataSystemManager.DoModal();
}

void CDlg_FileDataSelect::ClickEbtnMenuDataSelectMotorVel()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_DATA_SELECT"),_T("Motor Velocity"));

	CDlg_DataMotorVel Dlg_DataMotorVel;
	Dlg_DataMotorVel.DoModal();
}

void CDlg_FileDataSelect::ClickEbtnMenuDataSelectJogVel()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_DATA_SELECT"),_T("Jog Velocity"));

	CDlg_DataJogVel Dlg_DataJogVel;
	Dlg_DataJogVel.DoModal();
}
