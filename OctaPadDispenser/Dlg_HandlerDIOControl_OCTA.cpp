// Dlg_HandlerDIOControl_OCTA.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_HandlerDIOControl_OCTA.h"

// CDlg_HandlerDIOControl_OCTA 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_HandlerDIOControl_OCTA, CDialog)

CDlg_HandlerDIOControl_OCTA::CDlg_HandlerDIOControl_OCTA(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_HandlerDIOControl_OCTA::IDD, pParent)
{

}

CDlg_HandlerDIOControl_OCTA::~CDlg_HandlerDIOControl_OCTA()
{
}

void CDlg_HandlerDIOControl_OCTA::DoDataExchange(CDataExchange* pDX)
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
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_32, m_LedInput[32]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_33, m_LedInput[33]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_34, m_LedInput[34]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_35, m_LedInput[35]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_36, m_LedInput[36]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_37, m_LedInput[37]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_38, m_LedInput[38]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_39, m_LedInput[39]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_40, m_LedInput[40]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_41, m_LedInput[41]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_42, m_LedInput[42]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_43, m_LedInput[43]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_44, m_LedInput[44]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_45, m_LedInput[45]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_46, m_LedInput[46]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_47, m_LedInput[47]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_48, m_LedInput[48]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_49, m_LedInput[49]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_50, m_LedInput[50]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_51, m_LedInput[51]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_52, m_LedInput[52]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_53, m_LedInput[53]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_54, m_LedInput[54]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_55, m_LedInput[55]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_56, m_LedInput[56]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_57, m_LedInput[57]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_58, m_LedInput[58]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_59, m_LedInput[59]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_60, m_LedInput[60]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_61, m_LedInput[61]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_62, m_LedInput[62]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_63, m_LedInput[63]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_64, m_LedInput[64]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_65, m_LedInput[65]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_66, m_LedInput[66]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_67, m_LedInput[67]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_68, m_LedInput[68]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_69, m_LedInput[69]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_70, m_LedInput[70]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_71, m_LedInput[71]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_72, m_LedInput[72]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_73, m_LedInput[73]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_74, m_LedInput[74]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_75, m_LedInput[75]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_76, m_LedInput[76]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_77, m_LedInput[77]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_78, m_LedInput[78]);
	DDX_Control(pDX, IDC_ELBL_LED_INPUT_79, m_LedInput[79]);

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
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_32, m_LedOutput[32]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_33, m_LedOutput[33]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_34, m_LedOutput[34]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_35, m_LedOutput[35]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_36, m_LedOutput[36]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_37, m_LedOutput[37]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_38, m_LedOutput[38]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_39, m_LedOutput[39]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_40, m_LedOutput[40]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_41, m_LedOutput[41]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_42, m_LedOutput[42]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_43, m_LedOutput[43]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_44, m_LedOutput[44]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_45, m_LedOutput[45]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_46, m_LedOutput[46]);
	DDX_Control(pDX, IDC_ELBL_LED_OUTPUT_47, m_LedOutput[47]);

}


BEGIN_MESSAGE_MAP(CDlg_HandlerDIOControl_OCTA, CDialog)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDOK, &CDlg_HandlerDIOControl_OCTA::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTTN_OUT0, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT1, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT2, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT3, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT4, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT5, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT6, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT7, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT8, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT9, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT10, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT11, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT12, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT13, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT14, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT15, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT16, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT17, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT18, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT19, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT20, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT21, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT22, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT23, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT24, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT25, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT26, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT27, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT28, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT29, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT30, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
	ON_BN_CLICKED(IDC_BTTN_OUT31, &CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut)
END_MESSAGE_MAP()


