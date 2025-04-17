#pragma once
#include "afxwin.h"
#include "cmd_up.h"
#include "afxcmn.h"
#include "Control_ETC\\Control_ReportCtrl\\ReportCtrl.h"
#include "Dlg_MessageBox.h"
#include "Dlg_FileRecipeDrawDataInput.h"

// CDlg_CameraTracingRecipe 대화 상자입니다.

class CDlg_CameraTracingRecipe : public CDialog
{
	DECLARE_DYNAMIC(CDlg_CameraTracingRecipe)

public:
	CDlg_CameraTracingRecipe(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_CameraTracingRecipe();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENU_HANDLER_CAMERA_RECIPE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:

	virtual BOOL OnInitDialog();

	CEdit m_ctrlEdtPosX;
	CEdit m_ctrlEdtPosY;

	int m_nTraceCurrentPattern;
	int m_nBeforeTracePattern;
	int m_nTraceIndex;
	BOOL m_bTeachChanged;
	int m_SelRawNo;
	CString m_strDataIn;
	int		m_nSpeed;
	double	m_dJogSpeed;

	CReportCtrl m_ctrlTraceRecipeList;
	CReportCtrl m_ctrlTraceGapList;
	CReportCtrl m_ctrlTraceVisionList;


	void DisplayTraceGapList(int nGapMax, CString *strDataPos_X, CString *strDataPos_Y);
	void DisplayTraceVisionList(int nVisionMax, CString *strDataPos_X, CString *strDataPos_Y, CString *strDataInspect_Dir);
	void DataSorting_Trace_Gap_Point(BOOL bTemp);
	void DataUpdate_Trace_Gap_Point(BOOL bTemp);
	void DataSorting_Trace_Vision_Point(BOOL bTemp);
	void DataUpdate_Trace_Vision_Point(BOOL bTemp);
	void Temp_Recipe_Make();
	void TraceRecipeList_Line(int nLineMax, CString *strDataPos_Z_First, CString *strDataPos_X, CString *strDataPos_Y, CString *strDataPos_Cir_Center_X,CString *strDataPos_Cir_Center_Y, CString *strDataPos_Cir_Angle, CString *strDataSpeed_Line, CString *strDataSpeed_Z, CString *strDataShot, CString *strDataCirInter, CString *strDataGapPoint, CString *strDataVisionPoint, CString *strDataInspectDir, CString *strDataZ_Ctrl, CString *strDataWeight_Ratio);
	void Timer_Motor_Pos_Display();
	void Timer_Recipe_Info();
	void DataUpdate_Trace_Recipe_Info(BOOL bTemp, int nPatternNum);
	virtual BOOL DestroyWindow();
	CEdit m_ctrlEdtTracingCmdPosX;
	CEdit m_ctrlEdtTracingCmdPosY;
	afx_msg void OnBnClickedBtnPosMove();


	DECLARE_EVENTSINK_MAP()
	void MouseDownCmdUp(short Button, short Shift, float X, float Y);
	void MouseUpCmdUp(short Button, short Shift, float X, float Y);
	void MouseDownCmdDw(short Button, short Shift, float X, float Y);
	void MouseUpCmdDw(short Button, short Shift, float X, float Y);
	void MouseDownCmdRight(short Button, short Shift, float X, float Y);
	void MouseUpCmdRight(short Button, short Shift, float X, float Y);
	void MouseDownCmdLeft(short Button, short Shift, float X, float Y);
	void MouseUpCmdLeft(short Button, short Shift, float X, float Y);
	void MouseDownCmdUpRight(short Button, short Shift, float X, float Y);
	void MouseUpCmdUpRight(short Button, short Shift, float X, float Y);
	void MouseDownCmdDwRight(short Button, short Shift, float X, float Y);
	void MouseUpCmdDwRight(short Button, short Shift, float X, float Y);
	void MouseDownCmdUpLeft(short Button, short Shift, float X, float Y);
	void MouseUpCmdUpLeft(short Button, short Shift, float X, float Y);
	void MouseDownCmdDwLeft(short Button, short Shift, float X, float Y);
	void MouseUpCmdDwLeft(short Button, short Shift, float X, float Y);
	afx_msg void OnBnClickedBtnMark1();
	afx_msg void OnBnClickedBtnMark2();
	afx_msg void OnBnClickedBtnPosSet();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnNMClickRecipeTraceDrawList(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkRecipeTraceDrawList(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBtnTraceSaveRecipe();
	afx_msg void OnBnClickedBtnTraceLoadRecipe();
	afx_msg void OnBnClickedBtnTraceRecipeLineInsert();
	afx_msg void OnBnClickedBtnTraceRecipeLineDelete();
	afx_msg void OnBnClickedOk();
	afx_msg void OnSpeed();
};
