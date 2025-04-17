#pragma once

#include "Control_ETC\\Control_ReportCtrl\\ReportCtrl.h"
#include "Dlg_FileRecipeDrawDataInput.h"
#include "Dlg_FileRecipePathGragh.h"

#include "Dlg_MessageBox.h"
#include "afxcmn.h"
#include "afxwin.h"

// CDlg_FileRecipeDraw 대화 상자입니다.

class CDlg_FileRecipeDraw : public CDialog
{
	DECLARE_DYNAMIC(CDlg_FileRecipeDraw)

public:
	CDlg_FileRecipeDraw(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_FileRecipeDraw();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_RECIPE_DRAW };

public:
	CReportCtrl m_ctrlListTeach;
	CDlg_FileRecipePathGragh PathGragh;	//dsjung, path graph

	int	m_iHeadNo;		// 현재 설정 중인 Head 번호
	BOOL m_bTeachChanged;
	CString m_strDataIn;
	int m_SelRawNo;
	int m_nPatternCopyStart;
	int m_nPatternCopyEnd;
	int m_nCurrentPatternNo;

	double m_dXshift;
	double m_dYshift;
	double m_dZshift;

	//dsjung, Path Graph
	float m_Resize;
	float m_Shift_X;
	float m_Shift_Y;
	
protected:
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
//	afx_msg void OnBnClickedOk();
	afx_msg void OnNMClickRecipeDrawListTeach(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkRecipeDrawListTeach(NMHDR *pNMHDR, LRESULT *pResult);

	//	dsjung, Path_Graph
	afx_msg void OnDeltaposResize(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedShiftYP();
	afx_msg void OnBnClickedShiftYN();
	afx_msg void OnBnClickedShiftXN();
	afx_msg void OnBnClickedShiftXP();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();

	void Set_LineDrawRefresh();

	void DataUpdate_Recipe_Line(int nPatternNum);
	void DataUpdate_Recipe_Point(int nPatternNum);

	void DataUpdate_Gap_Point_Line();
	void DataUpdate_Gap_Point_Dot();

	void DataSorting_Gap_Point_Line();
	void DataCount_Gap_Point_Dot();

	double PatternLength(int nPatternNum);

	void DisplayGapList_Line(int nGapMax, CString *strDataPos_X, CString *strDataPos_Y);
	void DisplayGapList_Dot(int nGapMax, CString *strDataPos_X, CString *strDataPos_Y, CString *strDataPos_Z);

	void DisplayList_Line(int nLineMax, CString *strDataPos_Z_First, CString *strDataPos_X, CString *strDataPos_Y, CString *strDataPos_Cir_Center_X,CString *strDataPos_Cir_Center_Y, CString *strDataPos_Cir_Angle, CString *strDataSpeed_Line, CString *strDataSpeed_Z, CString *strDataShot, CString *strDataCirInter, CString *strDataGapPoint, CString *strDataVisionPoint, CString *strDataInspectDir, CString *strDataZ_Ctrl, CString *strDataWeight_Ratio);

	void DisplayList_Point(int nDataCount, CString *strDisp_X_Pos, CString *strDisp_Y_Pos, CString *strDisp_Z_Pos,
							 CString *strDisp_X_Speed, CString *strDisp_Y_Speed, CString *strDisp_Z_Speed, CString *strDispEnablePoint, CString *strDelay_Time, CString strDisp_AfterPullUpZ);

	void SaveRecipeData();

// 	CReportCtrl m_ctrlGapListTeach;
	CComboBox m_comboPatternNo;
//	afx_msg void OnDeltaposSpinPatternNum(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnCbnSelchangeComboPatternNo();
//	afx_msg void OnEnChangeEditDispTestCopyFrom();
//	afx_msg void OnEnChangeEditDispTestCopyTo();
	DECLARE_EVENTSINK_MAP()
//	void ClickCmdPathSet();

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	void ClickEbtnViewREditCopy();
	void ClickEbtnViewREditShift();
	void OnBnClickedCancel();
	void ClickEbtnViewREditInsert();
	void ClickEbtnViewREditDelete();
//	void ClickEbtnViewREditRefresh();
	void ClickEbtnViewREditLoad();
	void ClickEbtnViewREditSave();
	void ClickElblZshift();
	void ClickElblXshift();
	void ClickElblYshift();
	void ClickElblPatternCopyFrom();
	void ClickElblPatternCopyTo();
	void ClickElblLaserPosiX();
	void ClickElblLaserPosiY();
	void ClickElblLaserPosiZ();
	void ClickEbtnPatternNumUp();
	void ClickEbtnPatternNumDown();
	void ClickElblPathWeight();
	void ClickEbtnLaserUseEnable();
	void ClickEbtnPatternUseEnable();
};