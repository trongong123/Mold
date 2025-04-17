// Dlg_HandlerSPDDIOControl.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_HandlerSPDDIOControl.h"

#include "MainFrm.h"
#include "OctaPadDispenserView.h"


#define UPDATE_TIMER_DIO		50

// CDlg_HandlerSPDDIOControl 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_HandlerSPDDIOControl, CDialog)

CDlg_HandlerSPDDIOControl::CDlg_HandlerSPDDIOControl(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_HandlerSPDDIOControl::IDD, pParent)
{
	m_iSelGroupNum[0] = 0;	//P축
	m_iSelGroupNum[1] = 0;	//G축
}

CDlg_HandlerSPDDIOControl::~CDlg_HandlerSPDDIOControl()
{
}

void CDlg_HandlerSPDDIOControl::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EBLB_P_AXIS_TITLE, m_TitleName[0]);
	DDX_Control(pDX, IDC_EBLB_G_AXIS_TITLE, m_TitleName[1]);

	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_INPUT_0, m_LedSigInput_P[0]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_INPUT_1, m_LedSigInput_P[1]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_INPUT_2, m_LedSigInput_P[2]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_INPUT_3, m_LedSigInput_P[3]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_INPUT_4, m_LedSigInput_P[4]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_INPUT_5, m_LedSigInput_P[5]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_INPUT_6, m_LedSigInput_P[6]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_INPUT_7, m_LedSigInput_P[7]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_INPUT_8, m_LedSigInput_P[8]);

	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_OUTPUT_0, m_LedSigOutput_P[0]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_OUTPUT_1, m_LedSigOutput_P[1]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_OUTPUT_2, m_LedSigOutput_P[2]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_OUTPUT_3, m_LedSigOutput_P[3]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_OUTPUT_4, m_LedSigOutput_P[4]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_OUTPUT_5, m_LedSigOutput_P[5]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_OUTPUT_6, m_LedSigOutput_P[6]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_OUTPUT_7, m_LedSigOutput_P[7]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_P_OUTPUT_8, m_LedSigOutput_P[8]);

	DDX_Control(pDX, IDC_SPD_BTTN_P_IN0, m_SigNameInput_P[0]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_IN1, m_SigNameInput_P[1]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_IN2, m_SigNameInput_P[2]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_IN3, m_SigNameInput_P[3]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_IN4, m_SigNameInput_P[4]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_IN5, m_SigNameInput_P[5]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_IN6, m_SigNameInput_P[6]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_IN7, m_SigNameInput_P[7]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_IN8, m_SigNameInput_P[8]);

	DDX_Control(pDX, IDC_SPD_BTTN_P_OUT0, m_SigNameOutput_P[0]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_OUT1, m_SigNameOutput_P[1]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_OUT2, m_SigNameOutput_P[2]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_OUT3, m_SigNameOutput_P[3]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_OUT4, m_SigNameOutput_P[4]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_OUT5, m_SigNameOutput_P[5]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_OUT6, m_SigNameOutput_P[6]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_OUT7, m_SigNameOutput_P[7]);
	DDX_Control(pDX, IDC_SPD_BTTN_P_OUT8, m_SigNameOutput_P[8]);


	DDX_Control(pDX, IDC_ELBL_SPD_LED_G_INPUT_0, m_LedSigInput_G[0]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_G_INPUT_1, m_LedSigInput_G[1]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_G_INPUT_2, m_LedSigInput_G[2]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_G_INPUT_3, m_LedSigInput_G[3]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_G_INPUT_4, m_LedSigInput_G[4]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_G_INPUT_5, m_LedSigInput_G[5]);
	DDX_Control(pDX, IDC_ELBL_SPD_LED_G_INPUT_6, m_LedSigInput_G[6]);

	DDX_Control(pDX, IDC_ELBL_SPD_LED_G_OUTPUT_0, m_LedSigOutput_G);

	DDX_Control(pDX, IDC_SPD_BTTN_G_IN0, m_SigNameInput_G[0]);
	DDX_Control(pDX, IDC_SPD_BTTN_G_IN1, m_SigNameInput_G[1]);
	DDX_Control(pDX, IDC_SPD_BTTN_G_IN2, m_SigNameInput_G[2]);
	DDX_Control(pDX, IDC_SPD_BTTN_G_IN3, m_SigNameInput_G[3]);
	DDX_Control(pDX, IDC_SPD_BTTN_G_IN4, m_SigNameInput_G[4]);
	DDX_Control(pDX, IDC_SPD_BTTN_G_IN5, m_SigNameInput_G[5]);
	DDX_Control(pDX, IDC_SPD_BTTN_G_IN6, m_SigNameInput_G[6]);

	DDX_Control(pDX, IDC_SPD_BTTN_G_OUT0, m_SigNameOutput_G);
}


