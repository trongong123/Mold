// Dlg_MessageBox.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_MessageBox.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"


// CDlg_MessageBox 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_MessageBox, CDialog)

CDlg_MessageBox::CDlg_MessageBox(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_MessageBox::IDD, pParent)
{

}

CDlg_MessageBox::~CDlg_MessageBox()
{
}

void CDlg_MessageBox::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_MessageBox, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_OK, &CDlg_MessageBox::OnBnClickedButtonOk)
	ON_BN_CLICKED(IDC_BUTTON_CANCEL, &CDlg_MessageBox::OnBnClickedButtonCancel)
END_MESSAGE_MAP()


// CDlg_MessageBox 메시지 처리기입니다.
BOOL CDlg_MessageBox::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	CRect rectClient;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc*)(pFrame->GetActiveDocument());

	if (pView != NULL)
	{	
		((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);
		SetWindowPos(NULL, rectClient.left+300, rectClient.top+380, 0, 0, SWP_NOSIZE); //680, 630
	}


	SetDlgItemText(IDC_STATIC_MESSAGE, strMessage);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
void CDlg_MessageBox::OnBnClickedButtonOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	bMessageOK = TRUE;
	OnOK();
}

void CDlg_MessageBox::OnBnClickedButtonCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	bMessageOK = FALSE;
	OnOK();
}
