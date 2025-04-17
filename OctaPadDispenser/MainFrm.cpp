
// MainFrm.cpp : CMainFrame 클래스의 구현
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
//#include "OctaPadDispenserDoc.h"

#include "OctaPadDispenserView.h"

#include "MainFrm.h"


//#include "DefGlobal.h"
#include "Dlg_FileRecipeChange.h"
#include "Dlg_FileMechTeaching.h"
#include "Dlg_HandlerAlarmSetting.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	ON_COMMAND(ID_FILE_RECIPE, &CMainFrame::OnFileRecipe)
	ON_COMMAND(ID_FILE_TEACH, &CMainFrame::OnFileTeach)
	ON_COMMAND(ID_HANDLER_HANDLER_EASY_SETTING, &CMainFrame::OnHandlerHandlerEasySetting)
	ON_COMMAND(ID_HANDLER_HANDLER_EASY_DIO_CTRL, &CMainFrame::OnHandlerHandlereasydioctrl)
	ON_COMMAND(ID_HANDLER_DISP_SETTING, &CMainFrame::OnHandlerHandlerDispSetting)
	ON_COMMAND(ID_OPTION_ALARM_SETTING, &CMainFrame::OnOptionAlarmSetting)
	ON_WM_MOVE()
END_MESSAGE_MAP()

// CMainFrame 생성/소멸

CMainFrame::CMainFrame()
{
	// TODO: 여기에 멤버 초기화 코드를 추가합니다.
}

CMainFrame::~CMainFrame()
{
}

void CMainFrame::AppExit()
{
	CFrameWnd::OnClose();
}

//void CMainFrame::SetViewPtr(CFormView *ptrView)
//{
//	m_pCMTesterView = ptrView;
//}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CFrameWnd::PreCreateWindow(cs) )
		return FALSE;
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	//  Window 클래스 또는 스타일을 수정합니다.
#if _PC_TYPE
	cs.style = WS_OVERLAPPED | WS_POPUP;// | WS_CAPTION;// | FWS_ADDTOTITLE;
#else
	cs.style = WS_OVERLAPPED | WS_POPUP;// | WS_CAPTION | WS_THICKFRAME | WS_MAXIMIZE;// | FWS_ADDTOTITLE;
#endif
	// WS_OVERLAPPED		- 
	// WS_CAPTION			- 
	// FWS_ADDTOTITLE		- 
	// WS_THICKFRAME		- 화면 크기 조절용 Mouse 생성
	// WS_MINIMIZEBOX		- 화면 우측 상단, 다이얼로그 최소화 아이콘
	// WS_MAXIMIZE			- 화면 우측 상단, 다이얼로그 최대화 아이콘
	// WS_SYSMENU			- 화면 우측 상단, 닫기 아이콘

	if(cs.hMenu != NULL)
	{
		::DestroyMenu(cs.hMenu);
		cs.hMenu = NULL;
	}
	// Windows Size
	cs.x = 0;
	cs.y = 0;
	cs.cx = 1024;
	cs.cy = 768;

	//cs.cx = 1920;
	//cs.cy = 1045;

	return TRUE;
}

// CMainFrame 진단

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}
#endif //_DEBUG


// CMainFrame 메시지 처리기


void CMainFrame::DoEvents()
{
	MSG msg;
	while ( ::PeekMessage(&msg,NULL,0,0,PM_REMOVE) )
	{
		//if( msg.message == WM_QUIT)
		//    break;
		::TranslateMessage(&msg);
		::DispatchMessage(&msg);
	}
}

void CMainFrame::XSleep(int nDelay)
{
	LARGE_INTEGER nFreq, nCnt1, nCnt2;	
	__int64	nTime;

	QueryPerformanceFrequency(&nFreq);
	QueryPerformanceCounter(&nCnt1);

	while(1)
	{
		QueryPerformanceCounter(&nCnt2);
		nTime = ((nCnt2.QuadPart - nCnt1.QuadPart) * CLOCKS_PER_SEC) / nFreq.QuadPart;

		DoEvents();		
		Sleep(1);

		if (nDelay<=nTime) break;
	}
}

