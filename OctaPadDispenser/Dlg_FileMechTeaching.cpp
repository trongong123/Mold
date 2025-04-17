// Dlg_FileMechTeaching.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_FileMechTeaching.h"

#include "MainFrm.h"
#include "OctaPadDispenserView.h"

#include "OctaPadDispenserDoc.h"
#include "DefGlobal.h"

#include "Dlg_Auto_CountReset_Time.h"
#include "Dlg_TenKey.h"

//////////////////////////////////////////////////////////////////////////
// System Setting Menu
TCHAR * SystemSettingMenu[]		= {_T("SYSTEM SETTING")};
TCHAR * SystemSettingSubMenu[]	= {_T("Factory_Name")
									,_T("Log_File Remain Period")
									,_T("StopSwitchInputEnable")
									,_T("AutoRun_Alarm_Enable")
									,_T("UseOldPumpType")	};

TCHAR *TopMenu[]					= {_T("X AXIS"), _T("Y AXIS"), _T("Z AXIS"), _T("PROCESS TEACH") };

//////////////////////////////////////////////////////////////////////////
// X Axis Menu
TCHAR *XAxisMenu[]				= {_T("Head X")};
TCHAR *XAxisHeadAMenu[]			= {_T("Head X Teach")};
TCHAR *XAxisHeadAComMenu[]		= {_T("Head X Speed")};
TCHAR *XAxisHeadASubMenu[]		= {_T("Ready Pos")
									, _T("Laser Touch Pos")
									, _T("Laser Cal Pos")
									, _T("Nozzle Cal Pos")
									, _T("Nozzle Clean Pos")
									, _T("Nozzle Touch Pos")
									, _T("Nozzle Purge Pos")
									, _T("Nozzle Change Pos")
									, _T("Balance Measure Pos")
									, _T("Disp Pos Offset")};

//////////////////////////////////////////////////////////////////////////
// Y Axis Menu
TCHAR *YAxisMenu[]				= {_T("Head Y")};
TCHAR *YAxisHeadAMenu[]			= {_T("Head Y Teach")};
TCHAR *YAxisHeadAComMenu[]		= {_T("Head Y Speed")};
TCHAR *YAxisHeadASubMenu[]		= {_T("Ready Pos")
									, _T("Laser Touch Pos")
									, _T("Laser Cal Pos")
									, _T("Nozzle Cal Pos")
									, _T("Nozzle Clean Pos")
									, _T("Nozzle Touch Pos")
									, _T("Nozzle Purge Pos")
									, _T("Nozzle Change Pos")
									, _T("Balance Measure Pos")
									, _T("Disp Pos Offset")};


//////////////////////////////////////////////////////////////////////////
// Z Axis Menu
TCHAR *ZAxisMenu[]				= {_T("Head Z1"), _T("Head Z2"), _T("Head Z3"), _T("Head Z4")};
TCHAR *ZAxisHeadAMenu[]			= {_T("Head Z1 Teach")};
TCHAR *ZAxisHeadAComMenu[]		= {_T("Head Z1 Speed")};
TCHAR *ZAxisHeadASubMenu[]		= {_T("Disp Up Pos")
									, _T("Disp Down Pos")
									, _T("Laser Touch Zero Pos")
									, _T("Nozzle Clean Pos")
									, _T("Nozzle Touch Pos")
									, _T("Nozzle Purge Pos")
									, _T("Ready Pos")
									, _T("First Up Pos")
									, _T("Nozzle Change Pos")
									, _T("Balance Measure Pos")
									, _T("Calib Laser Z Offset")
									, _T("Nozzle Center First Pos")
									};

TCHAR *ZAxisHeadBMenu[]			= {_T("Head Z2 Teach")};
TCHAR *ZAxisHeadBComMenu[]		= {_T("Head Z2 Speed")};
TCHAR *ZAxisHeadBSubMenu[]		= {_T("Disp Up Pos")
									, _T("Disp Down Pos")
									, _T("Laser Touch Zero Pos")
									, _T("Nozzle Clean Pos")
									, _T("Nozzle Touch Pos")
									, _T("Nozzle Purge Pos")
									, _T("Ready Pos")
									, _T("First Up Pos")
									, _T("Nozzle Change Pos")
									, _T("Balance Measure Pos")
									, _T("Calib Laser Z Offset")
									, _T("Nozzle Center First Pos")
									};

TCHAR *ZAxisHeadCMenu[]			= {_T("Head Z3 Teach")};
TCHAR *ZAxisHeadCComMenu[]		= {_T("Head Z3 Speed")};
TCHAR *ZAxisHeadCSubMenu[]		= {_T("Disp Up Pos")
									, _T("Disp Down Pos")
									, _T("Laser Touch Zero Pos")
									, _T("Nozzle Clean Pos")
									, _T("Nozzle Touch Pos")
									, _T("Nozzle Purge Pos")
									, _T("Ready Pos")
									, _T("First Up Pos")
									, _T("Nozzle Change Pos")
									, _T("Balance Measure Pos")
									, _T("Calib Laser Z Offset")
									, _T("Nozzle Center First Pos")
									};


TCHAR *ZAxisHeadDMenu[]			= {_T("Head Z4 Teach")};
TCHAR *ZAxisHeadDComMenu[]		= {_T("Head Z4 Speed")};
TCHAR *ZAxisHeadDSubMenu[]		= {_T("Disp Up Pos")
									, _T("Disp Down Pos")
									, _T("Laser Touch Zero Pos")
									, _T("Nozzle Clean Pos")
									, _T("Nozzle Touch Pos")
									, _T("Nozzle Purge Pos")
									, _T("Ready Pos")
									, _T("First Up Pos")
									, _T("Nozzle Change Pos")
									, _T("Balance Measure Pos")
									, _T("Calib Laser Z Offset")
									, _T("Nozzle Center First Pos")
									};

//////////////////////////////////////////////////////////////////////////
// Process Menu
TCHAR *ProcessMenu[]			= {_T("Head Process")};
TCHAR *ProcessHeadASubMenu[]	= {_T("Laser Start Delay")
									, _T("Laser ResultMin")
									, _T("Laser ResultMax")
									, _T("Disp Down and Disp Enable")
									, _T("Disp Z Down End Delay")
									, _T("Disp End_Delay")
									, _T("Disp Z Up End Delay")
									, _T("Disp Exhaust Time")
									, _T("Disp SuckBack Time")
									, _T("Disp First Shot Wait Time")
									, _T("Disp First Shot Add Percent")
									, _T("Disp CDA Time Add Percent")
									, _T("Purge Time")
									, _T("Purge Sealant Amount")
									, _T("Nozzle Clean Interval")
									, _T("Nozzle Clean Stage Row")
									, _T("Nozzle Clean Stage Col")
									, _T("NZL Clean Stage Row Interval")
									, _T("NZL Clean Stage Col Interval")
									, _T("First_Z_Up_End_Delay")
									, _T("Sealant Input Amount")
									, _T("Sealant Warning Amount")
									, _T("Base Nozzle ZOffset")
									, _T("Laser Previous ResultMin")
									, _T("Laser Previous ResultMax")
									,_T("Auto_CountReset_Time_Hour")
									,_T("Auto_CountReset_Time_Minute")
									};

//////////////////////////////////////////////////////////////////////////

// CDlg_FileMechTeaching 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_FileMechTeaching, CDialog)

CDlg_FileMechTeaching::CDlg_FileMechTeaching(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_FileMechTeaching::IDD, pParent)
{
	m_bTeachChanged = FALSE;
	PrtSelItem = "";
	SelItem = "";
}

CDlg_FileMechTeaching::~CDlg_FileMechTeaching()
{

}

void CDlg_FileMechTeaching::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TREE_TEACH, m_ctrlTeachTree);
	DDX_Control(pDX, IDC_LIST_TEACH, m_ctrlListTeach);
}


BEGIN_MESSAGE_MAP(CDlg_FileMechTeaching, CDialog)
//	ON_BN_CLICKED(IDOK, &CDlg_FileMechTeaching::OnBnClickedOk)
	ON_NOTIFY(TVN_SELCHANGED, IDC_TREE_TEACH, &CDlg_FileMechTeaching::OnTvnSelchangedTreeTeach)
//	ON_BN_CLICKED(IDC_TEACH_SAVE2, &CDlg_FileMechTeaching::OnBnClickedTeachSave)
//	ON_BN_CLICKED(IDC_TEACH_LOAD, &CDlg_FileMechTeaching::OnBnClickedTeachLoad)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_TEACH, &CDlg_FileMechTeaching::OnNMDblclkListTeach)
//	ON_BN_CLICKED(IDCANCEL, &CDlg_FileMechTeaching::OnBnClickedCancel)
//    ON_BN_CLICKED(IDC_TEACH_POS_MOVE, &CDlg_FileMechTeaching::OnBnClickedTeachPosMove)
//	ON_BN_CLICKED(IDC_TEACH_CALIB_MOVE, &CDlg_FileMechTeaching::OnBnClickedTeachCalibMove)
END_MESSAGE_MAP()

BOOL CDlg_FileMechTeaching::PreTranslateMessage(MSG* pMsg)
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

