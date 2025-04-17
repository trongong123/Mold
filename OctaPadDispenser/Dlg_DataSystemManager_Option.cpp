// Dlg_DataSystemManager_Option.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_DataSystemManager_Option.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Control_ETC/3DBtnEnh/BtnEnh.h"


// CDlg_DataSystemManager_Option 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_DataSystemManager_Option, CDialog)

CDlg_DataSystemManager_Option::CDlg_DataSystemManager_Option(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_DataSystemManager_Option::IDD, pParent)
{

}

CDlg_DataSystemManager_Option::~CDlg_DataSystemManager_Option()
{

}

void CDlg_DataSystemManager_Option::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_DataSystemManager_Option, CDialog)
	ON_WM_TIMER()
	ON_WM_DESTROY()
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CDlg_DataSystemManager_Option, CDialog)
	ON_EVENT(CDlg_DataSystemManager_Option, IDC_ELBL_OPTION_INOUT_TYPE, DISPID_CLICK, CDlg_DataSystemManager_Option::ClickOption, VTS_NONE)
	ON_EVENT(CDlg_DataSystemManager_Option, IDC_ELBL_OPTION_START_TYPE, DISPID_CLICK, CDlg_DataSystemManager_Option::ClickOption, VTS_NONE)
END_EVENTSINK_MAP()

// CDlg_DataSystemManager_Option 메시지 처리기입니다.

BOOL CDlg_DataSystemManager_Option::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_DataSystemManager_Option::OnInitDialog()
{
	CDialog::OnInitDialog();

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	//CString strTemp = _T("");

	// 로봇 반입 사용 유무 //
	if(	pDoc->m_TesterTeach.System_Setting.Auto_Transfer_Mode == 1)
	{
		SetDlgItemText(IDC_ELBL_OPTION_INOUT_TYPE, _T("Auto"));
	}
	else
	{
		SetDlgItemText(IDC_ELBL_OPTION_INOUT_TYPE, _T("Manual"));
	}

	// 자동 Run 시작 사용 유무 //
	if(	pDoc->m_TesterTeach.System_Setting.Auto_Start_Mode == 1)
	{
		SetDlgItemText(IDC_ELBL_OPTION_START_TYPE, _T("Auto"));
	}
	else
	{
		SetDlgItemText(IDC_ELBL_OPTION_START_TYPE, _T("Manual"));
	}

	SetTimer(TIMER_LASER_COM_CHECK, 1000, NULL);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CDlg_DataSystemManager_Option::ClickOption()
{
	CString strTemp = _T("");

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_ELBL_OPTION_INOUT_TYPE:	
		{	
			GetDlgItemText(IDC_ELBL_OPTION_INOUT_TYPE, strTemp);
			if(strTemp == _T("Auto"))
			{
				GetDlgItem(IDC_ELBL_OPTION_INOUT_TYPE)->SetWindowText(_T("Manual"));
				//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is disabled by User"));
			}
			else
			{
				GetDlgItem(IDC_ELBL_OPTION_INOUT_TYPE)->SetWindowText(_T("Auto"));
				//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is Enabled by User"));
			}
		}	
		break;

	case IDC_ELBL_OPTION_START_TYPE:	
		{	
			GetDlgItemText(IDC_ELBL_OPTION_START_TYPE, strTemp);
			if(strTemp == _T("Auto"))
			{
				GetDlgItem(IDC_ELBL_OPTION_START_TYPE)->SetWindowText(_T("Manual"));
				//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is disabled by User"));
			}
			else
			{
				GetDlgItem(IDC_ELBL_OPTION_START_TYPE)->SetWindowText(_T("Auto"));
				//g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_PUSH, _T("Head 1 is Enabled by User"));
			}
		}	
		break;

	default:
		return;
	}
}

void CDlg_DataSystemManager_Option::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent)
	{ 
	case TIMER_LASER_COM_CHECK:	// COM Port 통신 Check
		{
			/*if (g_pDevice_UserData->m_TesterSystemOption.bTestNotePC == FALSE)
			{
				int IDList[NOZZLE_MAX] = {IDC_ELBL_LED_INPUT_1, IDC_ELBL_LED_INPUT_2, IDC_ELBL_LED_INPUT_3, IDC_ELBL_LED_INPUT_4};

				// 파나소닉 Gap 센서 RS-485통신 //
				for(int i = 0; i < NOZZLE_MAX; i++)
				{
					if(g_pHLG1Comm->Read_Alarm(i+1) == TRUE)
					{
						((CBtnEnh*)GetDlgItem(IDList[i]))->SetBackColor(ORANGERED);
					}
					else
					{
						((CBtnEnh*)GetDlgItem(IDList[i]))->SetBackColor(LIME);
					}
				}
			}*/
		}
		break;
	}

	CDialog::OnTimer(nIDEvent);
}

void CDlg_DataSystemManager_Option::OnDestroy()
{
	CDialog::OnDestroy();

	KillTimer(TIMER_LASER_COM_CHECK);
}