void CMainFrame::XSleep(int nDelay, BOOL *bFlag)
{
	LARGE_INTEGER nFreq, nCnt1, nCnt2;	
	__int64	nTime;

	QueryPerformanceFrequency(&nFreq);
	QueryPerformanceCounter(&nCnt1);

	while(1)
	{
		QueryPerformanceCounter(&nCnt2);
		nTime = ((nCnt2.QuadPart - nCnt1.QuadPart) * CLOCKS_PER_SEC) / nFreq.QuadPart;

		DoEvents();		
		Sleep(1);

		if (nDelay<=nTime) break;

		if (*bFlag==TRUE) break;
	}
}

void CMainFrame::OnFileRecipe()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDR_MAINFRAME"),_T("Recipe"));

	CDlg_FileRecipeChange Dlg_FileRecipeChange;
	Dlg_FileRecipeChange.DoModal();
}

void CMainFrame::OnFileTeach()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDR_MAINFRAME"),_T("Teach"));

	CDlg_FileMechTeaching Dlg_FileTeach;
	Dlg_FileTeach.DoModal();
}

void CMainFrame::OnHandlerHandlerEasySetting()
{
	// CDlg_HandlerHandlerEasySetting

	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDR_MAINFRAME"),_T("Handler Easy Setting"));

	//if (g_bflagLogin == TRUE)
	//{
		CDlg_HandlerHandlerEasySetting Dlg_HandlerHandlerEasySetting;
		Dlg_HandlerHandlerEasySetting.DoModal();

		//if(IsWindow(g_pDlgHandlerEasySetting->GetSafeHwnd())==FALSE)
		//{
		//	g_pDlgHandlerEasySetting->Create(IDD_TEACH_EASY_SETTING, this);
		//}
		//g_pDlgHandlerEasySetting->ShowWindow(SW_SHOW);
	//}	
}

void CMainFrame::OnHandlerHandlereasydioctrl()
{
	// CDlg_HandlerHandlerEasyDIOControl
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, BTN_PUSH,STEP_TEMP, _T("IDR_MAINFRAME"), _T("Handler Easy DIO Control"));

	//if (g_bflagLogin == TRUE)
	//{


	//}
	//else
	//{	AfxMessageBox(_T("Operator must Login !!!"));	}
}

void CMainFrame::OnHandlerHandlerDispSetting()
{
	// CDlg_HandlerHandlerDispSetting

	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDR_MAINFRAME"),_T("Handler Disp Setting"));

	//if (g_bflagLogin == TRUE)
	//{
		CDlg_HandlerHandlerDispSetting Dlg_HandlerHandlerDispSetting;
		Dlg_HandlerHandlerDispSetting.DoModal();

		//if(IsWindow(g_pDlgHandlerEasySetting->GetSafeHwnd())==FALSE)
		//{
		//	g_pDlgHandlerEasySetting->Create(IDD_TEACH_DISP_SETTING, this);
		//}
		//g_pDlgHandlerEasySetting->ShowWindow(SW_SHOW);
	//}	
}

void CMainFrame::OnOptionAlarmSetting()
{
	// CDlg_HandlerAlarmSetting

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT,BTN_PUSH,STEP_TEMP,_T("IDR_MAINFRAME"),_T("Alarm Setting"));

	//if (g_bflagLogin == TRUE)
	//{
		CDlg_HandlerAlarmSetting Dlg_OptionAlarmSetting;

		Dlg_OptionAlarmSetting.DoModal();
	//}
	//else
	//{	AfxMessageBox(_T("Operator must Login !!!"));	}
}

void CMainFrame::OnMove(int x, int y)
{
	CFrameWnd::OnMove(x, y);

	COctaPadDispenserView *pView = NULL;
	pView = (COctaPadDispenserView*)GetActiveView();
	if (pView==NULL)
	{
		return;
	}
}