BEGIN_MESSAGE_MAP(CDlg_HandlerSPDDIOControl, CDialog)
	ON_WM_TIMER()

	ON_BN_CLICKED(IDC_SPD_BTTN_P_OUT0, &CDlg_HandlerSPDDIOControl::OnBnClickedBttnOut_P)
	ON_BN_CLICKED(IDC_SPD_BTTN_P_OUT1, &CDlg_HandlerSPDDIOControl::OnBnClickedBttnOut_P)
	ON_BN_CLICKED(IDC_SPD_BTTN_P_OUT2, &CDlg_HandlerSPDDIOControl::OnBnClickedBttnOut_P)
	ON_BN_CLICKED(IDC_SPD_BTTN_P_OUT3, &CDlg_HandlerSPDDIOControl::OnBnClickedBttnOut_P)
	ON_BN_CLICKED(IDC_SPD_BTTN_P_OUT4, &CDlg_HandlerSPDDIOControl::OnBnClickedBttnOut_P)
	ON_BN_CLICKED(IDC_SPD_BTTN_P_OUT5, &CDlg_HandlerSPDDIOControl::OnBnClickedBttnOut_P)
	ON_BN_CLICKED(IDC_SPD_BTTN_P_OUT6, &CDlg_HandlerSPDDIOControl::OnBnClickedBttnOut_P)
	ON_BN_CLICKED(IDC_SPD_BTTN_P_OUT7, &CDlg_HandlerSPDDIOControl::OnBnClickedBttnOut_P)
	ON_BN_CLICKED(IDC_SPD_BTTN_P_OUT8, &CDlg_HandlerSPDDIOControl::OnBnClickedBttnOut_P)

	ON_BN_CLICKED(IDC_SPD_BTTN_G_OUT0, &CDlg_HandlerSPDDIOControl::OnBnClickedBttnOut_G)
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CDlg_HandlerSPDDIOControl, CDialog)
	ON_EVENT(CDlg_HandlerSPDDIOControl, IDC_EBTN_IO_CONTROL_FAS_CLOSE, DISPID_CLICK, CDlg_HandlerSPDDIOControl::ClickEbtnSPDDioDlgClose, VTS_NONE)

	ON_EVENT(CDlg_HandlerSPDDIOControl, IDC_EBTN_P_AXIS_PAGE_BEFORE, DISPID_CLICK, CDlg_HandlerSPDDIOControl::EBtnClickedChangePage_P, VTS_NONE)
	ON_EVENT(CDlg_HandlerSPDDIOControl, IDC_EBTN_P_AXIS_PAGE_AFTER, DISPID_CLICK, CDlg_HandlerSPDDIOControl::EBtnClickedChangePage_P, VTS_NONE)

	ON_EVENT(CDlg_HandlerSPDDIOControl, IDC_EBTN_G_AXIS_PAGE_BEFORE, DISPID_CLICK, CDlg_HandlerSPDDIOControl::EBtnClickedChangePage_G, VTS_NONE)
	ON_EVENT(CDlg_HandlerSPDDIOControl, IDC_EBTN_G_AXIS_PAGE_AFTER, DISPID_CLICK, CDlg_HandlerSPDDIOControl::EBtnClickedChangePage_G, VTS_NONE)

END_EVENTSINK_MAP()


// CDlg_HandlerSPDDIOControl 메시지 처리기입니다.

BOOL CDlg_HandlerSPDDIOControl::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_HandlerSPDDIOControl::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rectClient;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());
	if (pView != NULL)
	{	
		((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);
		SetWindowPos(NULL, rectClient.left+3, rectClient.top+50, 1018, 718, NULL);
	}

	SetTimer(UPDATE_TIMER_DIO, 300, NULL);

	for(int i = 0; i < 2; i++)
	{
		UpdateDisplay(i, m_iSelGroupNum[i]);
	}	

	return TRUE;
}

