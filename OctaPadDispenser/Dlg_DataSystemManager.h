#pragma once

#include "Control_ETC/3DBtnEnh/BtnEnh.h"

#include "Dlg_DataSystemManager_DispData.h"
#include "Dlg_DataSystemManager_SysData.h"
#include "Dlg_DataSystemManager_Option.h"

#include "Dlg_MessageBox_Alarm.h"
#include "Dlg_MessageBox_Normal.h"



// CDlg_DataSystemManager 대화 상자입니다.

class CDlg_DataSystemManager : public CDialog
{
	DECLARE_DYNAMIC(CDlg_DataSystemManager)

public:
	CDlg_DataSystemManager(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_DataSystemManager();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DATA_SYSTEM_MANAGER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	DECLARE_EVENTSINK_MAP()
	void ClickEbtnDataClose();
	virtual BOOL DestroyWindow();

	CDlg_DataSystemManager_DispData* Dlg_DataSystemManager_DispData;
	CDlg_DataSystemManager_SysData* Dlg_DataSystemManager_SysData;
	CDlg_DataSystemManager_Option* Dlg_DataSystemManager_Option;


	void ClickEbtnDataSystemMngSysData();
	void ClickEbtnDataSystemMngDispData();
	void ClickEbtnDataSystemMngOption();
	void ClickEbtnDataSave();




};
