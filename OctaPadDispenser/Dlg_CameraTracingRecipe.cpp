// Dlg_CameraTracingRecipe.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_CameraTracingRecipe.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#define TIMER_MOTOR_POS_TRACE		200
#define TIMER_RECIPE_INFO			201


// CDlg_CameraTracingRecipe 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_CameraTracingRecipe, CDialog)

CDlg_CameraTracingRecipe::CDlg_CameraTracingRecipe(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_CameraTracingRecipe::IDD, pParent)
{
	m_nTraceCurrentPattern = 0;
	m_nBeforeTracePattern = 0;
	m_nTraceIndex = 0;
	m_SelRawNo = -1;
	m_nSpeed = -1;
	m_dJogSpeed = 10.0;
}

CDlg_CameraTracingRecipe::~CDlg_CameraTracingRecipe()
{
}

void CDlg_CameraTracingRecipe::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_INC_POS_X, m_ctrlEdtPosX);
	DDX_Control(pDX, IDC_EDIT_INC_POS_Y, m_ctrlEdtPosY);
	DDX_Control(pDX, IDC_EDIT_CMD_POS_X, m_ctrlEdtTracingCmdPosX);
	DDX_Control(pDX, IDC_EDIT_CMD_POS_Y, m_ctrlEdtTracingCmdPosY);
	DDX_Control(pDX, IDC_RECIPE_TRACE_DRAW_LIST, m_ctrlTraceRecipeList);
	DDX_Control(pDX, IDC_TRACE_GAP_POINT_LIST, m_ctrlTraceGapList);
	DDX_Control(pDX, IDC_TRACE_VISION_POINT_LIST, m_ctrlTraceVisionList);
	DDX_Radio(pDX, IDC_JOG_SPEED1, m_nSpeed);
}


BEGIN_MESSAGE_MAP(CDlg_CameraTracingRecipe, CDialog)
	ON_BN_CLICKED(IDC_BTN_POS_MOVE, &CDlg_CameraTracingRecipe::OnBnClickedBtnPosMove)

	ON_BN_CLICKED(IDC_BTN_MARK1, &CDlg_CameraTracingRecipe::OnBnClickedBtnMark1)
	ON_BN_CLICKED(IDC_BTN_MARK2, &CDlg_CameraTracingRecipe::OnBnClickedBtnMark2)
	ON_BN_CLICKED(IDC_BTN_POS_SET, &CDlg_CameraTracingRecipe::OnBnClickedBtnPosSet)
	ON_WM_TIMER()
	ON_NOTIFY(NM_CLICK, IDC_RECIPE_TRACE_DRAW_LIST, &CDlg_CameraTracingRecipe::OnNMClickRecipeTraceDrawList)
	ON_NOTIFY(NM_DBLCLK, IDC_RECIPE_TRACE_DRAW_LIST, &CDlg_CameraTracingRecipe::OnNMDblclkRecipeTraceDrawList)
	ON_BN_CLICKED(IDC_BTN_TRACE_SAVE_RECIPE, &CDlg_CameraTracingRecipe::OnBnClickedBtnTraceSaveRecipe)
	ON_BN_CLICKED(IDC_BTN_TRACE_LOAD_RECIPE, &CDlg_CameraTracingRecipe::OnBnClickedBtnTraceLoadRecipe)
	ON_BN_CLICKED(IDC_BTN_TRACE_RECIPE_LINE_INSERT, &CDlg_CameraTracingRecipe::OnBnClickedBtnTraceRecipeLineInsert)
	ON_BN_CLICKED(IDC_BTN_TRACE_RECIPE_LINE_DELETE, &CDlg_CameraTracingRecipe::OnBnClickedBtnTraceRecipeLineDelete)
	ON_BN_CLICKED(IDOK, &CDlg_CameraTracingRecipe::OnBnClickedOk)
	ON_BN_CLICKED(IDC_JOG_SPEED1, &CDlg_CameraTracingRecipe::OnSpeed)
	ON_BN_CLICKED(IDC_JOG_SPEED2, &CDlg_CameraTracingRecipe::OnSpeed)
	ON_BN_CLICKED(IDC_JOG_SPEED3, &CDlg_CameraTracingRecipe::OnSpeed)
	ON_BN_CLICKED(IDC_JOG_SPEED4, &CDlg_CameraTracingRecipe::OnSpeed)
	ON_BN_CLICKED(IDC_JOG_SPEED5, &CDlg_CameraTracingRecipe::OnSpeed)
END_MESSAGE_MAP()


// CDlg_CameraTracingRecipe 메시지 처리기입니다.

BOOL CDlg_CameraTracingRecipe::OnInitDialog()
{
	CDialog::OnInitDialog();

	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_OPEN,STEP_TEMP,_T("IDD_MENU_HANDLER_CAMERA_RECIPE"),_T("Camera Tracing Recipe"));

//	CFont m_font; 

//	m_font.CreatePointFont(180,"굴림");
//	m_font.CreatePointFont(100,"Arail");


