#include "stdafx.h"
#include "MainFrm.h"
#include "OctaPadDispenserView.h"
#include "ProcessMain.h"
#include "Dlg_MessageBox_Alarm.h"


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CProcessMain::CProcessMain()
{
	m_bTrayReadyPosi = FALSE;
	m_bDualStartBtnClicked = FALSE;
	m_bTrayChangeBtnClicked = FALSE;
	m_bTrayChangeManual = FALSE;
	m_bStartBtnClicked = FALSE;
	m_bStopBtnClicked = FALSE;
	m_bMeasureBtnClicked = FALSE;
	m_bNozzleCleanBtnClicked = FALSE;
	m_bDummyDispBtnClicked = FALSE;

	// 도포 리페어를 위한, 도포 작업 완료 정보 저장 변수
	for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		for(int j=0; j<100; j++)
		{
			bDispDone[iHeadNo][j] = FALSE;		
		}
	}

	m_bDispensingComplete = FALSE;

	m_nUsedHead = HEAD_MAX;
	m_bTransWait = FALSE;
	m_nPatNo = 0;
	m_bLoadWaitingStop = FALSE;
	m_nGapMeasurePoint = 0;
	m_dwWorkStartTactTime = 0;
	m_bFirstStart = TRUE;
	m_bAutoDlg = TRUE;
	m_dwIdleTimeStart = 0;
	m_dIdleTimeCur = 0.0;
	m_nRunMode = 0;


	//Balance 변수
	m_nMeasureHead = HEAD_A;
	nBalanceStableCnt = 0;
	m_dFirstData = 0;
	m_dSecondData = 0;
	m_dRecentData = 0;
	m_bBalanceStableFirstflag = FALSE;
	m_bBalanceStableSecondflag = FALSE;
	TimerOver = FALSE;
	nTimerCount = 0;
	bBalRuning = FALSE;
	bAdjust = FALSE;
	//ExitFlag = TRUE;
	m_bMesuredDataDisplayEnable = FALSE;
	m_bMesuredDataSaveCompleted = FALSE;

	nLoopCount = 0;
	nDataSpecInCount = 0;	
	for(int i = 0; i < BALANCE_COUNT; i++)
	{
		m_dCurrentData[i] = 0.0;
		m_dPreviousData[i] = 0.0;
	}

	bStepMode = FALSE; //연속운전
	bExchangeMode = TRUE; //Exchange

	bManualClean = FALSE;
	bLaserAlarmDisplay = FALSE;
	bPreviousCleanJob = 0;

	bDummyDisp_AutoStart = FALSE;
	bDummyDisp_Manual = FALSE;	// 메뉴얼 더미 토출일 경우 지그 감지 안함.
	bDummyDisp_Idle = FALSE;

	bAutoMeasure = FALSE;

	bGridView = TRUE;
	bTactTimeApply = FALSE;

	for(int i = 0; i < NOZZLE_MAX; i++)
	{
		nJigStatus[i] = 1;
		m_bUseHeadSelect[i] = FALSE;
		m_bAutoAlarm[i] = FALSE;
		m_bUse_or_Not[i] = TRUE;
		m_bDisp_On_Off[i] = TRUE;
		m_bStatusInit[i] = FALSE;

		m_bHeadError[i] = FALSE;
		m_bBalanceSpecOK[i] = FALSE;
	}
	m_nDispensingHeadNo = 0;

	m_bEQ_Running = FALSE;
	bBuzzerInit = TRUE;

	m_nNiddleCleanCount = 0;
	m_nNiddleShiftCount = 0;

	StartTime = CTime::GetCurrentTime();
}

CProcessMain::~CProcessMain()
{
}

//////////////////////////////////////////////////////////////////////
// Thread define
//////////////////////////////////////////////////////////////////////

typedef struct tagTHREADPARAM {
	CProcessMain *pMain;
	CMainFrame *pFrame;
	COctaPadDispenserView *pView;
} THREADPARAM;

