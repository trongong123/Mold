// CDlg_TenKey.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_TenKey.h"


// CDlg_TenKey 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_TenKey, CDialog)

CDlg_TenKey::CDlg_TenKey(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_TenKey::IDD, pParent)
{
	m_strEdit = _T("");
}

CDlg_TenKey::~CDlg_TenKey()
{
}

void CDlg_TenKey::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Text(pDX, IDC_EDIT_OLD, m_strEditOldData);
	DDX_Text(pDX, IDC_EDIT, m_strEdit);
}


BEGIN_MESSAGE_MAP(CDlg_TenKey, CDialog)
	ON_BN_CLICKED(IDC_BTN_KEY_CANCEL, OnCancel)

	ON_BN_CLICKED(IDC_BTN_KEY_CLEAR, OnClear)
//	ON_BN_CLICKED(IDC_BTN_KEY_ENT, OnEnt)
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
	ON_BN_CLICKED(IDC_BTN_KEY_PM, OnButtonPm)
END_MESSAGE_MAP()


// CDlg_TenKey 메시지 처리기입니다.


BOOL CDlg_TenKey::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message == WM_KEYDOWN || pMsg->message == WM_SYSKEYDOWN)
	{
		if(pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN) // ESC or Return Key이거나 Alt+F4가 눌러지면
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

void CDlg_TenKey::OnButton() 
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
	case IDC_BTN_KEY_COMMA:
		if(m_strEdit.FindOneOf(".") > 0)	// "."이 있으면 1 이상 리턴?
		{	break;	}
		AddText(".");
		break;
	default:
		break;
	}	
}

void CDlg_TenKey::AddText(CString str)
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

void CDlg_TenKey::OnClear() 
{
	m_strEdit = _T("");
	UpdateData(FALSE);	
}

BOOL CDlg_TenKey::OnInitDialog() 
{
	CDialog::OnInitDialog();

	//((COctaPadDispenserView*)g_ptrView)->GetWindowRect(&rectClient);
	//SetWindowPos(NULL, rectClient.left+200, rectClient.top+150, 0, 0, SWP_NOSIZE);

	SetWindowPos( NULL,200, 150,
		0,0, SWP_SHOWWINDOW | SWP_NOSIZE | SWP_NOZORDER );

	m_strEditOldData = m_strOldData;
	m_strEdit = _T(""); // m_strOldData;

	((CEdit*)GetDlgItem(IDC_EDIT))->SetSel(0,-1);
	((CEdit*)GetDlgItem(IDC_EDIT))->SetFocus();

	//ChangeLanguage();
	UpdateData(FALSE);	

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CDlg_TenKey::OnCancel() 
{
	CDialog::OnCancel();		
}

void CDlg_TenKey::OnBs() 
{
	m_strEdit.Delete(m_strEdit.GetLength()-1, 1);
	UpdateData(FALSE);	
}

void CDlg_TenKey::OnButtonPm()
{
	if(m_strEdit.FindOneOf("-") == 0)	// "-" 있으면 0 리턴?
		m_strEdit.Delete(0);
	else m_strEdit.Insert(0,"-");

	UpdateData(FALSE);	

	//Edit에 포커스를 잡고 커서를 마지막에 위치 시킨다.
// 	m_ctrlEdit.SetFocus();
// 	int i = m_strEdit.GetLength();
// 	m_ctrlEdit.SetSel(i,i);	
}
BEGIN_EVENTSINK_MAP(CDlg_TenKey, CDialog)
	ON_EVENT(CDlg_TenKey, IDC_BTN_KEY_OK, DISPID_CLICK, CDlg_TenKey::ClickBtnKeyOk, VTS_NONE)
END_EVENTSINK_MAP()

void CDlg_TenKey::ClickBtnKeyOk()
{
	UpdateData(TRUE);
	m_strNewData = m_strEdit;

	if(m_strNewData == _T(""))
	{	CDialog::OnCancel();	}

	CDialog::OnOK();
}
