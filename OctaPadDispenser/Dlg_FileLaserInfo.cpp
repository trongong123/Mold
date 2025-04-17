// Dlg_FileLaserInfo.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"

#include "Dlg_FileLaserInfo.h"


// CDlg_FileLaserInfo 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_FileLaserInfo, CDialog)

CDlg_FileLaserInfo::CDlg_FileLaserInfo(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_FileLaserInfo::IDD, pParent)
{
	m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호
}

CDlg_FileLaserInfo::~CDlg_FileLaserInfo()
{
}

void CDlg_FileLaserInfo::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_FileLaserInfo, CDialog)
	ON_BN_CLICKED(IDOK, &CDlg_FileLaserInfo::OnBnClickedOk)
END_MESSAGE_MAP()


// CDlg_FileLaserInfo 메시지 처리기입니다.

BOOL CDlg_FileLaserInfo::OnInitDialog()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	

	CDialog::OnInitDialog();



	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CDlg_FileLaserInfo::OnBnClickedOk()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Dlg Close"));



	OnOK();
}

BOOL CDlg_FileLaserInfo::DestroyWindow()
{

	return CDialog::DestroyWindow();
}