void OnThreadMain(LPVOID pParam)
{
	THREADPARAM *pThreadParams	= (THREADPARAM *)pParam;
	CProcessMain *pMain			= pThreadParams->pMain;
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

	while(!ThreadData[pMain->m_nThreadIndex].ExitFlag)
	{
		pMain->Processing(pView);
		Sleep(5);
	}
}

void CProcessMain::run_thread()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	THREADPARAM *pThreadParam = new THREADPARAM;
	pThreadParam->pMain = this;
	pThreadParam->pFrame = pFrame;
	pThreadParam->pView = pView;

	ThreadData[m_nThreadIndex].ExitFlag = FALSE;

	m_pThread = AfxBeginThread((AFX_THREADPROC)OnThreadMain, pThreadParam);
}

void CProcessMain::kill_thread()
{
	ThreadData[m_nThreadIndex].ExitFlag = TRUE;

	DWORD dwReturn;
	if(m_pThread != NULL) 
	{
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


void CProcessMain::Processing(void *pParentWnd)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pParentWnd;

	CString strTemp = _T("");

	switch(ThreadData[m_nThreadIndex].nJobStep)
	{
	case STEP_IDLE:
		{
			//////////////////////////////////////////////////////////////////////////
			// NoteBook 옵션 체크
			if (g_pDevice_UserData->m_TesterSystemOption.bTestNotePC == TRUE)
			{	break;	}

			UpdateTrayStatus();

			//g_prcMain.m_bEQ_Running = FALSE;
		
			// 상태표시
//			pView->Func_MC_ResultDisplay(ALIGNCENTER, LIGHTGRAY, "IDLE");

			//////////////////////////////////////////////////////////////////////////

			if(g_prcMain.m_bAutoDlg == TRUE) //Auto 화면에서만 동작 되게...//Auto Mode에서만 동작되게...OP Start 버튼)
			{
				//////////////////////////////////////////////////////////////////////////
				// Stop 스위치 입력 체크
// 				if( (g_prcMain.m_bStopBtnClicked == TRUE) || (g_pDevice_Dio->Dio_InBitRead(IN_SW_STOP) == TRUE) )
// 				//Jig Clamp 조건도 넣어야하나?//
// 				{
// //					g_prcMain.m_bStopBtnClicked = FALSE;
// //jjseo Stop Event 주석
// 					g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);
// 
// 				}
				//////////////////////////////////////////////////////////////////////////

				//////////////////////////////////////////////////////////////////////////
				// Start 스위치 입력 체크		// 동작 없이 입력 변수만 변경해줌.
				if(		(g_pDevice_Dio->Dio_InBitRead(IN_SW_OP_START) == TRUE)//Jig Clamp 조건도 넣어야하나?//
					||	(g_prcMain.m_bStartBtnClicked == TRUE)	)
				{
					g_prcMain.m_bStartBtnClicked = FALSE;
					
					//220608 smkang HOME CHECK 구문 추가
					BOOL bRet = TRUE;
					for(int iAxisNo = 0; iAxisNo < AXIS_CNT_ALL; iAxisNo++)
					{
						if(g_bflagProcessOrg[iAxisNo] == FALSE)
						{	bRet = FALSE;	}
					}
					if(bRet == FALSE)
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Not Origin Error"));
						strTemp.Format(_T("Not Origin Error"));
						pView->ShortMsgDisplay(strTemp);

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Not Origin Error."), FALSE, FALSE, FALSE, TRUE, 0.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
						break;
					}

					int nErrorCount = 0;
					//Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
					for(int i = 0; i < NOZZLE_MAX; i++)
					{
						if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
						{
							if(g_prcMain.m_bUse_or_Not[i] == TRUE)
							{
								for(int j = 0; j < 4; j++)
								{
									if(g_prcMain.bCalibrationComplete[i][j] == FALSE)
									{
										nErrorCount++;
									}
								}
							}
						}
					}


					if(g_prcMain.m_nRunMode != RUN_DRY)
					{
						//nErrorCount = 0;
						if(nErrorCount != 0)
						{
							g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Calibration Error, Please Excute Calibration Job"));
							strTemp.Format(_T("Calibration Error, Please Excute Calibration Job"));
							pView->ShortMsgDisplay(strTemp);

							CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
							Dlg_MSG_Alarm.Set_MB_Param(_T("Calibration Error, Please Excute Calibration Job"), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
							Dlg_MSG_Alarm.DoModal();


							// 에러 처리하고 장비 멈춤.
							ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
							break;							
						}
					}

					if((g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_1] == FALSE) && (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_2] == FALSE)
						&& (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_3] == FALSE) && (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_4] == FALSE))
					{
						//선택된 Head가 없다.//
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("No head selected, Select HEAD on the recipe setup screen."));
						strTemp.Format(_T("No head selected, Select HEAD on the recipe setup screen."));
						pView->ShortMsgDisplay(strTemp);

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("No head selected, Select HEAD on the recipe setup screen."), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
						Dlg_MSG_Alarm.DoModal();


						// 에러 처리하고 장비 멈춤.
						ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
						break;							
					}

					g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_WORKING_READY);

				}

				// Dual Start 
				if((g_pDevice_Dio->Dio_OutBitRead(OUT_SW_LEFT_START) == TRUE) || (g_pDevice_Dio->Dio_OutBitRead(OUT_SW_RIGHT_START) == TRUE))
				{
					if(( g_pDevice_Dio->Dio_InBitRead(IN_SW_LEFT_START) == TRUE ) || ( g_pDevice_Dio->Dio_InBitRead(IN_SW_RIGHT_START) == TRUE ))
					{ 
						g_pDevice_LogCtrl->SaveLog(LOG_EVENT, ThreadData[m_nThreadIndex].nJobStep, _T("======================================================================================"));
						g_pDevice_LogCtrl->SaveLog(LOG_EVENT, ThreadData[m_nThreadIndex].nJobStep, _T("IN_SW_START Bit On"));
						
						////Recipe 변경/노즐 교체 후 Calibration 작업을 안했을 경우 알람 발생 시키기 위해...//
						//for(int i = 0; i < NOZZLE_MAX; i++)
						//{
						//	if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[i] == TRUE)
						//	{
						//		if(g_prcMain.m_bUse_or_Not[i] == TRUE)
						//		{
						//			for(int j = 0; j < 4; j++)
						//			{
						//				if(g_prcMain.bCalibrationComplete[i][j] == FALSE)
						//				{
						//					g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Calibration Error, Please Excute Calibration Job"));
						//					strTemp.Format(_T("Calibration Error, Please Excute Calibration Job"));
						//					pView->ShortMsgDisplay(strTemp);

						//					// 에러 처리하고 장비 멈춤.
						//					ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
						//					break;							
						//				}
						//			}
						//		}
						//	}
						//}

						//if((g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_1] == FALSE) && (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_2] == FALSE)
						//	&& (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_3] == FALSE) && (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_4] == FALSE))
						//{
						//	//선택된 Head가 없다.//
						//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("No head selected, Select HEAD on the recipe setup screen."));
						//	strTemp.Format(_T("No head selected, Select HEAD on the recipe setup screen."));
						//	pView->ShortMsgDisplay(strTemp);

						//	// 에러 처리하고 장비 멈춤.
						//	ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
						//	break;							
						//}

						if(Func_MC_DualStartBtnClicked() == TRUE)
						{
							//if(Processing_Start(pParentWnd) == FALSE)
							//{
							//}
						}
						pFrame->XSleep(300);
					}
				}				
			}

			if(		(ThreadData[Thread_DISP].nJobStep == STEP_IDLE)
				||	(ThreadData[Thread_DISP].nJobStep == DISP_TRAY_CHANGE_PROCESS_DONE_WAIT_START)	)
			{
				if(g_prcMain.m_bStopBtnClicked == TRUE || g_pDevice_Dio->Dio_InBitRead(IN_SW_STOP) == TRUE)
				{
					g_prcMain.m_bStopBtnClicked = FALSE;
					//g_pDevice_Part->TowerLampControl(LAMP_STOP);
					g_prcMain.m_bLoadWaitingStop = TRUE;
					//g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_TRAY_CHANGE);
					g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);

					pView->Func_MC_ResultDisplay(ALIGNCENTER, LIGHTGRAY, "IDLE");
				}

				if(g_prcMain.m_bTrayChangeBtnClicked == TRUE)
				{
					g_prcMain.m_bTrayChangeBtnClicked = FALSE;
					g_prcMain.m_bTrayChangeManual = TRUE;
					g_prcMain.bTactTimeApply = FALSE;

					if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));		
						strTemp.Format(_T("Door Open Error"));

						pView->ShortMsgDisplay(strTemp);

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						// 에러 처리하고 장비 멈춤.
						ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
						break;
					}

					if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR))
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Area Sensor Check Error!"));		
						strTemp.Format(_T("Area Sensor Check Error!"));

						pView->ShortMsgDisplay(strTemp);

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Area Sensor Check Error!"), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						// 에러 처리하고 장비 멈춤.
						ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
						break;
					}

					if (!g_pDevice_Part->Check_EMS_Switch())
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"));		
						strTemp.Format(_T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"));

						pView->ShortMsgDisplay(strTemp);

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						// 에러 처리하고 장비 멈춤.
						ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
						break;
					}

