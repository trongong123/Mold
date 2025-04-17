
// MainFrm.h : CMainFrame 클래스의 인터페이스
//

#pragma once

//#include "Dlg_Login.h"

#include "Dlg_HandlerHandlerEasySetting.h"
#include "Dlg_HandlerHandlerDispSetting.h"
//#include "Dlg_HandlerHandlerSetting.h"


class CMainFrame : public CFrameWnd
{
	
protected: // serialization에서만 만들어집니다.
	CMainFrame();
	DECLARE_DYNCREATE(CMainFrame)

// 특성입니다.
public:

// 작업입니다.
public:
	void AppExit();

	void DoEvents();
	void XSleep(int nDelay, BOOL *bFlag);
	void XSleep(int nDelay);

// 재정의입니다.
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

// 구현입니다.
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif


// 생성된 메시지 맵 함수
protected:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnFileRecipe();
	afx_msg void OnFileTeach();
	afx_msg void OnHandlerHandlerEasySetting();
	afx_msg void OnHandlerHandlereasydioctrl();
	afx_msg void OnHandlerHandlerDispSetting();
	afx_msg void OnOptionAlarmSetting();

	afx_msg void OnMove(int x, int y);
};


