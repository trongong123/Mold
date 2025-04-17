// Dlg_Keyboard.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_Keyboard.h"

#include "Dlg_TenKey.h"


// CDlg_Keyboard 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_Keyboard, CDialog)

CDlg_Keyboard::CDlg_Keyboard(CWnd* pParent /*=NULL*/)
: CDialog(CDlg_Keyboard::IDD, pParent)
{
	m_strEdit = _T("");
}

CDlg_Keyboard::~CDlg_Keyboard()
{
}

void CDlg_Keyboard::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Text(pDX, IDC_EDIT_OLD, m_strEditOldData);
	DDX_Text(pDX, IDC_EDIT, m_strEdit);
}


BEGIN_MESSAGE_MAP(CDlg_Keyboard, CDialog)
	//{{AFX_MSG_MAP(CDlg_Keyboard)
	ON_BN_CLICKED(IDC_BTN_KEY_CANCEL, OnCancel)

	ON_BN_CLICKED(IDC_BTN_KEY_CLEAR, OnClear)
	ON_BN_CLICKED(IDC_BTN_KEY_ENT, OnEnt)
	ON_BN_CLICKED(IDC_BTN_KEY_1, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_2, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_3, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_4, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_0, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_5, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_6, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_7, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_8, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_9, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_DASH, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_A, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_B, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_C, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_COMMA, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_D, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_E, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_F, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_G, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_H, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_I, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_J, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_K, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_L, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_M, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_N, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_O, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_P, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_Q, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_R, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_S, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_SPACE, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_T, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_U, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_V, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_W, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_X, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_Y, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_Z, OnButton)
	ON_BN_CLICKED(IDC_BTN_KEY_BS, OnBs)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()





// #ifdef _DEBUG
// #define new DEBUG_NEW
// #undef THIS_FILE
// static char THIS_FILE[] = __FILE__;
// #endif



/////////////////////////////////////////////////////////////////////////////


void CDlg_Keyboard::OnButton() 
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
	switch(nIDEvent) {
	case IDC_BTN_KEY_0:
		AddText("0");
		break;
	case IDC_BTN_KEY_1:
		AddText("1");
		break;
	case IDC_BTN_KEY_2:
		AddText("2");
		break;
	case IDC_BTN_KEY_3:
		AddText("3");
		break;
	case IDC_BTN_KEY_4:
		AddText("4");
		break;
	case IDC_BTN_KEY_5:
		AddText("5");
		break;
	case IDC_BTN_KEY_6:
		AddText("6");
		break;
	case IDC_BTN_KEY_7:
		AddText("7");
		break;
	case IDC_BTN_KEY_8:
		AddText("8");
		break;
	case IDC_BTN_KEY_9:
		AddText("9");
		break;
	case IDC_BTN_KEY_A:
		AddText("A");
		break;
	case IDC_BTN_KEY_B:
		AddText("B");
		break;
	case IDC_BTN_KEY_C:
		AddText("C");
		break;
	case IDC_BTN_KEY_D:
		AddText("D");
		break;
	case IDC_BTN_KEY_E:
		AddText("E");
		break;
	case IDC_BTN_KEY_F:
		AddText("F");
		break;
	case IDC_BTN_KEY_G:
		AddText("G");
		break;
	case IDC_BTN_KEY_H:
		AddText("H");
		break;
	case IDC_BTN_KEY_I:
		AddText("I");
		break;
	case IDC_BTN_KEY_J:
		AddText("J");
		break;
	case IDC_BTN_KEY_K:
		AddText("K");
		break;
	case IDC_BTN_KEY_L:
		AddText("L");
		break;
	case IDC_BTN_KEY_M:
		AddText("M");
		break;
	case IDC_BTN_KEY_N:
		AddText("N");
		break;
	case IDC_BTN_KEY_O:
		AddText("O");
		break;
	case IDC_BTN_KEY_P:
		AddText("P");
		break;
	case IDC_BTN_KEY_Q:
		AddText("Q");
		break;
	case IDC_BTN_KEY_R:
		AddText("R");
		break;
	case IDC_BTN_KEY_S:
		AddText("S");
		break;
	case IDC_BTN_KEY_T:
		AddText("T");
		break;
	case IDC_BTN_KEY_U:
		AddText("U");
		break;
	case IDC_BTN_KEY_V:
		AddText("V");
		break;
	case IDC_BTN_KEY_W:
		AddText("W");
		break;
	case IDC_BTN_KEY_X:
		AddText("X");
		break;
	case IDC_BTN_KEY_Y:
		AddText("Y");
		break;
	case IDC_BTN_KEY_Z:
		AddText("Z");
		break;
	case IDC_BTN_KEY_DASH:
		AddText("-");
		break;
	case IDC_BTN_KEY_COMMA:
		if(m_strEdit.FindOneOf(".") > 0)	// "."이 있으면 1 이상 리턴?
		{	break;	}
		AddText(".");
		break;
	case IDC_BTN_KEY_SPACE:
		AddText("_");
		break;
	default:
		break;
	}	
}

void CDlg_Keyboard::AddText(CString str)
{
	//	if(m_bIsStart) 
	//	{
	//		m_bIsStart = FALSE;
	//		OnClear();
	//	}

	UpdateData(TRUE);
	CString s;
	s.Format("%s%s", m_strEdit, str);
	m_strEdit = s;
	UpdateData(FALSE);
}

void CDlg_Keyboard::OnClear() 
{
	m_strEdit = _T("");
	UpdateData(FALSE);	
}

BOOL CDlg_Keyboard::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SetWindowPos( NULL,70, 100,
		0,0, SWP_SHOWWINDOW | SWP_NOSIZE | SWP_NOZORDER );

	m_strEditOldData = m_strOldData;
	m_strEdit = m_strOldData;

	//ChangeLanguage();
	UpdateData(FALSE);	

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CDlg_Keyboard::OnEnt() 
{
	UpdateData(TRUE);
	m_strNewData = m_strEdit;
	CDialog::OnOK();	
}

void CDlg_Keyboard::OnCancel() 
{
	CDialog::OnCancel();		
}

void CDlg_Keyboard::OnBs() 
{
	m_strEdit.Delete(m_strEdit.GetLength()-1, 1);
	UpdateData(FALSE);	
}

BOOL CDlg_Keyboard::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message == WM_KEYDOWN || pMsg->message == WM_SYSKEYDOWN)
	{
		//if(pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN) // ESC or Return Key이거나 Alt+F4가 눌러지면
		if(pMsg->wParam == VK_RETURN) // Return Key이거나 Alt+F4가 눌러지면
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

// void CDlg_Keyboard::ChangeLanguage()	
// {	
// 	// CDlg_StringInput
// 	SetCapture(IDC_BTN_KEY_CANCEL);
// 	SetCapture(IDC_BTN_KEY_CLEAR);
// 	SetCapture(IDC_BTN_KEY_SPACE);
// }	

// void CDlg_Keyboard::SetCapture(int iControlID)	
// {	
// 	CString *str = _T("");
// 
// 	//str = theApp.GetMultiLang(iControlID);
// 	//GetDlgItemText(iControlID, str)
// 
// 	if(str == "") return;
// 	//str.LoadString(iControlID);
// 	SetDlgItemText(iControlID,str);
//}