//					g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_RUN);	
					ThreadData[Thread_DISP].nJobStep = DISP_TRAY_CHANGE_PROCESS_START;
					break;
				}

				//Dummy Dispensing
				//CIPG 본딩기 // 구현 필요...더미 디스펜싱
				if(g_prcMain.m_bDummyDispBtnClicked == TRUE)
				{
					g_prcMain.m_bDummyDispBtnClicked = FALSE;
					g_prcMain.bDummyDisp_AutoStart = FALSE;
					g_prcMain.bDummyDisp_Idle = FALSE;

					if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));		
						strTemp.Format(_T("Door Open Error"));

						pView->ShortMsgDisplay(strTemp);

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						// 에러 처리하고 장비 멈춤.
						ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
						break;
					}

					if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR))
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Area Sensor Check Error!"));		
						strTemp.Format(_T("Area Sensor Check Error!"));

						pView->ShortMsgDisplay(strTemp);

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Area Sensor Check Error!"), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						// 에러 처리하고 장비 멈춤.
						ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
						break;
					}

					if (!g_pDevice_Part->Check_EMS_Switch())
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"));		
						strTemp.Format(_T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"));

						pView->ShortMsgDisplay(strTemp);
						
						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						// 에러 처리하고 장비 멈춤.
						ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
						break;
					}

					// 상태표시
					pView->Func_MC_ResultDisplay(ALIGNCENTER, YELLOW, "WORK");

					g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_RUN);	
					ThreadData[Thread_DISP].nJobStep = DISP_DUMMY_DISP_MOVE_START;
					break;
				}

				if(g_prcMain.m_bDualStartBtnClicked == TRUE)
				{
					if(Processing_Start(pParentWnd) == FALSE)
					{
					}
				}
			}

			// Tray change, 완료 후
			if(ThreadData[Thread_DISP].nJobStep == DISP_TRAY_CHANGE_PROCESS_DONE_WAIT_START) //DISP_TRAY_CHANGE_PROCESS_DONE_WAIT_START
			{
				if(g_prcMain.m_bAutoDlg == TRUE) 
				{
					//여기서 Auto Idle 조건 검사 하자//
					if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bDummyDispIdle == TRUE)
					{
						//idle time 확인//
						g_prcMain.m_dIdleTimeCur = ( 0.001 * (GetTickCount() - g_prcMain.m_dwIdleTimeStart) );

						if(m_dIdleTimeCur > g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dDummyDispWaitTime_Idle*60)
						{
							// Start 상태일 경우만 퍼징
							if(g_pDevice_Dio->Dio_OutBitRead(OUT_SW_OP_START) == FALSE)
							{
								g_prcMain.m_dwIdleTimeStart = GetTickCount();
							}
							else
							{
								//Dummy Dispensing Job
								if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
								{
									g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));		
									strTemp.Format(_T("Door Open Error"));

									pView->ShortMsgDisplay(strTemp);

									CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
									Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
									Dlg_MSG_Alarm.DoModal();

									// 에러 처리하고 장비 멈춤.
									ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
									break;
								}

								if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR_NO_SKIP))
								{
									g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Area Sensor Check Error!"));		
									strTemp.Format(_T("Area Sensor Check Error!"));

									pView->ShortMsgDisplay(strTemp);

									CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
									Dlg_MSG_Alarm.Set_MB_Param(_T("Area Sensor Check Error!"), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
									Dlg_MSG_Alarm.DoModal();

									// 에러 처리하고 장비 멈춤.
									ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
									break;
								}

								if (!g_pDevice_Part->Check_EMS_Switch())
								{
									g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"));		
									strTemp.Format(_T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"));

									pView->ShortMsgDisplay(strTemp);

									CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
									Dlg_MSG_Alarm.Set_MB_Param(_T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
									Dlg_MSG_Alarm.DoModal();

									// 에러 처리하고 장비 멈춤.
									ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
									break;
								}

								//Dummy Dispensing Job
								g_prcMain.bDummyDisp_Idle = TRUE;
								g_prcMain.bDummyDisp_AutoStart = FALSE;

								// 상태표시
								pView->Func_MC_ResultDisplay(ALIGNCENTER, YELLOW, "WORK");

								g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_RUN);	
								ThreadData[Thread_DISP].nJobStep =  DISP_DUMMY_DISP_MOVE_START;
								break;
							}
						}
					}
				}
				else
				{
					if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bDummyDispIdle == TRUE)
					{
						//idle time start (CIPG)
						g_prcMain.m_dwIdleTimeStart = GetTickCount();

	//					g_prcMain.m_dwIdleTimeStart = 0;
					}
				}

				if(g_prcMain.m_bDualStartBtnClicked == TRUE)
				{		
//					if((g_pDevice_Dio->Dio_OutBitRead(OUT_SW_LEFT_START) == TRUE) || (g_pDevice_Dio->Dio_OutBitRead(OUT_SW_RIGHT_START) == TRUE))
//					{
//						if(( g_pDevice_Dio->Dio_InBitRead(IN_SW_LEFT_START) == TRUE ) || ( g_pDevice_Dio->Dio_InBitRead(IN_SW_RIGHT_START) == TRUE ))
						{ 
							if(Processing_Start(pParentWnd) == FALSE)
							{
							}
							break;	
						}
//					}
				}
			}

			// Disp 완료
			// 작업 정상일 경우, Nozzle Clean 동작 시작, 정상적인 Pass 처리 진행
			if( ThreadData[Thread_DISP].nJobStep == DISP_INSPECT_DROP_DONE_WAIT_END )
			{
				if(g_prcMain.m_bTrayChangeBtnClicked == TRUE)
				{
					if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));		
						strTemp.Format(_T("Door Open Error"));

						pView->ShortMsgDisplay(strTemp);

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						// 에러 처리하고 장비 멈춤.
						ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
						break;
					}

					if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR))
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Area Sensor Check Error!"));		
						strTemp.Format(_T("Area Sensor Check Error!"));

						pView->ShortMsgDisplay(strTemp);

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Area Sensor Check Error!"), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						// 에러 처리하고 장비 멈춤.
						ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
						break;
					}

					if (!g_pDevice_Part->Check_EMS_Switch())
					{
						g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"));		
						strTemp.Format(_T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"));

						pView->ShortMsgDisplay(strTemp);

						CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
						Dlg_MSG_Alarm.Set_MB_Param(_T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
						Dlg_MSG_Alarm.DoModal();

						// 에러 처리하고 장비 멈춤.
						ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
						break;
					}

					g_prcMain.m_bTrayChangeBtnClicked = FALSE;
					g_prcMain.m_bTrayChangeManual = TRUE;
					g_prcMain.bTactTimeApply = FALSE;
//					g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_RUN);	
					ThreadData[Thread_DISP].nJobStep = DISP_TRAY_CHANGE_PROCESS_START;
					break;
				}

				break;
			}
			/////////////////////////////////

			// Dispensing 작업 불량일 경우