BOOL CDlg_HandlerSPDDIOControl::DestroyWindow()
{
	KillTimer(UPDATE_TIMER_DIO);

	return CDialog::DestroyWindow();
}

void CDlg_HandlerSPDDIOControl::ClickEbtnSPDDioDlgClose()
{
	OnOK();
}

void CDlg_HandlerSPDDIOControl::EBtnClickedChangePage_P()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_P_AXIS_PAGE_BEFORE:
		{
			if(m_iSelGroupNum[0] == 0)
			{
				AfxMessageBox(_T("First Input Page"));
				return;
			}

			m_iSelGroupNum[0]--;
		}
		break;
	case IDC_EBTN_P_AXIS_PAGE_AFTER:
		{
			if(m_iSelGroupNum[0] == 3)
			{
				AfxMessageBox(_T("Last Input Page"));
				return;
			}

			m_iSelGroupNum[0]++;
		}
		break;
	default:
		break;
	}

	UpdateDisplay(0, m_iSelGroupNum[0]);
}

void CDlg_HandlerSPDDIOControl::EBtnClickedChangePage_G()
{
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();

	switch(nIDEvent)
	{
	case IDC_EBTN_G_AXIS_PAGE_BEFORE:
		{
			if(m_iSelGroupNum[1] == 0)
			{
				AfxMessageBox(_T("First Input Page"));
				return;
			}

			m_iSelGroupNum[1]--;
		}
		break;
	case IDC_EBTN_G_AXIS_PAGE_AFTER:
		{
			if(m_iSelGroupNum[1] == 3)
			{
				AfxMessageBox(_T("Last Input Page"));
				return;
			}

			m_iSelGroupNum[1]++;
		}
		break;
	default:
		break;
	}

	UpdateDisplay(1, m_iSelGroupNum[1]);
}

void CDlg_HandlerSPDDIOControl::UpdateDisplay(int nType, int iGroupNo)
{
	//////////////////////////////////////////////////////////////////////////
	if(nType != 0 && nType != 1)
	{
		AfxMessageBox(_T("IO Define Error"));
		return;
	}

	if(iGroupNo > 3 || iGroupNo < 0)
	{
		AfxMessageBox(_T("Unknow Group Number. Please Try to Select the Group Number"));
		return;
	}
	//////////////////////////////////////////////////////////////////////////
	CString strTemp[2] = {_T(""), _T("")};
	CString strPageTitle[2] = {_T("P_AXIS"), _T("G_AXIS")};
	
	strTemp[nType].Format(_T("%s_%d"), strPageTitle[nType], iGroupNo+1);

	//Edit Box
	m_TitleName[nType].SetWindowText(strTemp[nType]);

	//////////////////////////////////////////////////////////////////////////

	Display_IO_List(nType, iGroupNo);
}