//	m_ctrlTraceRecipeList.SetFont(&m_font, TRUE);


	Timer_Motor_Pos_Display();
	SetTimer(TIMER_MOTOR_POS_TRACE, 500, NULL);
	SetTimer(TIMER_RECIPE_INFO, 200, NULL);

	m_nSpeed = 3; //10mm/s
	m_dJogSpeed = 10.0;
	
	CString str = _T("");
	double dPos = 0.0;

	str.Format(_T("%.3f"), dPos);
	m_ctrlEdtPosX.SetWindowText(str);
	
	str.Format(_T("%.3f"), dPos);
	m_ctrlEdtPosY.SetWindowText(str);

	//align mark 좌표 display
	CString strTemp = _T("");

	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMark1OffsetX);
	SetDlgItemText(IDC_EDIT_CMD_MARK1_POS_X, strTemp);

	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMark1OffsetY);
	SetDlgItemText(IDC_EDIT_CMD_MARK1_POS_Y, strTemp);

	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMark2OffsetX);
	SetDlgItemText(IDC_EDIT_CMD_MARK2_POS_X, strTemp);

	strTemp.Format(_T("%.3f"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMark2OffsetY);
	SetDlgItemText(IDC_EDIT_CMD_MARK2_POS_Y, strTemp);

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo);
	SetDlgItemText(IDC_EDIT_TRACE_PATTERN_NO, strTemp);

	strTemp.Format(_T("%d"), m_nTraceCurrentPattern + 1);
	SetDlgItemText(IDC_EDIT_TRACE_CURRENT_PAT, strTemp);

	strTemp.Format(_T("%d"), m_nTraceIndex + 1);
	SetDlgItemText(IDC_EDIT_TRACE_CURRENT_INDEX, strTemp);

	Temp_Recipe_Make();


	//Recipe Ontion Info. display
	double dZ_Offset = 0.0;
	double dDisp_Speed = 60.0;
	double dZ_Speed = 100.0;

	strTemp.Format(_T("%.3f"), dZ_Offset);
	SetDlgItemText(IDC_EDIT_Z_OFFSET, strTemp);

	strTemp.Format(_T("%.1f"), dDisp_Speed);
	SetDlgItemText(IDC_EDIT_DISP_SPEED, strTemp);

	strTemp.Format(_T("%.1f"), dZ_Speed);
	SetDlgItemText(IDC_EDIT_Z_SPEED, strTemp);

	((CButton*)GetDlgItem(IDC_CHECK_SHOT))->SetCheck(FALSE); 
	((CButton*)GetDlgItem(IDC_CHECK_CIRCLE))->SetCheck(FALSE); 
	((CButton*)GetDlgItem(IDC_CHECK_GAP))->SetCheck(FALSE); 
	((CButton*)GetDlgItem(IDC_CHECK_VISION))->SetCheck(FALSE); 

	DataUpdate_Trace_Recipe_Info(FALSE, m_nTraceCurrentPattern);

	//vision display//Head A Live
	m_pShareMem->m_pShareData->bAuto[HEAD_A] = false;

	m_pShareMem->m_pShareData->bShow[HEAD_B] = false;
	m_pShareMem->m_pShareData->bShow[HEAD_A] = true;	

	m_pShareMem->m_pShareData->DispArea[HEAD_A].left = 5;
	m_pShareMem->m_pShareData->DispArea[HEAD_A].top = 82;
	m_pShareMem->m_pShareData->DispArea[HEAD_A].right = 510 ;
	m_pShareMem->m_pShareData->DispArea[HEAD_A].bottom = 460;

	m_pShareMem->m_pShareData->UI_Type[HEAD_A] = 1; //setting

	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CDlg_CameraTracingRecipe::Timer_Motor_Pos_Display()
{
	CString strTemp = _T("");

	double dTemp_X_Min = 0.0f;
	double dTemp_X_Max = 0.0f;
	double dTemp_Y_Min = 0.0f;
	double dTemp_Y_Max = 0.0f;

	double dTemp_X_Posi = 0.0f;
	double dTemp_Y_Posi = 0.0f;
	double dTemp_Z_Posi = 0.0f;
	double dTemp_X_Posi_Act = 0.0f;
	double dTemp_Y_Posi_Act = 0.0f;
	double dTemp_Z_Posi_Act = 0.0f;

	dTemp_X_Posi = g_pDevice_Motion->GetCommandPos(axisX[HEAD_A]);
	dTemp_Y_Posi = g_pDevice_Motion->GetCommandPos(axisY[HEAD_A]);

	strTemp.Format("%.3f", dTemp_X_Posi);
	m_ctrlEdtTracingCmdPosX.SetWindowText(strTemp);
	strTemp.Format("%.3f", dTemp_Y_Posi);
	m_ctrlEdtTracingCmdPosY.SetWindowText(strTemp);

	int ret = 0;

	// Focus X Limit Display
	//if(g_pDevice_Motion->CheckLimitSensor(axisX[HEAD_A], ERR_P_LIMIT) == ERR_P_LIMIT)
	//	m_ctrlELblEasyDispXPLimit.SetBackColor(MIDRED);
	//else
	//	m_ctrlELblEasyDispXPLimit.SetBackColor(WHITEGRAY);

	//if(g_pDevice_Motion->CheckLimitSensor(axisX[HEAD_A], ERR_N_LIMIT) == ERR_N_LIMIT)
	//	m_ctrlELblEasyDispXNLimit.SetBackColor(MIDRED);
	//else
	//	m_ctrlELblEasyDispXNLimit.SetBackColor(WHITEGRAY);

	//// Focus Y Limit Display
	//if(g_pDevice_Motion->CheckLimitSensor(axisY[HEAD_A], ERR_P_LIMIT) == ERR_P_LIMIT)
	//	m_ctrlELblEasyDispYPLimit.SetBackColor(MIDRED);
	//else
	//	m_ctrlELblEasyDispYPLimit.SetBackColor(WHITEGRAY);

	//if(g_pDevice_Motion->CheckLimitSensor(axisY[HEAD_A], ERR_N_LIMIT) == ERR_N_LIMIT)
	//	m_ctrlELblEasyDispYNLimit.SetBackColor(MIDRED);
	//else
	//	m_ctrlELblEasyDispYNLimit.SetBackColor(WHITEGRAY);

}

void CDlg_CameraTracingRecipe::Timer_Recipe_Info()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

	CString strTemp = _T("");

	m_nBeforeTracePattern = m_nTraceCurrentPattern;

	//GetDlgItemText(IDC_EDIT_TRACE_PATTERN_NO, strTemp);
	//pDoc->m_TesterRecipe.Recipe_Information.nTotalPatternNo = atoi(strTemp);

	GetDlgItemText(IDC_EDIT_TRACE_CURRENT_PAT, strTemp);

	m_nTraceCurrentPattern =  atoi(strTemp) - 1;

	if(m_nTraceCurrentPattern < 0)
	{
		m_nTraceCurrentPattern = 0;

		strTemp.Format(_T("%d"), m_nTraceCurrentPattern + 1);
		SetDlgItemText(IDC_EDIT_TRACE_CURRENT_PAT, strTemp);
	}
	
	if(m_nTraceCurrentPattern >= pDoc->m_TesterRecipe.Recipe_Information.nTotalPatternNo)
	{
		m_nTraceCurrentPattern = pDoc->m_TesterRecipe.Recipe_Information.nTotalPatternNo-1;

		strTemp.Format(_T("%d"), m_nTraceCurrentPattern + 1);
		SetDlgItemText(IDC_EDIT_TRACE_CURRENT_PAT, strTemp);
	}

	if(m_nBeforeTracePattern != m_nTraceCurrentPattern)
	{
		m_nTraceIndex = 0;
		strTemp.Format(_T("%d"), m_nTraceIndex + 1);

		SetDlgItemText(IDC_EDIT_TRACE_CURRENT_INDEX, strTemp);

		DataUpdate_Trace_Recipe_Info(FALSE, m_nTraceCurrentPattern);
	}

	GetDlgItemText(IDC_EDIT_TRACE_CURRENT_INDEX, strTemp);

	m_nTraceIndex =  atoi(strTemp) - 1;

}

BOOL CDlg_CameraTracingRecipe::DestroyWindow()
{
	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_CLOSE,STEP_TEMP,_T("IDD_MENU_HANDLER_CAMERA_RECIPE"),_T("Camera Tracing Recipe"));


	KillTimer(TIMER_MOTOR_POS_TRACE);
	KillTimer(TIMER_RECIPE_INFO);


	return CDialog::DestroyWindow();
}
	

void CDlg_CameraTracingRecipe::OnBnClickedBtnPosMove()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	//사용자가 입력한 좌표로 이동한다//
	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_USER, BTN_START, _T("MANUAL : Inc Moving to Tracing Recipe Edit is started by User"));


	CString str;
	double dInc_Pos[2] = {0.0, 0.0};
	double dVel[2];
	double dAcc[2];	
	double dDec[2]; 
	double dJerk[2];

	dVel[0] = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_START;
	dVel[1] = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_START;
	dAcc[0] = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_ACCEL;
	dAcc[1] = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_ACCEL;
	dDec[0] = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_DECEL;
	dDec[1] = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_DECEL;
	dJerk[0] = 70.0f;
	dJerk[1] = 70.0f;


	m_ctrlEdtPosX.GetWindowText(str);
	dInc_Pos[0] = atof(str);

	m_ctrlEdtPosY.GetWindowText(str);
	dInc_Pos[1] = atof(str);

	if (g_pDevice_Motion->MoveIncMulti(2, axisXY[HEAD_A], dInc_Pos, dVel, dAcc, dDec, dJerk, TRUE))
	{
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_EVENT, STEP_TEMP, _T("Head XY moving is done"));
		return;	
	}
	else
	{	
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Head XY Moving is Error"));	
		return;	
	}
}


