// Dlg_IDLEPurgeMode.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_IDLEPurgeMode.h"


// CDlg_IDLEPurgeMode 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_IDLEPurgeMode, CDialog)

CDlg_IDLEPurgeMode::CDlg_IDLEPurgeMode(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_IDLEPurgeMode::IDD, pParent)
{

}

CDlg_IDLEPurgeMode::~CDlg_IDLEPurgeMode()
{
}

void CDlg_IDLEPurgeMode::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EBLB_IDLE_PURGE_TITLE, m_ctrlElblTilte);

	DDX_Control(pDX, IDC_EBLB_IDLE_PURGE_DISPLAY_H1, m_ctrlElblHeadSelect[0]);
	DDX_Control(pDX, IDC_EBLB_IDLE_PURGE_DISPLAY_H2, m_ctrlElblHeadSelect[1]);
	DDX_Control(pDX, IDC_EBLB_IDLE_PURGE_DISPLAY_H3, m_ctrlElblHeadSelect[2]);
	DDX_Control(pDX, IDC_EBLB_IDLE_PURGE_DISPLAY_H4, m_ctrlElblHeadSelect[3]);

	DDX_Control(pDX, IDC_EBLB_IDLE_PURGE_DISPLAY_TIME, m_ctrlElblTime);
	DDX_Control(pDX, IDC_EBLB_IDLE_PURGE_DISPLAY_COUNT, m_ctrlElblCount);

	DDX_Control(pDX, IDC_EBLB_IDLE_PURGE_DISPLAY_REMOVE_AMOUNT1, m_ctrlElblRemovalAmount[0]);
	DDX_Control(pDX, IDC_EBLB_IDLE_PURGE_DISPLAY_REMOVE_AMOUNT2, m_ctrlElblRemovalAmount[1]);
	DDX_Control(pDX, IDC_EBLB_IDLE_PURGE_DISPLAY_REMOVE_AMOUNT3, m_ctrlElblRemovalAmount[2]);
	DDX_Control(pDX, IDC_EBLB_IDLE_PURGE_DISPLAY_REMOVE_AMOUNT4, m_ctrlElblRemovalAmount[3]);
}


BEGIN_MESSAGE_MAP(CDlg_IDLEPurgeMode, CDialog)
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CDlg_IDLEPurgeMode, CDialog)
	ON_EVENT(CDlg_IDLEPurgeMode, IDC_EBTN_IDLE_PURGE_CLOSE, DISPID_CLICK, CDlg_IDLEPurgeMode::ClickEbtnStopClose, VTS_NONE)


END_EVENTSINK_MAP()


BOOL CDlg_IDLEPurgeMode::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_IDLEPurgeMode::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_bShowDlg = FALSE;
	

	return TRUE;
}

BOOL CDlg_IDLEPurgeMode::DestroyWindow()
{

	return CDialog::DestroyWindow();
}

void CDlg_IDLEPurgeMode::DisplayTimeCount()
{
	CString strText = _T("");
	strText.Format(_T("%d"), g_prcMain.m_nIdleCount);
	m_ctrlElblCount.SetWindowText(strText);
	//////////////////////////////////////////////////////////////////////////
	double dTimeSpan = (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dIdlePurgeCycleTime*60.0) - g_prcMain.m_dIdleTimeCur;
	int ihour = 0, iMin = 0, iSec = 0;

	iSec = int(dTimeSpan) % 60;
	iMin = int(dTimeSpan / 60.0) % 60;
	ihour = (int)((dTimeSpan / 60.0) / 60.0);

	strText.Format(_T("%02d:%02d:%02d"), ihour, iMin, iSec);
	m_ctrlElblTime.SetWindowText(strText);
}

void CDlg_IDLEPurgeMode::DisplayTotalUsedAmount(int iHeadNo, double dUsedAmount)
{
	CString strData = _T("");
	strData.Format(_T("%.3f"), dUsedAmount/1000.0);
	m_ctrlElblRemovalAmount[iHeadNo].SetWindowText(strData);
}

void CDlg_IDLEPurgeMode::SetInitDlg()
{
	m_ctrlElblTilte.SetWindowText(_T("IDLE PURGE MODE"));
	m_ctrlElblTilte.SetBackColorInterior(LIGHTSTEELBLUE);
	m_bShowDlg = TRUE;

	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		if(g_prcMain.m_bUseHeadSelect[iHeadNo] == TRUE)
		{	m_ctrlElblHeadSelect[iHeadNo].SetBackColorInterior(LAWNGREEN);	}
		else
		{	m_ctrlElblHeadSelect[iHeadNo].SetBackColorInterior(DIMGRAY);	}
	}
	m_ctrlElblTime.SetWindowText(_T("00:00:00"));
	m_ctrlElblCount.SetWindowText(_T("0"));

	this->ShowWindow(SW_SHOW);
}

void CDlg_IDLEPurgeMode::SetCloseDlg()
{
	m_bShowDlg = FALSE;
	this->ShowWindow(SW_HIDE);
}

void CDlg_IDLEPurgeMode::ClickEbtnStopClose()
{
	m_ctrlElblTilte.SetWindowText(_T("IDLE PURGE CLOSING...[WAIT]"));
	m_ctrlElblTilte.SetBackColorInterior(YELLOW);
	m_bShowDlg = FALSE;
	//this->ShowWindow(SW_HIDE);
}