void CDlg_HandlerSPDDIOControl::Display_IO_List(int nType, int iGruopNo)
{
	CString strTemp = _T("");

	switch(nType)
	{
	case 0:	//P축
		{
			//Input
			strTemp.Format(_T("[IN] : CYLINDER_%d_UP_POS"), iGruopNo+1);				m_SigNameInput_P[0].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : CYLINDER_%d_DOWN_POS"), iGruopNo+1);				m_SigNameInput_P[1].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : GATE_%d_OPEN_POS"), iGruopNo+1);					m_SigNameInput_P[2].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : GATE_%d_CLOSE_POS"), iGruopNo+1);					m_SigNameInput_P[3].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : ASSEMBLE_%d_SENSOR"), iGruopNo+1);				m_SigNameInput_P[4].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : SYRINGE_%d_SENSOR"), iGruopNo+1);					m_SigNameInput_P[5].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : SUCTION_%d_VAC"), iGruopNo+1);					m_SigNameInput_P[6].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : SYRINGE_%d_AIR"), iGruopNo+1);					m_SigNameInput_P[7].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : NONE"));											m_SigNameInput_P[8].SetWindowText(strTemp);


			//Output
			strTemp.Format(_T("[OUT] : CYLINDER_%d_UP_SOL"), iGruopNo+1);				m_SigNameOutput_P[0].SetWindowText(strTemp);
			strTemp.Format(_T("[OUT] : CYLINDER_%d_DOWN_SOL"), iGruopNo+1);				m_SigNameOutput_P[1].SetWindowText(strTemp);
			strTemp.Format(_T("[OUT] : PURGE_%d_SOL"), iGruopNo+1);									m_SigNameOutput_P[2].SetWindowText(strTemp);
			strTemp.Format(_T("[OUT] : NONE"));											m_SigNameOutput_P[3].SetWindowText(strTemp);
			strTemp.Format(_T("[OUT] : NONE"));											m_SigNameOutput_P[4].SetWindowText(strTemp);
			strTemp.Format(_T("[OUT] : NONE"));											m_SigNameOutput_P[5].SetWindowText(strTemp);
			strTemp.Format(_T("[OUT] : NONE"));											m_SigNameOutput_P[6].SetWindowText(strTemp);
			strTemp.Format(_T("[OUT] : NONE"));											m_SigNameOutput_P[7].SetWindowText(strTemp);
			strTemp.Format(_T("[OUT] : NONE"));											m_SigNameOutput_P[8].SetWindowText(strTemp);
		}
		break;
	case 1:	//G축
		{
			//Input
			strTemp.Format(_T("[IN] : NONE_%d"), iGruopNo+1);				m_SigNameInput_G[0].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : NONE_%d"), iGruopNo+1);				m_SigNameInput_G[1].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : NONE_%d"), iGruopNo+1);				m_SigNameInput_G[2].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : NONE_%d"), iGruopNo+1);				m_SigNameInput_G[3].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : NONE_%d"), iGruopNo+1);				m_SigNameInput_G[4].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : NONE_%d"), iGruopNo+1);				m_SigNameInput_G[5].SetWindowText(strTemp);
			strTemp.Format(_T("[IN] : NONE_%d"), iGruopNo+1);				m_SigNameInput_G[6].SetWindowText(strTemp);
	


			//Output
			strTemp.Format(_T("[OUT] : NONE_%d"), iGruopNo+1);				m_SigNameOutput_G.SetWindowText(strTemp);
		}
		break;
	default:
		break;
	}
}

void CDlg_HandlerSPDDIOControl::OnBnClickedBttnOut_P()
{
	int iOutputNo = 0;
	int nIO_StartNum = 0;

	nIO_StartNum = m_iSelGroupNum[0] * 9;

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_SPD_BTTN_P_OUT0:	{	iOutputNo = nIO_StartNum + 0;	}	break;
	case IDC_SPD_BTTN_P_OUT1:	{	iOutputNo = nIO_StartNum + 1;	}	break;
	case IDC_SPD_BTTN_P_OUT2:	{	iOutputNo = nIO_StartNum + 2;	}	break;
	case IDC_SPD_BTTN_P_OUT3:	{	iOutputNo = nIO_StartNum + 3;	}	break;
	case IDC_SPD_BTTN_P_OUT4:	{	iOutputNo = nIO_StartNum + 4;	}	break;
	case IDC_SPD_BTTN_P_OUT5:	{	iOutputNo = nIO_StartNum + 5;	}	break;
	case IDC_SPD_BTTN_P_OUT6:	{	iOutputNo = nIO_StartNum + 6;	}	break;
	case IDC_SPD_BTTN_P_OUT7:	{	iOutputNo = nIO_StartNum + 7;	}	break;
	case IDC_SPD_BTTN_P_OUT8:	{	iOutputNo = nIO_StartNum + 8;	}	break;

	default:
		{	return;		}		
	}

	if(g_pDeviceFAS_PR->Dio_OutBitRead(iOutputNo) == TRUE)
	{	g_pDeviceFAS_PR->Dio_OutBitWrite(iOutputNo, FALSE);	}
	else
	{	g_pDeviceFAS_PR->Dio_OutBitWrite(iOutputNo, TRUE);	}
}