BEGIN_EVENTSINK_MAP(CDlg_CameraTracingRecipe, CDialog)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_UP, DISPID_MOUSEDOWN, CDlg_CameraTracingRecipe::MouseDownCmdUp, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_UP, DISPID_MOUSEUP, CDlg_CameraTracingRecipe::MouseUpCmdUp, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_DW, DISPID_MOUSEDOWN, CDlg_CameraTracingRecipe::MouseDownCmdDw, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_DW, DISPID_MOUSEUP, CDlg_CameraTracingRecipe::MouseUpCmdDw, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_RIGHT, DISPID_MOUSEDOWN, CDlg_CameraTracingRecipe::MouseDownCmdRight, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_RIGHT, DISPID_MOUSEUP, CDlg_CameraTracingRecipe::MouseUpCmdRight, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_LEFT, DISPID_MOUSEDOWN, CDlg_CameraTracingRecipe::MouseDownCmdLeft, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_LEFT, DISPID_MOUSEUP, CDlg_CameraTracingRecipe::MouseUpCmdLeft, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_UP_RIGHT, DISPID_MOUSEDOWN, CDlg_CameraTracingRecipe::MouseDownCmdUpRight, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_UP_RIGHT, DISPID_MOUSEUP, CDlg_CameraTracingRecipe::MouseUpCmdUpRight, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_DW_RIGHT, DISPID_MOUSEDOWN, CDlg_CameraTracingRecipe::MouseDownCmdDwRight, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_DW_RIGHT, DISPID_MOUSEUP, CDlg_CameraTracingRecipe::MouseUpCmdDwRight, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_UP_LEFT, DISPID_MOUSEDOWN, CDlg_CameraTracingRecipe::MouseDownCmdUpLeft, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_UP_LEFT, DISPID_MOUSEUP, CDlg_CameraTracingRecipe::MouseUpCmdUpLeft, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_DW_LEFT, DISPID_MOUSEDOWN, CDlg_CameraTracingRecipe::MouseDownCmdDwLeft, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
	ON_EVENT(CDlg_CameraTracingRecipe, IDC_CMD_DW_LEFT, DISPID_MOUSEUP, CDlg_CameraTracingRecipe::MouseUpCmdDwLeft, VTS_I2 VTS_I2 VTS_R4 VTS_R4)
END_EVENTSINK_MAP()

void CDlg_CameraTracingRecipe::MouseDownCmdUp(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	//Y축 Up (+)

	double dVel = 10.0;
	double dAcc = 200.0;	
	double dDec = 200.0; 
	int nDir = 1;

	dVel = m_dJogSpeed;
	dAcc = dVel * 5.0f;
	dDec = dVel * 5.0f;

	g_pDevice_Motion->MoveJog(axisY[HEAD_A], dVel, dAcc, dDec, nDir);
}

void CDlg_CameraTracingRecipe::MouseUpCmdUp(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.

	g_pDevice_Motion->MoveStop(axisY[HEAD_A]);
}

void CDlg_CameraTracingRecipe::MouseDownCmdDw(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	//Y축 Up (-)
	double dVel = 10.0;
	double dAcc = 200.0;	
	double dDec = 200.0; 
	int nDir = 0;

	dVel = m_dJogSpeed;
	dAcc = dVel * 5.0f;
 	dDec = dVel * 5.0f;

	g_pDevice_Motion->MoveJog(axisY[HEAD_A], dVel, dAcc, dDec, nDir);
}

void CDlg_CameraTracingRecipe::MouseUpCmdDw(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	g_pDevice_Motion->MoveStop(axisY[HEAD_A]);
}

void CDlg_CameraTracingRecipe::MouseDownCmdRight(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	//X축 Right (+)
	double dVel = 10.0;
	double dAcc = 200.0;	
	double dDec = 200.0; 
	int nDir = 1;

	dVel = m_dJogSpeed;
	dAcc = dVel * 5.0f;
 	dDec = dVel * 5.0f;

	g_pDevice_Motion->MoveJog(axisX[HEAD_A], dVel, dAcc, dDec, nDir);
}

void CDlg_CameraTracingRecipe::MouseUpCmdRight(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	g_pDevice_Motion->MoveStop(axisX[HEAD_A]);
}

void CDlg_CameraTracingRecipe::MouseDownCmdLeft(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	//X축 Left (-)
	double dVel = 10.0;
	double dAcc = 200.0;	
	double dDec = 200.0; 
	int nDir = 0;

	dVel = m_dJogSpeed;
	dAcc = dVel * 5.0f;
 	dDec = dVel * 5.0f;

	g_pDevice_Motion->MoveJog(axisX[HEAD_A], dVel, dAcc, dDec, nDir);
}

void CDlg_CameraTracingRecipe::MouseUpCmdLeft(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	g_pDevice_Motion->MoveStop(axisX[HEAD_A]);
}

void CDlg_CameraTracingRecipe::MouseDownCmdUpRight(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	//Y축 Up (+) , X축 RIGHT (+)
	long axis[2] = {HEAD_X_A, HEAD_Y_A};

	double dVel[2] = {10.0, 10.0};
	double dAcc[2] = {200.0, 200.0};	
	double dDec[2] = {200.0, 200.0};	
	int nDir[2] = {1, 1};

	dVel[0] = m_dJogSpeed;
	dAcc[0] = dVel[0] * 5.0f;
 	dDec[0] = dVel[0] * 5.0f;

	dVel[1] = m_dJogSpeed;
	dAcc[1] = dVel[1] * 5.0f;
 	dDec[1] = dVel[1] * 5.0f;

	g_pDevice_Motion->MoveJogMulti(2, axis, dVel, dAcc, dDec, nDir);
}

void CDlg_CameraTracingRecipe::MouseUpCmdUpRight(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	g_pDevice_Motion->MoveStop(axisX[HEAD_A]);
	g_pDevice_Motion->MoveStop(axisY[HEAD_A]);
}

void CDlg_CameraTracingRecipe::MouseDownCmdDwRight(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	//Y축 DW (-) , X축 RIGHT (+)
	long axis[2] = {HEAD_X_A, HEAD_Y_A};

	double dVel[2] = {10.0, 10.0};
	double dAcc[2] = {200.0, 200.0};	
	double dDec[2] = {200.0, 200.0};	
	int nDir[2] = {1, 0};

	dVel[0] = m_dJogSpeed;
	dAcc[0] = dVel[0] * 5.0f;
 	dDec[0] = dVel[0] * 5.0f;

	dVel[1] = m_dJogSpeed;
	dAcc[1] = dVel[1] * 5.0f;
 	dDec[1] = dVel[1] * 5.0f;

	g_pDevice_Motion->MoveJogMulti(2, axis, dVel, dAcc, dDec, nDir);
}

void CDlg_CameraTracingRecipe::MouseUpCmdDwRight(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	g_pDevice_Motion->MoveStop(axisX[HEAD_A]);
	g_pDevice_Motion->MoveStop(axisY[HEAD_A]);
}

void CDlg_CameraTracingRecipe::MouseDownCmdUpLeft(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	//Y축 UP (+) , X축 LEFT (-)
	long axis[2] = {HEAD_X_A, HEAD_Y_A};

	double dVel[2] = {10.0, 10.0};
	double dAcc[2] = {200.0, 200.0};	
	double dDec[2] = {200.0, 200.0};	
	int nDir[2] = {0, 1};

	dVel[0] = m_dJogSpeed;
	dAcc[0] = dVel[0] * 5.0f;
 	dDec[0] = dVel[0] * 5.0f;

	dVel[1] = m_dJogSpeed;
	dAcc[1] = dVel[1] * 5.0f;
 	dDec[1] = dVel[1] * 5.0f;

	g_pDevice_Motion->MoveJogMulti(2, axis, dVel, dAcc, dDec, nDir);
}

void CDlg_CameraTracingRecipe::MouseUpCmdUpLeft(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	g_pDevice_Motion->MoveStop(axisX[HEAD_A]);
	g_pDevice_Motion->MoveStop(axisY[HEAD_A]);
}

void CDlg_CameraTracingRecipe::MouseDownCmdDwLeft(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	//Y축 UP (-) , X축 LEFT (-)
	long axis[2] = {HEAD_X_A, HEAD_Y_A};

	double dVel[2] = {10.0, 10.0};
	double dAcc[2] = {200.0, 200.0};	
	double dDec[2] = {200.0, 200.0};	
	int nDir[2] = {0, 0};

	dVel[0] = m_dJogSpeed;
	dAcc[0] = dVel[0] * 5.0f;
 	dDec[0] = dVel[0] * 5.0f;

	dVel[1] = m_dJogSpeed;
	dAcc[1] = dVel[1] * 5.0f;
 	dDec[1] = dVel[1] * 5.0f;

	g_pDevice_Motion->MoveJogMulti(2, axis, dVel, dAcc, dDec, nDir);
}

