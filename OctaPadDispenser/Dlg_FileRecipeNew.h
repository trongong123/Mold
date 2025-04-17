#pragma once

#include "Dlg_Keyboard.h"
#include "Dlg_TenKey.h"

#include "Control_ETC/3DBtnEnh/BtnEnh.h"


// CDlg_FileRecipeNew 대화 상자입니다.

class CDlg_FileRecipeNew : public CDialog
{
	DECLARE_DYNAMIC(CDlg_FileRecipeNew)

public:
	CDlg_FileRecipeNew(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_FileRecipeNew();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENU_FILE_RECIPE_CHANGE_NEW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()


public:

	virtual BOOL PreTranslateMessage(MSG* pMsg);

	CBtnEnh	m_btnRecipeName;
	CString m_strRecipeName;
	CDlg_Keyboard m_Dlg_Keyboard;

	BOOL m_bClicked_OK;		//창 종료 시, 작업자 선택정보 저장 및 전달
	BOOL m_bClicked_Cancel;	//창 종료 시, 작업자 선택정보 저장 및 전달


	DECLARE_EVENTSINK_MAP()
	void ClickEbtnRecipeNewOk();
	void ClickEbtnRecipeNewCancel();
	void ClickEbtnNewRecipeName();
	virtual BOOL OnInitDialog();
};
