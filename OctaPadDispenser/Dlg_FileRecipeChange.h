#pragma once
#include "afxcmn.h"

#include "Dlg_MessageBox_Alarm.h"
#include "Dlg_MessageBox_Normal.h"

#include "grid_result.h"

// CDlg_FileRecipeChange 대화 상자입니다.

class CDlg_FileRecipeChange : public CDialog
{
	DECLARE_DYNAMIC(CDlg_FileRecipeChange)

public:
	CDlg_FileRecipeChange(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_FileRecipeChange();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_RECIPE_CHANGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()


public:
	int	m_iHeadNo;		// 현재 설정 중인 Head 번호

	// Tab Control 관련 ///////////////
	//CTabCtrl m_TabHead;
	//CBitmap BmpTabImg2, BmpTabImg3;
	//CImageList ImgList2, ImgList3;
	///////////////////////////////////

// 	CComboBox m_cbRecipeList;

	CGrid_result m_fGridRecipeList;


	int m_nChangePressure[NOZZLE_MAX];

	BOOL	UpdateRecipeData();

	// 파일 복사 
	BOOL CopyFile(CString szFrom, CString szTo);

	// 폴더 이름 바꾸기
	BOOL RenameFile(CString szFrom, CString szTo);
	
	virtual BOOL OnInitDialog();
//	afx_msg void OnCbnSelchangeComboRecipeList();
	//afx_msg void OnBnClickedBtnInspListRefresh();
//	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
//	afx_msg void OnBnClickedBtnRecipeLoad();

	afx_msg void OnBnClickedCheckHHandlerEasyDispEnable1point2shot();

	afx_msg void OnBnClickedBtnDotingInfo();
//	afx_msg void OnCbnSelchangeComboDispShapeList();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	DECLARE_EVENTSINK_MAP()
	void ClickEbtnViewRecipeListRefresh();
	void ClickEbtnViewRecipeLoad();
	void ClickEbtnViewRecipeNew();
	void ClickEbtnViewRecipeDelete();
	void ClickEbtnViewRecipeCopy();
//	void ClickElblPatternCount();
	void ClickEbtnViewRecipeRename();

	void Init_RecipeList();
	void ClickRecipeListFlexgrid();


};