void CDlg_CameraTracingRecipe::MouseUpCmdDwLeft(short Button, short Shift, float X, float Y)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	g_pDevice_Motion->MoveStop(axisX[HEAD_A]);
	g_pDevice_Motion->MoveStop(axisY[HEAD_A]);
}

void CDlg_CameraTracingRecipe::OnBnClickedBtnMark1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_USER, BTN_START, _T("MANUAL : Mark #1 Position Set by User"));

	//////////////////////////////////////////////////////////////////////
	pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;


	CString strTemp = _T("");

	double dTemp_X_Posi = 0.0f;
	double dTemp_Y_Posi = 0.0f;
	double dX_Posi = 0.0f;
	double dY_Posi = 0.0f;

	dTemp_X_Posi = g_pDevice_Motion->GetCommandPos(axisX[HEAD_A]);
	dTemp_Y_Posi = g_pDevice_Motion->GetCommandPos(axisY[HEAD_A]);
	
	dX_Posi = dTemp_X_Posi - g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Align_AbsPos_bySeq[0][HEAD_X];
	dY_Posi = dTemp_Y_Posi - g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Align_AbsPos_bySeq[0][HEAD_Y];

	strTemp.Format("%.3f", dX_Posi);
	SetDlgItemText(IDC_EDIT_CMD_MARK1_POS_X, strTemp);
//	pDoc->m_TesterRecipe.Recipe_Information.dMark1OffsetX = dX_Posi;
	g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMark1OffsetX = dX_Posi;

	strTemp.Format("%.3f", dY_Posi);
	SetDlgItemText(IDC_EDIT_CMD_MARK1_POS_Y, strTemp);
//	pDoc->m_TesterRecipe.Recipe_Information.dMark1OffsetY = dY_Posi;
	g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMark1OffsetY = dY_Posi;

	m_bTeachChanged = TRUE;
}

void CDlg_CameraTracingRecipe::OnBnClickedBtnMark2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_USER, BTN_START, _T("MANUAL : Mark #2 Position Set by User"));

	//////////////////////////////////////////////////////////////////////
	pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;

	CString strTemp = _T("");

	double dTemp_X_Posi = 0.0f;
	double dTemp_Y_Posi = 0.0f;
	double dX_Posi = 0.0f;
	double dY_Posi = 0.0f;

	dTemp_X_Posi = g_pDevice_Motion->GetCommandPos(axisX[HEAD_A]);
	dTemp_Y_Posi = g_pDevice_Motion->GetCommandPos(axisY[HEAD_A]);

	dX_Posi = dTemp_X_Posi - g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Align_AbsPos_bySeq[0][HEAD_X];
	dY_Posi = dTemp_Y_Posi - g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Align_AbsPos_bySeq[0][HEAD_Y];

	strTemp.Format("%.3f", dX_Posi);
	SetDlgItemText(IDC_EDIT_CMD_MARK2_POS_X, strTemp);
//	pDoc->m_TesterRecipe.Recipe_Information.dMark2OffsetX = dX_Posi;
	g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMark2OffsetX = dX_Posi;

	strTemp.Format("%.3f", dY_Posi);
	SetDlgItemText(IDC_EDIT_CMD_MARK2_POS_Y, strTemp);
//	pDoc->m_TesterRecipe.Recipe_Information.dMark2OffsetY = dY_Posi;
	g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMark2OffsetY = dY_Posi;
	m_bTeachChanged = TRUE;
}

void CDlg_CameraTracingRecipe::OnBnClickedBtnPosSet()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView	= (COctaPadDispenserView *)pFrame->GetActiveView();

	g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_USER, BTN_START, _T("MANUAL : Dispensing Position Set by User"));

	//////////////////////////////////////////////////////////////////////
	pDoc->m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;

	CString strTemp = _T("");

	double dTemp_X_Posi = 0.0f;
	double dTemp_Y_Posi = 0.0f;
	double dX_Posi = 0.0f;
	double dY_Posi = 0.0f;


   //현재좌표및 Option 정보를 현재 patern / node index에 저장한다.//
	dTemp_X_Posi = g_pDevice_Motion->GetCommandPos(axisX[HEAD_A]);
	dTemp_Y_Posi = g_pDevice_Motion->GetCommandPos(axisY[HEAD_A]);

	dX_Posi = dTemp_X_Posi - g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Align_AbsPos_bySeq[0][HEAD_X];
	dY_Posi = dTemp_Y_Posi - g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Align_AbsPos_bySeq[0][HEAD_Y];

	g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.dTempPos_X[m_nTraceIndex] = dX_Posi;
	g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.dTempPos_Y[m_nTraceIndex] = dY_Posi;

	if( ( (CButton*)GetDlgItem(IDC_CHECK_SHOT) )->GetCheck() == TRUE ) //dispensing on/off
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.bTempShot[m_nTraceIndex] = TRUE;
	}
	else
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.bTempShot[m_nTraceIndex] = FALSE;
	}

	if( ( (CButton*)GetDlgItem(IDC_CHECK_CIRCLE) )->GetCheck() == TRUE ) //circle
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.nTempCirInter[m_nTraceIndex] = TRUE;
	}
	else
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.nTempCirInter[m_nTraceIndex] = FALSE;
	}

	if( ( (CButton*)GetDlgItem(IDC_CHECK_GAP) )->GetCheck() == TRUE ) //gap
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.nTempGapPoint[m_nTraceIndex] = TRUE;
	}
	else
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.nTempGapPoint[m_nTraceIndex] = FALSE;
	}

	if( ( (CButton*)GetDlgItem(IDC_CHECK_VISION) )->GetCheck() == TRUE ) //vision
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.nTempVisionPoint[m_nTraceIndex] = TRUE;
	}
	else
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.nTempVisionPoint[m_nTraceIndex] = FALSE;
	}

	GetDlgItemText(IDC_EDIT_Z_OFFSET, strTemp);
	g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.dTempPos_Z_First[m_nTraceIndex] = atof(strTemp);

	GetDlgItemText(IDC_EDIT_DISP_SPEED, strTemp);
	g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.dTempSpeed_Line[m_nTraceIndex] = atof(strTemp);

	GetDlgItemText(IDC_EDIT_Z_SPEED, strTemp);
	g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.dTempSpeed_Z[m_nTraceIndex] = atof(strTemp);

	//아래 info는 "0"으로 초기화 한다.// 일단 사용하지 않음으로...//
	g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.dTempPos_Cir_Center_X[m_nTraceIndex] = 0.0;
	g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.dTempPos_Cir_Center_Y[m_nTraceIndex] = 0.0;
	g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.dTempPos_Cir_Angle[m_nTraceIndex] = 0.0;
	g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.nTempInspectDir[m_nTraceIndex] = 0;

	if(g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.nTempLineCount <= m_nTraceIndex)
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[m_nTraceCurrentPattern].Line_Data.nTempLineCount = m_nTraceIndex + 1;
	}

	DataUpdate_Trace_Recipe_Info(FALSE, m_nTraceCurrentPattern);

	m_nTraceIndex++; //next index로 변경한다.//

	strTemp.Format(_T("%d"), m_nTraceIndex + 1);

	SetDlgItemText(IDC_EDIT_TRACE_CURRENT_INDEX, strTemp);

	m_bTeachChanged = TRUE;
}

