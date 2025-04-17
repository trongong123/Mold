// Dlg_Password.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_Password.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Dlg_MessageBox_Normal.h"

CString	m_strInputString;
extern int g_nGUIMode;

BOOL bPasswordChangeFlag;	// 패스워드 변경모드 

// CDlg_Password 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_Password, CDialog)

CDlg_Password::CDlg_Password(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_Password::IDD, pParent)
{
	bPasswordChangeFlag = FALSE;	// 패스워드 변경모드 
	m_bPasswordOkFlag  = FALSE;		// 패스워드 Check Pass 여부 저장 변수
}

CDlg_Password::~CDlg_Password()
{
}

void CDlg_Password::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//	DDX_Control(pDX, IDC_LABEL3, m_ctrlInputData1);

	//	DDX_Control(pDX, IDC_ELBL_VIEW_DISPLAY, m_ctrlTitlePassword);
	DDX_Control(pDX, IDC_ELBL_VIEW_DISPLAY, m_ctrlTitle);
}


BEGIN_MESSAGE_MAP(CDlg_Password, CDialog)
	ON_BN_CLICKED(IDC_BTN_PASSWORD_0, &CDlg_Password::OnBnClickedBtnPassword0)
	ON_BN_CLICKED(IDC_BTN_PASSWORD_1, &CDlg_Password::OnBnClickedBtnPassword1)
	ON_BN_CLICKED(IDC_BTN_PASSWORD_2, &CDlg_Password::OnBnClickedBtnPassword2)
	ON_BN_CLICKED(IDC_BTN_PASSWORD_3, &CDlg_Password::OnBnClickedBtnPassword3)
	ON_BN_CLICKED(IDC_BTN_PASSWORD_4, &CDlg_Password::OnBnClickedBtnPassword4)
	ON_BN_CLICKED(IDC_BTN_PASSWORD_5, &CDlg_Password::OnBnClickedBtnPassword5)
	ON_BN_CLICKED(IDC_BTN_PASSWORD_6, &CDlg_Password::OnBnClickedBtnPassword6)
	ON_BN_CLICKED(IDC_BTN_PASSWORD_7, &CDlg_Password::OnBnClickedBtnPassword7)
	ON_BN_CLICKED(IDC_BTN_PASSWORD_8, &CDlg_Password::OnBnClickedBtnPassword8)
	ON_BN_CLICKED(IDC_BTN_PASSWORD_9, &CDlg_Password::OnBnClickedBtnPassword9)
	ON_BN_CLICKED(IDC_BTN_PASSWORD_CLEAR, &CDlg_Password::OnBnClickedBtnPasswordClear)
	ON_BN_CLICKED(IDC_BTN_PASSWORD_OK, &CDlg_Password::OnBnClickedBtnPasswordOk)
	ON_BN_CLICKED(IDC_BTN_PASSWORD_CHANGE, &CDlg_Password::OnBnClickedBtnPasswordChange)
END_MESSAGE_MAP()


// CDlg_Password 메시지 처리기입니다.

BOOL CDlg_Password::DestroyWindow()
{
	m_cFontStyle[0].DeleteObject();
	m_cFontStyle[1].DeleteObject();

	return CDialog::DestroyWindow();
}

BOOL CDlg_Password::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rectClient;

	// 	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	// 	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());

	COctaPadDispenserView *pView = (COctaPadDispenserView*)g_ptrView;

	((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);

	if (pView != NULL)
	{	
		//SetWindowPos(NULL, rectClient.left+3, rectClient.top+50, 1018, 718, NULL);
		SetWindowPos(NULL, rectClient.left+3, rectClient.top+51, 1018, 718, NULL);
	}


	Func_Init_BtnStyle();

	GetDlgItem(IDC_BTN_PASSWORD_CHANGE)->EnableWindow(TRUE);

	m_strInputString.Empty();
	GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetWindowText(m_strInputString);

	return TRUE;
}

void CDlg_Password::Func_Init_BtnStyle()
{
	m_cFontStyle[0].CreateFont(28,0,0,0, FW_NORMAL, FALSE, FALSE, 0,0,0,0,0,0, _T("Verdana"));
	m_cFontStyle[1].CreateFont(36,0,0,0, FW_BOLD, FALSE, FALSE, 0,0,0,0,0,0, _T("Cambria"));

	GetDlgItem(IDC_BTN_PASSWORD_1)->SetFont(&m_cFontStyle[1]);
	GetDlgItem(IDC_BTN_PASSWORD_2)->SetFont(&m_cFontStyle[1]);
	GetDlgItem(IDC_BTN_PASSWORD_3)->SetFont(&m_cFontStyle[1]);
	GetDlgItem(IDC_BTN_PASSWORD_4)->SetFont(&m_cFontStyle[1]);
	GetDlgItem(IDC_BTN_PASSWORD_5)->SetFont(&m_cFontStyle[1]);
	GetDlgItem(IDC_BTN_PASSWORD_6)->SetFont(&m_cFontStyle[1]);
	GetDlgItem(IDC_BTN_PASSWORD_7)->SetFont(&m_cFontStyle[1]);
	GetDlgItem(IDC_BTN_PASSWORD_8)->SetFont(&m_cFontStyle[1]);
	GetDlgItem(IDC_BTN_PASSWORD_9)->SetFont(&m_cFontStyle[1]);
	GetDlgItem(IDC_BTN_PASSWORD_0)->SetFont(&m_cFontStyle[1]);

	GetDlgItem(IDC_BTN_PASSWORD_CLEAR)->SetFont(&m_cFontStyle[0]);
	GetDlgItem(IDC_BTN_PASSWORD_OK)->SetFont(&m_cFontStyle[0]);

}

