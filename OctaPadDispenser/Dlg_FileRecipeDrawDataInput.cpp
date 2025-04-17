// Dlg_FileRecipeDrawDataInput.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_FileRecipeDrawDataInput.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

// CDlg_FileRecipeDrawDataInput 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_FileRecipeDrawDataInput, CDialog)

CDlg_FileRecipeDrawDataInput::CDlg_FileRecipeDrawDataInput(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_FileRecipeDrawDataInput::IDD, pParent)
{
	m_bKeyInDataFlag = FALSE;
	m_strNewTeachingData = _T("");
	m_strOldTeachingData = _T("");
}

CDlg_FileRecipeDrawDataInput::~CDlg_FileRecipeDrawDataInput()
{
}

void CDlg_FileRecipeDrawDataInput::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Text(pDX, IDC_EDIT_KEY_DATA, m_strOldTeachingData);
	DDX_Text(pDX, IDC_EDIT_KEY_DATA2, m_strNewTeachingData);
}


BEGIN_MESSAGE_MAP(CDlg_FileRecipeDrawDataInput, CDialog)
	ON_BN_CLICKED(IDOK, &CDlg_FileRecipeDrawDataInput::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CDlg_FileRecipeDrawDataInput::OnBnClickedCancel)
	ON_EN_CHANGE(IDC_EDIT_KEY_DATA2, &CDlg_FileRecipeDrawDataInput::OnEnChangeEditKeyData2)
END_MESSAGE_MAP()


// CDlg_FileRecipeDrawDataInput 메시지 처리기입니다.

BOOL CDlg_FileRecipeDrawDataInput::OnInitDialog()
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
		SetWindowPos(NULL, rectClient.left+730, rectClient.top+200, 0, 0, SWP_NOSIZE); //800, 650
	}


	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_FileRecipeDrawDataInput::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN)
		{
			UpdateData(FALSE);
			SendMessage(WM_CLOSE, NULL, NULL);
		}
		else if(pMsg->wParam == VK_ESCAPE)
		{
			m_strNewTeachingData = m_strOldTeachingData;
			SendMessage(WM_CLOSE, NULL, NULL);
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CDlg_FileRecipeDrawDataInput::OnEnChangeEditKeyData2()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	UpdateData(TRUE);

	char *ch[] = {"0","1","2","3","4","5","6","7","8","9",".","-"};

	BOOL finded = FALSE;

	for(int i = 0; i < 12; i++)
	{
		for(int j = 0; j < m_strNewTeachingData.GetLength(); j++)
		{
			if(strstr(ch[i], m_strNewTeachingData.Mid(j)) != NULL)
			{
				finded = TRUE;
				break;
			}
		}
	}

	if(finded == TRUE)
	{	m_bKeyInDataFlag = TRUE;		}
	else
	{
		if(m_strNewTeachingData.GetLength() == 0)
		{	return;		}
		else
		{
			AfxMessageBox(_T("Just input number or [.],[-]"));
			m_strNewTeachingData = _T("");
		}
	}
	UpdateData(FALSE);
}

void CDlg_FileRecipeDrawDataInput::OnBnClickedOk()
{
	UpdateData(FALSE);
	SendMessage(WM_CLOSE, NULL, NULL);

	OnOK();
}

void CDlg_FileRecipeDrawDataInput::OnBnClickedCancel()
{
	m_strNewTeachingData = m_strOldTeachingData;
	SendMessage(WM_CLOSE, NULL, NULL);

	OnCancel();
}