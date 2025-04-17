// Dlg_HandlerHandlerSPDSettingParameter.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_HandlerHandlerSPDSettingParameter.h"
#include "Dlg_TenKey.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"


// CDlg_HandlerHandlerSPDSettingParameter 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_HandlerHandlerSPDSettingParameter, CDialog)

CDlg_HandlerHandlerSPDSettingParameter::CDlg_HandlerHandlerSPDSettingParameter(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_HandlerHandlerSPDSettingParameter::IDD, pParent)
{

}

CDlg_HandlerHandlerSPDSettingParameter::~CDlg_HandlerHandlerSPDSettingParameter()
{
}

void CDlg_HandlerHandlerSPDSettingParameter::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EBCHK_COPY_1,  m_ctrlChkHead[0]);
	DDX_Control(pDX, IDC_EBCHK_COPY_2,  m_ctrlChkHead[1]);
	DDX_Control(pDX, IDC_EBCHK_COPY_3,  m_ctrlChkHead[2]);
	
}


BEGIN_MESSAGE_MAP(CDlg_HandlerHandlerSPDSettingParameter, CDialog)
END_MESSAGE_MAP()


BEGIN_EVENTSINK_MAP(CDlg_HandlerHandlerSPDSettingParameter, CDialog)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DROP_VAL_1, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DROP_VAL_2, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DROP_VAL_3, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DROP_VAL_4, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DROP_VAL_5, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DROP_VAL_6, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DROP_VAL_7, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DROP_VAL_8, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DROP_VAL_9, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DROP_VAL_10, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DROP_VAL_11, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DROP_VAL_12, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DROP_VAL_13, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_PUMP_VAL_1, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedPumpCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_PUMP_VAL_2, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedPumpCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_PUMP_VAL_3, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedPumpCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_PUMP_VAL_4, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedPumpCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_PUMP_VAL_5, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedPumpCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_PUMP_VAL_6, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedPumpCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_PUMP_VAL_7, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedPumpCondition, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DUMMY_VAL_1, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDummyDropCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_DUMMY_VAL_2, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDummyDropCondition, VTS_NONE)

	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_BUBBLE_VAL_1, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedBubbleRemovalCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_BUBBLE_VAL_2, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedBubbleRemovalCondition, VTS_NONE)
	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_ELBL_SPD_BUBBLE_VAL_3, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedBubbleRemovalCondition, VTS_NONE)	

	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_EBTN_SPD_SETTING_PARAMETER_CLOSE, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEbtnClickedClose, VTS_NONE)	

	ON_EVENT(CDlg_HandlerHandlerSPDSettingParameter, IDC_EBTN_COPY_PARAM, DISPID_CLICK, CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedCopyParam, VTS_NONE)
	

END_EVENTSINK_MAP()


BOOL CDlg_HandlerHandlerSPDSettingParameter::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_HandlerHandlerSPDSettingParameter::OnInitDialog()
{
	CDialog::OnInitDialog();

	//상단 엑박 제거
	ModifyStyle(WS_SYSMENU, 0, 0);

	UpdateDisplayData();

	return TRUE;
}

BOOL CDlg_HandlerHandlerSPDSettingParameter::DestroyWindow()
{
	// 	KillTimer(UPDATE_TIMER_DIO);

	return CDialog::DestroyWindow();
}

