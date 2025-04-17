#pragma once

#include "Dlg_FileMechTeaching.h"
#include "Dlg_HandlerHandlerEasySetting.h"
#include "Dlg_HandlerHandlerDispSetting.h"


// CDlg_FileTeach_Select 대화 상자입니다.

class CDlg_FileTeach_Select : public CDialog
{
	DECLARE_DYNAMIC(CDlg_FileTeach_Select)

public:
	CDlg_FileTeach_Select(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_FileTeach_Select();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENU_FILE_TEACH_SELECT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	DECLARE_EVENTSINK_MAP()
	void ClickEbtnFileTeachSelectClose();
	void ClickEbtnFileTeachSelectParameter();
	void ClickEbtnFileTeachSelectPosition();
	void ClickEbtnFileTeachSelectDispCal();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};