BOOL CDlg_FileMechTeaching::OnInitDialog()
{
	CDialog::OnInitDialog();

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();


	CRect rectClient;
	if (pView != NULL)
	{	
		((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);
		SetWindowPos(NULL, rectClient.left+3, rectClient.top+50, 1018, 630, NULL);
	}

	m_Font.CreatePointFont(192, "Tahoma");
	m_Font2.CreatePointFont(150, "Tahoma");
	m_ctrlListTeach.SetFont(&m_Font);
	m_ctrlTeachTree.SetFont(&m_Font2);

	int i = 0, j = 0, k = 0;

	CBitmap bmp;

	if(IDB_MENU_TREE != NULL) 
	{
		bmp.LoadBitmap(IDB_MENU_TREE);
		m_ImageList.Create(16, 16, ILC_COLOR16, 0, 0);
		m_ImageList.Add(&bmp,RGB(0,0,0));
		m_ctrlTeachTree.SetImageList(&m_ImageList, TVSIL_NORMAL);
	}
	m_ctrlTeachTree.DeleteAllItems();

	/////////////////////////////////////////////////////////////////////////////////////////////////
	// System Setting Menu
	hSystemSetting_Lvl = m_ctrlTeachTree.InsertItem(SystemSettingMenu[0],0,0);

	for(i=0; i<sizeof(SystemSettingSubMenu)/sizeof(SystemSettingMenu[0]); i++)
	{
		m_ctrlTeachTree.InsertItem(SystemSettingSubMenu[i],4,7,hSystemSetting_Lvl);
	}

	/////////////////////////////////////////////////////////////////////////////////////////////////
	// X Axis Menu
	hX_Axis_Lvl_1 = m_ctrlTeachTree.InsertItem(TopMenu[0],0,0);

	for(i=0; i<sizeof(XAxisMenu)/sizeof(XAxisMenu[0]); i++)
	{
		hX_Axis_Lvl_2 = m_ctrlTeachTree.InsertItem(XAxisMenu[i],1,1,hX_Axis_Lvl_1);

		if(i==0)
		{
			for(j=0; j< sizeof(XAxisHeadAComMenu)/sizeof(XAxisHeadAComMenu[0]); j++)
			{
				m_ctrlTeachTree.InsertItem(XAxisHeadAComMenu[j],4,7,hX_Axis_Lvl_2);
			}

			for(j=0; j< sizeof(XAxisHeadAMenu)/sizeof(XAxisHeadAMenu[0]) ; j++) //32bit is sizeof(int)
			{
				hX_Axis_Lvl_3 = m_ctrlTeachTree.InsertItem(XAxisHeadAMenu[j],4,7,hX_Axis_Lvl_2);

				if(j==0)
				{
					for(k=0; k< sizeof(XAxisHeadASubMenu)/sizeof(XAxisHeadASubMenu[0]) ; k++) //32bit is sizeof(int)
					{
						m_ctrlTeachTree.InsertItem(XAxisHeadASubMenu[k],4,7,hX_Axis_Lvl_3);
					}
				}
			}
		}
	}

	////////////////////////////////////////////////////////////////////
	// Y Axis Menu
	hY_Axis_Lvl_1 = m_ctrlTeachTree.InsertItem(TopMenu[1],0,0);

	for(i=0; i<sizeof(YAxisMenu)/sizeof(YAxisMenu[0]); i++)
	{
		hY_Axis_Lvl_2 = m_ctrlTeachTree.InsertItem(YAxisMenu[i],1,1,hY_Axis_Lvl_1);

		if(i==0)
		{
			for(j=0; j< sizeof(YAxisHeadAComMenu)/sizeof(YAxisHeadAComMenu[0]); j++)
			{
				m_ctrlTeachTree.InsertItem(YAxisHeadAComMenu[j],4,7,hY_Axis_Lvl_2);
			}

			for(j=0; j< sizeof(YAxisHeadAMenu)/sizeof(YAxisHeadAMenu[0]) ; j++) //32bit is sizeof(int)
			{
				hY_Axis_Lvl_3 = m_ctrlTeachTree.InsertItem(YAxisHeadAMenu[j],4,7,hY_Axis_Lvl_2);

				if(j==0)
				{
					for(k=0; k< sizeof(YAxisHeadASubMenu)/sizeof(YAxisHeadASubMenu[0]) ; k++) //32bit is sizeof(int)
					{
						m_ctrlTeachTree.InsertItem(YAxisHeadASubMenu[k],4,7,hY_Axis_Lvl_3);
					}
				}
			}
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// Z Axis Menu
	hZ_Axis_Lvl_1 = m_ctrlTeachTree.InsertItem(TopMenu[2],0,0);

	for(i=0; i<sizeof(ZAxisMenu)/sizeof(ZAxisMenu[0]); i++)
	{
		hZ_Axis_Lvl_2 = m_ctrlTeachTree.InsertItem(ZAxisMenu[i],1,1,hZ_Axis_Lvl_1);

		if(i==0)
		{
			for(j=0; j< sizeof(ZAxisHeadAComMenu)/sizeof(ZAxisHeadAComMenu[0]); j++)
			{
				m_ctrlTeachTree.InsertItem(ZAxisHeadAComMenu[j],4,7,hZ_Axis_Lvl_2);
			}

			for(j=0; j< sizeof(ZAxisHeadAMenu)/sizeof(ZAxisHeadAMenu[0]) ; j++) //32bit is sizeof(int)
			{
				hZ_Axis_Lvl_3 = m_ctrlTeachTree.InsertItem(ZAxisHeadAMenu[j],4,7,hZ_Axis_Lvl_2);

				if(j==0)
				{
					for(k=0; k< sizeof(ZAxisHeadASubMenu)/sizeof(ZAxisHeadASubMenu[0]) ; k++) //32bit is sizeof(int)
					{
						m_ctrlTeachTree.InsertItem(ZAxisHeadASubMenu[k],4,7,hZ_Axis_Lvl_3);
					}
				}
			}
		}
		else if(i==1)
		{	
			for(j=0; j< sizeof(ZAxisHeadBComMenu)/sizeof(ZAxisHeadBComMenu[0]); j++)
			{
				m_ctrlTeachTree.InsertItem(ZAxisHeadBComMenu[j],4,7,hZ_Axis_Lvl_2);
			}

			for(j=0; j< sizeof(ZAxisHeadBMenu)/sizeof(ZAxisHeadBMenu[0]) ; j++) //32bit is sizeof(int)
			{	
				hZ_Axis_Lvl_3 = m_ctrlTeachTree.InsertItem(ZAxisHeadBMenu[j],4,7,hZ_Axis_Lvl_2);

				if(j==0)
				{
					for(k=0; k< sizeof(ZAxisHeadBSubMenu)/sizeof(ZAxisHeadBSubMenu[0]) ; k++) //32bit is sizeof(int)
					{	
						m_ctrlTeachTree.InsertItem(ZAxisHeadBSubMenu[k],4,7,hZ_Axis_Lvl_3);
					}
				}
			}
		}
		else if(i==2)
		{	
			for(j=0; j< sizeof(ZAxisHeadCComMenu)/sizeof(ZAxisHeadCComMenu[0]); j++)
			{
				m_ctrlTeachTree.InsertItem(ZAxisHeadCComMenu[j],4,7,hZ_Axis_Lvl_2);
			}

			for(j=0; j< sizeof(ZAxisHeadCMenu)/sizeof(ZAxisHeadCMenu[0]) ; j++) //32bit is sizeof(int)
			{	
				hZ_Axis_Lvl_3 = m_ctrlTeachTree.InsertItem(ZAxisHeadCMenu[j],4,7,hZ_Axis_Lvl_2);

				if(j==0)
				{
					for(k=0; k< sizeof(ZAxisHeadCSubMenu)/sizeof(ZAxisHeadCSubMenu[0]) ; k++) //32bit is sizeof(int)
					{	
						m_ctrlTeachTree.InsertItem(ZAxisHeadCSubMenu[k],4,7,hZ_Axis_Lvl_3);
					}
				}
			}
		}
		else if(i==3)
		{	
			for(j=0; j< sizeof(ZAxisHeadDComMenu)/sizeof(ZAxisHeadDComMenu[0]); j++)
			{
				m_ctrlTeachTree.InsertItem(ZAxisHeadDComMenu[j],4,7,hZ_Axis_Lvl_2);
			}

			for(j=0; j< sizeof(ZAxisHeadDMenu)/sizeof(ZAxisHeadDMenu[0]) ; j++) //32bit is sizeof(int)
			{	
				hZ_Axis_Lvl_3 = m_ctrlTeachTree.InsertItem(ZAxisHeadDMenu[j],4,7,hZ_Axis_Lvl_2);

				if(j==0)
				{
					for(k=0; k< sizeof(ZAxisHeadDSubMenu)/sizeof(ZAxisHeadDSubMenu[0]) ; k++) //32bit is sizeof(int)
					{	
						m_ctrlTeachTree.InsertItem(ZAxisHeadDSubMenu[k],4,7,hZ_Axis_Lvl_3);
					}
				}
			}
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// Process Menu
	hProcess_Lvl_l = m_ctrlTeachTree.InsertItem(TopMenu[3],0,0);

	for(i=0; i<sizeof(ProcessMenu)/sizeof(ProcessMenu[0]); i++)
	{
		hProcess_Lvl_2 = m_ctrlTeachTree.InsertItem(ProcessMenu[i],1,1,hProcess_Lvl_l);

		if(i==0)
		{
			for(j=0; j< sizeof(ProcessHeadASubMenu)/sizeof(ProcessHeadASubMenu[0]); j++)
			{
				m_ctrlTeachTree.InsertItem(ProcessHeadASubMenu[j],4,7,hProcess_Lvl_2);
			}
		}
	}

	DisplayList(NULL, 3, NULL, NULL, NULL, NULL, NULL);

	/////////////////////////////////////////////////////////////////////////////////////////////////
	//Teaching Value Init
	pDoc->m_TesterTeach.System_Setting	= g_pDevice_UserData->m_TesterTeach.System_Setting;
	for(int iHeadNo = 0 ; iHeadNo < HEAD_MAX ; iHeadNo++)
	{
		pDoc->m_TesterTeach.Head_X_Teach[iHeadNo]	= g_pDevice_UserData->m_TesterTeach.Head_X_Teach[iHeadNo];
		pDoc->m_TesterTeach.Head_Y_Teach[iHeadNo]	= g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[iHeadNo];
		pDoc->m_TesterTeach.Process_Teach[iHeadNo]	= g_pDevice_UserData->m_TesterTeach.Process_Teach[iHeadNo];
	}
	for(int INozzleNo = 0 ; INozzleNo < NOZZLE_MAX ; INozzleNo++)
	{
		pDoc->m_TesterTeach.Head_Z_Teach[INozzleNo]	= g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[INozzleNo];
	}

	return TRUE;  // return TRUE unless you set the focus to a control
}

BOOL CDlg_FileMechTeaching::DestroyWindow()
{
	return CDialog::DestroyWindow();
}

//void CDlg_FileMechTeaching::OnBnClickedOk()
//{
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, DLG_CLOSE,_T("IDD_MENU_TOOL_MECH_TEACHING"),_T(""));
//
//	if(m_bTeachChanged == TRUE)
//	{
//		if (AfxMessageBox(_T("데이타가 변경되었습니다.\n\n 변경내용을 저장 하시겠습니까?"), MB_YESNO|MB_ICONQUESTION, NULL) == IDYES)
//		{
//			m_bTeachChanged = FALSE;
//			OnBnClickedTeachSave();
//		}
//		else
//		{
//			m_bTeachChanged = FALSE;
//		}
//	}
//
//	OnOK();
//}

void CDlg_FileMechTeaching::OnTvnSelchangedTreeTeach(NMHDR *pNMHDR, LRESULT *pResult)
{
// 	m_nTeachInputDlgMode=0;

	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;

	HTREEITEM hItem = pNMTreeView->itemNew.hItem;

	SelItem = m_ctrlTeachTree.GetItemText(hItem);
	PrtSelItem = m_ctrlTeachTree.GetItemText(m_ctrlTeachTree.GetParentItem(hItem));

	CString str;
	str.Format(_T("<< %s %s >>\n\n Data was changed.\n\n Save changed data ?"),OldPrtSelItem,OldSelItem);

	if(m_bTeachChanged == TRUE)
	{
		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(str, TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_OK == TRUE)
		{
			m_bTeachChanged = FALSE;
			OnBnClickedTeachSave();
		}
		else
		{	m_bTeachChanged = FALSE;	}
	}

	DataUpdate_MechTeach_All();	

	OldSelItem = m_ctrlTeachTree.GetItemText(hItem);
	OldPrtSelItem = m_ctrlTeachTree.GetItemText(m_ctrlTeachTree.GetParentItem(hItem));

	*pResult = 0;
}


void CDlg_FileMechTeaching::DataUpdate_MechTeach_All()
{
	/////////////////////////////////////////////////////////////////////////////////////////////////
	if(SelItem == SystemSettingSubMenu[0] || SelItem == SystemSettingSubMenu[1] || SelItem == SystemSettingSubMenu[2] 
	|| SelItem == SystemSettingSubMenu[3] || SelItem == SystemSettingSubMenu[4] )
	{
		m_ctrlListTeach.DeleteAllColumns();

		DataUpdate_SystemSetting();
	}

	else if(PrtSelItem == XAxisMenu[0]
		 || SelItem == XAxisHeadAComMenu[0] || PrtSelItem == XAxisHeadAMenu[0] )
	{
		m_ctrlListTeach.DeleteAllColumns();

		DataUpdate_XAxis();
	}

	else if(PrtSelItem == YAxisMenu[0]
	 	 || SelItem == YAxisHeadAComMenu[0] || PrtSelItem == YAxisHeadAMenu[0] )
	{
		m_ctrlListTeach.DeleteAllColumns();

		DataUpdate_YAxis();
	}

	else if(PrtSelItem == ZAxisMenu[0] || PrtSelItem == ZAxisMenu[1]|| PrtSelItem == ZAxisMenu[2]|| PrtSelItem == ZAxisMenu[3]
	 	 || SelItem == ZAxisHeadAComMenu[0] || PrtSelItem == ZAxisHeadAMenu[0]
	 	 || SelItem == ZAxisHeadBComMenu[0] || PrtSelItem == ZAxisHeadBMenu[0] 
	 	 || SelItem == ZAxisHeadCComMenu[0] || PrtSelItem == ZAxisHeadCMenu[0] 
	 	 || SelItem == ZAxisHeadDComMenu[0] || PrtSelItem == ZAxisHeadDMenu[0] )
	{
		m_ctrlListTeach.DeleteAllColumns();

		DataUpdate_ZAxis();
	}

	else if(PrtSelItem == ProcessMenu[0] )
	{
		m_ctrlListTeach.DeleteAllColumns();

		DataUpdate_Process();
	}

	else
	{
		m_ctrlListTeach.DeleteAllColumns();

		CString strtemp;
		strtemp.Format(_T("%s"), SelItem);

		DisplayList(NULL, 3, NULL, NULL, NULL, NULL, NULL);
	}
}

void CDlg_FileMechTeaching::DisplayList(int nSelList, int nDataCount, CString *DataName, CString *Data, CString *Max, CString *Min, CString *Comment)
{

	// 리스트 스타일 설정
	m_ctrlListTeach.SetExtendedStyle(LVS_EX_DOUBLEBUFFER | LVS_EX_GRIDLINES);

	CRect rect;
	m_ctrlListTeach.GetWindowRect(rect);
	int iWidth = rect.Width();


// 	int i;
// 	CString strtemp;
// 	CString strFormat[6] = {_T("Data Name"), _T("Teach Param"), _T(""), _T("Min"), _T("Max"), _T("Comment")};
// 	int nWidth[6] = {130, 1400, 80, 1000, 1000, 8000} ;

	int RowMax = nDataCount+1;
	int ColMax = 6;

	m_ctrlListTeach.DeleteAllItems();
	m_ctrlListTeach.DeleteAllColumns();

	m_ctrlListTeach.InsertColumn(0, _T("Data Name"),	LVCFMT_CENTER, int(double(iWidth) * 0.2));
	m_ctrlListTeach.InsertColumn(1, _T("Teach Param"),	LVCFMT_CENTER, int(double(iWidth) * 0.2));
	m_ctrlListTeach.InsertColumn(2, _T("Min"),			LVCFMT_CENTER, int(double(iWidth) * 0.1));
	m_ctrlListTeach.InsertColumn(3, _T("Max"),			LVCFMT_CENTER, int(double(iWidth) * 0.1));
	m_ctrlListTeach.InsertColumn(4, _T("Comment"),		LVCFMT_CENTER, int(double(iWidth) * 0.4));

	for(int i = 0; i < ColMax; i++)
	{
		m_ctrlListTeach.SetItemBkColor(0, i, WHITEBLUE);
	}

	int nItem = 0;

	for(int i = 0; i < nDataCount; i++)
	{
		if(nSelList==1)
		{
			nItem = m_ctrlListTeach.InsertItem(i+1, _T(""));

			if(nItem >= 0)
			{
				// Data Name
				m_ctrlListTeach.SetItem(nItem, 0, LVIF_TEXT, DataName[i], 0,0,0,0);
				//Teach Param
				m_ctrlListTeach.SetItem(nItem, 1, LVIF_TEXT, Data[i], 0,0,0,0);

				//Max, Min
				m_ctrlListTeach.SetItem(nItem, 2, LVIF_TEXT, Min[i], 0,0,0,0);
				m_ctrlListTeach.SetItem(nItem, 3, LVIF_TEXT, Max[i], 0,0,0,0);
				m_ctrlListTeach.SetItem(nItem, 4, LVIF_TEXT, Comment[i], 0,0,0,0);
			}
		}
	}
}

void CDlg_FileMechTeaching::DataUpdate_SystemSetting()
{
	CString strtemp;

	int SelGrid, DataCount;
	CString DataName[10],Data[10],Max[10],Min[10],Comment[10];

// 	m_nTeachInputDlgMode=5;

	if(SelItem == SystemSettingSubMenu[0]) 
	{
		//Teach Param
		Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.System_Setting.FactoryName);
		//Max,Min
		Min[0].Format(_T("%d"), int(1));
		Max[0].Format(_T("%d"), int(3));

		//Comment
		Comment[0].Format(_T("Factory Name  ex(SEVT = 1, CHINA = 2, INDIA = 3)"), PrtSelItem);

		SelGrid = 1;
	}
	else if(SelItem == SystemSettingSubMenu[1])
	{
		//Teach Param
		Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.System_Setting.LogFile_Remain_Period);
		//Max,Min
		Min[0].Format(_T("%d"), int(1));
		Max[0].Format(_T("%d"), int(60));

		//Comment
		Comment[0].Format(_T("Log File Remain Period [Day]"), PrtSelItem);

		SelGrid = 1;
	}
	else if(SelItem == SystemSettingSubMenu[2])
	{
		//Teach Param
		Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.System_Setting.StopSwitchInputEnable);
		//Max,Min
		Min[0].Format(_T("%d"), int(0));
		Max[0].Format(_T("%d"), int(1));

		//Comment
		Comment[0].Format(_T("StopSwitchInputEnable"), PrtSelItem);

		SelGrid = 1;
	}
	else if(SelItem == SystemSettingSubMenu[3])
	{
		//Teach Param
		Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.System_Setting.AutoRun_Alarm_Enable);
		//Max,Min
		Min[0].Format(_T("%d"), int(0));
		Max[0].Format(_T("%d"), int(1));

		//Comment
		Comment[0].Format(_T(" AutoRun_Alarm_Enable : (Enable : 1, Skp : 0) "), PrtSelItem);

		SelGrid = 1;
	}
	else if(SelItem == SystemSettingSubMenu[4])
	{
		//Teach Param
		Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.System_Setting.bUseOldPumpType);
		//Max,Min
		Min[0].Format(_T("%d"), int(0));
		Max[0].Format(_T("%d"), int(1));

		//Comment
		Comment[0].Format(_T("Old Pump Type : (Old Pump: 1, New Pumpl: 0)"), PrtSelItem);

		SelGrid = 1;
	}
