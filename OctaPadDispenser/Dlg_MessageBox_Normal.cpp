// Dlg_MessageBox_Normal.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_MessageBox_Normal.h"

//#include "MainFrm.h"
//#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

// CDlg_MessageBox_Normal 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_MessageBox_Normal, CDialog)

CDlg_MessageBox_Normal::CDlg_MessageBox_Normal(CWnd* pParent /*=NULL*/)
: CDialog(CDlg_MessageBox_Normal::IDD, pParent)
{

}

CDlg_MessageBox_Normal::~CDlg_MessageBox_Normal()
{
}

void CDlg_MessageBox_Normal::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EBTN_MESSAGE_BOX_MSG,		m_ctrl_Msg);
	DDX_Control(pDX, IDC_EBTN_MESSAGE_BOX_OK,		m_ctrl_OK);
	DDX_Control(pDX, IDC_EBTN_MESSAGE_BOX_CANCEL,	m_ctrl_Calcel);
}


BEGIN_MESSAGE_MAP(CDlg_MessageBox_Normal, CDialog)
END_MESSAGE_MAP()


// CDlg_MessageBox_Normal 메시지 처리기입니다.


BOOL CDlg_MessageBox_Normal::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rectClient;

	((COctaPadDispenserView*)g_ptrView)->GetWindowRect(&rectClient);
	SetWindowPos(NULL, rectClient.left+200, rectClient.top+150, 0, 0, SWP_NOSIZE);

	m_bUseModaless = FALSE;
	m_bClicked_OK = FALSE;		//창 종료 시, 작업자 선택정보 저장 및 전달
	m_bClicked_Cancel = FALSE;	//창 종료 시, 작업자 선택정보 저장 및 전달

	//MJJANG // 초기화 이전에 Setting 함수에서 정의됨.
	// 	m_dwStartTime = 0;
	// 	m_bOK = FALSE;
	// 	m_bSave = FALSE;
	// 	m_bCancel = FALSE;

	m_ctrl_Msg.SetCaption(m_strMsg); //(LPCTSTR)

	if(m_bShow_OK == FALSE)
	{	m_ctrl_OK.ShowWindow(FALSE);	}
	else
	{	m_ctrl_OK.ShowWindow(TRUE);		}

	if(m_bShow_Cancel == FALSE)
	{	m_ctrl_Calcel.ShowWindow(FALSE);	}
	else
	{	m_ctrl_Calcel.ShowWindow(TRUE);		}

	m_dwStartTime = GetTickCount();
	m_dwResetTime = GetTickCount();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_MessageBox_Normal::DestroyWindow()
{
	return CDialog::DestroyWindow();
}

BOOL CDlg_MessageBox_Normal::Set_MB_Param(CString strMsg, BOOL bShow_OK, BOOL bShow_Cancel, double dTime_Buzzer_sec, double dTime_Flicker_sec)
{
	m_strMsg = strMsg;
	m_bShow_OK = bShow_OK;
	m_bShow_Cancel = bShow_Cancel;

	if(m_ctrl_Msg.GetSafeHwnd() != NULL)
	{
		m_ctrl_Msg.SetCaption(m_strMsg); //(LPCTSTR)
	}
	
	if(m_ctrl_OK.GetSafeHwnd() != NULL)
	{
		if(m_bShow_OK == FALSE)
		{	m_ctrl_OK.ShowWindow(FALSE);	}
		else
		{	m_ctrl_OK.ShowWindow(TRUE);		}
	}

	if(m_ctrl_Calcel.GetSafeHwnd() != NULL)
	{
		if(m_bShow_Cancel == FALSE)
		{	m_ctrl_Calcel.ShowWindow(FALSE);	}
		else
		{	m_ctrl_Calcel.ShowWindow(TRUE);		}
	}

	m_dwStartTime = GetTickCount();
	m_dwResetTime = GetTickCount();

	return TRUE;
}

BOOL CDlg_MessageBox_Normal::PreTranslateMessage(MSG* pMsg)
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
BEGIN_EVENTSINK_MAP(CDlg_MessageBox_Normal, CDialog)
	ON_EVENT(CDlg_MessageBox_Normal, IDC_EBTN_MESSAGE_BOX_OK, DISPID_CLICK, CDlg_MessageBox_Normal::ClickEbtnMessageBoxOk, VTS_NONE)
	ON_EVENT(CDlg_MessageBox_Normal, IDC_EBTN_MESSAGE_BOX_CANCEL, DISPID_CLICK, CDlg_MessageBox_Normal::ClickEbtnMessageBoxCancel, VTS_NONE)
END_EVENTSINK_MAP()

void CDlg_MessageBox_Normal::ClickEbtnMessageBoxOk()
{
	m_bClicked_OK = TRUE;		//창 종료 시, 작업자 선택정보 저장 및 전달
	
	if(!m_bUseModaless)
	{	OnOK();		}
	
}

void CDlg_MessageBox_Normal::ClickEbtnMessageBoxCancel()
{
	m_bClicked_Cancel = TRUE;	//창 종료 시, 작업자 선택정보 저장 및 전달
	
	if(!m_bUseModaless)
	{	OnCancel();		}
	
}

