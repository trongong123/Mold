// Dlg_HandlerAlignMonitor.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "OctaPadDispenserView.h"
#include "MainFrm.h"

#include "Dlg_HandlerAlignMonitor.h"


// CDlg_HandlerAlignMonitor 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_HandlerAlignMonitor, CDialog)

CDlg_HandlerAlignMonitor::CDlg_HandlerAlignMonitor(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_HandlerAlignMonitor::IDD, pParent)
{
	m_iHeadNo = HEAD_A;		// 현재 설정 중인 Head 번호

	m_nLast_TrayNo = 0;
	m_nLast_SeqNo = 0;
	m_bMonitorMoveLock = FALSE;
}

CDlg_HandlerAlignMonitor::~CDlg_HandlerAlignMonitor()
{
}

void CDlg_HandlerAlignMonitor::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, IDC_EDIT_MONITOR_ALIGN_LIGHT_ADJUST_VALUE, m_ctrlEdtLightAdjustValue);

	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CDlg_HandlerAlignMonitor, CDialog)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_REVIEW_MOVE, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorReviewMove)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_LIVE_ON, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorLiveOn)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_LIVE_PAUSE, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorLivePause)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_IMAGE_SAVE, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorImageSave)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_MARK_FIND, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorMarkFind)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_SET_DRAW_CENTER_LINE, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorSetDrawCenterLine)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_SET_DRAW_CIRCLE, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorSetDrawCircle)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_SET_DRAW_RECTANGLE, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorSetDrawRectangle)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_SET_ALIGN_LIGHT_ADJUST_VALUE, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorSetAlignLightAdjustValue)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_ALIGN_LAMP_ON, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorAlignLampOn)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_ALIGN_LAMP_OFF, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorAlignLampOff)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_DISP_MANUAL_SHOT, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorDispManualShot)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_X_LEFT, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorXLeft)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_X_RIGHT, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorXRight)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_Y_FRONT, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorYFront)
	ON_BN_CLICKED(IDC_BTN_H_MONITOR_Y_REAR, &CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorYRear)
END_MESSAGE_MAP()