// 			if( ThreadData[Thread_DISP].nJobStep == DISP_FAIL_ENDING)
// 			{
// 				// aging mode 인 경우 
// 				if( g_pDevice_UserData->m_TesterSystemOption.bAgingModeEnable == TRUE)
// 				{
// 					ThreadData[Thread_DISP].nJobStep = DISP_INSPECT_DROP_DONE_WAIT_END;	
// 					pFrame->XSleep(2000);
// 				}
// 				// aging mode 가 아닌 경우.
// 				else
// 				{
// 					// 에러 처리하고 장비 멈춤.
// 					ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
// 					break;
// 				}
// 				break;
// 			}
		}
		break;

	// 정리 동작을 진행 한다.
	case DISP_MAIN_SEQUENCE_END_WAIT_START:
		ThreadData[m_nThreadIndex].nJobStep = STEP_IDLE;	
		break;

		// 사용 안함?
	case STEP_ERROR:
		{
			pFrame->XSleep(20);
		}
		break;
		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


	default:
		pFrame->XSleep(200);
		break;
	}
}


BOOL CProcessMain::Func_MC_HomeBtnClicked()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	/////////////////////////////////////////////////////////////////////////////////////////////////
	g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_HOME, "---------------------------------------------------");
	g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_HOME, _T("Click Initial-All Motor Init by User"));	
	pView->ShortMsgDisplay(_T("Click Initial-All Motor Init by User"));	

	//////////////////////////////////////////////////////////////////////////
	g_pDevice_LogCtrl->SaveLog(LOG_USER, STEP_HOME, _T("Start Checking for Machine run state"));
	pView->ShortMsgDisplay(_T("Start Checking for Machine run state"));

	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_HOME, _T("Machine Error."));
		pView->ShortMsgDisplay(_T("Machine Error."));
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Machine Error.(Please Reset Error"), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return FALSE;
	}

	//if(ThreadData[Thread_DISP].nJobStep != STEP_IDLE)
	// 원점 다시 잡을 경우 에러 발생
	if( (ThreadData[Thread_DISP].nJobStep != STEP_IDLE)
		&& (ThreadData[Thread_DISP].nJobStep != DISP_TRAY_CHANGE_PROCESS_DONE_WAIT_START) )
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_HOME, _T("Machine is running."));
		pView->ShortMsgDisplay(_T("Machine is running."));
		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Machine is running."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();
		return FALSE;
	}

	//////////////////////////////////////////////////////////////////////////

	CString str = _T("");
	int ret = -1;

	ThreadData[Thread_DISP].nJobStep = STEP_IDLE;

	pView->Func_MC_ResultDisplay(ALIGNCENTER, YELLOW, "Start HOME Searching");
	
