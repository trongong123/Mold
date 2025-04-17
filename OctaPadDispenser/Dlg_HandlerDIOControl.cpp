// Dlg_HandlerDIOControl.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MainFrm.h"
#include "OctaPadDispenser.h"
#include "OctaPadDispenserView.h"
#include "Dlg_HandlerDIOControl.h"

#define UPDATE_TIMER_2			100

#define MAX_MODULE_IO_NO		32
#define MAX_INPUT_NO			32
#define MAX_OUTPUT_NO			32

// CDlg_HandlerDIOControl 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_HandlerDIOControl, CDialog)

CDlg_HandlerDIOControl::CDlg_HandlerDIOControl(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_HandlerDIOControl::IDD, pParent)
{

}

CDlg_HandlerDIOControl::~CDlg_HandlerDIOControl()
{
}

void CDlg_HandlerDIOControl::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_0, m_LedInput[0]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_1, m_LedInput[1]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_2, m_LedInput[2]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_3, m_LedInput[3]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_4, m_LedInput[4]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_5, m_LedInput[5]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_6, m_LedInput[6]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_7, m_LedInput[7]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_8, m_LedInput[8]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_9, m_LedInput[9]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_10, m_LedInput[10]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_11, m_LedInput[11]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_12, m_LedInput[12]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_13, m_LedInput[13]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_14, m_LedInput[14]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_15, m_LedInput[15]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_16, m_LedInput[16]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_17, m_LedInput[17]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_18, m_LedInput[18]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_19, m_LedInput[19]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_20, m_LedInput[20]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_21, m_LedInput[21]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_22, m_LedInput[22]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_23, m_LedInput[23]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_24, m_LedInput[24]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_25, m_LedInput[25]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_26, m_LedInput[26]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_27, m_LedInput[27]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_28, m_LedInput[28]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_29, m_LedInput[29]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_30, m_LedInput[30]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_31, m_LedInput[31]);

	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_0, m_LedOutput[0]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_1, m_LedOutput[1]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_2, m_LedOutput[2]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_3, m_LedOutput[3]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_4, m_LedOutput[4]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_5, m_LedOutput[5]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_6, m_LedOutput[6]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_7, m_LedOutput[7]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_8, m_LedOutput[8]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_9, m_LedOutput[9]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_10, m_LedOutput[10]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_11, m_LedOutput[11]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_12, m_LedOutput[12]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_13, m_LedOutput[13]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_14, m_LedOutput[14]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_15, m_LedOutput[15]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_16, m_LedOutput[16]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_17, m_LedOutput[17]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_18, m_LedOutput[18]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_19, m_LedOutput[19]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_20, m_LedOutput[20]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_21, m_LedOutput[21]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_22, m_LedOutput[22]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_23, m_LedOutput[23]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_24, m_LedOutput[24]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_25, m_LedOutput[25]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_26, m_LedOutput[26]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_27, m_LedOutput[27]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_28, m_LedOutput[28]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_29, m_LedOutput[29]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_30, m_LedOutput[30]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_31, m_LedOutput[31]);
}


BEGIN_MESSAGE_MAP(CDlg_HandlerDIOControl, CDialog)
	ON_WM_TIMER()
//	ON_BN_CLICKED(IDOK, &CDlg_HandlerDIOControl::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTTN_OUT0, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT1, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT2, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT3, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT4, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT5, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT6, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT7, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT8, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT9, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT10, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT11, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT12, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT13, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT14, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT15, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT16, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT17, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT18, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT19, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT20, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT21, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT22, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT23, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT24, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT25, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT26, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT27, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT28, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT29, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT30, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT31, &CDlg_HandlerDIOControl::OnBnClickedBttnOut)
END_MESSAGE_MAP()


// CDlg_HandlerDIOControl 메시지 처리기입니다.
BOOL CDlg_HandlerDIOControl::OnInitDialog()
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

	SetTimer(UPDATE_TIMER_2, 500, NULL);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CDlg_HandlerDIOControl::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	switch (nIDEvent)
	{
	case UPDATE_TIMER_2:
		{
			BOOL bOn, bLEDMode;

			//Ajin N3CAT DI/DO IO Start
			for(int i = 0; i < MAX_INPUT_NO; i++)
			{
				bOn = g_pDevice_Dio->Dio_InBitRead(i);
				bLEDMode = (m_LedInput[i].GetBackColor() == LIME) ? TRUE : FALSE; //MIDRED) ? TRUE : FALSE;

				if( bOn == bLEDMode ) continue;

				(bOn == TRUE) ? 
					m_LedInput[i].SetBackColor(LIME)
					:m_LedInput[i].SetBackColor(LIGHTGRAY);
			}
			for(int i = 0; i < MAX_OUTPUT_NO; i++)
			{
				bOn = g_pDevice_Dio->Dio_OutBitRead(i);
				bLEDMode = (m_LedOutput[i].GetBackColor() == ORANGERED) ? TRUE : FALSE;

				if( bOn == bLEDMode ) continue;

				(bOn == TRUE) ? 
					m_LedOutput[i].SetBackColor(ORANGERED)
					:m_LedOutput[i].SetBackColor(LIGHTGRAY);
			}

			UpdateData(FALSE);
		}
		break;
	default:
		break;
	}

	CDialog::OnTimer(nIDEvent);
}

