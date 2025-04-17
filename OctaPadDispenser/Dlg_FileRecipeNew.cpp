// Dlg_FileRecipeNew.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_FileRecipeNew.h"

#include "Dlg_MessageBox_Normal.h"
#include "Dlg_MessageBox_Alarm.h"


// CDlg_FileRecipeNew 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_FileRecipeNew, CDialog)

CDlg_FileRecipeNew::CDlg_FileRecipeNew(CWnd* pParent /*=NULL*/)
: CDialog(CDlg_FileRecipeNew::IDD, pParent)
{
	//m_bCheckDlgKbdOn = FALSE;	// 키보드 다이얼로그가 떠있는 상태인지 확인

}

CDlg_FileRecipeNew::~CDlg_FileRecipeNew()
{
}

void CDlg_FileRecipeNew::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EBTN_NEW_RECIPE_NAME, m_btnRecipeName );

}


BEGIN_MESSAGE_MAP(CDlg_FileRecipeNew, CDialog)
	//	ON_EN_SETFOCUS(IDC_EDIT_NEW_RECIPE_NAME, &CDlg_FileRecipeNew::OnEnSetfocusEditNewRecipeName)
END_MESSAGE_MAP()


// CDlg_FileRecipeNew 메시지 처리기입니다.

BOOL CDlg_FileRecipeNew::PreTranslateMessage(MSG* pMsg)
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
BEGIN_EVENTSINK_MAP(CDlg_FileRecipeNew, CDialog)
	ON_EVENT(CDlg_FileRecipeNew, IDC_EBTN_RECIPE_NEW_OK, DISPID_CLICK, CDlg_FileRecipeNew::ClickEbtnRecipeNewOk, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeNew, IDC_EBTN_RECIPE_NEW_CANCEL, DISPID_CLICK, CDlg_FileRecipeNew::ClickEbtnRecipeNewCancel, VTS_NONE)
	ON_EVENT(CDlg_FileRecipeNew, IDC_EBTN_NEW_RECIPE_NAME, DISPID_CLICK, CDlg_FileRecipeNew::ClickEbtnNewRecipeName, VTS_NONE)
END_EVENTSINK_MAP()

void CDlg_FileRecipeNew::ClickEbtnRecipeNewOk()
{
	m_strRecipeName = m_btnRecipeName.GetCaption();

	CString m_strRootFolderName = _T("D:\\TOP\\WATCH_MOLDING\\FILE\\Recipe");
	CString strFolderTmp = _T("");
	CString strFileTmp = _T("");

	strFolderTmp.Format(_T("%s\\%s"), m_strRootFolderName, m_strRecipeName);
	if (g_pDevice_LogCtrl->IsExistFolder(strFolderTmp) == FALSE)
	{
		m_bClicked_OK = TRUE;		//창 종료 시, 작업자 선택정보 저장 및 전달
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("User clicked OK"));
		OnOK();
	}
	else
	{
		CDlg_MessageBox_Alarm Dlg_MessageBox_Alarm;
		Dlg_MessageBox_Alarm.Set_MB_Param(_T("This Recipe Name is already Using Now"), FALSE, FALSE, TRUE, FALSE, 0.0, 0.0);
		Dlg_MessageBox_Alarm.DoModal();
	}
}

void CDlg_FileRecipeNew::ClickEbtnRecipeNewCancel()
{
	m_bClicked_Cancel = TRUE;	//창 종료 시, 작업자 선택정보 저장 및 전달
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T("User clicked Cancel"));
	OnOK();
}

void CDlg_FileRecipeNew::ClickEbtnNewRecipeName()
{
	m_Dlg_Keyboard.m_strOldData = m_btnRecipeName.GetCaption();
	if(m_Dlg_Keyboard.DoModal() == IDOK) 
	{
		m_btnRecipeName.SetCaption(m_Dlg_Keyboard.m_strNewData);
	}
	else
	{
		;
	}
}

BOOL CDlg_FileRecipeNew::OnInitDialog()
{
	CDialog::OnInitDialog();

	//m_strRecipeName = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName;

	m_btnRecipeName.SetCaption(m_strRecipeName);

	m_bClicked_OK = FALSE;		//창 종료 시, 작업자 선택정보 저장 및 전달
	m_bClicked_Cancel = FALSE;	//창 종료 시, 작업자 선택정보 저장 및 전달

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