//	pView->ButtonActivation(FALSE);
	
	if(pView->Processing_Home() == TRUE)
	{
		// 상태표시
		pView->Func_MC_ResultDisplay(ALIGNCENTER, LIGHTGRAY, "IDLE");
		return TRUE;
	}
	else
	{
		// 상태표시
		pView->Func_MC_ResultDisplay(ALIGNCENTER, MIDRED, "ERROR");
		return FALSE;
	}
	
//	pView->ButtonActivation(TRUE);
}

BOOL CProcessMain::Func_MC_DualStartBtnClicked()
{
	if (g_pDevice_UserData->m_TesterSystemOption.bTestNotePC == TRUE)   
	{	return FALSE;	}

	for(int iNozzleNo = 0; iNozzleNo < NOZZLE_MAX; iNozzleNo++)
	{
		if(g_bflagProcessOrg[iNozzleNo] == FALSE)
		{
			return FALSE;
		}
	}

	if(m_bDualStartBtnClicked == TRUE)
	{	return TRUE;	}

//	if(ThreadData[Thread_DISP].nJobStep != DISP_TRAY_CHANGE_PROCESS_DONE_WAIT_START)  //DISP_TRAY_CHANGE_PROCESS_DONE_WAIT_START
//	{	return FALSE;	}


	////////////////////////////////////////////////////////////////
	// Thread 상태 확인
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		CString str;
		str.Format(_T("DISP : Thread Status Error"));
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, ThreadData[m_nThreadIndex].nJobStep, str);
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(str);

		return FALSE;
	}

	m_bDualStartBtnClicked = TRUE;

	return TRUE;
}

