#pragma once

#include "Control_ETC/3DBtnEnh/BtnEnh.h"

#include "Dlg_HandlerHandlerEasySetting.h"
#include "Dlg_HandlerHandlerDispSetting.h"
#include "Dlg_FileMechTeaching.h"
#include "Dlg_Dispensing_TEST.h"
#include "Dlg_HandlerHandlerSPDSetting.h"

// CDlg_Teach 대화 상자입니다.

class CDlg_Teach : public CDialog
{
	DECLARE_DYNAMIC(CDlg_Teach)

public:
	CDlg_Teach(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_Teach();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_TEACH };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();

	CDlg_HandlerHandlerEasySetting* Dlg_HandlerHandlerEasySetting;
	CDlg_HandlerHandlerDispSetting* Dlg_HandlerHandlerDispSetting;
	CDlg_FileMechTeaching* Dlg_FileMechTeaching;
	CDlg_Dispensing_TEST* Dlg_Dispensing_TEST;
	CDlg_HandlerHandlerSPDSetting* Dlg_HandlerHandlerSPDSetting;

	virtual BOOL DestroyWindow();
	DECLARE_EVENTSINK_MAP()
	void ClickEbtnTeachPosiSetting();
	void ClickEbtnTeachDispCal();
	void ClickEbtnTeachParamSetting();
	void ClickEbtnTeachClose();
	void ClickEbtnTeachDispWeight();
	void ClickEbtnTeachSPDSetting();

	void ClickEbtnTeach();
	void UpdateDisplayPage(UINT nIDEvent);
};