// CDlg_HandlerDIOControl_OCTA 메시지 처리기입니다.
BOOL CDlg_HandlerDIOControl_OCTA::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_pShareMem->m_pShareData->bShow[HEAD_A] = false;
	m_pShareMem->m_pShareData->bShow[HEAD_B] = false;

	SetTimer(UPDATE_TIMER_2, 500, NULL);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CDlg_HandlerDIOControl_OCTA::OnTimer(UINT_PTR nIDEvent)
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
				bLEDMode = (m_LedInput[i].GetBackColor() == MIDRED) ? TRUE : FALSE;

				if( bOn == bLEDMode ) continue;

				(bOn == TRUE) ? 
					m_LedInput[i].SetBackColor(MIDRED)
					:m_LedInput[i].SetBackColor(LIGHTGRAY);
			}
			for(int i = 0; i < MAX_OUTPUT_NO; i++)
			{
				bOn = g_pDevice_Dio->Dio_OutBitRead(i);
				bLEDMode = (m_LedOutput[i].GetBackColor() == MIDRED) ? TRUE : FALSE;

				if( bOn == bLEDMode ) continue;

				(bOn == TRUE) ? 
					m_LedOutput[i].SetBackColor(MIDRED)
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

void CDlg_HandlerDIOControl_OCTA::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	KillTimer(UPDATE_TIMER_2);

	//vision display
	m_pShareMem->m_pShareData->bAuto[HEAD_A] = true;
	m_pShareMem->m_pShareData->bAuto[HEAD_B] = true;

	m_pShareMem->m_pShareData->bShow[HEAD_A] = true;
	m_pShareMem->m_pShareData->bShow[HEAD_B] = true;

	m_pShareMem->m_pShareData->DispArea[HEAD_A].left = 10;
	m_pShareMem->m_pShareData->DispArea[HEAD_A].top = 170;
	m_pShareMem->m_pShareData->DispArea[HEAD_A].right = 280;
	m_pShareMem->m_pShareData->DispArea[HEAD_A].bottom = 374;

	m_pShareMem->m_pShareData->DispArea[HEAD_B].left = 10;
	m_pShareMem->m_pShareData->DispArea[HEAD_B].top = 376;
	m_pShareMem->m_pShareData->DispArea[HEAD_B].right = 280;
	m_pShareMem->m_pShareData->DispArea[HEAD_B].bottom = 580;

	m_pShareMem->m_pShareData->UI_Type[HEAD_A] = 0; //align
	m_pShareMem->m_pShareData->UI_Type[HEAD_B] = 0; //align

	OnOK();
}

void CDlg_HandlerDIOControl_OCTA::OnBnClickedBttnOut()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int i=0;

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_BTTN_OUT0:		{	i = 0;	}	break;
	case IDC_BTTN_OUT1:		{	i = 1;	}	break;
	case IDC_BTTN_OUT2:		{	i = 2;	}	break;
	case IDC_BTTN_OUT3:		{	i = 3;	}	break;
	case IDC_BTTN_OUT4:		{	i = 4;	}	break;
	case IDC_BTTN_OUT5:		{	i = 5;	}	break;
	case IDC_BTTN_OUT6:		{	i = 6;	}	break;
	case IDC_BTTN_OUT7:		{	i = 7;	}	break;
	case IDC_BTTN_OUT8:		{	i = 8;	}	break;
	case IDC_BTTN_OUT9:		{	i = 9;	}	break;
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
	case IDC_BTTN_OUT32:	{	i = 32;	}	break;
	case IDC_BTTN_OUT33:	{	i = 33;	}	break;
	case IDC_BTTN_OUT34:	{	i = 34;	}	break;
	case IDC_BTTN_OUT35:	{	i = 35;	}	break;
	case IDC_BTTN_OUT36:	{	i = 36;	}	break;
	case IDC_BTTN_OUT37:	{	i = 37;	}	break;
	case IDC_BTTN_OUT38:	{	i = 38;	}	break;
	case IDC_BTTN_OUT39:	{	i = 39;	}	break;
	case IDC_BTTN_OUT40:	{	i = 40;	}	break;
	case IDC_BTTN_OUT41:	{	i = 41;	}	break;
	case IDC_BTTN_OUT42:	{	i = 42;	}	break;
	case IDC_BTTN_OUT43:	{	i = 43;	}	break;
	case IDC_BTTN_OUT44:	{	i = 44;	}	break;
	case IDC_BTTN_OUT45:	{	i = 45;	}	break;
	case IDC_BTTN_OUT46:	{	i = 46;	}	break;
	case IDC_BTTN_OUT47:	{	i = 47;	}	break;
	default:
		return;
	}

	if(i < MAX_OUTPUT_NO) 
	{
		if(g_pDevice_Dio->Dio_OutBitRead(i))
		{	g_pDevice_Dio->Dio_OutBitWrite( i, FALSE);	}
		else
		{	g_pDevice_Dio->Dio_OutBitWrite( i, TRUE);	}
	}
}