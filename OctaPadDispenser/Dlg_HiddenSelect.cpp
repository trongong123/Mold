// Dlg_HiddenSelect.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_HiddenSelect.h"


// CDlg_HiddenSelect 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_HiddenSelect, CDialog)

CDlg_HiddenSelect::CDlg_HiddenSelect(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_HiddenSelect::IDD, pParent)
{

}

CDlg_HiddenSelect::~CDlg_HiddenSelect()
{
}

void CDlg_HiddenSelect::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_HiddenSelect, CDialog)
END_MESSAGE_MAP()


BEGIN_EVENTSINK_MAP(CDlg_HiddenSelect, CDialog)
	ON_EVENT(CDlg_HiddenSelect, IDC_EBTN_HIDDEN_SELECT_MODE_HIDDEN, DISPID_CLICK, CDlg_HiddenSelect::ClickedModeSelect, VTS_NONE)
	ON_EVENT(CDlg_HiddenSelect, IDC_EBTN_HIDDEN_SELECT_MODE_DETAIL_INFO, DISPID_CLICK, CDlg_HiddenSelect::ClickedModeSelect, VTS_NONE)

END_EVENTSINK_MAP()

BOOL CDlg_HiddenSelect::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_HiddenSelect::OnInitDialog()
{
	CDialog::OnInitDialog();

	//상단 엑박 제거
	ModifyStyle(WS_SYSMENU, 0, 0);

	m_iHiddenSelectNo = 0;

	return TRUE;
}

BOOL CDlg_HiddenSelect::DestroyWindow()
{

	return CDialog::DestroyWindow();
}

void CDlg_HiddenSelect::ClickedModeSelect()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_HIDDEN_SELECT_MODE_HIDDEN:
		{
			m_iHiddenSelectNo = 1;
		}
		break;
	case IDC_EBTN_HIDDEN_SELECT_MODE_DETAIL_INFO:
		{
			m_iHiddenSelectNo = 2;
		}
		break;
	default:
		break;
	}

	CDialog::OnOK();
}