BOOL CProcessMain::Func_MC_TrayChangeBtnClicked()
{
	if(m_bTrayChangeBtnClicked == TRUE)
	{	return TRUE;	}

	CString str;

	////////////////////////////////////////////////////////////////
	// Thread 상태 확인
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		str.Format(_T("DISP : Thread Status Error"));
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, ThreadData[m_nThreadIndex].nJobStep, str);
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(str);

		return FALSE;
	}

	// 수정일자 201602017 // 수정자 : 유건길S // 수정내용 : TowerLamp 작동 Time 추가
	g_pDevice_Part->TowerLampControl(LAMP_ALL_OFF);

	//g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_TRAY_CHANGE);	
	m_bTrayChangeBtnClicked = TRUE;

	return TRUE;
}

BOOL CProcessMain::Func_MC_MeasureBtnClicked()
{
	if(m_bMeasureBtnClicked == TRUE)
	{	return TRUE;	}

	CString str;

	////////////////////////////////////////////////////////////////
	// Thread 상태 확인
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		str.Format(_T("DISP : Thread Status Error"));
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, ThreadData[m_nThreadIndex].nJobStep, str);
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(str);

		return FALSE;
	}

	m_bMeasureBtnClicked = TRUE;
	g_prcMain.bAutoMeasure = FALSE;

	return TRUE;
}

