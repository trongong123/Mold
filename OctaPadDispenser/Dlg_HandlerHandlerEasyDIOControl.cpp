// Dlg_HandlerHandlerEasyDIOControl.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_HandlerHandlerEasyDIOControl.h"

#define UPDATE_TIMER			100
#define MAX_FAS_IO_NO			24
#define MAX_MODULE_IO_NO		32
#define MAX_IO_NO				56

// CDlg_HandlerHandlerEasyDIOControl 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_HandlerHandlerEasyDIOControl, CDialog)

CDlg_HandlerHandlerEasyDIOControl::CDlg_HandlerHandlerEasyDIOControl(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_HandlerHandlerEasyDIOControl::IDD, pParent)
{

}

CDlg_HandlerHandlerEasyDIOControl::~CDlg_HandlerHandlerEasyDIOControl()
{
}

void CDlg_HandlerHandlerEasyDIOControl::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_0, m_LedSigInput[0]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_1, m_LedSigInput[1]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_2, m_LedSigInput[2]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_3, m_LedSigInput[3]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_4, m_LedSigInput[4]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_5, m_LedSigInput[5]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_6, m_LedSigInput[6]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_7, m_LedSigInput[7]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_8, m_LedSigInput[8]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_9, m_LedSigInput[9]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_10, m_LedSigInput[10]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_11, m_LedSigInput[11]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_12, m_LedSigInput[12]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_13, m_LedSigInput[13]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_14, m_LedSigInput[14]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_15, m_LedSigInput[15]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_16, m_LedSigInput[16]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_17, m_LedSigInput[17]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_18, m_LedSigInput[18]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_19, m_LedSigInput[19]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_20, m_LedSigInput[20]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_21, m_LedSigInput[21]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_22, m_LedSigInput[22]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_23, m_LedSigInput[23]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_24, m_LedSigInput[24]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_25, m_LedSigInput[25]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_26, m_LedSigInput[26]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_27, m_LedSigInput[27]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_28, m_LedSigInput[28]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_29, m_LedSigInput[29]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_30, m_LedSigInput[30]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_31, m_LedSigInput[31]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_32, m_LedSigInput[32]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_33, m_LedSigInput[33]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_34, m_LedSigInput[34]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_35, m_LedSigInput[35]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_36, m_LedSigInput[36]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_37, m_LedSigInput[37]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_38, m_LedSigInput[38]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_39, m_LedSigInput[39]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_40, m_LedSigInput[40]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_41, m_LedSigInput[41]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_42, m_LedSigInput[42]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_43, m_LedSigInput[43]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_44, m_LedSigInput[44]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_45, m_LedSigInput[45]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_46, m_LedSigInput[46]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_47, m_LedSigInput[47]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_48, m_LedSigInput[48]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_49, m_LedSigInput[49]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_50, m_LedSigInput[50]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_51, m_LedSigInput[51]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_52, m_LedSigInput[52]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_53, m_LedSigInput[53]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_54, m_LedSigInput[54]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_INPUT_55, m_LedSigInput[55]);

	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_0, m_LedSigOutput[0]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_1, m_LedSigOutput[1]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_2, m_LedSigOutput[2]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_3, m_LedSigOutput[3]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_4, m_LedSigOutput[4]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_5, m_LedSigOutput[5]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_6, m_LedSigOutput[6]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_7, m_LedSigOutput[7]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_8, m_LedSigOutput[8]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_9,  m_LedSigOutput[9]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_10, m_LedSigOutput[10]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_11, m_LedSigOutput[11]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_12, m_LedSigOutput[12]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_13, m_LedSigOutput[13]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_14, m_LedSigOutput[14]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_15, m_LedSigOutput[15]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_16, m_LedSigOutput[16]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_17, m_LedSigOutput[17]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_18, m_LedSigOutput[18]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_19, m_LedSigOutput[19]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_20, m_LedSigOutput[20]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_21, m_LedSigOutput[21]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_22, m_LedSigOutput[22]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT_23, m_LedSigOutput[23]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_24, m_LedSigOutput[24]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_25, m_LedSigOutput[25]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_26, m_LedSigOutput[26]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_27, m_LedSigOutput[27]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_28, m_LedSigOutput[28]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_29, m_LedSigOutput[29]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_30, m_LedSigOutput[30]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_31, m_LedSigOutput[31]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_32, m_LedSigOutput[32]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_33, m_LedSigOutput[33]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_34, m_LedSigOutput[34]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_35, m_LedSigOutput[35]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_36, m_LedSigOutput[36]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_37, m_LedSigOutput[37]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_38, m_LedSigOutput[38]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_39, m_LedSigOutput[39]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_40, m_LedSigOutput[40]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_41, m_LedSigOutput[41]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_42, m_LedSigOutput[42]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_43, m_LedSigOutput[43]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_44, m_LedSigOutput[44]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_45, m_LedSigOutput[45]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_46, m_LedSigOutput[46]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_47, m_LedSigOutput[47]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_48, m_LedSigOutput[48]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_49, m_LedSigOutput[49]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_50, m_LedSigOutput[50]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_51, m_LedSigOutput[51]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_52, m_LedSigOutput[52]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_53, m_LedSigOutput[53]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_54, m_LedSigOutput[54]);
	DDX_Control(pDX, IDC_ELBL_SIGLED_OUTPUT1_55, m_LedSigOutput[55]);
}


