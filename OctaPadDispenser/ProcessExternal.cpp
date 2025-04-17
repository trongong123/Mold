#include "stdafx.h"
#include "MainFrm.h"
#include "OctaPadDispenserView.h"
#include "ProcessExternal.h"
#include "Dlg_MessageBox_Alarm.h"


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CProcessExternal::CProcessExternal()
{
	m_nThreadIndex = Thread_EXTN;
	bBuzzerOn = FALSE;


	BuzzerStartTime = CTime::GetCurrentTime();
}

CProcessExternal::~CProcessExternal()
{
}

//////////////////////////////////////////////////////////////////////
// Thread define
//////////////////////////////////////////////////////////////////////

typedef struct tagTHREADPARAM {
	CProcessExternal *pExternal;
	CMainFrame *pFrame;
	COctaPadDispenserView *pView;
} THREADPARAM;

void OnThreadExternal(LPVOID pParam)
{
	THREADPARAM *pThreadParams	= (THREADPARAM *)pParam;
	CProcessExternal *pExternal		= pThreadParams->pExternal;
	CMainFrame *pFrame			= pThreadParams->pFrame;
	COctaPadDispenserView *pView		= pThreadParams->pView;
	delete []pThreadParams;


	HRESULT hr;
	hr = CoInitialize(NULL);
	if (FAILED(hr))
	{
		AfxMessageBox (_T("CoInitialize Failed"));
		return ;
	}

	while(!ThreadData[pExternal->m_nThreadIndex].ExitFlag)
	{
		pExternal->Processing(pView);
		Sleep(50);
	}
}

void CProcessExternal::run_thread()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	THREADPARAM *pThreadParam = new THREADPARAM;
	pThreadParam->pExternal = this;
	pThreadParam->pFrame = pFrame;
	pThreadParam->pView = pView;

	ThreadData[m_nThreadIndex].ExitFlag = FALSE;

	m_pThread = AfxBeginThread((AFX_THREADPROC)OnThreadExternal, pThreadParam);
}

void CProcessExternal::kill_thread()
{
	ThreadData[m_nThreadIndex].ExitFlag = TRUE;

	DWORD dwReturn;
	if(m_pThread != NULL) {
		HANDLE hThread = m_pThread->m_hThread;
		dwReturn = ::WaitForSingleObject(hThread, 1000);

		if(dwReturn == WAIT_OBJECT_0)
		{
			TRACE("THREAD EXIT\n");
		}
		else if(dwReturn==WAIT_TIMEOUT)
		{
			TerminateThread(hThread,0);
		}
		m_pThread = NULL;
	}
}

void CProcessExternal::Processing(void *pParentWnd)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pParentWnd;

	switch(ThreadData[m_nThreadIndex].nJobStep)
	{
	case STEP_IDLE:
		{
			if (bBuzzerOn == TRUE)
			{
				Processing_BuzzerTimeOverCheck();
			}
		}
		Sleep(10);
		break;

	case STEP_ERROR:
		{
			g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);
			g_prcMain.m_bEQ_Running = FALSE;

			// 특별한 기능이 없으므로 바로 재가동
			ThreadData[Thread_EXTN].nJobStep = STEP_IDLE;
		}
		Sleep(300);
		break;

	default:
		Sleep(300);
		break;
	}
}

void CProcessExternal::Processing_BuzzerTimeOverCheck()
{
	CTime CurrentTime;

// 	CurrentTime = CTime::GetCurrentTime();
// 	if((CurrentTime - BuzzerStartTime) > g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode.BUZZER_TIME)
// 	{
// 		bBuzzerOn = FALSE;
// 		g_pDevice_Part->TowerLampControl(BUZZER_STOP);
// 	}

	return;
}