BOOL CProcessMain::Func_MC_NozzleCleanBtnClicked()
{
	if(m_bNozzleCleanBtnClicked == TRUE)
	{	return TRUE;	}

	CString str;

	////////////////////////////////////////////////////////////////
	// Thread 상태 확인
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		str.Format(_T("DISP : Thread Status Error"));
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, ThreadData[m_nThreadIndex].nJobStep, str);
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(str);

		return FALSE;
	}

	m_bNozzleCleanBtnClicked = TRUE;

	return TRUE;
}

BOOL CProcessMain::Func_MC_Dummy_Disp_BtnClicked()
{
	if(m_bDummyDispBtnClicked == TRUE)
	{	return TRUE;	}

	CString str;

	////////////////////////////////////////////////////////////////
	// Thread 상태 확인
	if(ThreadData[Thread_DISP].nJobStep == STEP_ERROR)
	{
		str.Format(_T("DISP : Thread Status Error"));
		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, ThreadData[m_nThreadIndex].nJobStep, str);
		((COctaPadDispenserView*)g_ptrView)->ShortMsgDisplay(str);

		return FALSE;
	}

	g_prcMain.bDummyDisp_Manual = TRUE;	// 메뉴얼 더미 토출일 경우 지그 감지 안함.

	m_bDummyDispBtnClicked = TRUE;

	return TRUE;
}

BOOL CProcessMain::UpdateTrayStatus()
{
	m_bTrayReadyPosi = TRUE;

	return TRUE;
}