// CDlg_HandlerAlignMonitor 메시지 처리기입니다.
BOOL CDlg_HandlerAlignMonitor::OnInitDialog()
{
	CDialog::OnInitDialog();

	//////////////////////////////////////////////////////////////////////////
	// Align Monitor View Control
// 	CMTAlign_CameraLive(m_iHeadNo, FALSE);
// 
// 	CMTAlign_SetMonitoringViewDisp(m_iHeadNo, TRUE, GetDlgItem(IDC_ALIGN_DISPLAY_AB_MONITOR), (CWnd*)this);
// 
// 	CMTAlign_SetEnableDrawCenterCircle(m_iHeadNo, TRUE);
// 	CMTAlign_SetCenterCircleRadiusRate(m_iHeadNo, 30);
// 
// 	CMTAlign_CameraLive(m_iHeadNo, TRUE, TRUE);
	//////////////////////////////////////////////////////////////////////////

	ResetDisplayData(m_iHeadNo);

	m_nLast_TrayNo = 0;
	m_nLast_SeqNo = 0;

	m_bMonitorMoveLock = FALSE;

	SetMonitorDrawText();


	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorReviewMove()
{
	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_USER, BTN_START, _T("Manual review is started by User"));

	//if(AfxMessageBox(_T("Do you wnat to start moving for review ?"), MB_OKCANCEL) == IDCANCEL)
	//{
	//	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
	//	return;
	//}
	m_pShareMem->m_pShareData->bAuto[m_iHeadNo] = false;


	CDlg_MessageBox Dlg_MessageBox;
	Dlg_MessageBox.strMessage = _T("Do you wnat to start moving for review ?");
	Dlg_MessageBox.DoModal();


	if(Dlg_MessageBox.bMessageOK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	// Error 상태 체크
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Step is Error"));
		((COctaPadDispenserView *)g_ptrView)->ShortMsgDisplay(_T("Step is Error"));
		return;
	}

	// 메뉴얼 동작하는 Seq 번호 지정.
	CString str;
	GetDlgItemText(IDC_EDIT_H_MONITOR_REVIEW_TRAY_NO, str);
	int nTrayNo = atoi(str);
	GetDlgItemText(IDC_EDIT_H_MONITOR_REVIEW_SEQ_NO, str);
	int nTraySequenceNo = atoi(str);

	if(nTrayNo < 1 || 2 < nTrayNo)
	{
		return;
	}
	int iTrayNo = nTrayNo-1;
	if( nTraySequenceNo < 1 || nTraySequenceNo > g_pDevice_UserData->m_Cm_Test_Data[m_iHeadNo][iTrayNo].nSeq_Max)
	{
		return;
	}
	int iTraySequenceNo = nTraySequenceNo-1;

	// Align 제거
	//CMTAlign_CameraLivePause(m_iHeadNo, FALSE);
//	CMTAlign_CameraLive(m_iHeadNo, TRUE);

	// Align 위치 이동 후 Lamp on 이전에 align 시작 문제 발생. 이동 전 Lamp On
	g_Device_AlignLED.AlignLampOn(m_iHeadNo, TRUE);

	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Align Position Start"));
	if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
	{
		if (g_pDevice_Part->Head_XY_Move_Vision_Align_Pos(m_iHeadNo, iTrayNo, iTraySequenceNo, FALSE, TRUE))
		{
			if (! g_pDevice_Part->Head_Z_Move_Align_Pos(m_iHeadNo, TRUE))
			{	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Head Z Move Align Position Error"));	return;	}
		}
		else
		{	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Head XY Move Align Position Error"));	return;	}
	}
	else
	{	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	return;	}

	m_nLast_TrayNo = iTrayNo;
	m_nLast_SeqNo = iTraySequenceNo;

	SetMonitorDrawText();

	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Align Position End"));
}

BOOL CDlg_HandlerAlignMonitor::DestroyWindow()
{
	//////////////////////////////////////////////////////////////////////////
	// Align Monitor View Control
// 	CMTAlign_CameraLive(m_iHeadNo, FALSE, TRUE);
// 
// 	CMTAlign_SetMonitoringViewDisp(m_iHeadNo, FALSE, GetDlgItem(IDC_ALIGN_DISPLAY_AB_MONITOR), (CWnd*)this);
// 
// 	CMTAlign_CameraLive(m_iHeadNo, TRUE);

	//////////////////////////////////////////////////////////////////////////


	return CDialog::DestroyWindow();
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorLiveOn()
{
//	CMTAlign_CameraLive(m_iHeadNo, TRUE, TRUE);
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorLivePause()
{
//	CMTAlign_CameraLivePause(m_iHeadNo, TRUE, TRUE);
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorImageSave()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorMarkFind()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_USER, BTN_START, _T("MANUAL : Vision V Test Started by User"));

	// Align 제거
	//CMTAlign_CameraLivePause(m_iHeadNo, FALSE);
//	CMTAlign_CameraLive(m_iHeadNo, TRUE, TRUE);

	g_Device_AlignLED.AlignLampOn(m_iHeadNo, TRUE);


//	CMTAlign_CameraLivePause(m_iHeadNo, TRUE);

	CString strTemp;
	strTemp.Format("[Align Result First]X : %.3f mm Y : %.3f mm Angle : %.1f deg Match Score : %.1f %%",
		g_pDevice_UserData->m_AlignResult[m_iHeadNo].dX, g_pDevice_UserData->m_AlignResult[m_iHeadNo].dY, g_pDevice_UserData->m_AlignResult[m_iHeadNo].dTheta, g_pDevice_UserData->m_AlignResult[m_iHeadNo].dMatchScore);
	g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, strTemp);
	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(strTemp);

	SetMonitorDrawText();

	UpdateData(FALSE);
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorSetDrawCenterLine()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorSetDrawCircle()
{
//	CMTAlign_SetEnableDrawCenterCircle(m_iHeadNo, TRUE);
//	CMTAlign_SetCenterCircleRadiusRate(m_iHeadNo, 30);
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorSetDrawRectangle()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorSetAlignLightAdjustValue()
{
	CString str = _T("");
	int nAdjustValue;
	GetDlgItemText(IDC_EDIT_MONITOR_ALIGN_LIGHT_ADJUST_VALUE, str);
	nAdjustValue = atoi(str);

	if (nAdjustValue < 0)		nAdjustValue = 0;
	if (nAdjustValue > 255)		nAdjustValue = 255;

	g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nLightAdjustValue = nAdjustValue;
	g_Device_AlignLED.AlignLampLightAdjust(m_iHeadNo, g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nLightAdjustValue);
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorAlignLampOn()
{
	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_USER, BTN_START, _T("MANUAL : Align Lamp On Started by User"));

	g_Device_AlignLED.AlignLampOn(m_iHeadNo, TRUE);
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorAlignLampOff()
{
	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_USER, BTN_START, _T("MANUAL : Align Lamp Off Started by User"));

	g_Device_AlignLED.AlignLampOn(m_iHeadNo, FALSE);
}

BOOL CDlg_HandlerAlignMonitor::ResetDisplayData(int iHeadNo)
{
	CString str = _T("");
	str.Format("%d", g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nLightAdjustValue);
	m_ctrlEdtLightAdjustValue.SetWindowText(str);

	SetDlgItemText(IDC_EDIT_H_MONITOR_REVIEW_TRAY_NO, _T("1"));
	SetDlgItemText(IDC_EDIT_H_MONITOR_REVIEW_SEQ_NO, _T("1"));

	return TRUE;
}
void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorDispManualShot()
{
	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_USER, BTN_START, _T("----------------------------------------------------------"));
	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_USER, BTN_START, _T("Manual Dispensing Started by User"));

	//if(AfxMessageBox(_T("Manual Dispensing을 시작 하시겠습니까?"), MB_OKCANCEL) == IDCANCEL)
	//{
	//	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
	//	return;
	//}

	CDlg_MessageBox Dlg_MessageBox;
	Dlg_MessageBox.strMessage = _T("Manual Dispensing을 시작 하시겠습니까 ?");
	Dlg_MessageBox.DoModal();


	if(Dlg_MessageBox.bMessageOK == FALSE) 
	{
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	// Error 상태 체크
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR
		|| ThreadData[Thread_MAIN].nJobStep == STEP_ERROR)
	{
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Step is Error"));
		return;
	}

	g_pDevice_UserData->m_bOptionManualMove[m_iHeadNo] = TRUE;
	if(g_prcMain.Func_MC_StartBtnClicked() == FALSE)
	{
		g_pDevice_UserData->m_bOptionManualMove[m_iHeadNo] = FALSE;
	}
	else	// 메뉴얼 동작하는 Seq 번호 지정.
	{
		//vision display
		m_pShareMem->m_pShareData->bAuto[m_iHeadNo] = true;

		CString str;
		GetDlgItemText(IDC_EDIT_H_MONITOR_REVIEW_TRAY_NO, str);
		g_prcDisp.m_iTrayNo[m_iHeadNo] = atoi(str);
		GetDlgItemText(IDC_EDIT_H_MONITOR_REVIEW_SEQ_NO, str);
		g_prcDisp.m_iTraySequenceNo[m_iHeadNo] = atoi(str);
	}
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorXLeft()
{
	m_pShareMem->m_pShareData->bAuto[m_iHeadNo] = false;
	AlignMonitorMove(LEFT);	
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorXRight()
{
	m_pShareMem->m_pShareData->bAuto[m_iHeadNo] = false;
	AlignMonitorMove(RIGHT);
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorYFront()
{
	m_pShareMem->m_pShareData->bAuto[m_iHeadNo] = false;
	AlignMonitorMove(UP);
}

void CDlg_HandlerAlignMonitor::OnBnClickedBtnHMonitorYRear()
{
	m_pShareMem->m_pShareData->bAuto[m_iHeadNo] = false;
	AlignMonitorMove(DOWN);
}

void CDlg_HandlerAlignMonitor::AlignMonitorMove(int nDirection)
{
	int nSequenceNoDirection = 0;

/*	if (m_bMonitorMoveLock == FALSE)
	{
		m_bMonitorMoveLock = TRUE;

		int iTrayNo = m_nLast_TrayNo;
		int iTraySequenceNo = m_nLast_SeqNo;

		nSequenceNoDirection = (iTraySequenceNo / nTmpTray_Col_Max) % 2;

		switch (nDirection)
		{
		case LEFT:
			{
				// 정방향
				if (nSequenceNoDirection == 0)
				{
					if ( (iTraySequenceNo % nTmpTray_Col_Max) == 0 )
					{
						m_bMonitorMoveLock = FALSE;
						return;
					}

					iTraySequenceNo = iTraySequenceNo - 1;
				}
				// 역방향
				else
				{
					if ( (iTraySequenceNo % nTmpTray_Col_Max) == (nTmpTray_Col_Max -1) )
					{
						m_bMonitorMoveLock = FALSE;
						return;
					}

					iTraySequenceNo = iTraySequenceNo + 1;
				}
			}
			break;
		case RIGHT:
			{
				// 정방향
				if (nSequenceNoDirection == 0)
				{
					if ( (iTraySequenceNo % nTmpTray_Col_Max) == (nTmpTray_Col_Max -1) )
					{
						m_bMonitorMoveLock = FALSE;
						return;
					}

					iTraySequenceNo = iTraySequenceNo + 1;
				}
				// 역방향
				else
				{
					if ( (iTraySequenceNo % nTmpTray_Col_Max) == 0 )
					{
						m_bMonitorMoveLock = FALSE;
						return;
					}

					iTraySequenceNo = iTraySequenceNo - 1;
				}
			}
			break;
		case UP:
			{
				//if ( (iTraySequenceNo / nTmpTray_Row_Max) == (nTmpTray_Row_Max -1) )
				//시퀀스 번호를 Col으로 나누어서 Max Row를 넘지 않도록 해야한다..... [8/27/2016 Administrator]
				if ( (iTraySequenceNo / nTmpTray_Col_Max) == (nTmpTray_Row_Max -1) )
				{
					m_bMonitorMoveLock = FALSE;
					return;
				}

				iTraySequenceNo = ( ( ( ( (iTraySequenceNo/nTmpTray_Col_Max) * nTmpTray_Col_Max) + (nTmpTray_Col_Max * 2) ) 
					- (iTraySequenceNo % nTmpTray_Col_Max) )  -1);
			}
			break;
		case DOWN:
			{
				//if ( iTraySequenceNo / nTmpTray_Row_Max == 0 )
				//시퀀스 번호를 Col으로 나누어서 Min Row를 넘지 않도록 해야한다..... [8/27/2016 Administrator]
				if ( iTraySequenceNo / nTmpTray_Col_Max == 0 )
				{
					m_bMonitorMoveLock = FALSE;
					return;
				}

				iTraySequenceNo = ( ( ( (iTraySequenceNo/nTmpTray_Col_Max)*nTmpTray_Col_Max) 
					- (iTraySequenceNo % nTmpTray_Col_Max) ) -1);
			}
			break;
		}

		// Align 제거
		//CMTAlign_CameraLivePause(m_iHeadNo, FALSE);
//		CMTAlign_CameraLive(m_iHeadNo, TRUE);

		// Align 위치 이동 후 Lamp on 이전에 align 시작 문제 발생. 이동 전 Lamp On
		g_Device_AlignLED.AlignLampOn(m_iHeadNo, TRUE);

		g_pDevice_LogCtrl->SaveLog(m_iHeadNo, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Align Position Start"));
		if (g_pDevice_Part->Head_Z_Move_Up_Pos(m_iHeadNo, TRUE))
		{
			if (g_pDevice_Part->Head_XY_Move_Vision_Align_Pos(m_iHeadNo, iTrayNo, iTraySequenceNo, FALSE, TRUE))
			{
				if (! g_pDevice_Part->Head_Z_Move_Align_Pos(m_iHeadNo, TRUE))
				{	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Head Z Move Align Position Error"));	return;	}
			}
			else
			{	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Head XY Move Align Position Error"));	return;	}
		}
		else
		{	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Head Z Move Up Error"));	return;	}

		m_nLast_TrayNo = iTrayNo;
		m_nLast_SeqNo = iTraySequenceNo;

		CString strTmp = _T("");

		strTmp.Format(_T("%d"), m_nLast_TrayNo+1);
		SetDlgItemText(IDC_EDIT_H_MONITOR_REVIEW_TRAY_NO, strTmp);

		strTmp.Format(_T("%d"), m_nLast_SeqNo+1);
		SetDlgItemText(IDC_EDIT_H_MONITOR_REVIEW_SEQ_NO, strTmp);

		SetMonitorDrawText();

		m_bMonitorMoveLock = FALSE;

		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP, _T("Head XYZ Move Align Position End"));
	}
	else
	{
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Align Monitor Next Step 이동 중 입니다."));
	}*/
}

BOOL CDlg_HandlerAlignMonitor::PreTranslateMessage(MSG* pMsg)
{
	switch(pMsg->message)
	{
	case WM_KEYUP:
		if (pMsg->wParam == VK_LEFT)
		{
			AlignMonitorMove(LEFT);
			break;
		}
		else if (pMsg->wParam == VK_RIGHT)
		{
			AlignMonitorMove(RIGHT);
			break;
		}
		else if (pMsg->wParam == VK_UP)
		{
			AlignMonitorMove(UP);
			break;
		}
		else if (pMsg->wParam == VK_DOWN)
		{
			AlignMonitorMove(DOWN);
			break;
		}
		else 
			break;
	default:
		if (pMsg->message == WM_KEYDOWN)
		{
			if (pMsg->wParam == VK_RETURN)
			{
				OnBnClickedBtnHMonitorReviewMove();		
			}
			if (pMsg->wParam == VK_ESCAPE)
			{
				return TRUE;
			}
		}
		break;

	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CDlg_HandlerAlignMonitor::SetMonitorDrawText()
{
	int nDrawTextPos_X = 30;
	int nDrawTextPos_Y = 10;
	int nDrawTextSize = 30;

	CString strHead = _T("");
	CString strTray_No = _T("");
	CString strSequence_No = _T("");

	if (m_iHeadNo == HEAD_A)	{		strHead.Format(_T("Head A"));	}
	else						{		strHead.Format(_T("Head B"));	}

	strTray_No.Format(_T("Tray No.  %2d"), m_nLast_TrayNo +1);
	strSequence_No.Format(_T("Seq No.  %2d"), m_nLast_SeqNo +1);

//	CMTAlign_DrawTextOnVisionView(m_iHeadNo, DISPLAY_HEAD_NO,		nDrawTextPos_X, nDrawTextPos_Y,		nDrawTextSize, GREEN, (char *)(LPCSTR)strHead, TRUE);
//	CMTAlign_DrawTextOnVisionView(m_iHeadNo, DISPLAY_TRAY_NO,		nDrawTextPos_X, nDrawTextPos_Y +30,	nDrawTextSize, GREEN, (char *)(LPCSTR)strTray_No, TRUE);
//	CMTAlign_DrawTextOnVisionView(m_iHeadNo, DISPLAY_SEQUENCE_NO,	nDrawTextPos_X, nDrawTextPos_Y +60,	nDrawTextSize, GREEN, (char *)(LPCSTR)strSequence_No, TRUE);

	Sleep(100);

	return;
}