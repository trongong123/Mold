// Dlg_Password.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"


#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"

#include "Dlg_Password.h"


// CDlg_Password 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_Password, CDialog)

CDlg_Password::CDlg_Password(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_Password::IDD, pParent)
{
	m_strPassword = _T("");
}

CDlg_Password::~CDlg_Password()
{
}

void CDlg_Password::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_Password, CDialog)
//	ON_BN_CLICKED(IDC_BTN_PASSWORD_CHANGE, &CDlg_Password::OnBnClickedBtnPasswordChange)
//ON_BN_CLICKED(IDC_BTN_INPUT_PASSWORD, &CDlg_Password::OnBnClickedBtnInputPassword)
ON_BN_CLICKED(IDC_BTN_PASSWORD_OK, &CDlg_Password::OnBnClickedBtnPasswordOk)
ON_BN_CLICKED(IDC_BTN_PASSWORD_6, &CDlg_Password::OnBnClickedBtnPassword6)
END_MESSAGE_MAP()


// CDlg_Password 메시지 처리기입니다.

BOOL CDlg_Password::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN || pMsg->message == WM_SYSKEYDOWN)
	{
		// ESC or Return Key이거나 Alt+F4가 눌러지면
		if(pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)
		{
			pMsg->wParam = NULL;
			pMsg->lParam = NULL;
		}

		if(pMsg->message == WM_SYSKEYDOWN && pMsg->wParam == VK_F4)
		{
			pMsg->wParam = NULL;
			pMsg->lParam = NULL;
		}
	}	

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CDlg_Password::OnInitDialog()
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

	CString strFolder = _T("");

	//상단 엑박 제거
	ModifyStyle(WS_SYSMENU, 0, 0);

	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Operator Login Open"));

	strFolder = PATH_MAIN;
	m_strPath.Format(_T("%s\\FILE\\Login.ini"), strFolder);

	//////////////////////////////////////////////////////////////////////////
	TCHAR cOutput[128] = {0, };
	char *token = NULL;
	char *chTokTypeTmp = NULL;

	GetPrivateProfileString( _T("SaveID"), _T("Key"), _T(""), cOutput, sizeof(cOutput), m_strPath);
	token = strtok_s((LPSTR)cOutput, ",\n", &chTokTypeTmp);

//	m_strID = token;
	//////////////////////////////////////////////////////////////////////////

	Sleep(100);

	Func_Init_BtnStyle();


	//다시 로그인 시 Password LOCK 조건문

// 	if(g_bflagLogin == TRUE)
// 	{
// 		m_ctrlPassword.EnableWindow(FALSE);
// 
// 		GetDlgItem(IDC_BTN_LOGIN)->EnableWindow(FALSE);
// 		GetDlgItem(IDC_BTN_LOGOUT)->EnableWindow(TRUE);
// 		GetDlgItem(IDC_BTN_NEW_PASSWORD)->EnableWindow(TRUE);
// 	}
// 	else
// 	{
// 		m_ctrlPassword.EnableWindow(TRUE);
// 		m_ctrlPassword.SetFocus();
// 
// 		//m_ctrlPassword.SetCaretPos()
// 
// 		GetDlgItem(IDC_BTN_LOGIN)->EnableWindow(TRUE);
// 		GetDlgItem(IDC_BTN_LOGOUT)->EnableWindow(FALSE);
// 		GetDlgItem(IDC_BTN_NEW_PASSWORD)->EnableWindow(FALSE);
// 	}

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_Password::DestroyWindow()
{
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Operator Login Close"));

	//m_BackBrush.DeleteObject();
	m_cFontStyle[0].DeleteObject();
	m_cFontStyle[1].DeleteObject();

	return CDialog::DestroyWindow();
}


void CDlg_Password::Func_Init_BtnStyle()
{
	// 	if(m_cFontStyle[0] == NULL)
	m_cFontStyle[0].CreateFont(15,0,0,0, FW_NORMAL, FALSE, FALSE, 0,0,0,0,0,0, _T("Verdana"));
	m_cFontStyle[1].CreateFont(16,0,0,0, FW_SEMIBOLD, FALSE, FALSE, 0,0,0,0,0,0, _T("Cambria"));

/*	GetDlgItem(IDC_STATIC_ID)->SetFont(&m_cFontStyle[1]);*/
	GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetFont(&m_cFontStyle[1]);

// 	GetDlgItem(IDC_BTN_LOGOUT)->SetFont(&m_cFontStyle[0]);
// 	GetDlgItem(IDC_BTN_LOGIN)->SetFont(&m_cFontStyle[0]);
	GetDlgItem(IDC_BTN_PASSWORD_OK)->SetFont(&m_cFontStyle[0]);
// 	GetDlgItem(IDC_BTN_NEW_PASSWORD)->SetFont(&m_cFontStyle[0]);
// 	GetDlgItem(IDC_EDIT_ID)->SetFont(&m_cFontStyle[0]);

}

void CDlg_Password::OnBnClickedBtnPasswordOk()
{
	Sleep(100);

	DestroyWindow();
}

void CDlg_Password::OnBnClickedBtnPassword6()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