void CDlg_Password::OnBnClickedBtnPassword0()
{
	m_strInputString += "0";
	GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetWindowText(m_strInputString);
	//m_ctrlInputData1.put_Caption(m_strInputString);
}

void CDlg_Password::OnBnClickedBtnPassword1()
{
	m_strInputString += "1";
	GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetWindowText(m_strInputString);
	//m_ctrlInputData1.put_Caption(m_strInputString);
}

void CDlg_Password::OnBnClickedBtnPassword2()
{
	m_strInputString += "2";
	GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetWindowText(m_strInputString);
	//m_ctrlInputData1.put_Caption(m_strInputString);
}

void CDlg_Password::OnBnClickedBtnPassword3()
{
	m_strInputString += "3";
	GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetWindowText(m_strInputString);
	//m_ctrlInputData1.put_Caption(m_strInputString);
}

void CDlg_Password::OnBnClickedBtnPassword4()
{
	m_strInputString += "4";
	GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetWindowText(m_strInputString);
	//m_ctrlInputData1.put_Caption(m_strInputString);
}

void CDlg_Password::OnBnClickedBtnPassword5()
{
	m_strInputString += "5";
	GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetWindowText(m_strInputString);
	//m_ctrlInputData1.put_Caption(m_strInputString);
}

void CDlg_Password::OnBnClickedBtnPassword6()
{
	m_strInputString += "6";
	GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetWindowText(m_strInputString);
	//m_ctrlInputData1.put_Caption(m_strInputString);
}

void CDlg_Password::OnBnClickedBtnPassword7()
{
	m_strInputString += "7";
	GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetWindowText(m_strInputString);
	//m_ctrlInputData1.put_Caption(m_strInputString);
}

void CDlg_Password::OnBnClickedBtnPassword8()
{
	m_strInputString += "8";
	GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetWindowText(m_strInputString);
	//m_ctrlInputData1.put_Caption(m_strInputString);
}

void CDlg_Password::OnBnClickedBtnPassword9()
{
	m_strInputString += "9";
	GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetWindowText(m_strInputString);
	//m_ctrlInputData1.put_Caption(m_strInputString);
}

void CDlg_Password::OnBnClickedBtnPasswordClear()
{
	m_strInputString.Empty();
	GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetWindowText(m_strInputString);
	//m_ctrlInputData1.put_Caption(m_strInputString);
}

void CDlg_Password::OnBnClickedBtnPasswordOk()
{
	if(bPasswordChangeFlag == FALSE)
	{
		if (m_strInputString == g_pDevice_UserData->m_strPassword)
		{
			m_bPasswordOkFlag = TRUE;
			m_strInputString.Empty();
			EndDialog(IDOK);
		}
		else
		{
			m_bPasswordOkFlag = FALSE;

			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Wrong Password!, Retry?"), TRUE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();
			if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
			{
				EndDialog(IDOK);
			}

			m_strInputString.Empty();
			GetDlgItem(IDC_ELBL_PASSWORD_DISPLAY)->SetWindowText(m_strInputString);
		}
	}
	else
	{
		CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
		COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();


		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(_T("Change Password?"), TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();
		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			g_pDevice_UserData->m_strPassword = m_strInputString;
			pDoc->SaveLastData(TRUE);
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("Password is changed by User."));
		}
	}
}

void CDlg_Password::OnBnClickedBtnPasswordChange()
{
	if(bPasswordChangeFlag == FALSE)
	{
		//현재 Password 확인 후 변경
		if (m_strInputString == g_pDevice_UserData->m_strPassword)
		{
			m_strInputString.Empty();

			m_ctrlTitle.SetWindowText("Change Password");
			GetDlgItem(IDC_BTN_PASSWORD_CHANGE)->SetWindowText(_T("PASSWORD  INPUT"));
			bPasswordChangeFlag = TRUE;
		}
		else
		{
			m_strInputString.Empty();

			m_bPasswordOkFlag = FALSE;

			CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
			Dlg_MessageBox_Normal.Set_MB_Param(_T("Wrong Password!, Retry?"), TRUE, TRUE, 0.0, 0.0);
			Dlg_MessageBox_Normal.DoModal();
		}
	}
	else
	{
		//원래대로 돌아오는 부분인 인터락 안검
		m_ctrlTitle.SetWindowText("PASSWORD");
		GetDlgItem(IDC_BTN_PASSWORD_CHANGE)->SetWindowText(_T("PASSWORD  CHANGE"));
		bPasswordChangeFlag = FALSE;
	}
}


