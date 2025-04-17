// Dlg_Auto_CountReset_Time.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_Auto_CountReset_Time.h"


// CDlg_Auto_CountReset_Time 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_Auto_CountReset_Time, CDialog)

CDlg_Auto_CountReset_Time::CDlg_Auto_CountReset_Time(CWnd* pParent /*=NULL*/)
: CDialog(CDlg_Auto_CountReset_Time::IDD, pParent)
{

}

CDlg_Auto_CountReset_Time::~CDlg_Auto_CountReset_Time()
{
}

void CDlg_Auto_CountReset_Time::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_COMBO_AUTO_COUNT_RESET_TIME_HOUR,			m_ctrlCmb_ResetTime[0]);
	DDX_Control(pDX, IDC_COMBO_AUTO_COUNT_RESET_TIME_MINUTE,		m_ctrlCmb_ResetTime[1]);
	DDX_Control(pDX, IDC_EBTN_AUTO_RESET_TIME_DISP,					m_ctrl_ResetTimeDisplay);

}


BEGIN_MESSAGE_MAP(CDlg_Auto_CountReset_Time, CDialog)
	ON_CBN_SELCHANGE(IDC_COMBO_AUTO_COUNT_RESET_TIME_HOUR, &CDlg_Auto_CountReset_Time::OnCbnSelchangeComboAutoCountResetTimeHour)
	ON_CBN_SELCHANGE(IDC_COMBO_AUTO_COUNT_RESET_TIME_MINUTE, &CDlg_Auto_CountReset_Time::OnCbnSelchangeComboAutoCountResetTimeMinute)
END_MESSAGE_MAP()


BOOL CDlg_Auto_CountReset_Time::OnInitDialog()
{
	CDialog::OnInitDialog();

	CString strTemp;
	int i=0;

	// 미리 기조값 입력 후 DoModal 실행함.
	//m_iResetTime_Hour = 0;
	//m_iResetTime_Minute = 0;


	for(i = 0; i < 24; i++)
	{
		strTemp.Format(_T("%d"), i);
		m_ctrlCmb_ResetTime[0].AddString(strTemp);

		if(m_iResetTime_Hour == i)
		{
			m_ctrlCmb_ResetTime[0].SetCurSel(i);
		}
	}
	m_ctrlCmb_ResetTime[0].AddString(_T("99"));	// Auto reset 안함.
	if(m_iResetTime_Hour == 99)
	{
		m_ctrlCmb_ResetTime[0].SetCurSel(24);
	}

	for(i = 0; i < 6; i++)
	{
		strTemp.Format(_T("%d"), i*10);
		m_ctrlCmb_ResetTime[1].AddString(strTemp);

		if(m_iResetTime_Minute == i*10)
		{
			m_ctrlCmb_ResetTime[1].SetCurSel(i);
		}
	}
	m_ctrlCmb_ResetTime[1].AddString(_T("99"));	// Auto reset 안함.
	if(m_iResetTime_Minute == 99)
	{
		m_ctrlCmb_ResetTime[1].SetCurSel(6);
	}

	UpdateResetTime();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}



// CDlg_Auto_CountReset_Time 메시지 처리기입니다.

BOOL CDlg_Auto_CountReset_Time::PreTranslateMessage(MSG* pMsg)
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


void CDlg_Auto_CountReset_Time::OnCbnSelchangeComboAutoCountResetTimeHour()
{
	int iCurSel = m_ctrlCmb_ResetTime[0].GetCurSel();

	CString strTemp;
	m_ctrlCmb_ResetTime[0].GetLBText(iCurSel, strTemp);
	
	m_iResetTime_Hour = atoi(strTemp);

	UpdateResetTime();
}

void CDlg_Auto_CountReset_Time::OnCbnSelchangeComboAutoCountResetTimeMinute()
{
	int iCurSel = m_ctrlCmb_ResetTime[1].GetCurSel();

	//m_iResetTime_Minute = iCurSel*10;

	CString strTemp;
	m_ctrlCmb_ResetTime[1].GetLBText(iCurSel, strTemp);

	m_iResetTime_Minute = atoi(strTemp);

	UpdateResetTime();
}

void CDlg_Auto_CountReset_Time::UpdateResetTime()
{
	CString strTemp;

	if(m_iResetTime_Hour == 99 || m_iResetTime_Minute == 99)
	{
		strTemp.Format(_T("Manual Reset"));
	}
	else
	{
		strTemp.Format("%02d:%02d %s", m_iResetTime_Hour%12, m_iResetTime_Minute, 
			((m_iResetTime_Hour/12)>0 ? _T("PM") : _T("AM")) );
	}
	m_ctrl_ResetTimeDisplay.SetCaption(strTemp);
	m_strReturn = strTemp;
}
