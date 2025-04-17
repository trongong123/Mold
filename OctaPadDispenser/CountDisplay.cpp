// CountDisplay.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "CountDisplay.h"
#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

// CCountDisplay 대화 상자입니다.

IMPLEMENT_DYNAMIC(CCountDisplay, CDialog)

CCountDisplay::CCountDisplay(CWnd* pParent /*=NULL*/)
	: CDialog(CCountDisplay::IDD, pParent)
{

}

CCountDisplay::~CCountDisplay()
{
}

void CCountDisplay::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_COUNT_LIST, m_ctrlListCount);
	DDX_Control(pDX, IDC_TREE1, m_ctrlDateTree);
}


BEGIN_MESSAGE_MAP(CCountDisplay, CDialog)
	ON_NOTIFY(TVN_SELCHANGED, IDC_TREE1, &CCountDisplay::OnTvnSelchangedTree1)
END_MESSAGE_MAP()


// CCountDisplay 메시지 처리기입니다.

void CCountDisplay::OnTvnSelchangedTree1(NMHDR *pNMHDR, LRESULT *pResult)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

//	LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;

	HTREEITEM hItem = pNMTreeView->itemNew.hItem;

	SelItem = m_ctrlDateTree.GetItemText(hItem);

	pDoc->ReadCountData(HEAD_A,FALSE,SelItem);
	pDoc->ReadCountData(HEAD_B,FALSE,SelItem);

	DisplayList();

	*pResult = 0;
}

BOOL CCountDisplay::OnInitDialog()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	CDialog::OnInitDialog();


	CRect rectClient;

	if (pView != NULL)
	{	
		((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);
		SetWindowPos(NULL, rectClient.left+150, rectClient.top+350, 0, 0, SWP_NOSIZE);
	}


	CTime t = CTime::GetCurrentTime();

	pDoc->ReadCountData(HEAD_A,FALSE,"",TRUE);
	pDoc->ReadCountData(HEAD_B,FALSE,"",TRUE);
	/////////////////////////////////////////////////////////////////////////////////////////////////
	// System Setting Menu
	//hSystemSetting_Lvl = m_ctrlDateTree.InsertItem(SystemSettingMenu[0],0,0);
	m_ctrlDateTree.DeleteAllItems();
	int i;
	for(i=0; i<7300; i++)
	{
		if(pView->m_strCountDirName[i] == _T("")) break;
		m_ctrlDateTree.InsertItem(pView->m_strCountDirName[i],0,1,TVI_ROOT, TVI_FIRST);
	}

	/////////////////////////////////////////////////////////////////////////////////////////////////

	DisplayList();
	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CCountDisplay::DestroyWindow()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	return CDialog::DestroyWindow();
}

void CCountDisplay::DisplayList()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();	
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	CString str="";
	//m_ctrlListCount.SetColumnHeader (_T(" Time, 40; A_Count, 80; A_TotalCount, 100; Time, 40; B_Count, 80; B_TotalCount, 100; AB_CycleCount, 100;ABTotalCount, 100;"));
	m_ctrlListCount.DeleteAllItems();
	m_ctrlListCount.DeleteAllColumns();
	// 리스트 스타일 설정
	//m_ctrlListCount.SetExtendedStyle(LVS_EX_DOUBLEBUFFER | LVS_EX_GRIDLINES);

	m_ctrlListCount.InsertColumn(0, _T("Time"), LVCFMT_CENTER, 130);
	m_ctrlListCount.InsertColumn(1, _T("A_Count"), LVCFMT_CENTER, 80);
	m_ctrlListCount.InsertColumn(2, _T("A_TotalCount"), LVCFMT_CENTER, 100);
//	m_ctrlListCount.InsertColumn(3, _T("Time"), LVCFMT_CENTER, 40);
	m_ctrlListCount.InsertColumn(3, _T("B_Count"), LVCFMT_CENTER, 80);
	m_ctrlListCount.InsertColumn(4, _T("B_TotalCount"), LVCFMT_CENTER, 100);
	m_ctrlListCount.InsertColumn(5, _T("AB_CycleCount"), LVCFMT_CENTER, 100);
	m_ctrlListCount.InsertColumn(6, _T("ABTotalCount"), LVCFMT_CENTER, 100);
	m_ctrlListCount.SetExtendedStyle(LVS_EX_GRIDLINES);


	for(int i = 0; i < 8; i++)
	{
		m_ctrlListCount.SetItemBkColor(0, i, WHITEBLUE);
	}
	// 	int RowMax = nDataCount + 1;
	// 	int ColMax = 6;

	for(int i = 0; i < 24; i++)
	{
		const int IDX = m_ctrlListCount.InsertItem(i, _T(""));

		// Time 
		//00:00:00 ~ 00:59:59
		//01:00:00 ~ 01:59:59
		str.Format("%2d:00:00 ~ %2d:59:59", i,i);
		m_ctrlListCount.SetItemText(IDX, 0, str);

		// Count
		m_ctrlListCount.SetItemText(IDX, 1, pView->m_strCountDisplay[HEAD_A][i]);
		// TotalCount
		m_ctrlListCount.SetItemText(IDX, 2, pView->m_strCountTotalDisplay[HEAD_A][i]);

		// Time 
//		m_ctrlListCount.SetItemText(IDX, 3, i);

		// Count
		m_ctrlListCount.SetItemText(IDX, 3, pView->m_strCountDisplay[HEAD_B][i]);
		// TotalCount
		m_ctrlListCount.SetItemText(IDX, 4, pView->m_strCountTotalDisplay[HEAD_B][i]);

		str.Format("%d", atoi(pView->m_strCountDisplay[HEAD_A][i])+atoi(pView->m_strCountDisplay[HEAD_B][i]));
		m_ctrlListCount.SetItemText(IDX, 5, str);
		// TotalCount
		str.Format("%d", atoi(pView->m_strCountTotalDisplay[HEAD_A][i])+atoi(pView->m_strCountTotalDisplay[HEAD_B][i]));
		m_ctrlListCount.SetItemText(IDX, 6, str);
	}
}