void CDlg_CameraTracingRecipe::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	switch(nIDEvent) 
	{	
	case TIMER_MOTOR_POS_TRACE:
		{
			Timer_Motor_Pos_Display();
		}			
		break;
	case TIMER_RECIPE_INFO:
		{
			Timer_Recipe_Info();
		}
		break;

	default:

		break;
	}


	CDialog::OnTimer(nIDEvent);
}




void CDlg_CameraTracingRecipe::OnNMClickRecipeTraceDrawList(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;

	long selRow = pNMItemActivate->iItem;

	if( selRow > -1 && m_ctrlTraceRecipeList.GetItemCount() )
	{
		m_SelRawNo = selRow;
	}
	else
	{
		m_SelRawNo = -1;
	}

	return;
}

void CDlg_CameraTracingRecipe::OnNMDblclkRecipeTraceDrawList(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;

	long selRow = pNMItemActivate->iItem;
	long selCol = pNMItemActivate->iSubItem;

	CDlg_FileRecipeDrawDataInput dlgKeyIn;

	CString str = _T("");

	dlgKeyIn.m_strOldTeachingData = m_ctrlTraceRecipeList.GetItemText(selRow, selCol);


	if( selRow > -1 && (selCol == 1 || selCol == 2 || selCol == 3 || selCol == 4 || selCol == 5 || selCol == 6 || selCol == 7 || selCol == 8 || selCol == 9 || selCol == 10 || selCol == 11 || selCol == 12 || selCol == 13 || selCol == 14 || selCol == 15) )
	{
		if(dlgKeyIn.DoModal())
		{
			if(dlgKeyIn.m_bKeyInDataFlag == TRUE)
			{
				m_strDataIn = dlgKeyIn.m_strNewTeachingData;
			}
			else
			{
				return;
			}
		}

		if(m_strDataIn == "")
			return;


 		m_ctrlTraceRecipeList.SetItemText(selRow, selCol, m_strDataIn);


		UpdateData();
		m_bTeachChanged = TRUE;
	}
	return;
}

void CDlg_CameraTracingRecipe::TraceRecipeList_Line(int nLineMax, CString *strDataPos_Z_First, CString *strDataPos_X, CString *strDataPos_Y, CString *strDataPos_Cir_Center_X, CString *strDataPos_Cir_Center_Y,  CString *strData_Cir_Angle, CString *strDataSpeed_Line, CString *strDataSpeed_Z, 
										   CString *strDataShot, CString *strDataCirInter, CString *strDataGapPoint, CString *strDataVisionPoint, CString *strDataInspectDir, CString *strDataZ_Ctrl, CString *strDataWeight_Ratio)
{
	m_ctrlTraceRecipeList.SetColumnHeader (_T("No, 30; ZPos, 50; XPos, 50; YPos, 50; C.PosX, 65; C.PosY, 65; Angle, 50; LSpd, 60; ZSpd, 50; Shot, 45; Cir, 35; Gap, 40; Edge, 45; InsDir, 50; Z Ctrl, 45; Weight(%), 70"));

	// 리스트 스타일 설정
	m_ctrlTraceRecipeList.SetExtendedStyle(LVS_EX_DOUBLEBUFFER | LVS_EX_GRIDLINES);

	// 	int RowMax = nDataCount + 1;
	// 	int ColMax = 6;

	for(int nLineCount = 0; nLineCount < nLineMax; nLineCount++)
	{
		const int IDX = m_ctrlTraceRecipeList.InsertItem(nLineCount, _T(""));

		// Line Count
		m_ctrlTraceRecipeList.SetItemText(IDX, 0, nLineCount + 1);

		// Z_First  Posi
		m_ctrlTraceRecipeList.SetItemText(IDX, 1, strDataPos_Z_First[nLineCount]);
		// X  Posi
		m_ctrlTraceRecipeList.SetItemText(IDX, 2, strDataPos_X[nLineCount]);
		// Y  Posi
		m_ctrlTraceRecipeList.SetItemText(IDX, 3, strDataPos_Y[nLineCount]);
		// CirCle_Intepolation_MId  Posi
		m_ctrlTraceRecipeList.SetItemText(IDX, 4, strDataPos_Cir_Center_X[nLineCount]);
		m_ctrlTraceRecipeList.SetItemText(IDX, 5, strDataPos_Cir_Center_Y[nLineCount]);

		// CirCle_Intepolation_End  Posi
		m_ctrlTraceRecipeList.SetItemText(IDX, 6, strData_Cir_Angle[nLineCount]);

		// Line Speed
		m_ctrlTraceRecipeList.SetItemText(IDX, 7, strDataSpeed_Line[nLineCount]);
		// Z Speed
		m_ctrlTraceRecipeList.SetItemText(IDX, 8, strDataSpeed_Z[nLineCount]);

		// Dispenser Shot
		m_ctrlTraceRecipeList.SetItemText(IDX, 9, strDataShot[nLineCount]);
	
		// Circle Interpolation
		m_ctrlTraceRecipeList.SetItemText(IDX, 10, strDataCirInter[nLineCount]);

		// Gap Measure Point
		m_ctrlTraceRecipeList.SetItemText(IDX, 11, strDataGapPoint[nLineCount]);
		// Vision Measure Point
		m_ctrlTraceRecipeList.SetItemText(IDX, 12, strDataVisionPoint[nLineCount]);
		// line width insection dir
		m_ctrlTraceRecipeList.SetItemText(IDX, 13, strDataInspectDir[nLineCount]);
		//Z Ctrl//Gap 측정 시 움직일지 여부//
		m_ctrlTraceRecipeList.SetItemText(IDX, 14, strDataZ_Ctrl[nLineCount]);
		//Weight//노드별 screw ratio//
		m_ctrlTraceRecipeList.SetItemText(IDX, 15, strDataWeight_Ratio[nLineCount]);
	}
}

