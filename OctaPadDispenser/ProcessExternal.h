#pragma once

class CProcessExternal
{
public:
	CProcessExternal();
	virtual ~CProcessExternal();

public:
	UINT m_nThreadIndex;

private:
	HWND m_hThread;
	CWinThread *m_pThread;

public:

	void run_thread();
	void kill_thread();
	void Processing(void *pParentWnd);

	//////////////////////////////////////////////////////////////////////////
	//  Process External Thread - Tower Lamp Buzzle Off Timer, Time Count

	BOOL bBuzzerOn;
	CTime BuzzerStartTime;
	void Processing_BuzzerTimeOverCheck();
};