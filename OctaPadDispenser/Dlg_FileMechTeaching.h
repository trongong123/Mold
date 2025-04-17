#pragma once

#include "afxcmn.h"
#include "afxwin.h"

#include "ReportCtrl.h"

#include "Dlg_FileRecipeDrawDataInput.h"

// CDlg_FileMechTeaching 대화 상자입니다.

class CDlg_FileMechTeaching : public CDialog
{
	DECLARE_DYNAMIC(CDlg_FileMechTeaching)

public:
	CDlg_FileMechTeaching(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_FileMechTeaching();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENU_FILE_MECH_TEACHING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CFont m_Font;
	CFont m_Font2;

	HTREEITEM hSystemSetting_Lvl;
	HTREEITEM hX_Axis_Lvl_1,		hX_Axis_Lvl_2,		hX_Axis_Lvl_3;
	HTREEITEM hY_Axis_Lvl_1,		hY_Axis_Lvl_2,		hY_Axis_Lvl_3;
	HTREEITEM hZ_Axis_Lvl_1,		hZ_Axis_Lvl_2,		hZ_Axis_Lvl_3;
	HTREEITEM hProcess_Lvl_l,		hProcess_Lvl_2;

	CTreeCtrl m_ctrlTeachTree;

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

	void DisplayList(int nSelList, int nDataCount, CString *DataName, CString *Data, CString *Max, CString *Min, CString *Comment);
	void DataUpdate_MechTeach_All();
	void DataUpdate_SystemSetting();
	void DataUpdate_XAxis();
	void DataUpdate_YAxis();
	void DataUpdate_ZAxis();
	void DataUpdate_Process();

//	afx_msg void OnBnClickedOk();
	afx_msg void OnTvnSelchangedTreeTeach(NMHDR *pNMHDR, LRESULT *pResult);

	BOOL m_bTeachChanged;
	CString m_strDataIn;

	CString SelItem;
	CString PrtSelItem;
	CString OldSelItem;
	CString OldPrtSelItem;

	CImageList	m_ImageList;

	int m_nTeachInputDlgMode; //이미지 로드 변수
	CReportCtrl m_ctrlListTeach;
//	afx_msg void OnBnClickedTeachSave();
//	afx_msg void OnBnClickedTeachLoad();
	afx_msg void OnNMDblclkListTeach(NMHDR *pNMHDR, LRESULT *pResult);
//	afx_msg void OnBnClickedCancel();
//	afx_msg void OnBnClickedTeachPosMove();
//	afx_msg void OnBnClickedTeachCalibMove();
	DECLARE_EVENTSINK_MAP()
//	void ClickEbtnMenuFileMechThachingClose();
	void ClickEbtnMenuFileMechThachingSave();
	void ClickEbtnMenuFileMechThachingLoad();
	void OnBnClickedTeachSave();
//	void ClickEbtnAutoResetTimeSet();
//	void ClickEbtnAutoResetTimeSave();
};