BEGIN_MESSAGE_MAP(CDlg_HandlerHandlerEasyDIOControl, CDialog)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_OUTPUT1, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT2, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT3, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT4, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT5, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT6, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT7, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT8, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT9, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT10, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT11, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT12, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT13, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT14, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT15, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT16, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT17, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT18, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT19, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT20, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT21, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT22, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT23, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT24, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_25, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_26, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_27, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_28, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_29, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_30, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_31, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_32, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_33, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_34, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_35, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_36, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_37, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_38, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_39, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_40, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_41, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_42, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_43, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_44, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_45, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_46, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_47, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_48, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput) 
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_49, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_50, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_51, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_52, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_53, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_54, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_55, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
	ON_BN_CLICKED(IDC_BTN_OUTPUT1_56, &CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput)
END_MESSAGE_MAP()


// CDlg_HandlerHandlerEasyDIOControl 메시지 처리기입니다.

BOOL CDlg_HandlerHandlerEasyDIOControl::OnInitDialog()
{
	CDialog::OnInitDialog();

	SetTimer(UPDATE_TIMER, 500, NULL);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_HandlerHandlerEasyDIOControl::DestroyWindow()
{
	KillTimer(UPDATE_TIMER);

	return CDialog::DestroyWindow();
}

void CDlg_HandlerHandlerEasyDIOControl::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent)
	{
	case UPDATE_TIMER:
		{
			BOOL bOn, bLEDMode;

			//Ajin N3CAT DI/DO IO Start
			for(int i = 0; i < MAX_MODULE_IO_NO; i++)
			{
				bOn = g_pDevice_Dio->Dio_InBitRead(i);
				bLEDMode = (m_LedSigInput[i].GetBackColor() == MIDRED) ? TRUE : FALSE;

				if( bOn == bLEDMode ) continue;

				(bOn == TRUE) ? 
					m_LedSigInput[i].SetBackColor(MIDRED)
					:m_LedSigInput[i].SetBackColor(LIGHTGRAY);
			}
			for(int i = 0; i < MAX_MODULE_IO_NO; i++)
			{
				bOn = g_pDevice_Dio->Dio_OutBitRead(i);
				bLEDMode = (m_LedSigOutput[i].GetBackColor() == MIDRED) ? TRUE : FALSE;

				if( bOn == bLEDMode ) continue;

				(bOn == TRUE) ? 
					m_LedSigOutput[i].SetBackColor(MIDRED)
					:m_LedSigOutput[i].SetBackColor(LIGHTGRAY);
			}
			//Ajin PCI Type IO End


			////Ajin IO Module IO Start
			//for(int i = MAX_PCI_IO_NO; i < MAX_IO_NO; i++)
			//{
			//	bOn = g_pDevice_Dio->Dio_InBitRead( i-MAX_PCI_IO_NO);
			//	bLEDMode = (m_LedSigInput[i].GetBackColor() == MIDRED) ? TRUE : FALSE;

			//	if( bOn == bLEDMode ) continue;

			//	(bOn == TRUE) ? 
			//		m_LedSigInput[i].SetBackColor(MIDRED)
			//		:m_LedSigInput[i].SetBackColor(LIGHTGRAY);
			//}
			//for(int i = MAX_PCI_IO_NO; i < MAX_IO_NO; i++)
			//{
			//	bOn = g_pDevice_Dio->Dio_OutBitRead( i-MAX_PCI_IO_NO);
			//	bLEDMode = (m_LedSigOutput[i].GetBackColor() == MIDRED) ? TRUE : FALSE;

			//	if( bOn == bLEDMode ) continue;

			//	(bOn == TRUE) ? 
			//		m_LedSigOutput[i].SetBackColor(MIDRED)
			//		:m_LedSigOutput[i].SetBackColor(LIGHTGRAY);
			//}
			//Ajin IO Module IO End

			//Fastech Ethernet Type IO Start
			for(int i = MAX_MODULE_IO_NO; i < MAX_IO_NO; i++)
			{
				bOn = g_pDevice_Motion->_get_io(i);
				bLEDMode = (m_LedSigInput[i].GetBackColor() == MIDRED) ? TRUE : FALSE;

				if( bOn == bLEDMode ) continue;

				(bOn == TRUE) ? 
					m_LedSigInput[i].SetBackColor(MIDRED)
					:m_LedSigInput[i].SetBackColor(LIGHTGRAY);
			}
			for(int i = MAX_MODULE_IO_NO; i < MAX_IO_NO; i++)
			{
				bOn = g_pDevice_Motion->_get_io_Output(i);
				bLEDMode = (m_LedSigOutput[i].GetBackColor() == MIDRED) ? TRUE : FALSE;

				if( bOn == bLEDMode ) continue;

				(bOn == TRUE) ? 
					m_LedSigOutput[i].SetBackColor(MIDRED)
					:m_LedSigOutput[i].SetBackColor(LIGHTGRAY);
			}
			//Fastech Ethernet Type IO End

			UpdateData(FALSE);
		}
		break;
	default:
		break;
	}

	CDialog::OnTimer(nIDEvent);
}

void CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput()
{
	int i=0;

	switch(GetFocus()->GetDlgCtrlID())
	{
	case IDC_BTN_OUTPUT1:	{	i = 0;	}	break;
	case IDC_BTN_OUTPUT2:	{	i = 1;	}	break;
	case IDC_BTN_OUTPUT3:	{	i = 2;	}	break;
	case IDC_BTN_OUTPUT4:	{	i = 3;	}	break;
	case IDC_BTN_OUTPUT5:	{	i = 4;	}	break;
	case IDC_BTN_OUTPUT6:	{	i = 5;	}	break;
	case IDC_BTN_OUTPUT7:	{	i = 6;	}	break;
	case IDC_BTN_OUTPUT8:	{	i = 7;	}	break;
	case IDC_BTN_OUTPUT9:	{	i = 8;	}	break;
	case IDC_BTN_OUTPUT10:	{	i = 9;	}	break;
	case IDC_BTN_OUTPUT11:	{	i = 10;	}	break;
	case IDC_BTN_OUTPUT12:	{	i = 11;	}	break;
	case IDC_BTN_OUTPUT13:	{	i = 12;	}	break;
	case IDC_BTN_OUTPUT14:	{	i = 13;	}	break;
	case IDC_BTN_OUTPUT15:	{	i = 14;	}	break;
	case IDC_BTN_OUTPUT16:	{	i = 15;	}	break;
	case IDC_BTN_OUTPUT17:	{	i = 16;	}	break;
	case IDC_BTN_OUTPUT18:	{	i = 17;	}	break;
	case IDC_BTN_OUTPUT19:	{	i = 18;	}	break;
	case IDC_BTN_OUTPUT20:	{	i = 19;	}	break;
	case IDC_BTN_OUTPUT21:	{	i = 20;	}	break;
	case IDC_BTN_OUTPUT22:	{	i = 21;	}	break;
	case IDC_BTN_OUTPUT23:	{	i = 22;	}	break;
	case IDC_BTN_OUTPUT24:	{	i = 23;	}	break;
	case IDC_BTN_OUTPUT1_25:	{	i = 24;	}	break;
	case IDC_BTN_OUTPUT1_26:	{	i = 25;	}	break;
	case IDC_BTN_OUTPUT1_27:	{	i = 26;	}	break;
	case IDC_BTN_OUTPUT1_28:	{	i = 27;	}	break;
	case IDC_BTN_OUTPUT1_29:	{	i = 28;	}	break;
	case IDC_BTN_OUTPUT1_30:	{	i = 29;	}	break;
	case IDC_BTN_OUTPUT1_31:	{	i = 30;	}	break;
	case IDC_BTN_OUTPUT1_32:	{	i = 31;	}	break;
	case IDC_BTN_OUTPUT1_33:	{	i = 32;	}	break;
	case IDC_BTN_OUTPUT1_34:	{	i = 33;	}	break;
	case IDC_BTN_OUTPUT1_35:	{	i = 34;	}	break;
	case IDC_BTN_OUTPUT1_36:	{	i = 35;	}	break;
	case IDC_BTN_OUTPUT1_37:	{	i = 36;	}	break;
	case IDC_BTN_OUTPUT1_38:	{	i = 37;	}	break;
	case IDC_BTN_OUTPUT1_39:	{	i = 38;	}	break;
	case IDC_BTN_OUTPUT1_40:	{	i = 39;	}	break;
	case IDC_BTN_OUTPUT1_41:	{	i = 40;	}	break;
	case IDC_BTN_OUTPUT1_42:	{	i = 41;	}	break;
	case IDC_BTN_OUTPUT1_43:	{	i = 42;	}	break;
	case IDC_BTN_OUTPUT1_44:	{	i = 43;	}	break;
	case IDC_BTN_OUTPUT1_45:	{	i = 44;	}	break;
	case IDC_BTN_OUTPUT1_46:	{	i = 45;	}	break;
	case IDC_BTN_OUTPUT1_47:	{	i = 46;	}	break;
	case IDC_BTN_OUTPUT1_48:	{	i = 47;	}	break;
	case IDC_BTN_OUTPUT1_49:	{	i = 48;	}	break;
	case IDC_BTN_OUTPUT1_50:	{	i = 49;	}	break;
	case IDC_BTN_OUTPUT1_51:	{	i = 50;	}	break;
	case IDC_BTN_OUTPUT1_52:	{	i = 51;	}	break;
	case IDC_BTN_OUTPUT1_53:	{	i = 52;	}	break;
	case IDC_BTN_OUTPUT1_54:	{	i = 53;	}	break;
	case IDC_BTN_OUTPUT1_55:	{	i = 54;	}	break;
	case IDC_BTN_OUTPUT1_56:	{	i = 55;	}	break;
	default:
		return;
	}

	if(i < MAX_MODULE_IO_NO) //Ajin PCI Type IO
	{
		if(g_pDevice_Dio->Dio_OutBitRead(i))
		{	g_pDevice_Dio->Dio_OutBitWrite( i, FALSE);	}
		else
		{	g_pDevice_Dio->Dio_OutBitWrite( i, TRUE);	}
	}
	//else (i >= MAX_PCI_IO_NO && i < MAX_IO_NO) //Ajin IO Module IO
	//{
	//	if(g_pDevice_Dio->Dio_OutBitRead( i-MAX_PCI_IO_NO))
	//	{	g_pDevice_Dio->Dio_OutBitWrite( i-MAX_PCI_IO_NO, FALSE);	}
	//	else
	//	{	g_pDevice_Dio->Dio_OutBitWrite( i-MAX_PCI_IO_NO, TRUE);	}
	//}

	else //Fastech Ethernet Type IO
	{
		if(g_pDevice_Motion->_get_io_Output(i))
		{
			g_pDevice_Motion->_set_io(i, FALSE);
		}
		else
		{
			g_pDevice_Motion->_set_io(i, TRUE);	
		}
	}

}


//void CDlg_HandlerHandlerEasyDIOControl::OnBnClickedBtnOutput149()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//}
