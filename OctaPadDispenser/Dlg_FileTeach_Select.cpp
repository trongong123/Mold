// Dlg_FileTeach_Select.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_FileTeach_Select.h"


// CDlg_FileTeach_Select 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_FileTeach_Select, CDialog)

CDlg_FileTeach_Select::CDlg_FileTeach_Select(CWnd* pParent /*=NULL*/)
: CDialog(CDlg_FileTeach_Select::IDD, pParent)
{

}

CDlg_FileTeach_Select::~CDlg_FileTeach_Select()
{
}

void CDlg_FileTeach_Select::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_FileTeach_Select, CDialog)
END_MESSAGE_MAP()


// CDlg_FileTeach_Select 메시지 처리기입니다.
BEGIN_EVENTSINK_MAP(CDlg_FileTeach_Select, CDialog)
	ON_EVENT(CDlg_FileTeach_Select, IDC_EBTN_FILE_TEACH_SELECT_CLOSE, DISPID_CLICK, CDlg_FileTeach_Select::ClickEbtnFileTeachSelectClose, VTS_NONE)
	ON_EVENT(CDlg_FileTeach_Select, IDC_EBTN_FILE_TEACH_SELECT_PARAMETER, DISPID_CLICK, CDlg_FileTeach_Select::ClickEbtnFileTeachSelectParameter, VTS_NONE)
	ON_EVENT(CDlg_FileTeach_Select, IDC_EBTN_FILE_TEACH_SELECT_POSITION, DISPID_CLICK, CDlg_FileTeach_Select::ClickEbtnFileTeachSelectPosition, VTS_NONE)
	ON_EVENT(CDlg_FileTeach_Select, IDC_EBTN_FILE_TEACH_SELECT_DISP_CAL, DISPID_CLICK, CDlg_FileTeach_Select::ClickEbtnFileTeachSelectDispCal, VTS_NONE)
END_EVENTSINK_MAP()

void CDlg_FileTeach_Select::ClickEbtnFileTeachSelectClose()
{
	g_prcMain.m_bAutoDlg = TRUE;

	OnOK();
}

void CDlg_FileTeach_Select::ClickEbtnFileTeachSelectParameter()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_MENU_FILE_TEACH_SELECT"),_T("Parameter Setting"));

	CDlg_FileMechTeaching Dlg_FileTech;
	Dlg_FileTech.DoModal();
}

void CDlg_FileTeach_Select::ClickEbtnFileTeachSelectPosition()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_MENU_FILE_TEACH_SELECT"),_T("Position Setting"));

	CDlg_HandlerHandlerEasySetting Dlg_HandlerHandlerEasySetting;
	Dlg_HandlerHandlerEasySetting.m_iHeadNo = HEAD_A;
	Dlg_HandlerHandlerEasySetting.DoModal();
}

void CDlg_FileTeach_Select::ClickEbtnFileTeachSelectDispCal()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER,BTN_PUSH,STEP_TEMP,_T("IDD_MENU_FILE_TEACH_SELECT"),_T("Dispensing Cal."));

	CDlg_HandlerHandlerDispSetting Dlg_HandlerHandlerDispSetting;
	Dlg_HandlerHandlerDispSetting.m_iHeadNo = HEAD_A;
	Dlg_HandlerHandlerDispSetting.DoModal();
}

BOOL CDlg_FileTeach_Select::PreTranslateMessage(MSG* pMsg)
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