void CDlg_HandlerSPDDIOControl::OnBnClickedBttnOut_G()
{
	int iOutputNo = 0;
	int nIO_StartNum = 0;

	nIO_StartNum = 36 + m_iSelGroupNum[1];

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_SPD_BTTN_G_OUT0:	{	iOutputNo = nIO_StartNum + 0;	}	break;

	default:
		{	return;		}		
	}

	if(g_pDeviceFAS_PR->Dio_OutBitRead(iOutputNo) == TRUE)
	{	g_pDeviceFAS_PR->Dio_OutBitWrite(iOutputNo, FALSE);	}
	else
	{	g_pDeviceFAS_PR->Dio_OutBitWrite(iOutputNo, TRUE);	}
}

void CDlg_HandlerSPDDIOControl::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent)
	{
	case UPDATE_TIMER_DIO:
		{
			BOOL bOn, bLEDMode;
			int nIO_StartNum = 0;
			int nIO_InputIndex[9] = {0, };
			int nIO_OutputIndex[9] = {0, };

			//////////////////////////////////////////////////////////////////////////
			//IO Index 설정 (Input)

			//------------------------------------//P축 - Start
			
			nIO_StartNum = m_iSelGroupNum[0] * 9;

			//Input
			for(int i = 0; i < 9; i++)
			{
				bOn = g_pDeviceFAS_PR->Dio_InBitRead(nIO_StartNum + i);
				bLEDMode = ((m_LedSigInput_P[i].GetBackColor() == LIME) ? TRUE : FALSE);

				if( bOn == bLEDMode )
				{	continue;	}

				if(bOn == TRUE)
				{
					if(m_LedSigInput_P[i].GetBackColor() != LIME)
					{	m_LedSigInput_P[i].SetBackColor(LIME);	}
				}
				else
				{
					if(m_LedSigInput_P[i].GetBackColor() != LIGHTGRAY)
					{	m_LedSigInput_P[i].SetBackColor(LIGHTGRAY);	}
				}
			}

			//Output
			for(int i = 0; i < 9; i++)
			{
				bOn = g_pDeviceFAS_PR->Dio_OutBitRead(nIO_StartNum + i);
				bLEDMode = ((m_LedSigOutput_P[i].GetBackColor() == ORANGERED) ? TRUE : FALSE);

				if( bOn == bLEDMode )
				{	continue;	}

				if(bOn == TRUE)
				{
					if(m_LedSigOutput_P[i].GetBackColor() != ORANGERED)
					{	m_LedSigOutput_P[i].SetBackColor(ORANGERED);	}
				}
				else
				{
					if(m_LedSigOutput_P[i].GetBackColor() != LIGHTGRAY)
					{	m_LedSigOutput_P[i].SetBackColor(LIGHTGRAY);	}
				}
			}
			
			//------------------------------------//P축 - End
			

			//------------------------------------//G축 - Start

			nIO_StartNum = 36 + m_iSelGroupNum[1] * 7;

			//Input
			for(int i = 0; i < 7; i++)
			{
				bOn = g_pDeviceFAS_PR->Dio_InBitRead(nIO_StartNum + i);
				bLEDMode = ((m_LedSigInput_G[i].GetBackColor() == LIME) ? TRUE : FALSE);

				if( bOn == bLEDMode )
				{	continue;	}

				if(bOn == TRUE)
				{
					if(m_LedSigInput_G[i].GetBackColor() != LIME)
					{	m_LedSigInput_G[i].SetBackColor(LIME);	}
				}
				else
				{
					if(m_LedSigInput_G[i].GetBackColor() != LIGHTGRAY)
					{	m_LedSigInput_G[i].SetBackColor(LIGHTGRAY);	}
				}
			}

			//Output
			nIO_StartNum = 36 + m_iSelGroupNum[1];
			bOn = g_pDeviceFAS_PR->Dio_OutBitRead(nIO_StartNum);
			bLEDMode = ((m_LedSigOutput_G.GetBackColor() == ORANGERED) ? TRUE : FALSE);

			if(bOn != bLEDMode)
			{	
				if(bOn == TRUE)
				{
					if(m_LedSigOutput_G.GetBackColor() != ORANGERED)
					{	m_LedSigOutput_G.SetBackColor(ORANGERED);	}
				}
				else
				{
					if(m_LedSigOutput_G.GetBackColor() != LIGHTGRAY)
					{	m_LedSigOutput_G.SetBackColor(LIGHTGRAY);	}
				}
			}

			//------------------------------------//G축 - End
		}
		break;
	default:
		break;
	}

	CDialog::OnTimer(nIDEvent);
}