void CDlg_CameraTracingRecipe::DataUpdate_Trace_Recipe_Info(BOOL bTemp, int nPatternNum) //Temp data : false, recipe data : true
{
	CString strtemp;

	CString strPos_Z_First[LINE_MAX], strPos_Cir_Center_X[LINE_MAX], strPos_Cir_Center_Y[LINE_MAX], 
		strPos_Cir_Angle[LINE_MAX], strSpeed_Z[LINE_MAX],
		strPos_X[LINE_MAX], strPos_Y[LINE_MAX], strSpeed_Line[LINE_MAX],
		strShot[LINE_MAX], strCirInter[LINE_MAX], strGapPoint[LINE_MAX], strVisionPoint[LINE_MAX], strInspectDir[LINE_MAX], strZ_Ctrl[LINE_MAX], strWeight_Ratio[LINE_MAX];

	if(bTemp == FALSE) //trace recipe temp
	{
		if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempLineCount == 0) //초기 recipe 생성 시 data가 없음으로...//
		{
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempLineCount = 1;
		}

		for (int nDataCount = 0; nDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempLineCount; nDataCount++)
		{
			strPos_Z_First[nDataCount].Format(_T("%.2f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Z_First[nDataCount]);		
			strPos_Cir_Center_X[nDataCount].Format(_T("%.3f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Center_X[nDataCount]);
			strPos_Cir_Center_Y[nDataCount].Format(_T("%.3f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Center_Y[nDataCount]);
			strPos_Cir_Angle[nDataCount].Format(_T("%.1f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Angle[nDataCount]);		
			strSpeed_Z[nDataCount].Format(_T("%.0f"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempSpeed_Z[nDataCount]);

			strPos_X[nDataCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_X[nDataCount]);
			strPos_Y[nDataCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Y[nDataCount]);
			strSpeed_Line[nDataCount].Format(_T("%.3f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempSpeed_Line[nDataCount]);

			strShot[nDataCount].Format(_T("%d"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bTempShot[nDataCount]);	
			strCirInter[nDataCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempCirInter[nDataCount]);

			strGapPoint[nDataCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempGapPoint[nDataCount]);		
			strVisionPoint[nDataCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempVisionPoint[nDataCount]);		
			strInspectDir[nDataCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempInspectDir[nDataCount]);		

			strZ_Ctrl[nDataCount].Format(_T("%d"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bZ_Ctrl[nDataCount]);	
			strWeight_Ratio[nDataCount].Format(_T("%.3f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dWeight_Ratio[nDataCount]);		
	
		}

		TraceRecipeList_Line(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempLineCount, 
			&(strPos_Z_First[0]), &(strPos_X[0]), &(strPos_Y[0]), &(strPos_Cir_Center_X[0]), &(strPos_Cir_Center_Y[0]),  &(strPos_Cir_Angle[0]), &(strSpeed_Line[0]), &(strSpeed_Z[0]), &(strShot[0]), &(strCirInter[0]), &(strGapPoint[0]), &(strVisionPoint[0]), &(strInspectDir[0]), &(strZ_Ctrl[0]), &(strWeight_Ratio[0]));

		Sleep(100);
	}
	else //recipe
	{
		if(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount == 0) //초기 recipe 생성 시 data가 없음으로...//
		{
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount = 1;
		}

		for (int nDataCount = 0; nDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount; nDataCount++)
		{
			strPos_Z_First[nDataCount].Format(_T("%.2f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Z_First[nDataCount]);		
			strPos_Cir_Center_X[nDataCount].Format(_T("%.3f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_X[nDataCount]);
			strPos_Cir_Center_Y[nDataCount].Format(_T("%.3f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_Y[nDataCount]);
			strPos_Cir_Angle[nDataCount].Format(_T("%.1f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Angle[nDataCount]);		
			strSpeed_Z[nDataCount].Format(_T("%.0f"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Z[nDataCount]);

			strPos_X[nDataCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nDataCount]);
			strPos_Y[nDataCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nDataCount]);
			strSpeed_Line[nDataCount].Format(_T("%.0f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Line[nDataCount]);

			strShot[nDataCount].Format(_T("%d"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bShot[nDataCount]);	
			strCirInter[nDataCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nCirInter[nDataCount]);

			strGapPoint[nDataCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nGapPoint[nDataCount]);		
			strVisionPoint[nDataCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nVisionPoint[nDataCount]);		
			strInspectDir[nDataCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nInspectDir[nDataCount]);		
		
			strZ_Ctrl[nDataCount].Format(_T("%d"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bZ_Ctrl[nDataCount]);	
			strWeight_Ratio[nDataCount].Format(_T("%.3f"),	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dWeight_Ratio[nDataCount]);
		}

		TraceRecipeList_Line(g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount, 
			&(strPos_Z_First[0]), &(strPos_X[0]), &(strPos_Y[0]), &(strPos_Cir_Center_X[0]), &(strPos_Cir_Center_Y[0]),  &(strPos_Cir_Angle[0]), &(strSpeed_Line[0]), &(strSpeed_Z[0]), &(strShot[0]), &(strCirInter[0]), &(strGapPoint[0]), &(strVisionPoint[0]), &(strInspectDir[0]), &(strZ_Ctrl[0]), &(strWeight_Ratio[0]));

		Sleep(100);
	}
	DataSorting_Trace_Gap_Point(bTemp);
	DataSorting_Trace_Vision_Point(bTemp);
}

void CDlg_CameraTracingRecipe::Temp_Recipe_Make()
{
	//Recipe 정보를 TempRecipe에 넣는다.// data save 전까지는 temp data로 저장//
	int iPatternNo = 0;

	for(iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
	{
		g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempLineCount = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nLineCount;

		for (int iLineCount = 0; iLineCount < LINE_MAX; iLineCount++)
		{
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_Z_First[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_Z_First[iLineCount];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempSpeed_Z[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dSpeed_Z[iLineCount];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_X[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_X[iLineCount];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_Y[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_Y[iLineCount];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempSpeed_Line[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dSpeed_Line[iLineCount];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.bTempShot[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.bShot[iLineCount];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_Cir_Center_X[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_Cir_Center_X[iLineCount];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_Cir_Center_Y[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_Cir_Center_Y[iLineCount];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_Cir_Angle[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_Cir_Angle[iLineCount];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempCirInter[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nCirInter[iLineCount];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempGapPoint[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nGapPoint[iLineCount];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempVisionPoint[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nVisionPoint[iLineCount];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempInspectDir[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nInspectDir[iLineCount];
			
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.bTempZ_Ctrl[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.bZ_Ctrl[iLineCount];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempWeight_Ratio[iLineCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dWeight_Ratio[iLineCount];

		}
	}
}

void CDlg_CameraTracingRecipe::DataSorting_Trace_Gap_Point(BOOL bTemp) //FALSE : trace temp data, TRUE : Recipe Data
{
	//Recipe 좌표로 부터 Gap 측정 포인트 정보를 추출한다.//
	int nGapDataCount = 0;
	
	if(bTemp == FALSE)
	{
		for(int iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
		{
			nGapDataCount = 0;
			for (int nDataCount = 0; nDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempLineCount; nDataCount++)
			{
				if(g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempGapPoint[nDataCount] == 1)
				{
					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.dTempPos_X[nGapDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_X[nDataCount];
					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.dTempPos_Y[nGapDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_Y[nDataCount];

					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.nTempGapMatchIndex[nGapDataCount] = nDataCount;

					nGapDataCount++;
				}
			}
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.nTempGapCount = nGapDataCount;
		}
	}
	else
	{
		for(int iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
		{
			nGapDataCount = 0;
			for (int nDataCount = 0; nDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nLineCount; nDataCount++)
			{
				if(g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nGapPoint[nDataCount] == 1)
				{
					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.dPos_X[nGapDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_X[nDataCount];
					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.dPos_Y[nGapDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_Y[nDataCount];

					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.nGapMatchIndex[nGapDataCount] = nDataCount;

					nGapDataCount++;
				}
			}
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.nGapCount = nGapDataCount;
		}
	}

	DataUpdate_Trace_Gap_Point(bTemp);
}

void CDlg_CameraTracingRecipe::DataSorting_Trace_Vision_Point(BOOL bTemp)
{
	//Recipe 좌표로 부터 Vision 측정 포인트 정보를 추출한다.//
	int nVisionDataCount = 0;
	
	if(bTemp == FALSE)
	{
		for(int iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
		{
			 nVisionDataCount = 0;
			for (int nDataCount = 0; nDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempLineCount; nDataCount++)
			{
				if(g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempVisionPoint[nDataCount] == 1)
				{
					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.dTempPos_X[nVisionDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_X[nDataCount];
					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.dTempPos_Y[nVisionDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_Y[nDataCount];
					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.nTempInspectDir[nVisionDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempInspectDir[nDataCount];

					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.nTempVisionMatchIndex[nVisionDataCount] = nDataCount;

					nVisionDataCount++;
				}
			}
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.nTempVisionCount = nVisionDataCount;
		}
	}
	else
	{
		for(int iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
		{
			 nVisionDataCount = 0;
			for (int nDataCount = 0; nDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nLineCount; nDataCount++)
			{
				if(g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nVisionPoint[nDataCount] == 1)
				{
					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.dPos_X[nVisionDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_X[nDataCount];
					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.dPos_Y[nVisionDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_Y[nDataCount];
					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.nInspectDir[nVisionDataCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nInspectDir[nDataCount];

					g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.nVisionMatchIndex[nVisionDataCount] = nDataCount;

					nVisionDataCount++;
				}
			}
			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.nVisionCount = nVisionDataCount;
		}
	}

	DataUpdate_Trace_Vision_Point(bTemp);
}

void CDlg_CameraTracingRecipe::DataUpdate_Trace_Gap_Point(BOOL bTemp)
{
	CString strtemp;

	CString strPos_X[GAP_MAX], strPos_Y[GAP_MAX];
	int GapData_Count_Max = 0;
	int nCount = 0;

	if(bTemp == FALSE)
	{
		for(int iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
		{	
			for (int nGapDataCount = 0; nGapDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.nTempGapCount; nGapDataCount++)
			{
				strPos_X[nGapDataCount+nCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.dTempPos_X[nGapDataCount]);
				strPos_Y[nGapDataCount+nCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.dTempPos_Y[nGapDataCount]);

				GapData_Count_Max++;
			}	
			nCount = GapData_Count_Max;
		}

		g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTempGapCountTotal = GapData_Count_Max;
	}
	else
	{
		for(int iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
		{	
			for (int nGapDataCount = 0; nGapDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.nGapCount; nGapDataCount++)
			{
				strPos_X[nGapDataCount+nCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.dPos_X[nGapDataCount]);
				strPos_Y[nGapDataCount+nCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data.dPos_Y[nGapDataCount]);

				GapData_Count_Max++;
			}	
			nCount = GapData_Count_Max;
		}

		g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nGapCountTotal = GapData_Count_Max;
	}


	DisplayTraceGapList(GapData_Count_Max, &(strPos_X[0]), &(strPos_Y[0]));
	
	Sleep(100);
}

void CDlg_CameraTracingRecipe::DataUpdate_Trace_Vision_Point(BOOL bTemp)
{
	CString strtemp;

	CString strPos_X[VISION_MAX], strPos_Y[VISION_MAX], strInspect_Dir[VISION_MAX];
	int VisionData_Count_Max = 0;
	int nCount = 0;

	if(bTemp == FALSE)
	{
		for(int iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
		{	
			for (int nVisionDataCount = 0; nVisionDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.nTempVisionCount; nVisionDataCount++)
			{
				strPos_X[nVisionDataCount+nCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.dTempPos_X[nVisionDataCount]);
				strPos_Y[nVisionDataCount+nCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.dTempPos_Y[nVisionDataCount]);
				strInspect_Dir[nVisionDataCount+nCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.nTempInspectDir[nVisionDataCount]);

				VisionData_Count_Max++;
			}
			nCount = VisionData_Count_Max;
		}

		g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTempVisionCountTotal = VisionData_Count_Max;
	}
	else
	{
		for(int iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
		{	
			for (int nVisionDataCount = 0; nVisionDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.nVisionCount; nVisionDataCount++)
			{
				strPos_X[nVisionDataCount+nCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.dPos_X[nVisionDataCount]);
				strPos_Y[nVisionDataCount+nCount].Format(_T("%.3f"),			g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.dPos_Y[nVisionDataCount]);
				strInspect_Dir[nVisionDataCount+nCount].Format(_T("%d"),		g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Vision_Data.nInspectDir[nVisionDataCount]);

				VisionData_Count_Max++;
			}
			nCount = VisionData_Count_Max;
		}

		g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nVisionCountTotal = VisionData_Count_Max;
	}

	DisplayTraceVisionList(VisionData_Count_Max, &(strPos_X[0]), &(strPos_Y[0]), &(strInspect_Dir[0]));

	Sleep(100);
}

void CDlg_CameraTracingRecipe::DisplayTraceGapList(int nGapMax, CString *strDataPos_X, CString *strDataPos_Y)
{
	m_ctrlTraceGapList.SetColumnHeader (_T("No, 55; X Pos, 80; Y Pos, 80;"));

	// 리스트 스타일 설정
	m_ctrlTraceGapList.SetExtendedStyle(LVS_EX_DOUBLEBUFFER | LVS_EX_GRIDLINES);


	for(int nGapCount = 0; nGapCount < nGapMax; nGapCount++)
	{
		const int IDX = m_ctrlTraceGapList.InsertItem(nGapCount, _T(""));

		// Gap Count
		m_ctrlTraceGapList.SetItemText(IDX, 0, nGapCount + 1);

		// X  Posi
		m_ctrlTraceGapList.SetItemText(IDX, 1, strDataPos_X[nGapCount]);
		// Y  Posi
		m_ctrlTraceGapList.SetItemText(IDX, 2, strDataPos_Y[nGapCount]);
	}
}

void CDlg_CameraTracingRecipe::DisplayTraceVisionList(int nVisionMax, CString *strDataPos_X, CString *strDataPos_Y, CString *strDataInspect_Dir)
{
	m_ctrlTraceVisionList.SetColumnHeader (_T("No, 55; X Pos, 80; Y Pos, 80; Inspect Dir, 80"));

	// 리스트 스타일 설정
	m_ctrlTraceVisionList.SetExtendedStyle(LVS_EX_DOUBLEBUFFER | LVS_EX_GRIDLINES);


	for(int nVisionCount = 0; nVisionCount < nVisionMax; nVisionCount++)
	{
		const int IDX = m_ctrlTraceVisionList.InsertItem(nVisionCount, _T(""));

		// Vision Count
		m_ctrlTraceVisionList.SetItemText(IDX, 0, nVisionCount + 1);

		// X  Posi
		m_ctrlTraceVisionList.SetItemText(IDX, 1, strDataPos_X[nVisionCount]);
		// Y  Posi
		m_ctrlTraceVisionList.SetItemText(IDX, 2, strDataPos_Y[nVisionCount]);
		// inspect dir
		m_ctrlTraceVisionList.SetItemText(IDX, 3, strDataInspect_Dir[nVisionCount]);
	}
}

void CDlg_CameraTracingRecipe::OnBnClickedBtnTraceSaveRecipe()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(HEAD_MAX, LOG_USER, BTN_START, _T("Dlg_CameraTraceRecipe"), _T("Save Recipe"));

	int nPatternNum = m_nTraceCurrentPattern;

	CString str;
	if(m_bTeachChanged == TRUE)
	{
		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = _T("Recipe 변경 값을 저장 하시겠습니까 ?");
		Dlg_MessageBox.DoModal();

		if(Dlg_MessageBox.bMessageOK == FALSE) 
		{
			return;
		}
	}
	else
	{
		return;
	}

	g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempLineCount;

	pDoc->m_TesterRecipe.Recipe_Information = g_pDevice_UserData->m_TesterRecipe.Recipe_Information;
	pDoc->m_TesterRecipe.Head_Information[nPatternNum] = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum];

	pDoc->m_TesterRecipe.Recipe_Information.dMark1OffsetX = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMark1OffsetX;
	pDoc->m_TesterRecipe.Recipe_Information.dMark1OffsetY = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMark1OffsetY;
	pDoc->m_TesterRecipe.Recipe_Information.dMark2OffsetX = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMark2OffsetX;
	pDoc->m_TesterRecipe.Recipe_Information.dMark2OffsetY = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMark2OffsetY;


	pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount;

	for (int nLineCount = 0; nLineCount < pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nLineCount; nLineCount++)
	{
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Z_First[nLineCount]	= atof(m_ctrlTraceRecipeList.GetItemText(nLineCount, 1));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Z[nLineCount]		= atof(m_ctrlTraceRecipeList.GetItemText(nLineCount, 8));

		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_X[nLineCount]		= atof(m_ctrlTraceRecipeList.GetItemText(nLineCount, 2));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Y[nLineCount]		= atof(m_ctrlTraceRecipeList.GetItemText(nLineCount, 3));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dSpeed_Line[nLineCount]	= atof(m_ctrlTraceRecipeList.GetItemText(nLineCount, 7));

		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bShot[nLineCount]		= atoi(m_ctrlTraceRecipeList.GetItemText(nLineCount, 9));
		
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_X[nLineCount]		= atof(m_ctrlTraceRecipeList.GetItemText(nLineCount, 4));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Center_Y[nLineCount]		= atof(m_ctrlTraceRecipeList.GetItemText(nLineCount, 5));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dPos_Cir_Angle[nLineCount]		= atof(m_ctrlTraceRecipeList.GetItemText(nLineCount, 6));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nCirInter[nLineCount]			= atoi(m_ctrlTraceRecipeList.GetItemText(nLineCount, 10));

		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nGapPoint[nLineCount]			= atoi(m_ctrlTraceRecipeList.GetItemText(nLineCount, 11));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nVisionPoint[nLineCount]			= atoi(m_ctrlTraceRecipeList.GetItemText(nLineCount, 12));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nInspectDir[nLineCount]			= atoi(m_ctrlTraceRecipeList.GetItemText(nLineCount, 13));

		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bZ_Ctrl[nLineCount]			= atoi(m_ctrlTraceRecipeList.GetItemText(nLineCount, 14));
		pDoc->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dWeight_Ratio[nLineCount]			= atoi(m_ctrlTraceRecipeList.GetItemText(nLineCount, 15));	
	}

	//최종 저장된 Recipe Line Data를 업데이트 한다.//인자를 추가하여 temp data / recipe data로 구분하자...//
	DataUpdate_Trace_Recipe_Info(TRUE, nPatternNum);

	if( !pDoc->SaveRecipeData(pDoc->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE))
	{
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Recipe file save error"));

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = _T("Recipe file save error");
		Dlg_MessageBox.DoModal();

		return;
	}

	if( !pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE)) 
	{
		g_critical_Changing_data.Unlock();
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Recipe file read Error"));

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = _T("Recipe file read Error");
		Dlg_MessageBox.DoModal();

	}

	DataUpdate_Trace_Recipe_Info(TRUE, nPatternNum);

	m_bTeachChanged = FALSE;
	g_pDevice_LogCtrl->SaveLog(HEAD_MAX, LOG_USER, BTN_END, _T("Dlg_CameraTraceRecipe"), _T("Save Recipe"));

}

void CDlg_CameraTracingRecipe::OnBnClickedBtnTraceLoadRecipe()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CDlg_MessageBox Dlg_MessageBox;
	Dlg_MessageBox.strMessage = _T("Load Recipe Data ?");
	Dlg_MessageBox.DoModal();

	if(Dlg_MessageBox.bMessageOK == FALSE) 
	{
		return;
	}

	g_pDevice_LogCtrl->SaveLog(HEAD_MAX, LOG_USER, BTN_START, _T("Dlg_CameraTraceRecipe"), _T("Load Recipe"));

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	if( !pDoc->ReadRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_FILE) ) 
	{
		g_pDevice_LogCtrl->SaveLog(POSITION_ALL, LOG_ERROR, STEP_TEMP, _T("Recipe File Read Error"));

		CDlg_MessageBox Dlg_MessageBox;
		Dlg_MessageBox.strMessage = _T("Recipe File Read Error");
		Dlg_MessageBox.DoModal();

		return;
	}
	m_ctrlTraceRecipeList.DeleteAllItems();


	int nPatternNum = m_nTraceCurrentPattern;

	Temp_Recipe_Make();

	DataUpdate_Trace_Recipe_Info(FALSE, nPatternNum);

	m_bTeachChanged = TRUE;
	g_pDevice_LogCtrl->SaveLog(HEAD_MAX, LOG_USER, BTN_END, _T("Dlg_CameraTraceRecipe"), _T("Load Recipe"));
}

void CDlg_CameraTracingRecipe::OnBnClickedBtnTraceRecipeLineInsert()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_SelRawNo == -1)
		return;

	m_bTeachChanged = TRUE;

	int nPatternNum = m_nTraceCurrentPattern;

	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
	{
		int nLineMax = 0;
		nLineMax = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempLineCount;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempLineCount = nLineMax + 1;

		for (int i = nLineMax; i > m_SelRawNo - 1; i--)
		{
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Z_First[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Z_First[i];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempSpeed_Z[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempSpeed_Z[i];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_X[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_X[i];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Y[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Y[i];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempSpeed_Line[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempSpeed_Line[i];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bTempShot[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bTempShot[i];
							
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Center_X[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Center_X[i];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Center_Y[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Center_Y[i];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Angle[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Angle[i];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempCirInter[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempCirInter[i];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempGapPoint[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempGapPoint[i];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempVisionPoint[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempVisionPoint[i];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempInspectDir[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempInspectDir[i];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bTempZ_Ctrl[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bTempZ_Ctrl[i];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempWeight_Ratio[i + 1]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempWeight_Ratio[i];
		}

		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Z_First[m_SelRawNo] = 0.0;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempSpeed_Z[m_SelRawNo] = 100.0;

		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_X[m_SelRawNo] = 0.0;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Y[m_SelRawNo] = 0.0;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempSpeed_Line[m_SelRawNo] = 60.0;

		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bTempShot[m_SelRawNo] = 0;
		
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Center_X[m_SelRawNo] = 0.0;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Center_Y[m_SelRawNo] = 0.0;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Angle[m_SelRawNo] = 0.0;	
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempCirInter[m_SelRawNo] = 0;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempGapPoint[m_SelRawNo] = 0;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempVisionPoint[m_SelRawNo] = 0;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempInspectDir[m_SelRawNo] = 0;

		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bTempZ_Ctrl[m_SelRawNo] = 0;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempWeight_Ratio[m_SelRawNo] = 0.0;

		DataUpdate_Trace_Recipe_Info(FALSE, nPatternNum);
	}

	m_SelRawNo = -1;

	return;
}

void CDlg_CameraTracingRecipe::OnBnClickedBtnTraceRecipeLineDelete()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_SelRawNo == -1)
		return;

	m_bTeachChanged = TRUE;

	int nPatternNum = m_nTraceCurrentPattern;


	if (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.iDispShapeMode == DispShapeMode_Line)
	{
		int nLineMax = 0;
		nLineMax = g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempLineCount;
		g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempLineCount = nLineMax - 1;

		for (int i = m_SelRawNo; i < nLineMax; i++)
		{
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Z_First[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Z_First[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempSpeed_Z[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempSpeed_Z[i + 1];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_X[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_X[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Y[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Y[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempSpeed_Line[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempSpeed_Line[i + 1];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bTempShot[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bTempShot[i + 1];
					
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Center_X[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Center_X[i + 1];
					g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Center_Y[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Center_Y[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Angle[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempPos_Cir_Angle[i + 1];					
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempCirInter[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempCirInter[i + 1];

			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempGapPoint[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempGapPoint[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempVisionPoint[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempVisionPoint[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempInspectDir[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.nTempInspectDir[i + 1];
		
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bTempZ_Ctrl[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.bTempZ_Ctrl[i + 1];
			g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempWeight_Ratio[i]
					= g_pDevice_UserData->m_TesterRecipe.Head_Information[nPatternNum].Line_Data.dTempWeight_Ratio[i + 1];
		}
		DataUpdate_Trace_Recipe_Info(FALSE, nPatternNum);
	}

	m_SelRawNo = -1;
	
	return;
}

void CDlg_CameraTracingRecipe::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	g_pDevice_UserData->ResetTrayData();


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


void CDlg_CameraTracingRecipe::OnSpeed()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);

	if(m_nSpeed == 0) //0.1mm/s
	{
		m_dJogSpeed = 0.1;
	}
	else if(m_nSpeed == 1) //1mm/s
	{
		m_dJogSpeed = 1.0;
	}
	else if(m_nSpeed == 2) //5mm/s
	{
		m_dJogSpeed = 5.0;
	}
	else if(m_nSpeed == 3) //10mm/s
	{
		m_dJogSpeed = 10.0;
	}
	else if(m_nSpeed == 4) //50mm/s
	{
		m_dJogSpeed = 50.0;
	}
	else
	{
		m_dJogSpeed = 10.0;
	}
}