//void CDlg_HandlerDIOControl::OnBnClickedOk()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	KillTimer(UPDATE_TIMER_2);
//
//	//작업자에 의한 강제 IO OFF 가능성있음으로 BY_PASS 신호 살리자//
//	g_pDevice_Dio->Dio_OutBitWrite(OUT_DOOR_BY_PASS, TRUE);
//
//	OnOK();
//}

void CDlg_HandlerDIOControl::OnBnClickedBttnOut()
{
	if(g_prcMain.m_bEQ_Running == TRUE) //Run 중일 때는 강제 reset 못함//
		return;

	int i=0;

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_BTTN_OUT0:	{	i = 0;	}	break;
	case IDC_BTTN_OUT1:	{	i = 1;	}	break;
	case IDC_BTTN_OUT2:	{	i = 2;	}	break;
	case IDC_BTTN_OUT3:	{	i = 3;	}	break;
	case IDC_BTTN_OUT4:	{	i = 4;	}	break;
	case IDC_BTTN_OUT5:	{	i = 5;	}	break;
	case IDC_BTTN_OUT6:	{	i = 6;	}	break;
	case IDC_BTTN_OUT7:	{	i = 7;	}	break;
	case IDC_BTTN_OUT8:	{	i = 8;	}	break;
	case IDC_BTTN_OUT9:	{	i = 9;	}	break;
	case IDC_BTTN_OUT10:	{	i = 10;	}	break;
	case IDC_BTTN_OUT11:	{	i = 11;	}	break;
	case IDC_BTTN_OUT12:	{	i = 12;	}	break;
	case IDC_BTTN_OUT13:	{	i = 13;	}	break;
	case IDC_BTTN_OUT14:	{	i = 14;	}	break;
	case IDC_BTTN_OUT15:	{	i = 15;	}	break;
	case IDC_BTTN_OUT16:	{	i = 16;	}	break;
	case IDC_BTTN_OUT17:	{	i = 17;	}	break;
	case IDC_BTTN_OUT18:	{	i = 18;	}	break;
	case IDC_BTTN_OUT19:	{	i = 19;	}	break;
	case IDC_BTTN_OUT20:	{	i = 20;	}	break;
	case IDC_BTTN_OUT21:	{	i = 21;	}	break;
	case IDC_BTTN_OUT22:	{	i = 22;	}	break;
	case IDC_BTTN_OUT23:	{	i = 23;	}	break;
	case IDC_BTTN_OUT24:	{	i = 24;	}	break;
	case IDC_BTTN_OUT25:	{	i = 25;	}	break;
	case IDC_BTTN_OUT26:	{	i = 26;	}	break;
	case IDC_BTTN_OUT27:	{	i = 27;	}	break;
	case IDC_BTTN_OUT28:	{	i = 28;	}	break;
	case IDC_BTTN_OUT29:	{	i = 29;	}	break;
	case IDC_BTTN_OUT30:	{	i = 30;	}	break;
	case IDC_BTTN_OUT31:	{	i = 31;	}	break;
	default:
		return;
	}

	if(g_prcMain.m_bEQ_Running == FALSE) //Run중일때는 강제 io control 못하게...//
	{
		if(i < MAX_OUTPUT_NO) 
		{
			if(g_pDevice_Dio->Dio_OutBitRead(i))
			{	g_pDevice_Dio->Dio_OutBitWrite( i, FALSE);	}
			else
			{	g_pDevice_Dio->Dio_OutBitWrite( i, TRUE);	}
		}
	}
}

BOOL CDlg_HandlerDIOControl::PreTranslateMessage(MSG* pMsg)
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
BEGIN_EVENTSINK_MAP(CDlg_HandlerDIOControl, CDialog)
	ON_EVENT(CDlg_HandlerDIOControl, IDC_EBTN_HANDLER_IO_CONTROL_CLOSE, DISPID_CLICK, CDlg_HandlerDIOControl::ClickEbtnHandlerIoControlClose, VTS_NONE)
END_EVENTSINK_MAP()

void CDlg_HandlerDIOControl::ClickEbtnHandlerIoControlClose()
{
	KillTimer(UPDATE_TIMER_2);

	//작업자에 의한 강제 IO OFF 가능성있음으로 BY_PASS 신호 살리자//
	g_pDevice_Dio->Dio_OutBitWrite(OUT_DOOR_BY_PASS, TRUE);

	OnOK();
}

BOOL CDlg_HandlerDIOControl::DestroyWindow()
{
//	KillTimer(UPDATE_TIMER_2);

	return CDialog::DestroyWindow();
}