void CDlg_HandlerHandlerSPDSettingParameter::UpdateDisplayData()
{
	CString strTemp = _T("");
	//////////////////////////////////////////////////////////////////////////
	//Copy Param
	for(int i = 0; i < 3; i++)
	{		m_ctrlChkHead[i].SetValue(FALSE);	}

	if(m_iHeadNo == NOZZLE_1)
	{
		m_ctrlChkHead[0].SetCaption(_T(" H2"));
		m_ctrlChkHead[1].SetCaption(_T(" H3"));
		m_ctrlChkHead[2].SetCaption(_T(" H4"));
	}

	if(m_iHeadNo == NOZZLE_2)
	{
		m_ctrlChkHead[0].SetCaption(_T(" H1"));
		m_ctrlChkHead[1].SetCaption(_T(" H3"));
		m_ctrlChkHead[2].SetCaption(_T(" H4"));
	}

	if(m_iHeadNo == NOZZLE_3)
	{
		m_ctrlChkHead[0].SetCaption(_T(" H1"));
		m_ctrlChkHead[1].SetCaption(_T(" H2"));
		m_ctrlChkHead[2].SetCaption(_T(" H4"));
	}

	if(m_iHeadNo == NOZZLE_4)
	{
		m_ctrlChkHead[0].SetCaption(_T(" H1"));
		m_ctrlChkHead[1].SetCaption(_T(" H2"));
		m_ctrlChkHead[2].SetCaption(_T(" H3"));
	}

	//////////////////////////////////////////////////////////////////////////
	// -------------- Drop Condition --------------
	// 1: 목표토출량 - double
	// 2: 목표 오차 - double
	// 3: Gate Motor 속도 - double
	// 4: Drop 지연 시간 - int
	// 5: 반복 횟수 - int
	// 6: 토출 횟수 - int
	// 7: 발란스 최대양 - double
	// 8: 가속도 - double
	// 9: 감속도 - double
	// 10: 시작 속도 - double
	// 11: Spec In 횟수 - int
	// 12: 서브 토출량 - double
	// 13: 사이클 측정 횟수 - int

	strTemp.Format(_T("H%d"), m_iHeadNo+1);
	((CBtnEnh *)GetDlgItem(IDC_EBLB_SPD_HEAD_NAME2))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dTargetWeight);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DROP_VAL_1))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dTargetError);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DROP_VAL_2))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dGateMotorSpeed);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DROP_VAL_3))->SetWindowText(strTemp);

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.nDelay);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DROP_VAL_4))->SetWindowText(strTemp);

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.nLoopCount);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DROP_VAL_5))->SetWindowText(strTemp);

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.nDropCount);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DROP_VAL_6))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dMaxCupWeight);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DROP_VAL_7))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dAccTime);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DROP_VAL_9))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dDecTime);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DROP_VAL_10))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dStartSpeed);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DROP_VAL_8))->SetWindowText(strTemp);

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.nSpecInCount);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DROP_VAL_11))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dSubTargetWeight);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DROP_VAL_12))->SetWindowText(strTemp);

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.nMeasureCycle);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DROP_VAL_13))->SetWindowText(strTemp);


	//////////////////////////////////////////////////////////////////////////
	// -------------- Pump Condition --------------
	// 1: Suction 위치 - double(구(int))
	// 2: Drop 위치 - double(구(int))
	// 3: 조정 위치 - double
	// 4: 장착 위치 - double(구(int))
	// 5: Suction 속도 - double(구(int))
	// 6: Drop 속도 - double(구(int))
	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dSuctionPosition);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_PUMP_VAL_1))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dDropBasePosition);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_PUMP_VAL_2))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dAdjustPosition);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_PUMP_VAL_3))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dAssemblePosition);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_PUMP_VAL_4))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.dSuctionSpeed);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_PUMP_VAL_5))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.dShotSpeed);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_PUMP_VAL_6))->SetWindowText(strTemp);

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.dTargetShotTime);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_PUMP_VAL_7))->SetWindowText(strTemp);

	//////////////////////////////////////////////////////////////////////////
	// -------------- Dummy Condition --------------
	// 1: Dummy Drop 횟수 - int
	// 2: Dummy 반복 횟수 - int

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.nDummyCount);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DUMMY_VAL_1))->SetWindowText(strTemp);

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.nDummyLoop);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_DUMMY_VAL_2))->SetWindowText(strTemp);

	//////////////////////////////////////////////////////////////////////////
	// -------------- Bubble Removal Condition --------------
	// 1: 기포제거 위치 - double
	// 2: 액정 공급 횟수 - int
	// 3: 기포 제거 횟수 - int

	strTemp.Format(_T("%.1f"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dRemoveBubblePos);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_BUBBLE_VAL_1))->SetWindowText(strTemp);

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.nSupplyCount);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_BUBBLE_VAL_2))->SetWindowText(strTemp);

	strTemp.Format(_T("%d"), g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.nRemovalCount);
	((CBtnEnh *)GetDlgItem(IDC_ELBL_SPD_BUBBLE_VAL_3))->SetWindowText(strTemp);

}

void CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedCopyParam()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());

	CString strTemp;
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	strTemp.Format(_T("Copy All of Head[%d] Parameter ?"), m_iHeadNo+1);
	Dlg_MessageBox_Normal.Set_MB_Param(strTemp, TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
	{		return;		}
	//////////////////////////////////////////////////////////////////////////

	BOOL bOn[4] = {FALSE, };

	switch(m_iHeadNo)
	{
	case NOZZLE_1:
		{
			bOn[0] = FALSE;
			bOn[1] = m_ctrlChkHead[0].GetValue();
			bOn[2] = m_ctrlChkHead[1].GetValue();
			bOn[3] = m_ctrlChkHead[2].GetValue();

			//Head 1 Parameter 복사
			
		}
		break;
	case NOZZLE_2:
		{
			bOn[0] = m_ctrlChkHead[0].GetValue();
			bOn[1] = FALSE;
			bOn[2] = m_ctrlChkHead[1].GetValue();
			bOn[3] = m_ctrlChkHead[2].GetValue();
		}
		break;
	case NOZZLE_3:
		{
			bOn[0] = m_ctrlChkHead[0].GetValue();
			bOn[1] = m_ctrlChkHead[1].GetValue();
			bOn[2] = FALSE;
			bOn[3] = m_ctrlChkHead[2].GetValue();
		}
		break;
	case NOZZLE_4:
		{
			bOn[0] = m_ctrlChkHead[0].GetValue();
			bOn[1] = m_ctrlChkHead[1].GetValue();
			bOn[2] = m_ctrlChkHead[2].GetValue();
			bOn[3] = FALSE;
		}
		break;
	default:
		break;
	}

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		if(bOn[i] == FALSE)
		{		continue;		}

		pDoc->m_TesterRecipe.SPD_Parameter[i].DropCondition = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition;
		pDoc->m_TesterRecipe.SPD_Parameter[i].InitCondition = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition;
		pDoc->m_TesterRecipe.SPD_Parameter[i].SPD_P_Teach = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach;
		pDoc->m_TesterRecipe.SPD_Parameter[i].SPD_G_Teach = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_G_Teach;
	}

	if(!pDoc->SaveRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_SPD_FILE))
	{
		AfxMessageBox(_T("Recipe SPD Save Error"));
		return;
	}

	//View Target Drop Display 갱신
	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		pView->Display_DropData(0, i, g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[i].DropCondition.dTargetWeight);
	}
}

void CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDropCondition()
{	
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

// 	int nIDCtrl[13] = {IDC_ELBL_SPD_DROP_VAL_1, IDC_ELBL_SPD_DROP_VAL_2, IDC_ELBL_SPD_DROP_VAL_3, IDC_ELBL_SPD_DROP_VAL_4, IDC_ELBL_SPD_DROP_VAL_5, IDC_ELBL_SPD_DROP_VAL_6,
// 						IDC_ELBL_SPD_DROP_VAL_7, IDC_ELBL_SPD_DROP_VAL_8, IDC_ELBL_SPD_DROP_VAL_9, IDC_ELBL_SPD_DROP_VAL_10, IDC_ELBL_SPD_DROP_VAL_11, IDC_ELBL_SPD_DROP_VAL_12,
// 						IDC_ELBL_SPD_DROP_VAL_13	};
	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
	CDlg_TenKey Dlg_TenKey;
	GetDlgItemText(nIDEvent, Dlg_TenKey.m_strOldData);

	if(Dlg_TenKey.DoModal() != IDOK) 
	{	return;		}

	if(Dlg_TenKey.m_strNewData == "")
	{	return;		}

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Save this Parameter ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
	{		return;		}
	
	//////////////////////////////////////////////////////////////////////////
	// 1: 목표토출량 - double
	// 2: 목표 오차 - double
	// 3: Gate Motor 속도 - double
	// 4: Drop 지연 시간 - int
	// 5: 반복 횟수 - int
	// 6: 토출 횟수 - int
	// 7: 발란스 최대양 - double
	// 8: 가속도 - double
	// 9: 감속도 - double
	// 10: 시작 속도 - double
	// 11: Spec In 횟수 - int
	// 12: 서브 토출량 - double
	// 13: 사이클 측정 횟수 - int

	//Int / Double 분류
	BOOL bDataIntType = FALSE;

	switch(nIDEvent)
	{
	case IDC_ELBL_SPD_DROP_VAL_4:
	case IDC_ELBL_SPD_DROP_VAL_5:
	case IDC_ELBL_SPD_DROP_VAL_6:
	case IDC_ELBL_SPD_DROP_VAL_11:
	case IDC_ELBL_SPD_DROP_VAL_13:
		{	bDataIntType = TRUE;	}
		break;
	default:
		{	bDataIntType = FALSE;	}
		break;
	}

	if(bDataIntType == TRUE)
	{
		int nResult = atoi(Dlg_TenKey.m_strNewData);

		switch(nIDEvent)
		{
		case IDC_ELBL_SPD_DROP_VAL_4:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.nDelay = nResult;				
			}
			break;
		case IDC_ELBL_SPD_DROP_VAL_5:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.nLoopCount = nResult;
			}
			break;
		case IDC_ELBL_SPD_DROP_VAL_6:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.nDropCount = nResult;
			}
			break;
		case IDC_ELBL_SPD_DROP_VAL_11:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.nSpecInCount = nResult;
			}
			break;
		case IDC_ELBL_SPD_DROP_VAL_13:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.nMeasureCycle = nResult;
			}
			break;
		default:
			break;
		}		
	}
	else
	{
		double dResult = atof(Dlg_TenKey.m_strNewData);

		switch(nIDEvent)
		{
		case IDC_ELBL_SPD_DROP_VAL_1:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dTargetWeight = dResult;				
			}
			break;
		case IDC_ELBL_SPD_DROP_VAL_2:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dTargetError = dResult;
			}
			break;
		case IDC_ELBL_SPD_DROP_VAL_3:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dGateMotorSpeed = dResult;
			}
			break;
		case IDC_ELBL_SPD_DROP_VAL_7:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dMaxCupWeight = dResult;
			}
			break;
		case IDC_ELBL_SPD_DROP_VAL_9:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dAccTime = dResult;
			}
			break;
		case IDC_ELBL_SPD_DROP_VAL_10:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dDecTime = dResult;
			}
			break;
		case IDC_ELBL_SPD_DROP_VAL_8:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dStartSpeed = dResult;
			}
			break;
		case IDC_ELBL_SPD_DROP_VAL_12:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dSubTargetWeight = dResult;
			}
			break;
		default:
			break;
		}
	}

	if(!pDoc->SaveRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_SPD_FILE))
	{
		AfxMessageBox(_T("Recipe SPD Save Error"));
		return;
	}

	//View Target Drop Display 갱신
	pView->Display_DropData(0, m_iHeadNo, g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[m_iHeadNo].DropCondition.dTargetWeight);

	UpdateDisplayData();	
}


void CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedPumpCondition()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
	CDlg_TenKey Dlg_TenKey;
	GetDlgItemText(nIDEvent, Dlg_TenKey.m_strOldData);

	if(Dlg_TenKey.DoModal() != IDOK) 
	{	return;		}

	if(Dlg_TenKey.m_strNewData == "")
	{	return;		}

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Save this Parameter ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
	{		return;		}
	//////////////////////////////////////////////////////////////////////////
	// -------------- Pump Condition --------------
	// 1: Suction 위치 - double(구(int))
	// 2: Drop 위치 - double(구(int))
	// 3: 조정 위치 - double
	// 4: 장착 위치 - double(구(int))
	// 5: Suction 속도 - double(구(int))
	// 6: Drop 속도 - double(구(int))
	// 7: Target Shot 시간 - double

	double dResult = atof(Dlg_TenKey.m_strNewData);

	switch(nIDEvent)
	{
	case IDC_ELBL_SPD_PUMP_VAL_1:
		{
			pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dSuctionPosition = dResult;
		}
		break;
	case IDC_ELBL_SPD_PUMP_VAL_2:
		{
			pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dDropBasePosition = dResult;
		}
		break;
	case IDC_ELBL_SPD_PUMP_VAL_3:
		{
			pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dAdjustPosition = dResult;
		}
		break;
	case IDC_ELBL_SPD_PUMP_VAL_4:
		{
			pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dAssemblePosition = dResult;
		}
		break;
	case IDC_ELBL_SPD_PUMP_VAL_5:
		{
			pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.dSuctionSpeed = dResult;
		}
		break;
	case IDC_ELBL_SPD_PUMP_VAL_6:
		{
			pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.dShotSpeed = dResult;
		}
		break;
	case IDC_ELBL_SPD_PUMP_VAL_7:
		{
			pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.dTargetShotTime = dResult;
		}
		break;
	default:
		break;
	}

	if(!pDoc->SaveRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_SPD_FILE))
	{
		AfxMessageBox(_T("Recipe SPD Save Error"));
		return;
	}

	UpdateDisplayData();

}

void CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedDummyDropCondition()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
	CDlg_TenKey Dlg_TenKey;
	GetDlgItemText(nIDEvent, Dlg_TenKey.m_strOldData);

	if(Dlg_TenKey.DoModal() != IDOK) 
	{	return;		}

	if(Dlg_TenKey.m_strNewData == "")
	{	return;		}

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Save this Parameter ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
	{		return;		}
	//////////////////////////////////////////////////////////////////////////
	// -------------- Dummy Condition --------------
	// 1: Dummy Drop 횟수 - int
	// 2: Dummy 반복 횟수 - int

	int nResult = atoi(Dlg_TenKey.m_strNewData);

	switch(nIDEvent)
	{
	case IDC_ELBL_SPD_DUMMY_VAL_1:
		{
			pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.nDummyCount = nResult;
		}
		break;
	case IDC_ELBL_SPD_DUMMY_VAL_2:
		{
			pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.nDummyLoop = nResult;
		}
		break;
	default:
		break;
	}

	if(!pDoc->SaveRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_SPD_FILE))
	{
		AfxMessageBox(_T("Recipe SPD Save Error"));
		return;
	}

	UpdateDisplayData();
}

void CDlg_HandlerHandlerSPDSettingParameter::CEBtnClickedBubbleRemovalCondition()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	UINT nIDEvent = GetFocus()->GetDlgCtrlID();
	CDlg_TenKey Dlg_TenKey;
	GetDlgItemText(nIDEvent, Dlg_TenKey.m_strOldData);

	if(Dlg_TenKey.DoModal() != IDOK) 
	{	return;		}

	if(Dlg_TenKey.m_strNewData == "")
	{	return;		}

	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Save this Parameter ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_OK != TRUE)
	{		return;		}
	//////////////////////////////////////////////////////////////////////////
	// -------------- Bubble Removal Condition --------------
	// 1: 기포제거 위치 - double
	// 2: 액정 공급 횟수 - int
	// 3: 기포 제거 횟수 - int

	//Int / Double 분류
	BOOL bDataIntType = FALSE;

	switch(nIDEvent)
	{
	case IDC_ELBL_SPD_BUBBLE_VAL_2:
	case IDC_ELBL_SPD_BUBBLE_VAL_3:
		{	bDataIntType = TRUE;	}
		break;
	default:
		{	bDataIntType = FALSE;	}
		break;
	}

	if(bDataIntType == TRUE)
	{
		int nResult = atoi(Dlg_TenKey.m_strNewData);

		switch(nIDEvent)
		{
		case IDC_ELBL_SPD_BUBBLE_VAL_2:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.nSupplyCount = nResult;
			}
			break;
		case IDC_ELBL_SPD_BUBBLE_VAL_3:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].InitCondition.nRemovalCount = nResult;
			}
			break;
		default:
			break;
		}
	}
	else
	{
		double dResult = atof(Dlg_TenKey.m_strNewData);

		switch(nIDEvent)
		{
		case IDC_ELBL_SPD_BUBBLE_VAL_1:
			{
				pDoc->m_TesterRecipe.SPD_Parameter[m_iHeadNo].SPD_P_Teach.dRemoveBubblePos = dResult;
			}
			break;
		default:
			break;
		}
	}

	if(!pDoc->SaveRecipeData(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName, RECIPE_SPD_FILE))
	{
		AfxMessageBox(_T("Recipe SPD Save Error"));
		return;
	}

	UpdateDisplayData();
}

void CDlg_HandlerHandlerSPDSettingParameter::CEbtnClickedClose()
{
	CDialog::OnOK();
}