BOOL CProcessMain::Processing_Start(void *pParentWnd)
{
	//CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pParentWnd;

	CString strTemp = _T("");

	if (g_pDevice_Part->CheckDoorInterlock() == FALSE)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Door Open Error"));		
		strTemp.Format(_T("Door Open Error"));

		pView->ShortMsgDisplay(strTemp);

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Door Open Error."), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		// 에러 처리하고 장비 멈춤.
		ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
		return FALSE;
	}

	if (!g_pDevice_Part->CheckInterlock(INTERLOCK_DIO_AREASENSOR))
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Area Sensor Check Error!"));		
		strTemp.Format(_T("Area Sensor Check Error!"));

		pView->ShortMsgDisplay(strTemp);

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Area Sensor Check Error!"), FALSE, FALSE, TRUE, FALSE, 1.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		// 에러 처리하고 장비 멈춤.
		ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
		return FALSE;
	}

	if (!g_pDevice_Part->Check_EMS_Switch())
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"));		
		strTemp.Format(_T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"));

		pView->ShortMsgDisplay(strTemp);

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Please Check EQ Circuit Status. (EMS, Servo Power, Control Power)"), FALSE, FALSE, TRUE, FALSE, 3.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		// 에러 처리하고 장비 멈춤.
		ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
		return FALSE;
	}

	g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_WORKING_READY);
	
	if( (g_prcMain.m_bStopBtnClicked == TRUE) || (g_pDevice_Dio->Dio_InBitRead(IN_SW_STOP) == TRUE) )
	//Jig Clamp 조건도 넣어야하나?//
	{
		g_prcMain.m_bStopBtnClicked = FALSE;
		g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);
		g_prcMain.m_bDualStartBtnClicked = FALSE;
	}
					
	if(g_prcMain.m_bDispensingComplete == TRUE)
	{
		g_prcMain.m_bDualStartBtnClicked = FALSE;

		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("Please remove the product."));		
		strTemp.Format(_T("Please remove the product."));

		pView->ShortMsgDisplay(strTemp);

		g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_STOP);

		CDlg_MessageBox_Alarm Dlg_MSG_Alarm;
		Dlg_MSG_Alarm.Set_MB_Param(_T("Please remove the product.!"), FALSE, FALSE, TRUE, FALSE, 0.0, 0.0);
		Dlg_MSG_Alarm.DoModal();

		// 에러 처리하고 장비 멈춤.
		ThreadData[Thread_DISP].nJobStep = STEP_ERROR;
		return FALSE;
	}
	g_pDevice_LogCtrl->SaveLog(LOG_EVENT, ThreadData[m_nThreadIndex].nJobStep, _T("AUTO : Process Start "));

	g_prcMain.m_bDualStartBtnClicked = FALSE;

	g_pDevice_Part->ButtonLED_Control(SWITCH_LAMP_RUN);
	g_pDevice_Part->TowerLampControl(LAMP_RUN);

	// 상태표시
	pView->Func_MC_ResultDisplay(ALIGNCENTER, YELLOW, "WORK");

// 	CString strLaserValue = "";
// 	for(int i = 0; i < NOZZLE_MAX; i++)
// 	{
// 		pView->m_ctrlLaserPoint1[i].SetCaption(strLaserValue);
// 		pView->m_ctrlLaserPoint2[i].SetCaption(strLaserValue);
// 		pView->m_ctrlLaserPoint3[i].SetCaption(strLaserValue);
// 		pView->m_ctrlLaserPoint4[i].SetCaption(strLaserValue);
// 	}

	//if(g_prcMain.m_bFirstStart == TRUE)
	//{
		g_prcMain.m_dwWorkStartTactTime = GetTickCount();
	//	g_prcMain.m_bFirstStart = FALSE;
	//}

	//by shin//2021/05.03//dry run
	if(g_prcMain.m_nRunMode == RUN_DRY)
	{
		g_prcMain.bDummyDisp_AutoStart = FALSE;
		ThreadData[Thread_DISP].nJobStep = DISP_PROCESS_START;   //DISP_PROCESS_START
	}
	else
	{
		//1초 Purging 추가//
// 		if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bDummyDispBeforeStart == TRUE && (g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nDummyDispCycle_BeforeStart <= g_prcDisp.m_nDummyDispCurCycleCnt_BeforeStart))
// 		{
// 			g_prcMain.bDummyDisp_Idle = FALSE;
// 			g_prcMain.bDummyDisp_AutoStart = TRUE;
// 			g_prcMain.bDummyDisp_Manual = FALSE;	// 메뉴얼 더미 토출일 경우 지그 감지 안함.
// 
// 			ThreadData[Thread_DISP].nJobStep = DISP_DUMMY_DISP_MOVE_START;   //DISP_PROCESS_START
// 		}
// 		else
// 		{
			g_prcMain.bDummyDisp_AutoStart = FALSE;
			g_prcMain.bDummyDisp_Manual = FALSE;	// 메뉴얼 더미 토출일 경우 지그 감지 안함.

// 			if(g_pDevice_UserData->m_TesterRecipe.Recipe_Information.bDummyDispBeforeStart == TRUE)
// 				g_prcMain.bDummyDisp_AutoStart = TRUE;

			ThreadData[Thread_DISP].nJobStep = DISP_PROCESS_START;   //DISP_PROCESS_START
// 		}	
	}

	return TRUE;
}