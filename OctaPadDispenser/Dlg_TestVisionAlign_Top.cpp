// Dlg_TestVisionAlign_Top.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "Dlg_TestVisionAlign_Top.h"


// CDlg_TestVisionAlign_Top 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_TestVisionAlign_Top, CDialog)

CDlg_TestVisionAlign_Top::CDlg_TestVisionAlign_Top(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_TestVisionAlign_Top::IDD, pParent)
{
	m_iHeadNo = HEAD_A;
}

CDlg_TestVisionAlign_Top::~CDlg_TestVisionAlign_Top()
{
}

void CDlg_TestVisionAlign_Top::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_TestVisionAlign_Top, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_CAM_LIVE_OFF, &CDlg_TestVisionAlign_Top::OnBnClickedButtonCamLiveOff)
	ON_BN_CLICKED(IDC_BUTTON_LIVEON, &CDlg_TestVisionAlign_Top::OnBnClickedButtonLiveon)
	ON_BN_CLICKED(IDC_BUTTON_MARK_SETTING, &CDlg_TestVisionAlign_Top::OnBnClickedButtonMarkSetting)
	ON_BN_CLICKED(IDC_BUTTON_MARK_FIND, &CDlg_TestVisionAlign_Top::OnBnClickedButtonMarkFind)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_IMG, &CDlg_TestVisionAlign_Top::OnBnClickedButtonLoadImg)
	ON_BN_CLICKED(IDC_BUTTON_SAVE_IMG, &CDlg_TestVisionAlign_Top::OnBnClickedButtonSaveImg)
	ON_BN_CLICKED(IDC_BUTTON_MAN_CAM_OPEN, &CDlg_TestVisionAlign_Top::OnBnClickedButtonManCamOpen)
	ON_BN_CLICKED(IDC_BUTTON_GET_MODEL_LIST, &CDlg_TestVisionAlign_Top::OnBnClickedButtonGetModelList)
	ON_BN_CLICKED(IDOK, &CDlg_TestVisionAlign_Top::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CDlg_TestVisionAlign_Top::OnBnClickedCancel)
	ON_BN_CLICKED(IDC_BUTTON_PAUSE, &CDlg_TestVisionAlign_Top::OnBnClickedButtonPause)
	ON_BN_CLICKED(IDC_BUTTON_RESTART, &CDlg_TestVisionAlign_Top::OnBnClickedButtonRestart)
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CDlg_TestVisionAlign_Top 메시지 처리기입니다.

void CDlg_TestVisionAlign_Top::OnBnClickedButtonLiveon()
{
	// Align 제거
	//if (CMTAlign_CameraLive(m_iHeadNo, TRUE) != 0)
	//{
	//	AfxMessageBox("Error...");
	//}
}

void CDlg_TestVisionAlign_Top::OnBnClickedButtonCamLiveOff()
{
	// Align 제거
	//CMTAlign_CameraLive(m_iHeadNo, FALSE);
}

void CDlg_TestVisionAlign_Top::OnBnClickedButtonMarkSetting()
{
	// Align 제거
	//CMTAlign_OpenAlignSetDialog(TRUE);
}

void CDlg_TestVisionAlign_Top::OnBnClickedButtonMarkFind()
{
	// Align 제거
/*
	//((CCMTesterView*)g_ptrView)->Func_Get_VisionAlignData(m_iHeadNo, 0);

	CMTAlign_Result rstTmp;

	if (CMTAlign_FindMark(m_iHeadNo, &rstTmp) !=0)
	{
		AfxMessageBox("Error");
		return;
	}

	CString strTmp = _T("");
	strTmp.Format("Result = X:%.3fmm, Y:%.3fmm, Theta:%.1fdeg, MatchScore:%.1f", 
		rstTmp.dX, rstTmp.dY, rstTmp.dtheta, rstTmp.dMatchScore);
	AfxMessageBox(strTmp);
*/
}

void CDlg_TestVisionAlign_Top::OnBnClickedButtonLoadImg()
{
	// Align 제거
	//char chTmp[10]={0,};
	//CMTAlign_LoadImg(m_iHeadNo, chTmp);
}

void CDlg_TestVisionAlign_Top::OnBnClickedButtonSaveImg()
{
	// Align 제거
	//CString strFile = _T("VISION_ALIGN_IMAGE");	
	//CString strFolder = PATH_VISION_ALIGN_IMEGE;
	//
	//CMTAlign_SaveLastMarkFindImg(m_iHeadNo, (char *)(LPCSTR)strFolder, (char *)(LPCSTR)strFile);
}

void CDlg_TestVisionAlign_Top::OnBnClickedButtonManCamOpen()
{
	// Align 제거
	//if (CMTAlign_CameraDevicManualOpen(TRUE) !=0)
	//{
	//	AfxMessageBox("Error");
	//}
}

void CDlg_TestVisionAlign_Top::OnBnClickedButtonGetModelList()
{
	// Align 제거
/*
	int iValTmp = CMTAlign_GetMarkModelCnt();
	if (iValTmp <=0) return;

	char **chTmp = NULL;
	chTmp = new char*[iValTmp];
	for(int i = 0; i < iValTmp; i++)
	{
		chTmp[i] = new char[128];
		memset(chTmp[i], 0, sizeof(char) * 128);
	}

	CMTAlign_GetMarkModelName(chTmp);

	CMTAlign_ChangeMarkModel(chTmp[0]);

	for(int i=0; i<iValTmp; i++)
	{
		TRACE("%s\n", chTmp[i]);
		delete[] chTmp[i];
	}
	delete [] chTmp;
*/
}

void CDlg_TestVisionAlign_Top::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//OnOK();
}

void CDlg_TestVisionAlign_Top::OnBnClickedCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//OnCancel();
}

BOOL CDlg_TestVisionAlign_Top::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Align 제거
	//if (CMTAlign_SetCamViewDisp(m_iHeadNo, GetDlgItem(IDC_STATIC_CAM_DISP_VIEW), (CWnd*)this) !=0)
	//{
	//	AfxMessageBox("Cam View Disp Set Error");
	//	return FALSE;
	//}

	//CMTAlign_SetEnableDrawCenterCircle(m_iHeadNo, TRUE);
	//CMTAlign_SetCenterCircleRadiusRate(m_iHeadNo, 70);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CDlg_TestVisionAlign_Top::OnBnClickedButtonPause()
{
	// Align 제거
	//CMTAlign_CameraLivePause(m_iHeadNo, TRUE);
}

void CDlg_TestVisionAlign_Top::OnBnClickedButtonRestart()
{
	// Align 제거
	//CMTAlign_CameraLivePause(m_iHeadNo, FALSE);
}

void CDlg_TestVisionAlign_Top::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.	
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.

//	CMTAlign_ReflashCamViewDisp();
}

BOOL CDlg_TestVisionAlign_Top::PreTranslateMessage(MSG* pMsg)
{
	// It protects to finish program when ESC, ENTER Key is pressed.
	if(pMsg->message == WM_KEYDOWN)
	{
		//if(pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)
		//{
			pMsg->wParam = NULL;
			return TRUE;
		//}
	}

	return CDialog::PreTranslateMessage(pMsg);
}