// 	else if(SelItem == SystemSettingSubMenu[4])
// 	{
// 		//Teach Param
// 		Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_Transfer_Mode);
// 		//Max,Min
// 		Min[0].Format(_T("%d"), int(0));
// 		Max[0].Format(_T("%d"), int(1));
// 
// 		//Comment
// 		Comment[0].Format(_T("Auto_Transfer_Mode : (Auto Transfer : 1, Manual : 0)"), PrtSelItem);
// 
// 		SelGrid = 1;
// 	}
// 	else if(SelItem == SystemSettingSubMenu[5])
// 	{
// 		//Teach Param
// 		Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_Start_Mode);
// 		//Max,Min
// 		Min[0].Format(_T("%d"), int(0));
// 		Max[0].Format(_T("%d"), int(1));
// 
// 		//Comment
// 		Comment[0].Format(_T("Auto_Start_Mode : (Auto Start : 1, Manual : 0)"), PrtSelItem);
// 
// 		SelGrid = 1;
// 	}

	DataCount = 1;
	DataName[0] = SelItem;

	DisplayList(static_cast<WORD>(SelGrid), static_cast<WORD>(DataCount), &(DataName[0]), &(Data[0]), &(Max[0]), &(Min[0]), &(Comment[0]));
}

void CDlg_FileMechTeaching::DataUpdate_XAxis()
{
	CString strtemp;

	int SelGrid, DataCount;
	CString DataName[10],Data[10],Max[10],Min[10],Comment[10];

	// 	m_nTeachInputDlgMode=5;

	//////////////////////////////////////////////////////////////////////////
	// Head A
	if(SelItem == XAxisHeadAComMenu[0])  
	{
		//Teach Param
		Data[0].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_START);
		Data[1].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_ACCEL);
		Data[2].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_DECEL);
		Data[3].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_MAX);

		Data[4].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_START);
		Data[5].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_ACCEL);
		Data[6].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_DECEL);
		Data[7].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_MAX);

		//Max,Min
		Min[0].Format(_T("%d"), int(1));
		Max[0].Format(_T("%d"), int(1000));
		Min[1].Format(_T("%d"), int(1));
		Max[1].Format(_T("%d"), int(5000));
		Min[2].Format(_T("%d"), int(1));
		Max[2].Format(_T("%d"), int(5000));
		Min[3].Format(_T("%d"), int(1));
		Max[3].Format(_T("%d"), int(1000));

		Min[4].Format(_T("%d"), int(1));
		Max[4].Format(_T("%d"), int(500));
		Min[5].Format(_T("%d"), int(1));
		Max[5].Format(_T("%d"), int(1000));
		Min[6].Format(_T("%d"), int(1));
		Max[6].Format(_T("%d"), int(1000));
		Min[7].Format(_T("%d"), int(1));
		Max[7].Format(_T("%d"), int(500));

		//Comment
		Comment[0]= " X Speed";
		Comment[1]= " X Accel";
		Comment[2]= " X Decel";
		Comment[3]= " X Max Speed";
		Comment[4]= " X JOG Speed";
		Comment[5]= " X JOG Accel";
		Comment[6]= " X JOG Decel";
		Comment[7]= " X JOG Max Speed";

		SelGrid = 1;
		DataCount = 8;

		DataName[0] = "X Speed";
		DataName[1] = "X Accel";
		DataName[2] = "X Decel";
		DataName[3] = "X Max Speed";
		DataName[4] = "X JOG Speed";
		DataName[5] = "X JOG Accel";
		DataName[6] = "X JOG Decel";
		DataName[7] = "X JOG Max Speed";
	}

	else if(PrtSelItem == XAxisHeadAMenu[0])
	{
		if (SelItem == XAxisHeadASubMenu[0])
		{
			DataName[0].Format(_T("Head A X Ready Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].READY_POS);
			Min[0].Format(_T("%d"), int(0));
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Ready Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == XAxisHeadASubMenu[1]) 
		{
			DataName[0].Format(_T("1"));
			Data[0].Format(_T("%.3f"), 1.0);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Laser Touch Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}	
		else if(SelItem == XAxisHeadASubMenu[2]) 
		{
			DataName[0].Format(_T("Laser Cal Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].LASER_CAL_XY_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Laser Cal Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == XAxisHeadASubMenu[3]) 
		{
			DataName[0].Format(_T("Nozzle Cal Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].NZL_CAL_XY_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Cal Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == XAxisHeadASubMenu[4]) 
		{
			DataName[0].Format(_T("Nozzle Clean Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].NZL_CLEAN_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Clean Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == XAxisHeadASubMenu[5]) 
		{
			DataName[0].Format(_T("Nozzle Touch Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].NZL_TOUCH_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Touch Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == XAxisHeadASubMenu[6]) 
		{
			DataName[0].Format(_T("Nozzle Purge Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].NZL_PURGE_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Purge Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == XAxisHeadASubMenu[7]) 
		{
			DataName[0].Format(_T("1"));
			Data[0].Format(_T("%.3f"), 1.0);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Change Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == XAxisHeadASubMenu[8]) 
		{
			DataName[0].Format(_T("Balance Measure Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].BAL_MEASURE_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Balance Measure Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == XAxisHeadASubMenu[9]) 
		{
			DataName[0].Format(_T("Disp Pos Offset"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].Disp_Pos_Offset);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Disp Position Offset [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		DataCount = 1;
	}

	//////////////////////////////////////////////////////////////////////////

	DisplayList(static_cast<WORD>(SelGrid), static_cast<WORD>(DataCount), &(DataName[0]), &(Data[0]), &(Max[0]), &(Min[0]), &(Comment[0]));
}
void CDlg_FileMechTeaching::DataUpdate_YAxis()
{
	CString strtemp;

	int SelGrid, DataCount;
	CString DataName[10],Data[10],Max[10],Min[10],Comment[10];

	// 	m_nTeachInputDlgMode=5;

	//////////////////////////////////////////////////////////////////////////
	// Head A
	if(SelItem == YAxisHeadAComMenu[0])  
	{
		//Teach Param
		Data[0].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_START);
		Data[1].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_ACCEL);
		Data[2].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_DECEL);
		Data[3].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_MAX);

		Data[4].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_START);
		Data[5].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_ACCEL);
		Data[6].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_DECEL);
		Data[7].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_MAX);

		//Max,Min
		Min[0].Format(_T("%d"), int(1));
		Max[0].Format(_T("%d"), int(1000));
		Min[1].Format(_T("%d"), int(1));
		Max[1].Format(_T("%d"), int(5000));
		Min[2].Format(_T("%d"), int(1));
		Max[2].Format(_T("%d"), int(5000));
		Min[3].Format(_T("%d"), int(1));
		Max[3].Format(_T("%d"), int(1000));

		Min[4].Format(_T("%d"), int(1));
		Max[4].Format(_T("%d"), int(500));
		Min[5].Format(_T("%d"), int(1));
		Max[5].Format(_T("%d"), int(1000));
		Min[6].Format(_T("%d"), int(1));
		Max[6].Format(_T("%d"), int(1000));
		Min[7].Format(_T("%d"), int(1));
		Max[7].Format(_T("%d"), int(500));

		//Comment
		Comment[0]= " Y Speed";
		Comment[1]= " Y Accel";
		Comment[2]= " Y Decel";
		Comment[3]= " Y Max Speed";
		Comment[4]= " Y JOG Speed";
		Comment[5]= " Y JOG Accel";
		Comment[6]= " Y JOG Decel";
		Comment[7]= " Y JOG Max Speed";

		SelGrid = 1;
		DataCount = 8;

		DataName[0] = "Y Speed";
		DataName[1] = "Y Accel";
		DataName[2] = "Y Decel";
		DataName[3] = "Y Max Speed";
		DataName[4] = "Y JOG Speed";
		DataName[5] = "Y JOG Accel";
		DataName[6] = "Y JOG Decel";
		DataName[7] = "Y JOG Max Speed";
	}

	else if(PrtSelItem == YAxisHeadAMenu[0])
	{
		if (SelItem == YAxisHeadASubMenu[0])
		{
			DataName[0].Format(_T("Head A Y Ready Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].READY_POS);
			Min[0].Format(_T("%d"), int(0));
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Ready Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == YAxisHeadASubMenu[1]) 
		{
			DataName[0].Format(_T("1"));
			Data[0].Format(_T("%.3f"), 1.0);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Laser Touch Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}	
		else if(SelItem == YAxisHeadASubMenu[2]) 
		{
			DataName[0].Format(_T("Laser Cal Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].LASER_CAL_XY_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Laser Cal Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == YAxisHeadASubMenu[3]) 
		{
			DataName[0].Format(_T("Nozzle Cal Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].NZL_CAL_XY_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Cal Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == YAxisHeadASubMenu[4]) 
		{
			DataName[0].Format(_T("Nozzle Clean Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].NZL_CLEAN_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Clean Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == YAxisHeadASubMenu[5]) 
		{
			DataName[0].Format(_T("Nozzle Touch Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].NZL_TOUCH_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Touch Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == YAxisHeadASubMenu[6]) 
		{
			DataName[0].Format(_T("Nozzle Purge Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].NZL_PURGE_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Purge Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == YAxisHeadASubMenu[7]) 
		{
			DataName[0].Format(_T("Nozzle Change Pos"));
// 			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].NZL_CHANGE_POS);
// 			Min[0].Format(_T("%d"), int(0));											    
// 			Max[0].Format(_T("%d"), int(100));
// 			Comment[0].Format(_T("Nozzle Change Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == YAxisHeadASubMenu[8]) 
		{
			DataName[0].Format(_T("Balance Measure Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].BAL_MEASURE_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Balance Measure Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == YAxisHeadASubMenu[9]) 
		{
			DataName[0].Format(_T("Disp Pos Offset"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].Disp_Pos_Offset);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Disp Position Offset [mm]"), PrtSelItem);
			SelGrid = 1;
		}

		DataCount = 1;
	}

	//////////////////////////////////////////////////////////////////////////

	DisplayList(static_cast<WORD>(SelGrid), static_cast<WORD>(DataCount), &(DataName[0]), &(Data[0]), &(Max[0]), &(Min[0]), &(Comment[0]));
}
void CDlg_FileMechTeaching::DataUpdate_ZAxis()
{
	CString strtemp;

	int SelGrid, DataCount;
	CString DataName[10],Data[10],Max[10],Min[10],Comment[10];

	// 	m_nTeachInputDlgMode=5;

	//////////////////////////////////////////////////////////////////////////
	// Head A
	if(SelItem == ZAxisHeadAComMenu[0])  
	{
		//Teach Param
		Data[0].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_START);
		Data[1].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_ACCEL);
		Data[2].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_DECEL);
		Data[3].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_MAX);

		Data[4].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_START);
		Data[5].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_ACCEL);
		Data[6].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_DECEL);
		Data[7].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_MAX);

		//Max,Min
		Min[0].Format(_T("%d"), int(1));
		Max[0].Format(_T("%d"), int(1000));
		Min[1].Format(_T("%d"), int(1));
		Max[1].Format(_T("%d"), int(5000));
		Min[2].Format(_T("%d"), int(1));
		Max[2].Format(_T("%d"), int(5000));
		Min[3].Format(_T("%d"), int(1));
		Max[3].Format(_T("%d"), int(1000));

		Min[4].Format(_T("%d"), int(1));
		Max[4].Format(_T("%d"), int(500));
		Min[5].Format(_T("%d"), int(1));
		Max[5].Format(_T("%d"), int(1000));
		Min[6].Format(_T("%d"), int(1));
		Max[6].Format(_T("%d"), int(1000));
		Min[7].Format(_T("%d"), int(1));
		Max[7].Format(_T("%d"), int(500));

		//Comment
		Comment[0]= " Z Speed";
		Comment[1]= " Z Accel";
		Comment[2]= " Z Decel";
		Comment[3]= " Z Max Speed";

		Comment[4]= " Z JOG Speed";
		Comment[5]= " Z JOG Accel";
		Comment[6]= " Z JOG Decel";
		Comment[7]= " Z JOG Max Speed";

		SelGrid = 1;
		DataCount = 8;

		DataName[0] = "Z Speed";
		DataName[1] = "Z Accel";
		DataName[2] = "Z Decel";
		DataName[3] = "Z Max Speed";
		DataName[4] = "Z JOG Speed";
		DataName[5] = "Z JOG Accel";
		DataName[6] = "Z JOG Decel";
		DataName[7] = "Z JOG Max Speed";
	}

	else if(PrtSelItem == ZAxisHeadAMenu[0])
	{
		if (SelItem == ZAxisHeadASubMenu[0])
		{
			DataName[0].Format(_T("Disp Up Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].DISP_UP_POS);
			Min[0].Format(_T("%d"), int(0));
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Disp Up Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if (SelItem == ZAxisHeadASubMenu[1])
		{
			DataName[0].Format(_T("Disp Down Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].DISP_DOWN_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));											    
			Comment[0].Format(_T("Disp Down Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadASubMenu[2]) 
		{
			DataName[0].Format(_T("1"));
			Data[0].Format(_T("%.3f"), 1.0);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Laser Touch Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}	
		else if(SelItem == ZAxisHeadASubMenu[3]) 
		{
			DataName[0].Format(_T("Nozzle Clean Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_CLEAN);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Clean Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadASubMenu[4]) 
		{
			DataName[0].Format(_T("Nozzle Touch Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_TOUCH_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Touch Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadASubMenu[5]) 
		{
			DataName[0].Format(_T("Nozzle Purge Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_PURGE_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Purge Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadASubMenu[6]) 
		{
			DataName[0].Format(_T("Z Ready Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].READY_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Z Ready Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadASubMenu[7]) 
		{
			DataName[0].Format(_T("Z First Up Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].FIRST_UP_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Z First Up Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadASubMenu[8]) 
		{
			DataName[0].Format(_T("1"));
			Data[0].Format(_T("%.3f"), 1.0);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Change Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadASubMenu[9]) 
		{
			DataName[0].Format(_T("Balance Measure Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].BAL_MEASURE_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Balance Measure Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadASubMenu[10]) 
		{
			DataName[0].Format(_T("Calb Laser Z Offset"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].CALIB_LASER_Z_OFFSET);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Calibration Laser Z Offset [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadASubMenu[11]) 
		{
			DataName[0].Format(_T("Nozzle Center First Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NOZZLE_CENTER_FIRST_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Calibration Laser Z Offset [mm]"), PrtSelItem);
			SelGrid = 1;
		}

		DataCount = 1;
	}

	//////////////////////////////////////////////////////////////////////////
	// Head B
	else if(SelItem == ZAxisHeadBComMenu[0])
	{
		//Teach Param
		Data[0].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_START);
		Data[1].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_ACCEL);
		Data[2].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_DECEL);
		Data[3].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_MAX);

		Data[4].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_START);
		Data[5].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_ACCEL);
		Data[6].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_DECEL);
		Data[7].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_MAX);

		//Max,Min
		Min[0].Format(_T("%d"), int(1));
		Max[0].Format(_T("%d"), int(1000));
		Min[1].Format(_T("%d"), int(1));
		Max[1].Format(_T("%d"), int(5000));
		Min[2].Format(_T("%d"), int(1));
		Max[2].Format(_T("%d"), int(5000));
		Min[3].Format(_T("%d"), int(1));
		Max[3].Format(_T("%d"), int(1000));

		Min[4].Format(_T("%d"), int(1));
		Max[4].Format(_T("%d"), int(500));
		Min[5].Format(_T("%d"), int(1));
		Max[5].Format(_T("%d"), int(1000));
		Min[6].Format(_T("%d"), int(1));
		Max[6].Format(_T("%d"), int(1000));
		Min[7].Format(_T("%d"), int(1));
		Max[7].Format(_T("%d"), int(500));

		//Comment
		Comment[0]= " Z 축 속도";
		Comment[1]= " Z 축 가속";
		Comment[2]= " Z 축 감속";
		Comment[3]= " Z 축 Max";

		Comment[4]= " Z 축 JOG 속도";
		Comment[5]= " Z 축 JOG 가속";
		Comment[6]= " Z 축 JOG 감속";
		Comment[7]= " Z 축 JOG Max";

		SelGrid = 1;
		DataCount = 8;

		DataName[0] = "Z Speed";
		DataName[1] = "Z Accel";
		DataName[2] = "Z Decel";
		DataName[3] = "Z Max Speed";
		DataName[4] = "Z JOG Speed";
		DataName[5] = "Z JOG Accel";
		DataName[6] = "Z JOG Decel";
		DataName[7] = "Z JOG Max Speed";
	}

	else if(PrtSelItem == ZAxisHeadBMenu[0])
	{
		if (SelItem == ZAxisHeadBSubMenu[0])
		{
			DataName[0].Format(_T("Disp Up Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].DISP_UP_POS);
			Min[0].Format(_T("%d"), int(0));
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Disp Up Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if (SelItem == ZAxisHeadBSubMenu[1])
		{
			DataName[0].Format(_T("Disp Down Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].DISP_DOWN_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));											    
			Comment[0].Format(_T("Disp Down Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadBSubMenu[2]) 
		{
			DataName[0].Format(_T("1"));
			Data[0].Format(_T("%.3f"), 1.0);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Laser Touch Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}	
		else if(SelItem == ZAxisHeadBSubMenu[3]) 
		{
			DataName[0].Format(_T("Nozzle Clean"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_CLEAN);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Clean Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadBSubMenu[4]) 
		{
			DataName[0].Format(_T("Nozzle Touch Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_TOUCH_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Touch Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadBSubMenu[5]) 
		{
			DataName[0].Format(_T("Nozzle Purge Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_PURGE_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Purge Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadASubMenu[6]) //  [8/29/2016 Administrator]
		{
			DataName[0].Format(_T("Z Ready Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].READY_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Z Ready Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadASubMenu[7]) //  [8/29/2016 Administrator]
		{
			DataName[0].Format(_T("Z First Up Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].FIRST_UP_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Z First Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadBSubMenu[8]) 
		{
			DataName[0].Format(_T("1"));
			Data[0].Format(_T("%.3f"), 1.0);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Change Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadBSubMenu[9]) 
		{
			DataName[0].Format(_T("Balance Measure Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].BAL_MEASURE_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Balance Measure Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadBSubMenu[10]) 
		{
			DataName[0].Format(_T("Calb Laser Z Offset"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].CALIB_LASER_Z_OFFSET);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Calibration Laser Z Offset [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadBSubMenu[11]) 
		{
			DataName[0].Format(_T("Nozzle Center First Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NOZZLE_CENTER_FIRST_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Calibration Laser Z Offset [mm]"), PrtSelItem);
			SelGrid = 1;
		}

		DataCount = 1;
	}
	// Head C
	else if(SelItem == ZAxisHeadCComMenu[0])
	{
		//Teach Param
		Data[0].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_START);
		Data[1].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_ACCEL);
		Data[2].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_DECEL);
		Data[3].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_MAX);

		Data[4].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_START);
		Data[5].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_ACCEL);
		Data[6].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_DECEL);
		Data[7].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_MAX);

		//Max,Min
		Min[0].Format(_T("%d"), int(1));
		Max[0].Format(_T("%d"), int(1000));
		Min[1].Format(_T("%d"), int(1));
		Max[1].Format(_T("%d"), int(5000));
		Min[2].Format(_T("%d"), int(1));
		Max[2].Format(_T("%d"), int(5000));
		Min[3].Format(_T("%d"), int(1));
		Max[3].Format(_T("%d"), int(1000));

		Min[4].Format(_T("%d"), int(1));
		Max[4].Format(_T("%d"), int(500));
		Min[5].Format(_T("%d"), int(1));
		Max[5].Format(_T("%d"), int(1000));
		Min[6].Format(_T("%d"), int(1));
		Max[6].Format(_T("%d"), int(1000));
		Min[7].Format(_T("%d"), int(1));
		Max[7].Format(_T("%d"), int(500));

		//Comment
		Comment[0]= " Z 축 속도";
		Comment[1]= " Z 축 가속";
		Comment[2]= " Z 축 감속";
		Comment[3]= " Z 축 Max";

		Comment[4]= " Z 축 JOG 속도";
		Comment[5]= " Z 축 JOG 가속";
		Comment[6]= " Z 축 JOG 감속";
		Comment[7]= " Z 축 JOG Max";

		SelGrid = 1;
		DataCount = 8;

		DataName[0] = "Z Speed";
		DataName[1] = "Z Accel";
		DataName[2] = "Z Decel";
		DataName[3] = "Z Max Speed";
		DataName[4] = "Z JOG Speed";
		DataName[5] = "Z JOG Accel";
		DataName[6] = "Z JOG Decel";
		DataName[7] = "Z JOG Max Speed";
	}

	else if(PrtSelItem == ZAxisHeadCMenu[0])
	{
		if (SelItem == ZAxisHeadCSubMenu[0])
		{
			DataName[0].Format(_T("Disp Up Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].DISP_UP_POS);
			Min[0].Format(_T("%d"), int(0));
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Disp Up Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if (SelItem == ZAxisHeadCSubMenu[1])
		{
			DataName[0].Format(_T("Disp Down Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].DISP_DOWN_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));											    
			Comment[0].Format(_T("Disp Down Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadCSubMenu[2]) 
		{
			DataName[0].Format(_T("1"));
			Data[0].Format(_T("%.3f"), 1.0);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Laser Touch Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}	
		else if(SelItem == ZAxisHeadCSubMenu[3]) 
		{
			DataName[0].Format(_T("Nozzle Clean"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_CLEAN);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Clean Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadCSubMenu[4]) 
		{
			DataName[0].Format(_T("Nozzle Touch Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_TOUCH_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Touch Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadCSubMenu[5]) 
		{
			DataName[0].Format(_T("Nozzle Purge Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_PURGE_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Purge Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadCSubMenu[6]) //  [8/29/2016 Administrator]
		{
			DataName[0].Format(_T("Z Ready Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].READY_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Z Ready Position [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadCSubMenu[7]) //  [8/29/2016 Administrator]
		{
			DataName[0].Format(_T("Z First Up Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].FIRST_UP_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Z First Position  [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadCSubMenu[8]) 
		{
			DataName[0].Format(_T("1"));
			Data[0].Format(_T("%.3f"), 1.0);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Change Position  [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadCSubMenu[9]) 
		{
			DataName[0].Format(_T("Balance Measure Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].BAL_MEASURE_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Balance Measure Position  [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadCSubMenu[10]) 
		{
			DataName[0].Format(_T("Calb Laser Z Offset"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].CALIB_LASER_Z_OFFSET);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Calibration Laser Z Offset  [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadCSubMenu[11]) 
		{
			DataName[0].Format(_T("Nozzle Center First Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NOZZLE_CENTER_FIRST_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Calibration Laser Z Offset  [mm]"), PrtSelItem);
			SelGrid = 1;
		}

		DataCount = 1;
	}

	// Head D
	else if(SelItem == ZAxisHeadDComMenu[0])
	{
		//Teach Param
		Data[0].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_START);
		Data[1].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_ACCEL);
		Data[2].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_DECEL);
		Data[3].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_MAX);

		Data[4].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_START);
		Data[5].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_ACCEL);
		Data[6].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_DECEL);
		Data[7].Format(_T("%.3f (mm/s)"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_MAX);

		//Max,Min
		Min[0].Format(_T("%d"), int(1));
		Max[0].Format(_T("%d"), int(1000));
		Min[1].Format(_T("%d"), int(1));
		Max[1].Format(_T("%d"), int(5000));
		Min[2].Format(_T("%d"), int(1));
		Max[2].Format(_T("%d"), int(5000));
		Min[3].Format(_T("%d"), int(1));
		Max[3].Format(_T("%d"), int(1000));

		Min[4].Format(_T("%d"), int(1));
		Max[4].Format(_T("%d"), int(500));
		Min[5].Format(_T("%d"), int(1));
		Max[5].Format(_T("%d"), int(1000));
		Min[6].Format(_T("%d"), int(1));
		Max[6].Format(_T("%d"), int(1000));
		Min[7].Format(_T("%d"), int(1));
		Max[7].Format(_T("%d"), int(500));

		//Comment
		Comment[0]= " Z 축 속도";
		Comment[1]= " Z 축 가속";
		Comment[2]= " Z 축 감속";
		Comment[3]= " Z 축 Max";

		Comment[4]= " Z 축 JOG 속도";
		Comment[5]= " Z 축 JOG 가속";
		Comment[6]= " Z 축 JOG 감속";
		Comment[7]= " Z 축 JOG Max";

		SelGrid = 1;
		DataCount = 8;

		DataName[0] = "Z Speed";
		DataName[1] = "Z Accel";
		DataName[2] = "Z Decel";
		DataName[3] = "Z Max Speed";
		DataName[4] = "Z JOG Speed";
		DataName[5] = "Z JOG Accel";
		DataName[6] = "Z JOG Decel";
		DataName[7] = "Z JOG Max Speed";
	}

	else if(PrtSelItem == ZAxisHeadDMenu[0])
	{
		if (SelItem == ZAxisHeadDSubMenu[0])
		{
			DataName[0].Format(_T("Disp Up Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].DISP_UP_POS);
			Min[0].Format(_T("%d"), int(0));
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Disp Up Position  [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if (SelItem == ZAxisHeadDSubMenu[1])
		{
			DataName[0].Format(_T("Disp Down Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].DISP_DOWN_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));											    
			Comment[0].Format(_T("Disp Down Position  [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadDSubMenu[2]) 
		{
			DataName[0].Format(_T("1"));
			Data[0].Format(_T("%.3f"), 1.0);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Laser Touch Position  [mm]"), PrtSelItem);
			SelGrid = 1;
		}	
		else if(SelItem == ZAxisHeadDSubMenu[3]) 
		{
			DataName[0].Format(_T("Nozzle Clean"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_CLEAN);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Clean Position  [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadDSubMenu[4]) 
		{
			DataName[0].Format(_T("Nozzle Touch Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_TOUCH_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Touch Position  [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadDSubMenu[5]) 
		{
			DataName[0].Format(_T("Nozzle Purge Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_PURGE_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Purge Position  [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadDSubMenu[6]) //  [8/29/2016 Administrator]
		{
			DataName[0].Format(_T("Z Ready Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].READY_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Z Ready Position  [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadDSubMenu[7]) //  [8/29/2016 Administrator]
		{
			DataName[0].Format(_T("Z First Up Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].FIRST_UP_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Nozzle Z First Position  [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadDSubMenu[8]) 
		{
			DataName[0].Format(_T("1"));
			Data[0].Format(_T("%.3f"), 1.0);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadDSubMenu[9]) 
		{
			DataName[0].Format(_T("Balance Measure Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].BAL_MEASURE_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadDSubMenu[10]) 
		{
			DataName[0].Format(_T("Calb Laser Z Offset"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].CALIB_LASER_Z_OFFSET);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Calibration Laser Z Offset  [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ZAxisHeadDSubMenu[11]) 
		{
			DataName[0].Format(_T("Nozzle Center First Pos"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NOZZLE_CENTER_FIRST_POS);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Calibration Laser Z Offset  [mm]"), PrtSelItem);
			SelGrid = 1;
		}

		DataCount = 1;
	}

	DisplayList(static_cast<WORD>(SelGrid), static_cast<WORD>(DataCount), &(DataName[0]), &(Data[0]), &(Max[0]), &(Min[0]), &(Comment[0]));
}

void CDlg_FileMechTeaching::DataUpdate_Process()
{
	CString strtemp;

	int SelGrid, DataCount;
	CString DataName[10],Data[10],Max[10],Min[10],Comment[10];

	// 	m_nTeachInputDlgMode=5;

	//////////////////////////////////////////////////////////////////////////
	// Head A
	if(PrtSelItem == ProcessMenu[0])
	{
		if(SelItem == ProcessHeadASubMenu[0]) 
		{
			DataName[0].Format(_T("Laser Start Delay"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [sec]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[1]) 
		{
			DataName[0].Format(_T("Laser Result Min"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[2]) 
		{
			DataName[0].Format(_T("Laser Result Max"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[3]) 
		{
			DataName[0].Format(_T("Disp Down and Disp Enable"));
			Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Disp_Down_and_Disp_Enable);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(1));
			Comment[0].Format(_T("  1:Enable, 0:Disable"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[4]) 
		{
			DataName[0].Format(_T("Disp Z Down End Delay"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Disp_Z_Down_End_Delay);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [Sec]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[5]) 
		{
			DataName[0].Format(_T("Disp End Delay"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Disp_End_Delay);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [Sec]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[6]) 
		{
			DataName[0].Format(_T("Disp Z Up End Delay"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Disp_Z_Up_End_Delay);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [sec]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[7]) 
		{
			DataName[0].Format(_T("Disp Exhaust Time"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Disp_Exhaust_Time);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [Sec]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[8]) 
		{
			DataName[0].Format(_T("Disp SuckBack Time"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Disp_SuckBack_Time);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [Sec]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[9]) 
		{
			DataName[0].Format(_T("Disp First Shot Wait Time"));
			Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Disp_First_Shot_Wait_Time);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [Sec]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[10]) 
		{
			DataName[0].Format(_T("Disp First Shot Add Percent"));
			Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Disp_First_Shot_Add_Percent);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [%%]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[11]) 
		{
			DataName[0].Format(_T("Disp CDA Time Add Percent"));
			Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Disp_CDA_Time_Add_Percent);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [%%]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[12]) 
		{
			DataName[0].Format(_T("Purge Time"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Dummy_Disp_Time);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(600));
			Comment[0].Format(_T("  Unit [Sec]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[13]) 
		{
			DataName[0].Format(_T("Purge Sealant Amount"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Dummy_Sealant_Amount);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(600));
			Comment[0].Format(_T("  Unit [g]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[14]) 
		{
			DataName[0].Format(_T("Nozzle Clean Interval"));
			Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].NZL_Clean_Interval);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[15]) 
		{
			DataName[0].Format(_T("Nozzle Clean Stage Row"));
			Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].NZL_Clean_Stage_Row);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[16]) 
		{
			DataName[0].Format(_T("Nozzle Clean Stage Col"));
			Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].NZL_Clean_Stage_Col);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[17]) 
		{
			DataName[0].Format(_T("NZL Clean Stage Row Interval"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].NZL_Clean_Stage_Row_Interval);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("N  Unit [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[18]) 
		{
			DataName[0].Format(_T("NZL Clean Stage Col Interval"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].NZL_Clean_Stage_Col_Interval);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[19]) //  [8/29/2016 Administrator]
		{
			DataName[0].Format(_T("First Z Up End Delay"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Disp_First_Z_Up_End_Delay);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("First_Z_Up_End_Delay "), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[20]) //  [8/29/2016 Administrator]
		{
			DataName[0].Format(_T("Sealant Input Amount"));
			Data[0].Format(_T("%.1f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [g] "), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[21]) //  [8/29/2016 Administrator]
		{
			DataName[0].Format(_T("Sealant Warning Amount"));
			Data[0].Format(_T("%.1f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Warning_Amount);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [Percentage]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[22]) //  [8/29/2016 Administrator]
		{
			DataName[0].Format(_T("Base_Nozzle_ZOffset"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Base_Nozzle_Offset);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("Base_Nozzle_ZOffset "), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[23]) 
		{
			DataName[0].Format(_T("Laser Previous Result Min"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_PrevResultMin);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[24]) 
		{
			DataName[0].Format(_T("Laser Previous Result Max"));
			Data[0].Format(_T("%.3f"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Laser_PrevResultMax);
			Min[0].Format(_T("%d"), int(0));											    
			Max[0].Format(_T("%d"), int(100));
			Comment[0].Format(_T("  Unit [mm]"), PrtSelItem);
			SelGrid = 1;
		}
		else if(SelItem == ProcessHeadASubMenu[25])
		{
			DataName[0].Format(_T("Auto CountReset Time Hour"));
			Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Auto_CountReset_Time_Hour);
			Min[0].Format(_T("%d"), int(0));
			Max[0].Format(_T("%d"), int(99));
			Comment[0].Format(_T(" Unit [Hour], 99 : Manual "), PrtSelItem);
			SelGrid = 1;
		}	
		else if(SelItem == ProcessHeadASubMenu[26])
		{
			DataName[0].Format(_T("Auto CountReset Time Minute"));
			Data[0].Format(_T("%d"), g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A].Auto_CountReset_Time_Minute);
			Min[0].Format(_T("%d"), int(0));
			Max[0].Format(_T("%d"), int(99));
			Comment[0].Format(_T(" Unit [Minute], 99 : Manual "), PrtSelItem);
			SelGrid = 1;
		}
		DataCount = 1;
	}

	//////////////////////////////////////////////////////////////////////////

	DisplayList(static_cast<WORD>(SelGrid), static_cast<WORD>(DataCount), &(DataName[0]), &(Data[0]), &(Max[0]), &(Min[0]), &(Comment[0]));
}



void CDlg_FileMechTeaching::OnBnClickedTeachSave()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	g_pDevice_LogCtrl->SaveLog(HEAD_A, LOG_USER, BTN_START, _T("IDD_MENU_TOOL_MECH_TEACHING"), _T("Save Teach"));

	if (g_pDevice_UserData->m_TesterSystemOption.bAgingModeEnable == TRUE) 
	{
		AfxMessageBox(_T("Can't save data, when Aging Mode"));
		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled Teach_Save with Aging Mode"));
		return;
	}
	
	CString str;
	if(m_bTeachChanged == TRUE)
	{
		str.Format(_T("<< %s %s >>\n\n Save teaching data ?"),OldPrtSelItem,OldSelItem);

		CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
		Dlg_MessageBox_Normal.Set_MB_Param(str, TRUE, TRUE, 0.0, 0.0);
		Dlg_MessageBox_Normal.DoModal();

		if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
		{
			g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
			return;
		}
	}

	/////////////////////////////////////////////////////////////////////////////////////////////////
	// System Setting
	if(OldSelItem == SystemSettingSubMenu[0] || OldSelItem == SystemSettingSubMenu[1] || OldSelItem == SystemSettingSubMenu[2] 
	|| OldSelItem == SystemSettingSubMenu[3] || OldSelItem == SystemSettingSubMenu[4] )
	{
		pDoc->m_TesterTeach.System_Setting = g_pDevice_UserData->m_TesterTeach.System_Setting;

		if(OldSelItem == SystemSettingSubMenu[0])
		{	pDoc->m_TesterTeach.System_Setting.FactoryName = atoi(m_ctrlListTeach.GetItemText(0, 1));		}
		else if (OldSelItem == SystemSettingSubMenu[1])
		{	pDoc->m_TesterTeach.System_Setting.LogFile_Remain_Period = atoi(m_ctrlListTeach.GetItemText(0, 1));		}
		else if (OldSelItem == SystemSettingSubMenu[2])
		{	pDoc->m_TesterTeach.System_Setting.StopSwitchInputEnable = atoi(m_ctrlListTeach.GetItemText(0, 1));		}
		else if (OldSelItem == SystemSettingSubMenu[3])
		{	pDoc->m_TesterTeach.System_Setting.AutoRun_Alarm_Enable = atoi(m_ctrlListTeach.GetItemText(0, 1));		}
		else if (OldSelItem == SystemSettingSubMenu[4])
		{	pDoc->m_TesterTeach.System_Setting.bUseOldPumpType = atoi(m_ctrlListTeach.GetItemText(0, 1));		}
// 		else if (OldSelItem == SystemSettingSubMenu[4])
// 		{	pDoc->m_TesterTeach.System_Setting.Auto_Transfer_Mode = atoi(m_ctrlListTeach.GetItemText(0, 1));		}
// 		else if (OldSelItem == SystemSettingSubMenu[5])
// 		{	pDoc->m_TesterTeach.System_Setting.Auto_Start_Mode = atoi(m_ctrlListTeach.GetItemText(0, 1));		}

		//////////////////////////////////////////////////////////////////////////
		// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
		// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
		// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
		if( pDoc->SaveTeachData(HEAD_A, SYSTEM_SETTING_FILE) == FALSE )	
		{
			AfxMessageBox(_T("SYSTEM_SETTING_FILE file save error"));
			return;
		}	
		//////////////////////////////////////////////////////////////////////////
	}

	//////////////////////////////////////////////////////////////////////////
	// X Axis
	else if(OldPrtSelItem == XAxisMenu[0] || OldPrtSelItem == XAxisMenu[1]
	|| OldSelItem == XAxisHeadAComMenu[0] || OldPrtSelItem == XAxisHeadAMenu[0] )
	{
		pDoc->m_TesterTeach.Head_X_Teach[HEAD_A] = g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A];

		//////////////////////////////////////////////////////////////////////////
		// Head A

		if(OldSelItem == XAxisHeadAComMenu[0])
		{
			pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_START		= atof(m_ctrlListTeach.GetItemText(0, 1));
			pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_ACCEL		= atof(m_ctrlListTeach.GetItemText(1, 1));
			pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_DECEL		= atof(m_ctrlListTeach.GetItemText(2, 1));
			pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_MAX			= atof(m_ctrlListTeach.GetItemText(3, 1));

			pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_START	= atof(m_ctrlListTeach.GetItemText(4, 1));
			pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_ACCEL	= atof(m_ctrlListTeach.GetItemText(5, 1));
			pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_DECEL	= atof(m_ctrlListTeach.GetItemText(6, 1));
			pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].SPEED_JOG_MAX		= atof(m_ctrlListTeach.GetItemText(7, 1));
		}

		else if(OldPrtSelItem == XAxisHeadAMenu[0])
		{
			if (OldSelItem == XAxisHeadASubMenu[0])
			{	pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].READY_POS				= atof(m_ctrlListTeach.GetItemText(0, 1));	}
// 			else if (OldSelItem == XAxisHeadASubMenu[1])
// 			{	pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].LASER_TOUCH_POS		= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == XAxisHeadASubMenu[2])
			{	pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].LASER_CAL_XY_POS		= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == XAxisHeadASubMenu[3])
			{	pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].NZL_CAL_XY_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == XAxisHeadASubMenu[4])
			{	pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].NZL_CLEAN_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == XAxisHeadASubMenu[5])
			{	pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].NZL_TOUCH_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == XAxisHeadASubMenu[6])
			{	pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].NZL_PURGE_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
// 			else if (OldSelItem == XAxisHeadASubMenu[7])
// 			{	pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].NZL_CHANGE_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == XAxisHeadASubMenu[8])
			{	pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].BAL_MEASURE_POS		= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == XAxisHeadASubMenu[9])
			{	pDoc->m_TesterTeach.Head_X_Teach[HEAD_A].Disp_Pos_Offset		= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		}

		//////////////////////////////////////////////////////////////////////////
		// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
		// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
		for(int iHeadNo = HEAD_A; iHeadNo < HEAD_MAX; iHeadNo++)
		{
			if( pDoc->SaveTeachData(iHeadNo, HEAD_FILE) == false )	
			{
				AfxMessageBox(_T("Head[%d] HEAD_FILE.INI file save error"), iHeadNo);
				return;
			}
		}
	}
		//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// Y Axis
	else if(OldPrtSelItem == YAxisMenu[0] || OldPrtSelItem == YAxisMenu[1]
	|| OldSelItem == YAxisHeadAComMenu[0] || OldPrtSelItem == YAxisHeadAMenu[0] )
	{
		pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A] = g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A];

		//////////////////////////////////////////////////////////////////////////
		// Head A
		if(OldSelItem == YAxisHeadAComMenu[0])
		{
			pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_START		= atof(m_ctrlListTeach.GetItemText(0, 1));
			pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_ACCEL		= atof(m_ctrlListTeach.GetItemText(1, 1));
			pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_DECEL		= atof(m_ctrlListTeach.GetItemText(2, 1));
			pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_MAX			= atof(m_ctrlListTeach.GetItemText(3, 1));

			pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_START	= atof(m_ctrlListTeach.GetItemText(4, 1));
			pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_ACCEL	= atof(m_ctrlListTeach.GetItemText(5, 1));
			pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_DECEL	= atof(m_ctrlListTeach.GetItemText(6, 1));
			pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].SPEED_JOG_MAX		= atof(m_ctrlListTeach.GetItemText(7, 1));
		}

		else if(OldPrtSelItem == YAxisHeadAMenu[0])
		{
			if (OldSelItem == YAxisHeadASubMenu[0])
			{	pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].READY_POS				= atof(m_ctrlListTeach.GetItemText(0, 1));	}
// 			else if (OldSelItem == YAxisHeadASubMenu[1])
// 			{	pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].LASER_TOUCH_POS		= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == YAxisHeadASubMenu[2])
			{	pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].LASER_CAL_XY_POS		= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == YAxisHeadASubMenu[3])
			{	pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].NZL_CAL_XY_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == YAxisHeadASubMenu[4])
			{	pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].NZL_CLEAN_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == YAxisHeadASubMenu[5])
			{	pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].NZL_TOUCH_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == YAxisHeadASubMenu[6])
			{	pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].NZL_PURGE_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
// 			else if (OldSelItem == YAxisHeadASubMenu[7])
// 			{	pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].NZL_CHANGE_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == YAxisHeadASubMenu[8])
			{	pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].BAL_MEASURE_POS		= atof(m_ctrlListTeach.GetItemText(0, 1));	} 
			else if (OldSelItem == YAxisHeadASubMenu[9])
			{	pDoc->m_TesterTeach.Head_Y_Teach[HEAD_A].Disp_Pos_Offset		= atof(m_ctrlListTeach.GetItemText(0, 1));	} 
		}

		//////////////////////////////////////////////////////////////////////////

		// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
		// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
		// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
		for(int iHeadNo = HEAD_A; iHeadNo < HEAD_MAX; iHeadNo++)
		{
			if( pDoc->SaveTeachData(iHeadNo, HEAD_FILE) == false )	
			{
				AfxMessageBox(_T("Head[%d] HEAD_FILE.INI file save error"), iHeadNo);
				return;
			}
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// Z Axis
	else if(OldPrtSelItem == ZAxisMenu[0] || OldPrtSelItem == ZAxisMenu[1]
	|| OldSelItem == ZAxisHeadAComMenu[0] || OldPrtSelItem == ZAxisHeadAMenu[0]
	|| OldSelItem == ZAxisHeadBComMenu[0] || OldPrtSelItem == ZAxisHeadBMenu[0]
	|| OldSelItem == ZAxisHeadCComMenu[0] || OldPrtSelItem == ZAxisHeadCMenu[0]
	|| OldSelItem == ZAxisHeadDComMenu[0] || OldPrtSelItem == ZAxisHeadDMenu[0])
	{
		pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_1];
		pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_2];
		pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_3];
		pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4] = g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[NOZZLE_4];

		//////////////////////////////////////////////////////////////////////////
		// Head A
		if(OldSelItem == ZAxisHeadAComMenu[0])
		{
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_START		= atof(m_ctrlListTeach.GetItemText(0, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_ACCEL		= atof(m_ctrlListTeach.GetItemText(1, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_DECEL		= atof(m_ctrlListTeach.GetItemText(2, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_MAX		= atof(m_ctrlListTeach.GetItemText(3, 1));

			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_START	= atof(m_ctrlListTeach.GetItemText(4, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_ACCEL	= atof(m_ctrlListTeach.GetItemText(5, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_DECEL	= atof(m_ctrlListTeach.GetItemText(6, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].SPEED_JOG_MAX	= atof(m_ctrlListTeach.GetItemText(7, 1));
		}

		else if(OldPrtSelItem == ZAxisHeadAMenu[0])
		{
			if (OldSelItem == ZAxisHeadASubMenu[0])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].DISP_UP_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadASubMenu[1])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].DISP_DOWN_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
// 			else if (OldSelItem == ZAxisHeadASubMenu[2])
// 			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].LASER_TOUCH_ZERO_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadASubMenu[3])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_CLEAN						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadASubMenu[4])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_TOUCH_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadASubMenu[5])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_PURGE_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadASubMenu[6])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].READY_POS						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadASubMenu[7])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].FIRST_UP_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
// 			else if (OldSelItem == ZAxisHeadASubMenu[8])
// 			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NZL_CHANGE_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadASubMenu[9])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].BAL_MEASURE_POS				= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadASubMenu[10])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].CALIB_LASER_Z_OFFSET				= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadASubMenu[11])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_1].NOZZLE_CENTER_FIRST_POS				= atof(m_ctrlListTeach.GetItemText(0, 1));	}		
		}

		//////////////////////////////////////////////////////////////////////////
		// Head B
		if(OldSelItem == ZAxisHeadBComMenu[0])
		{
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_START		= atof(m_ctrlListTeach.GetItemText(0, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_ACCEL		= atof(m_ctrlListTeach.GetItemText(1, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_DECEL		= atof(m_ctrlListTeach.GetItemText(2, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_MAX		= atof(m_ctrlListTeach.GetItemText(3, 1));

			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_START	= atof(m_ctrlListTeach.GetItemText(4, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_ACCEL	= atof(m_ctrlListTeach.GetItemText(5, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_DECEL	= atof(m_ctrlListTeach.GetItemText(6, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].SPEED_JOG_MAX	= atof(m_ctrlListTeach.GetItemText(7, 1));
		}

		else if(OldPrtSelItem == ZAxisHeadBMenu[0])
		{
			if (OldSelItem == ZAxisHeadBSubMenu[0])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].DISP_UP_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadBSubMenu[1])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].DISP_DOWN_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
// 			else if (OldSelItem == ZAxisHeadBSubMenu[2])
// 			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].LASER_TOUCH_ZERO_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadBSubMenu[3])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_CLEAN						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadBSubMenu[4])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_TOUCH_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadBSubMenu[5])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_PURGE_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadBSubMenu[6])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].READY_POS						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadBSubMenu[7])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].FIRST_UP_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
// 			else if (OldSelItem == ZAxisHeadBSubMenu[8])
// 			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NZL_CHANGE_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadBSubMenu[9])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].BAL_MEASURE_POS				= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadBSubMenu[10])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].CALIB_LASER_Z_OFFSET				= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadBSubMenu[11])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_2].NOZZLE_CENTER_FIRST_POS				= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		}

		//////////////////////////////////////////////////////////////////////////
		// Head C
		if(OldSelItem == ZAxisHeadCComMenu[0])
		{
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_START		= atof(m_ctrlListTeach.GetItemText(0, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_ACCEL		= atof(m_ctrlListTeach.GetItemText(1, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_DECEL		= atof(m_ctrlListTeach.GetItemText(2, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_MAX		= atof(m_ctrlListTeach.GetItemText(3, 1));

			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_START	= atof(m_ctrlListTeach.GetItemText(4, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_ACCEL	= atof(m_ctrlListTeach.GetItemText(5, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_DECEL	= atof(m_ctrlListTeach.GetItemText(6, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].SPEED_JOG_MAX	= atof(m_ctrlListTeach.GetItemText(7, 1));
		}

		else if(OldPrtSelItem == ZAxisHeadCMenu[0])
		{
			if (OldSelItem == ZAxisHeadCSubMenu[0])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].DISP_UP_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadCSubMenu[1])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].DISP_DOWN_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
// 			else if (OldSelItem == ZAxisHeadCSubMenu[2])
// 			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].LASER_TOUCH_ZERO_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadCSubMenu[3])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_CLEAN						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadCSubMenu[4])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_TOUCH_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadCSubMenu[5])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_PURGE_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadCSubMenu[6])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].READY_POS						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadCSubMenu[7])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].FIRST_UP_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
// 			else if (OldSelItem == ZAxisHeadCSubMenu[8])
// 			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NZL_CHANGE_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadCSubMenu[9])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].BAL_MEASURE_POS				= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadCSubMenu[10])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].CALIB_LASER_Z_OFFSET				= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadCSubMenu[11])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_3].NOZZLE_CENTER_FIRST_POS				= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		}

		//////////////////////////////////////////////////////////////////////////
		// Head D
		if(OldSelItem == ZAxisHeadDComMenu[0])
		{
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_START		= atof(m_ctrlListTeach.GetItemText(0, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_ACCEL		= atof(m_ctrlListTeach.GetItemText(1, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_DECEL		= atof(m_ctrlListTeach.GetItemText(2, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_MAX		= atof(m_ctrlListTeach.GetItemText(3, 1));

			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_START	= atof(m_ctrlListTeach.GetItemText(4, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_ACCEL	= atof(m_ctrlListTeach.GetItemText(5, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_DECEL	= atof(m_ctrlListTeach.GetItemText(6, 1));
			pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].SPEED_JOG_MAX	= atof(m_ctrlListTeach.GetItemText(7, 1));
		}

		else if(OldPrtSelItem == ZAxisHeadDMenu[0])
		{
			if (OldSelItem == ZAxisHeadDSubMenu[0])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].DISP_UP_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadDSubMenu[1])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].DISP_DOWN_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
// 			else if (OldSelItem == ZAxisHeadDSubMenu[2])
// 			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].LASER_TOUCH_ZERO_POS			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadDSubMenu[3])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_CLEAN						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadDSubMenu[4])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_TOUCH_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadDSubMenu[5])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_PURGE_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadDSubMenu[6])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].READY_POS						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadDSubMenu[7])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].FIRST_UP_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
// 			else if (OldSelItem == ZAxisHeadDSubMenu[8])
// 			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NZL_CHANGE_POS					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadDSubMenu[9])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].BAL_MEASURE_POS				= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadDSubMenu[10])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].CALIB_LASER_Z_OFFSET				= atof(m_ctrlListTeach.GetItemText(0, 1));	}
			else if (OldSelItem == ZAxisHeadDSubMenu[11])
			{	pDoc->m_TesterTeach.Head_Z_Teach[NOZZLE_4].NOZZLE_CENTER_FIRST_POS				= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		}

		//////////////////////////////////////////////////////////////////////////

		// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
		// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
		// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
		for(int iHeadNo = HEAD_A; iHeadNo < HEAD_MAX; iHeadNo++)
		{
			if( pDoc->SaveTeachData(iHeadNo, HEAD_FILE) == false )	
			{
				AfxMessageBox(_T("Head[%d] HEAD_FILE.INI file save error"), iHeadNo);
				return;
			}
		}
	}

	else if(OldPrtSelItem == ProcessMenu[0])
	{
		if (OldSelItem == ProcessHeadASubMenu[0])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Laser_Start_Delay						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[1])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMin						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[2])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Laser_ResultMax						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[3])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Disp_Down_and_Disp_Enable				= atoi(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[4])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Disp_Z_Down_End_Delay					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[5])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Disp_End_Delay						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[6])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Disp_Z_Up_End_Delay					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[7])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Disp_Exhaust_Time						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[8])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Disp_SuckBack_Time					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[9])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Disp_First_Shot_Wait_Time				= atoi(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[10])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Disp_First_Shot_Add_Percent			= atoi(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[11])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Disp_CDA_Time_Add_Percent				= atoi(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[12])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Dummy_Disp_Time						= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[13])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Dummy_Sealant_Amount					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[14])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].NZL_Clean_Interval					= atoi(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[15])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].NZL_Clean_Stage_Row					= atoi(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[16])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].NZL_Clean_Stage_Col					= atoi(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[17])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].NZL_Clean_Stage_Row_Interval			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[18])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].NZL_Clean_Stage_Col_Interval			= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[19])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Disp_First_Z_Up_End_Delay				= atof(m_ctrlListTeach.GetItemText(0, 1));}
		else if (OldSelItem == ProcessHeadASubMenu[20])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Input_Amount					= atof(m_ctrlListTeach.GetItemText(0, 1));}
		else if (OldSelItem == ProcessHeadASubMenu[21])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Sealant_Warning_Amount				= atof(m_ctrlListTeach.GetItemText(0, 1));}
		else if (OldSelItem == ProcessHeadASubMenu[22])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Base_Nozzle_Offset					= atof(m_ctrlListTeach.GetItemText(0, 1));}
		else if (OldSelItem == ProcessHeadASubMenu[23])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Laser_PrevResultMin					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		else if (OldSelItem == ProcessHeadASubMenu[24])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Laser_PrevResultMax					= atof(m_ctrlListTeach.GetItemText(0, 1));	}
		
		else if (OldSelItem == ProcessHeadASubMenu[25])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Auto_CountReset_Time_Hour				= atoi(m_ctrlListTeach.GetItemText(0, 1));		}	
		else if (OldSelItem == ProcessHeadASubMenu[26])
		{	pDoc->m_TesterTeach.Process_Teach[HEAD_A].Auto_CountReset_Time_Minute			= atoi(m_ctrlListTeach.GetItemText(0, 1));		}	


		// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
		// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
		// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
		for(int iHeadNo = HEAD_A; iHeadNo < HEAD_MAX; iHeadNo++)
		{
			if( pDoc->SaveTeachData(iHeadNo, PROCESS_FILE) == false )	
			{
				AfxMessageBox(_T("Head[%d] PROCESS_FILE.INI file save error"), iHeadNo);
				return;
			}
		}
	}

	m_bTeachChanged = FALSE;

	((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(_T("Save Teach Complete"));
	g_pDevice_LogCtrl->SaveLog(HEAD_A, LOG_USER, BTN_END, _T("IDD_MENU_TOOL_MECH_TEACHING"), _T("Save Teach"));
}

//void CDlg_FileMechTeaching::OnBnClickedTeachLoad()
//{
//	if(AfxMessageBox(_T("Load All Teaching Data ?"), MB_YESNO|MB_ICONQUESTION, NULL) == IDNO)
//		return;
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("IDD_MENU_TOOL_MECH_TEACHING"), _T("Load Teach"));
//
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//
//	/////////////////////////////////////////////////////////////////////////////////////////////////
//
//	EnterCriticalSection(critical_Changing_teach_data);
//	if ( !pDoc->ReadTeachDataAll() )
//	{
//		LeaveCriticalSection(critical_Changing_teach_data);
//		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Teach Data Read Error"));
//		AfxMessageBox(_T("Teach Data Read Error"));	 
//		return;	
//	}
//
//	LeaveCriticalSection(critical_Changing_teach_data);
//
//	/////////////////////////////////////////////////////////////////////////////////////////////////
//
//	m_ctrlListTeach.DeleteAllItems();
//	m_ctrlListTeach2.DeleteAllItems();
//
//	DataUpdate_MechTeach_All();
//
//	// 	m_bTeachChanged = TRUE;
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_END, _T("IDD_MENU_TOOL_MECH_TEACHING"), _T("Load Teach"));
//}

void CDlg_FileMechTeaching::OnNMDblclkListTeach(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;

	long selRow = pNMItemActivate->iItem;
	long selCol = pNMItemActivate->iSubItem;

	CDlg_FileRecipeDrawDataInput dlgKeyIn;	
	double dataMax;
	double dataMin;
	CString str = _T("");

// 	dlgKeyIn.m_strOldTeachingData = m_ctrlListTeach.GetItemText(selRow, selCol);
// 	//dlgKeyIn.m_nTeachInputDlgMode = m_nTeachInputDlgMode;

	CDlg_TenKey m_Dlg_TenKey;
	m_Dlg_TenKey.m_strOldData = m_ctrlListTeach.GetItemText(selRow, selCol);

	if( selRow > -1 && (selCol == 1 || selCol == 2 || selCol==3 || selCol==4) )
	{
// 		if(dlgKeyIn.DoModal())
// 		{
// 			if(dlgKeyIn.m_bKeyInDataFlag == TRUE)
// 			{
// 				m_strDataIn = dlgKeyIn.m_strNewTeachingData;
// 			}
// 			else
// 			{
// 				return;
// 			}
// 		}

		if(m_Dlg_TenKey.DoModal() == IDOK) 
		{
			m_strDataIn = m_Dlg_TenKey.m_strNewData;
		}
		else
		{
			return;
		}

		if(m_strDataIn == "") return;

		dataMax = atof(m_ctrlListTeach.GetItemText(selRow,3));
		dataMin = atof(m_ctrlListTeach.GetItemText(selRow,2));

		m_ctrlListTeach.SetItemText(selRow, selCol, m_strDataIn);
// 제한해제
// 		if( dataMax >= atof(m_strDataIn) && dataMin <= atof(m_strDataIn) )
// 		{
// 			m_ctrlListTeach.SetItemText(selRow, selCol, m_strDataIn);
// 		}
// 		else if(dataMax < atof(m_strDataIn))
// 		{
// 			AfxMessageBox(_T("Data Max 초과"), MB_ICONSTOP);
// 			return;
// 		}
// 		else if(dataMin > atof(m_strDataIn))
// 		{
// 			AfxMessageBox(_T("Data Min 미만"), MB_ICONSTOP);
// 			return;
// 		}		
		UpdateData();
		m_bTeachChanged = TRUE;
	}
	return;
}

BEGIN_EVENTSINK_MAP(CDlg_FileMechTeaching, CDialog)
// 	ON_EVENT(CDlg_FileMechTeaching, IDC_EBTN_MENU_FILE_MECH_THACHING_SAVE, DISPID_CLICK, CDlg_FileMechTeaching::ClickEbtnMenuFileMechThachingSave, VTS_NONE)
	ON_EVENT(CDlg_FileMechTeaching, IDC_EBTN_MENU_FILE_MECH_THACHING_LOAD, DISPID_CLICK, CDlg_FileMechTeaching::ClickEbtnMenuFileMechThachingLoad, VTS_NONE)
	ON_EVENT(CDlg_FileMechTeaching, IDC_EBTN_MENU_FILE_MECH_THACHING_SAVE2, DISPID_CLICK, CDlg_FileMechTeaching::OnBnClickedTeachSave, VTS_NONE)
END_EVENTSINK_MAP()


// void CDlg_FileMechTeaching::ClickEbtnMenuFileMechThachingSave()
// {
// 	g_pDevice_LogCtrl->SaveLog(HEAD_A, LOG_USER, DLG_CLOSE,_T("IDD_MENU_TOOL_MECH_TEACHING"),_T(""));
// 
// 	if(m_bTeachChanged == TRUE)
// 	{
// 		if (AfxMessageBox(_T("This Data was changed.\n\n Do you want to Save Data ?"), MB_YESNO|MB_ICONQUESTION, NULL) == IDYES)
// 		{
// 			m_bTeachChanged = FALSE;
// 			OnBnClickedTeachSave();
// 		}
// 		else
// 		{
// 			m_bTeachChanged = FALSE;
// 		}
// 	}
// 
// 	//OnOK();
// }

//void CDlg_FileMechTeaching::ClickEbtnMenuFileMechThachingClose()
//{
//	OnCancel();
//}

void CDlg_FileMechTeaching::ClickEbtnMenuFileMechThachingLoad()
{
	CDlg_MessageBox_Normal Dlg_MessageBox_Normal;
	Dlg_MessageBox_Normal.Set_MB_Param(_T("Load All Teaching Data ?"), TRUE, TRUE, 0.0, 0.0);
	Dlg_MessageBox_Normal.DoModal();

	if(Dlg_MessageBox_Normal.m_bClicked_Cancel == TRUE)
	{
// 		g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_TEMP, _T("Canceled by User"));
		return;
	}

	g_pDevice_LogCtrl->SaveLog(HEAD_A, LOG_USER, BTN_START, _T("IDD_MENU_TOOL_MECH_TEACHING"), _T("Load Teach"));

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();

	/////////////////////////////////////////////////////////////////////////////////////////////////

	EnterCriticalSection(critical_Changing_teach_data);
	if ( !pDoc->ReadTeachDataAll() )
	{
		LeaveCriticalSection(critical_Changing_teach_data);
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Teach Data Read Error"));
		AfxMessageBox(_T("Teach Data Read Error"));	 
		return;	
	}

	LeaveCriticalSection(critical_Changing_teach_data);

	/////////////////////////////////////////////////////////////////////////////////////////////////

	m_ctrlListTeach.DeleteAllItems();

	DataUpdate_MechTeach_All();

	// 	m_bTeachChanged = TRUE;

	g_pDevice_LogCtrl->SaveLog(HEAD_A, LOG_USER, BTN_END, _T("IDD_MENU_TOOL_MECH_TEACHING"), _T("Load Teach"));
}


//void CDlg_FileMechTeaching::ClickEbtnAutoResetTimeSet()
//{
//	CDlg_Auto_CountReset_Time Dlg_Auto_CountReset_Time;
//
//	Dlg_Auto_CountReset_Time.m_iResetTime_Hour   = g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_CountReset_Time_Hour;
//	Dlg_Auto_CountReset_Time.m_iResetTime_Minute = g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_CountReset_Time_Minute;
//
//	Dlg_Auto_CountReset_Time.DoModal();
//
//	g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_CountReset_Time_Hour   = Dlg_Auto_CountReset_Time.m_iResetTime_Hour;
//	g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_CountReset_Time_Minute = Dlg_Auto_CountReset_Time.m_iResetTime_Minute;
//}

//void CDlg_FileMechTeaching::ClickEbtnAutoResetTimeSave()
//{
//	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
//	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
//	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();	
//
//	g_pDevice_LogCtrl->SaveLog(LOG_USER, BTN_START, _T("IDD_MENU_TOOL_MECH_TEACHING"), _T("Save Teach : Auto Counter Reset"));
//
//	//pDoc->m_TesterTeach.System_Setting = g_pDevice_UserData->m_TesterTeach.System_Setting;
//
//	pDoc->m_TesterTeach.System_Setting.Auto_CountReset_Time_Hour = g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_CountReset_Time_Hour;
//	pDoc->m_TesterTeach.System_Setting.Auto_CountReset_Time_Minute = g_pDevice_UserData->m_TesterTeach.System_Setting.Auto_CountReset_Time_Minute;	
//
//	if( pDoc->SaveTeachData(HEAD_A, SYSTEM_SETTING_FILE) == FALSE )	
//	{
//		AfxMessageBox(_T("SYSTEM_SETTING_FILE file save error"));
//		return;
//	}	
//
//	pView->UpdateResetTime();
//}
