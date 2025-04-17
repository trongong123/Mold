// Device_UserData.cpp: implementation of the CDevice_UserData class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "OctaPadDispenserView.h"

//#include "DefGlobal.h"

#include "Device_UserData.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDevice_UserData::CDevice_UserData()
{
	int i = 0, j = 0, k = 0;
	int iHeadNo = HEAD_A;

	m_TesterSystemOption.bTeaching_DoorInterlock = TRUE;
	/////////////////////////////////////////////////////////////////////////////////////////////////
	// Alarm Mode Setting
	m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.INITIALIZE_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.INITIALIZE_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.INITIALIZE_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_1 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_2 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_3 = FALSE;

	m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.RUN_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.RUN_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.RUN_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_1 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_2 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_3 = FALSE;

	m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.FINISH_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.FINISH_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.FINISH_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_1 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_2 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_3 = FALSE;

	m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.STOP_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.STOP_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.STOP_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_1 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_2 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_3 = FALSE;

	m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.EMERGENCY_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.EMERGENCY_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.EMERGENCY_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_1 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_2 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_3 = FALSE;

	m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.HOME_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.HOME_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.HOME_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_1 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_2 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_3 = FALSE;

	m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.ERROR_GREEN = FALSE;
	m_TesterTeach.Device_Alarm_Mode.ERROR_RED = FALSE;
	m_TesterTeach.Device_Alarm_Mode.ERROR_WHITE = FALSE;
	m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_1 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_2 = FALSE;
	m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_3 = FALSE;

	m_TesterTeach.Device_Alarm_Mode.BUZZER_TIME = 0;
	/////////////////////////////////////////////////////////////////////////////////////////////////

	//skip count
	for(iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		m_SkipCount[iHeadNo].m_nGapHeight = 0;

		for(i = 0; i < 100; i++)
		{
			m_SkipCount[iHeadNo].m_nGapHeightNG_Point[i] = 0;
		}
	}

	//WorkInfoData
	for(iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		m_WorkDataInfo[iHeadNo].m_nWorkCount = 0;
		m_WorkDataInfo[iHeadNo].m_nOkCount = 0;
		m_WorkDataInfo[iHeadNo].m_nNgCount = 0;
		m_WorkDataInfo[iHeadNo].m_dNgRate = 0;
		m_WorkDataInfo[iHeadNo].m_dPreTactTime = 0.0;
		m_WorkDataInfo[iHeadNo].m_dAverageTactTime = 0.0;
		m_WorkDataInfo[iHeadNo].m_dCurrentTactTime = 0.0;
	}

// 	for(iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
// 	{
// 		for(int i = 0; i < MAX_MEASURED_DATA; i++)
// 		{
// 			m_BalMeasured[iHeadNo].m_dMeasuredData[i] = 0.0f;
// 			m_BalMeasured[iHeadNo].m_dMeasuredDataDate[i] = "000000000000";		
// 			m_BalMeasured[iHeadNo].m_dAverageFlowrateData[i] =  0.0f;
// 		}
// 
// 	}

	// Laser
	for(iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		m_LaserJudgementResult[iHeadNo].result = 0.0f;
		m_LaserJudgementResult[iHeadNo].ResultCnt = 0;
		m_LaserJudgementResult[iHeadNo].Repeat = 2;
		m_LaserJudgementResult[iHeadNo].dFirstSequenceLaserResult = 0.0f;

		for(i = 0; i < GAP_MAX; i++)
		{
			m_LaserJudgementResult[iHeadNo].dGapResult[i] = 0.0f;
			m_LaserJudgementResult[iHeadNo].dPrevGapResult[i] = -999.999; //초기값
		}
	}

	for(iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		for(int nCycle = 0; nCycle < LASER_MEASURE_MAX; nCycle++)
		{
			for(int nPoint = 0; nPoint < LASER_POINT_MAX; nPoint++)
			{
				m_LaserJudgementResult[iHeadNo].dLaserMeasurement[nCycle][nPoint] = 0.0f;
			}
		}
	}

	for (i=0;i<TRAY_MAX;i++)
	{
		for(iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
		{
			m_LaserJudgementResult[iHeadNo].bOnePointLaserSucces[i] = FALSE;
		}
	}

	for (i=0;i<TRAY_MAX;i++)
	{
		for(iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
		{
			for (j=0;j<10;j++)
			{
				m_LaserJudgementResult[iHeadNo].bTenPointLaserSucces[i][j] = FALSE;
			}
		}
	}

	///////////////////////////////////////////////////////////////////////////////////////////////////
	m_TesterTeach.System_Setting.FactoryName = 0;
	m_TesterTeach.System_Setting.LogFile_Remain_Period = 100;

	m_TesterTeach.System_Setting.StopSwitchInputEnable = 0;
	m_TesterTeach.System_Setting.AutoRun_Alarm_Enable = 1; //auto run 중 alarm 발생 시킴. : 1, alarm skip : 0
	m_TesterTeach.System_Setting.Auto_Transfer_Mode = 0; //0 : Manual 투입 (Area Sensor 유효), 1 : Auto Transfer 투입 (Area Sensor 무효)
	m_TesterTeach.System_Setting.Auto_Start_Mode = 0; //0 : Manual Run start, 1 : Auto Run 시작

	m_TesterTeach.System_Setting.dJogSpeedLvl[0] = 0.01;
	m_TesterTeach.System_Setting.dJogSpeedLvl[1] = 0.5;
	m_TesterTeach.System_Setting.dJogSpeedLvl[2] = 2.0;
	m_TesterTeach.System_Setting.dJogSpeedLvl[3] = 10.0;
	m_TesterTeach.System_Setting.dJogSpeedLvl[4] = 20.0;
	m_TesterTeach.System_Setting.dJogSpeedLvl[5] = 50.0;

	//smkang 220627
	m_TesterTeach.System_Setting.bAreaSensor_Type = FALSE;
	m_TesterTeach.System_Setting.nAreaSensor_CheckCount = 100;


	m_TesterTeach.System_Setting.bUseOldPumpType = FALSE;
	///////////////////////////////////////////////////////////////////////////////////////////////////

	m_TesterRecipe.Recipe_Information.iDispShapeMode = DispShapeMode_Point;
	m_TesterRecipe.Recipe_Information.bLaserCheckEnable = TRUE;
	m_TesterRecipe.Recipe_Information.iNozzleModelNo = _1_NOZZLE;

	m_TesterRecipe.Recipe_Information.nLaser_Check_Method = LASER_MEASURE_All_POINT;

	for(iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
	{
		m_TesterRecipe.Recipe_Information.bUsedHead[iHeadNo] = FALSE;

		m_TesterRecipe.Recipe_Information.nDispPressure[iHeadNo] = 20;

// 		m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Z[iHeadNo] = 0.0f;

// 		m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[iHeadNo] = 0.0f;
		//220608 smkang
		m_TesterRecipe.Recipe_Information.dDispLowVac[iHeadNo] = -1.0f;

		//220609 smkang
		m_TesterRecipe.Recipe_Information.dDispSuckBack[iHeadNo] = -1.0f;
		//220718 smkang
		m_TesterRecipe.Recipe_Information.bDisp_On_Off[iHeadNo] = FALSE;

		g_pDevice_UserData->m_dBalanceLastValue[iHeadNo] = 0.0;
	}

	for(int i = 0; i < HEAD_MAX; i++)
	{
		m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[i] = 0.0f;
		m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[i] = 0.0f;

// 		m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_X[i] = 0.0f;
// 		m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Y[i] = 0.0f;
	}

	m_TesterRecipe.Recipe_Information.dNiddleDepth_Z = 0.0f;

	m_TesterRecipe.Recipe_Information.nTotalPatternNo = 1;
	m_TesterRecipe.Recipe_Information.nModuleCountForOneWork = 1;	// 한번 작업 할 때 생산되는 모듈 갯수 //한꺼번에 2개 이상의 모듈을 생산할 때 사용

	m_TesterRecipe.Recipe_Information.bEnableIdlePurge		= TRUE;	
	m_TesterRecipe.Recipe_Information.nIdlePurgeCount		= 1;	
	m_TesterRecipe.Recipe_Information.dIdlePurgeCycleTime	= 10.0;	

	m_TesterRecipe.Recipe_Information.bEnableVacAirCheck	= TRUE;	

	m_TesterRecipe.Recipe_Information.bDummyDispIdle = TRUE;	
	m_TesterRecipe.Recipe_Information.bUsedJigDetect = TRUE;	
	m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13 = FALSE;

	m_TesterRecipe.Recipe_Information.bEnableBarcode = TRUE;
	m_TesterRecipe.Recipe_Information.bEnableBarcodeSaveCSV = TRUE;

	m_TesterRecipe.Recipe_Information.bUsedEpoxyDetect = TRUE;

	m_TesterRecipe.Recipe_Information.bEnableSeqDoneBuzzer = FALSE;
	m_TesterRecipe.Recipe_Information.nSeqDoneBuzzerTime = 0;
	m_TesterRecipe.Recipe_Information.nSeqDoneBuzzerType = 0;

	m_TesterRecipe.Recipe_Information.bAirPurgeEnable = FALSE;	
	m_TesterRecipe.Recipe_Information.nAirPurgeCycleCount = 1;
	m_TesterRecipe.Recipe_Information.dAirPurgeTime = 1.0;

	m_TesterRecipe.Recipe_Information.bNiddleCleanEnable = FALSE;	
	m_TesterRecipe.Recipe_Information.nNiddleCleanCycleCount = 0;
	m_TesterRecipe.Recipe_Information.dNiddleCleanShiftDist = 0.0;
	m_TesterRecipe.Recipe_Information.nNiddleCleanShiftCount = 0;

	//221003 smkang
	m_TesterRecipe.Recipe_Information.bLaserMeasurementDirection = FALSE;	
	

	//220608 smkang 변수초기화
	m_TesterRecipe.Recipe_Information.nDipping_Offset_Col = 1;	
	m_TesterRecipe.Recipe_Information.nDipping_Offset_Interval = 1;	

	//220628 smkang 
	m_TesterRecipe.Recipe_Information.bDispensingVac = TRUE;	


	m_TesterRecipe.Recipe_Information.nGapCountTotal = 1;	

	m_TesterRecipe.Recipe_Information.dDummyDispWaitTime_Idle = 5.0f;
	m_TesterRecipe.Recipe_Information.dDummyDispTime_Idle = 5.0f;
	

	for(int iPatternNo = 0; iPatternNo < PATTERN_MAX; iPatternNo++)
	{
		m_TesterRecipe.Recipe_Information.dPathWeight[iPatternNo] = 0.0f;
		m_TesterRecipe.Recipe_Information.dRealPathSpeed[iPatternNo] = 0.0f;
// 		m_TesterRecipe.Recipe_Information.dGapPos_X[iPatternNo] = 0.0f;
// 		m_TesterRecipe.Recipe_Information.dGapPos_Y[iPatternNo] = 0.0f;
// 		m_TesterRecipe.Recipe_Information.dGapPos_Z[iPatternNo] = 0.0f;
		m_TesterRecipe.Recipe_Information.nPatNo_GapPoint[iPatternNo] = 0;
		m_TesterRecipe.Recipe_Information.bPatternDisable[iPatternNo] = FALSE;
	}

	for (int iGapCount = 0; iGapCount < GAP_MAX; iGapCount++)
	{
		dGap_Pos_X[iGapCount] = 0.0;
		dGap_Pos_Y[iGapCount] = 0.0;
		dGap_Pos_Z[iGapCount] = 0.0;
		bGapDisable[iGapCount] = FALSE;
	}

	for(int iPatternNo = 0; iPatternNo < PATTERN_MAX; iPatternNo++)
	{
		m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nLineCount = 1;
		m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempLineCount = 1;
		m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_ZAfterPullUp = 0.0;

		for (int iLineCount = 0; iLineCount < LINE_MAX; iLineCount++)
		{
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_Z_First[iLineCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dSpeed_Z[iLineCount] = 0.0f;

			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_X[iLineCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_Y[iLineCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dSpeed_Line[iLineCount] = 0.0f;

			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.bShot[iLineCount] = FALSE;

			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_Cir_Center_X[iLineCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_Cir_Center_Y[iLineCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dPos_Cir_Angle[iLineCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nCirInter[iLineCount] = FALSE;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nGapPoint[iLineCount] = 0;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nVisionPoint[iLineCount] = 0;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nInspectDir[iLineCount] = 0;

			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.bZ_Ctrl[iLineCount] = FALSE;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dWeight_Ratio[iLineCount] = 0.0f;

			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_Z_First[iLineCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempSpeed_Z[iLineCount] = 0.0f;

			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_X[iLineCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_Y[iLineCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempSpeed_Line[iLineCount] = 0.0f;

			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.bTempShot[iLineCount] = FALSE;

			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_Cir_Center_X[iLineCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_Cir_Center_Y[iLineCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempPos_Cir_Angle[iLineCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempCirInter[iLineCount] = FALSE;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempGapPoint[iLineCount] = 0;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempVisionPoint[iLineCount] = 0;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.nTempInspectDir[iLineCount] = 0;

			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.bTempZ_Ctrl[iLineCount] = FALSE;
			m_TesterRecipe.Head_Information[iPatternNo].Line_Data.dTempWeight_Ratio[iLineCount] = 0.0f;
		}
	}

	for(int iPatternNo = 0; iPatternNo < PATTERN_MAX; iPatternNo++)
	{
		m_TesterRecipe.Head_Information[iPatternNo].Point_Data.nDottingCount = 1;
		m_TesterRecipe.Head_Information[iPatternNo].Point_Data.dPos_ZAfterPullUp = 0.0;

		for (int iDottingCount = 0; iDottingCount < DOTTING_MAX; iDottingCount++)
		{
			m_TesterRecipe.Head_Information[iPatternNo].Point_Data.bDispEnablePoint[iDottingCount] = FALSE;

			m_TesterRecipe.Head_Information[iPatternNo].Point_Data.dPos_Z[iDottingCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Point_Data.dPos_X[iDottingCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Point_Data.dPos_Y[iDottingCount] = 0.0f;

			m_TesterRecipe.Head_Information[iPatternNo].Point_Data.dSpeed_Z[iDottingCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Point_Data.dSpeed_X[iDottingCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Point_Data.dSpeed_Y[iDottingCount] = 0.0f;

			m_TesterRecipe.Head_Information[iPatternNo].Point_Data.Delay_Time[iDottingCount] = 0.0f;

		}

		m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.nGapCount = 1;

		for (int iGapCount = 0; iGapCount < GAP_MAX; iGapCount++)
		{
			m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.dPos_X[iGapCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.dPos_Y[iGapCount] = 0.0f;
			m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.dPos_Z[iGapCount] = 0.0f;

			m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.bGapDisable[iGapCount] = FALSE;
		}
	}

	//Z_Cal 위치<- 1번 패턴 중 가강 낮은 포인트 Z좌표 //CIPG
	m_TesterRecipe.Head_Information[0].Point_Data.dPos_Cal_Bottom_Z = 0.0f;
	m_TesterRecipe.Head_Information[0].Point_Data.dSpeed_Cal_Z = 10.0f;


	/////////////////////////////////////////////////////////////////////////////////////////////////
	m_TesterTeach.Device_Setting.COMPORT_LASER = 1;
	m_TesterTeach.Device_Setting.COMPORT_BALANCE1 = 2;
	m_TesterTeach.Device_Setting.COMPORT_BALANCE2 = 3;

	m_TesterTeach.Device_Setting.COMPORT_BARCODE[0] = 5;
	m_TesterTeach.Device_Setting.COMPORT_BARCODE[1] = 6;
	m_TesterTeach.Device_Setting.COMPORT_BARCODE[2] = 7;
	m_TesterTeach.Device_Setting.COMPORT_BARCODE[3] = 8;
	///////////////////////////////////////////////////////////////////////////////////////////////////

	for(iHeadNo = 0; iHeadNo < HEAD_MAX; iHeadNo++)
	{
		m_TesterTeach.Process_Teach[iHeadNo].Laser_Start_Delay = 0.0f;
		m_TesterTeach.Process_Teach[iHeadNo].Laser_ResultMin = 0.0f;
		m_TesterTeach.Process_Teach[iHeadNo].Laser_ResultMax = 0.0f;

		m_TesterTeach.Process_Teach[iHeadNo].Disp_Down_and_Disp_Enable = FALSE;
		m_TesterTeach.Process_Teach[iHeadNo].Disp_Z_Down_End_Delay = 0.0f;
		m_TesterTeach.Process_Teach[iHeadNo].Disp_End_Delay = 0.0f;
		m_TesterTeach.Process_Teach[iHeadNo].Disp_Z_Up_End_Delay = 0.0f;
		m_TesterTeach.Process_Teach[iHeadNo].Disp_Exhaust_Time = 0.0f;
		m_TesterTeach.Process_Teach[iHeadNo].Disp_SuckBack_Time = 0.0f;
		m_TesterTeach.Process_Teach[iHeadNo].Disp_First_Shot_Wait_Time = 0;
		m_TesterTeach.Process_Teach[iHeadNo].Disp_First_Shot_Add_Percent = 0;

		m_TesterTeach.Process_Teach[iHeadNo].Disp_CDA_Time_Add_Percent = 0;

		for(int nDottingCount = 0; nDottingCount < DOTTING_MAX; nDottingCount++)
		{	m_TesterTeach.Process_Teach[iHeadNo].Disp_CDA_Time_compensated[nDottingCount] = 0.37f;		}

		m_TesterTeach.Process_Teach[iHeadNo].Dummy_Disp_Time = 10.0f;
		m_TesterTeach.Process_Teach[iHeadNo].Dummy_Sealant_Amount = 10.0f;

		m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Interval = 0;
		m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Stage_Row = 0;
		m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Stage_Col = 0;
		m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Stage_Row_Interval = 0.0f;
		m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Stage_Col_Interval = 0.0f;

		///////////////////////////////////////////////////////////////////////////////////////////////////
		m_TesterTeach.Process_Teach[iHeadNo].Disp_First_Z_Up_End_Delay = 0.0f;//  [8/29/2016 Administrator]
		m_TesterTeach.Process_Teach[iHeadNo].Sealant_Input_Amount = 5.0f;
		m_TesterTeach.Process_Teach[iHeadNo].bEnableWarningAmount = TRUE;	
		m_TesterTeach.Process_Teach[iHeadNo].Sealant_Warning_Amount = 5.0f;		
		m_TesterTeach.Process_Teach[iHeadNo].Sealant_LifeTime = 24;	
		m_TesterTeach.Process_Teach[iHeadNo].Sealant_WariningTime = 10;
		m_TesterTeach.Process_Teach[iHeadNo].Base_Nozzle_Offset = -0.2f;
		m_TesterTeach.Process_Teach[iHeadNo].Laser_PrevResultMin = 0.0f;
		m_TesterTeach.Process_Teach[iHeadNo].Laser_PrevResultMax = 0.0f;

		m_TesterTeach.Process_Teach[iHeadNo].Auto_CountReset_Time_Hour = 99; // 0~24시
		m_TesterTeach.Process_Teach[iHeadNo].Auto_CountReset_Time_Minute = 99; // 0~60분
	}

	InitializeCriticalSection(&critical_ListDataCSV);

	if(0 < m_ListDataCSV.GetCount())
	{	m_ListDataCSV.RemoveAll();	}
}

CDevice_UserData::~CDevice_UserData()
{
	DeleteCriticalSection(&critical_ListDataCSV);
}

int CDevice_UserData::HexConvert(CString strHexData)
{
	int		nCovert;

	if ( strHexData.Compare("0") > 0 && strHexData.Compare("A") < 0 )
	{
		nCovert = atoi(strHexData);
	}
	else
	{
		if		( strHexData.Compare("A") == 0 || strHexData.Compare("a") == 0 ) nCovert = 10;
		else if ( strHexData.Compare("B") == 0 || strHexData.Compare("b") == 0 ) nCovert = 11;
		else if ( strHexData.Compare("C") == 0 || strHexData.Compare("c") == 0 ) nCovert = 12;
		else if ( strHexData.Compare("D") == 0 || strHexData.Compare("d") == 0 ) nCovert = 13;
		else if ( strHexData.Compare("E") == 0 || strHexData.Compare("e") == 0 ) nCovert = 14;
		else if ( strHexData.Compare("F") == 0 || strHexData.Compare("f") == 0 ) nCovert = 15;
		else	nCovert = 0;
	}

	return nCovert;
}

//	Hex 값(0x0...0000)을 10진수로 변환한다. // Byte 단위로 전체의 순서를 바꾼다.
//	0x**** 형식으로 입력  // 4자리까지만 입력, 0xFFFF 
//	unsigned short : 0 to 65535 // short : -32768 to +32767
//	unsigned short 이상으로 리턴 받아야 함.
long CDevice_UserData::HexToVal(CString lData)
{
	int			dLen = 0, dCount = 0;
	int			dRepeat = 0;
	int			dFirst = 0, dSecond = 0;
	long		dTotal = 0;

	lData.Delete(0, 2);	// 0x 삭제 

	// 문자열 길이가 홀수 일경우 짝수로 작업한다.
	dLen = lData.GetLength();
	if ( (dLen % 2) == 1 )
	{
		dLen += 1;
		lData.Insert(0, "0");
	}

	dRepeat = 0;
	dTotal = 0;
	for ( dCount = dLen; dCount > 0; dCount -= 2 )
	{
		dFirst = HexConvert(lData.Mid(dCount-2,1));
		dSecond = HexConvert(lData.Mid(dCount-1,1));

		dTotal = (long)(dTotal + dFirst * powf(16, (float)(dRepeat+1)) + dSecond * powf(16, (float)dRepeat));
		dRepeat += 2;
	}
	return dTotal;	
}

double CDevice_UserData::Convert_roundXL(double x, int digits) 
{
	char format[5 + 1] = "%.";
	char temp[2 + 1];
	char result[500 + 1];

	if (digits > 99) digits = 99; // 자릿수가 너무 크면 제한

	///////////////////////////////////////////////////////////
	// sprintf 에서 사용할 "형식 지정자" 문자열 만들기
	// 소수점 몇째 자리까지 나타낼 것인가 하는 것
	_itoa_s(digits, temp, 10);						// 자릿수인 digits 를 10진수로, 문자열 temp 로 변환

	strcat_s(format, temp); strcat_s(format, "f");	// "%.3f" 이런 식으로 형식 지정자 생성

	///////////////////////////////////////////////////////////
	// 본격적인 반올림 작업 시작
	sprintf_s(result, format, x); // x 를 digits(=format) 자리에서 반올림하여 문자열 result에 저장

	return atof(result); // 문자열 result 를, 숫자(실수)로 변환 후 반환
}

BOOL CDevice_UserData::ReadRecipeName()
{
	CFileFind FileFind;
	CString strLog = _T("");
	CString strPath = _T("");
	CString strDirName = _T("");

	//////////////////////////////////////////////////////////////////////////]

	try
	{
		for( int i = 0 ; i < 100 ; i++)
		{
			g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[i] = "No Recipe";
		}				// recipe name list

		g_pDevice_UserData->m_TesterRecipe.nCameraModuleNum = 0;

		strPath.Format("%s\\FILE\\Recipe\\*.*", PATH_MAIN);

		BOOL bContinue = FileFind.FindFile((LPCTSTR)strPath);

		while (bContinue)
		{
			bContinue = FileFind.FindNextFile();
			if(FileFind.IsDirectory())
			{
				strDirName = FileFind.GetFileName();														//GetFilePath();
		
				if(strDirName != "." && strDirName != "..")
				{
					g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[g_pDevice_UserData->m_TesterRecipe.nCameraModuleNum] = strDirName;
					g_pDevice_UserData->m_TesterRecipe.nCameraModuleNum++;
				}
			
			}
		}
		FileFind.Close();
	}
	catch(...)
	{
		strLog.Format("[Try_Catch] Read Recipe Name Fail");
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);
		return FALSE;
	}
	//////////////////////////////////////////////////////////////////////////

	return TRUE;
}


// 반드시 Step이 Idle 인지 확인한 후 호출할 것.
//void CDevice_UserData::ResetTrayData()
//{
//	g_pDevice_UserData->Get_Position_Table_of_Tray();
//
//	DataMerging_Transform_Gap_Point();
//	DataSorting_Calibration_Z();
//}

void CDevice_UserData::Get_Position_Table_of_Tray()
{
	//////////////////////////////////////////////////////////////////////////
	// 사용 변수 선언
	//TESTER_RECIPE_TRAY	Tray_Information_Temp;

	double	dTmp_Head_X_Align_Pos[HEAD_MAX],	dTmp_Head_X_Laser_Pos[HEAD_MAX],	dTmp_Head_X_Disp_Pos[HEAD_MAX];
	double	dTmp_Head_Y_Align_Pos[HEAD_MAX],	dTmp_Head_Y_Laser_Pos[HEAD_MAX],	dTmp_Head_Y_Disp_Pos[HEAD_MAX];

	//////////////////////////////////////////////////////////////////////////
	// 시작 위치 Data Value 변수 저장.

	//HEAD_A
	dTmp_Head_X_Align_Pos[HEAD_A] = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[HEAD_A];
	dTmp_Head_Y_Align_Pos[HEAD_A] = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[HEAD_A];
						
	dTmp_Head_X_Laser_Pos[HEAD_A] = dTmp_Head_X_Align_Pos[HEAD_A] 
							- g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].LASER_CAL_XY_POS; //LASER CAL은 노즐과 LASER간 상대적 거리, 부호 확인 필요
				
	dTmp_Head_Y_Laser_Pos[HEAD_A] = dTmp_Head_Y_Align_Pos[HEAD_A]
							- g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].LASER_CAL_XY_POS; //LASER CAL은 노즐과 LASER간 상대적 거리, 부호 확인 필요
				
	dTmp_Head_X_Disp_Pos[HEAD_A] = dTmp_Head_X_Align_Pos[HEAD_A] 
							+ g_pDevice_UserData->m_TesterTeach.Head_X_Teach[HEAD_A].Disp_Pos_Offset; 

	dTmp_Head_Y_Disp_Pos[HEAD_A] = dTmp_Head_Y_Align_Pos[HEAD_A] 
							+ g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[HEAD_A].Disp_Pos_Offset; 


	//HEAD_A
	g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Align_AbsPos_bySeq[0][HEAD_X]		= dTmp_Head_X_Align_Pos[HEAD_A];	
	g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Laser_AbsPos_bySeq[0][HEAD_X]		= dTmp_Head_X_Laser_Pos[HEAD_A];		
	g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Disp_AbsPos_bySeq [0][HEAD_X]		= dTmp_Head_X_Disp_Pos[HEAD_A];	

	g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Align_AbsPos_bySeq[0][HEAD_Y]		= dTmp_Head_Y_Align_Pos[HEAD_A];	
	g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Laser_AbsPos_bySeq[0][HEAD_Y]		= dTmp_Head_Y_Laser_Pos[HEAD_A];	
	g_pDevice_UserData->m_Cm_Test_Data[HEAD_A][0].dCM_Disp_AbsPos_bySeq [0][HEAD_Y]		= dTmp_Head_Y_Disp_Pos[HEAD_A];	 

	return;
}

void CDevice_UserData::DataMerging_Transform_Gap_Point()
{
	//Gap 측정 포인트 정보를, 1차원 변수에 저장해 놓는다.//
	int GapData_Count_Max = 0;
	int nCount = 0;

	//Dotting일 경우,

	for(int iPatternNo = 0; iPatternNo < g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
	{
		for (int nGapDataCount = 0; nGapDataCount < g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.nGapCount; nGapDataCount++)
		{
			g_pDevice_UserData->dGap_Pos_X[nGapDataCount+nCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.dPos_X[nGapDataCount];
			g_pDevice_UserData->dGap_Pos_Y[nGapDataCount+nCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.dPos_Y[nGapDataCount];
			g_pDevice_UserData->dGap_Pos_Z[nGapDataCount+nCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.dPos_Z[nGapDataCount];

			g_pDevice_UserData->bGapDisable[nGapDataCount+nCount] = g_pDevice_UserData->m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.bGapDisable[nGapDataCount];

			g_pDevice_UserData->m_TesterRecipe.Recipe_Information.nPatNo_GapPoint[iPatternNo] = nGapDataCount + nCount;
	
			GapData_Count_Max++;
		}

		nCount = GapData_Count_Max;		
	}
	//Line일 경우,
}

BYTE CDevice_UserData::HexToByte(CString strHex)
{
	BYTE bt8Bits = 0;

	if(strHex.GetLength() == 1)
	{	bt8Bits = HexTo8Bits(strHex.Left(1));	}
	else
	{	bt8Bits = (HexTo8Bits(strHex.Left(1))*16) + HexTo8Bits(strHex.Right(1));	}

	return bt8Bits;
}

BYTE CDevice_UserData::HexTo8Bits(CString strHex)
{
	BYTE bt8Bits = 0;

	if		( strHex == _T("0") )	bt8Bits = 0;
	else if ( strHex == _T("1") )	bt8Bits = 1;
	else if ( strHex == _T("2") )	bt8Bits = 2;
	else if ( strHex == _T("3") )	bt8Bits = 3;
	else if ( strHex == _T("4") )	bt8Bits = 4;
	else if ( strHex == _T("5") )	bt8Bits = 5;
	else if ( strHex == _T("6") )	bt8Bits = 6;
	else if ( strHex == _T("7") )	bt8Bits = 7;
	else if ( strHex == _T("8") )	bt8Bits = 8;
	else if ( strHex == _T("9") )	bt8Bits = 9;
	else if ( strHex == _T("A") || strHex == _T("a") )	bt8Bits = 10;
	else if ( strHex == _T("B") || strHex == _T("b") )	bt8Bits = 11;
	else if ( strHex == _T("C") || strHex == _T("c") )	bt8Bits = 12;
	else if ( strHex == _T("D") || strHex == _T("d") )	bt8Bits = 13;
	else if ( strHex == _T("E") || strHex == _T("e") )	bt8Bits = 14;
	else if ( strHex == _T("F") || strHex == _T("f") )	bt8Bits = 15;

	return bt8Bits;
}

BOOL CDevice_UserData::OnCreateFolder(CString strFolderPath)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	CString strDrivName = _T("");
	strDrivName.Format(_T("%s"), strFolderPath.Left(2));

	CString strLog;

	BOOL m_bMakeFolder = FALSE;
	CString m_strTemp = _T("");
	CString m_strParentPath = _T("");

	int nFolderCount = 0;
	int nIdx = 0;
	CString m_strFolder[20];

	m_strTemp = strFolderPath;
	nFolderCount = 0;

	while(m_strTemp.ReverseFind(_T('\\')) >= 0)
	{
		if (nFolderCount >= 20) break;
		m_strFolder[nFolderCount++] = m_strTemp.Right(m_strTemp.GetLength() - m_strTemp.ReverseFind(_T('\\')) - 1);
		m_strTemp = m_strTemp.Left(m_strTemp.ReverseFind(_T('\\')));

		pFrame->XSleep(5);
	}

	for(nIdx = nFolderCount-1; nIdx >= 0; nIdx--)
	{
		if (nIdx == nFolderCount-1)
		{
			m_strParentPath.Format(_T("%s"), strDrivName);
		}
		m_strParentPath += (_T('\\')) + m_strFolder[nIdx];

		if(_chdir(LPCTSTR(m_strParentPath)) == FALSE)
		{
			if (nIdx == 0) m_bMakeFolder = TRUE;
			continue;
		}
		else
		{
			m_bMakeFolder = FALSE;

			if(_mkdir(LPCTSTR(m_strParentPath)) == FALSE )
			{
				m_bMakeFolder = TRUE;
			}
			else
			{
				break;
			}
		}
	}

	return m_bMakeFolder;
}

BOOL CDevice_UserData::IsExistFolder( LPCTSTR lpszSrc )
{
	CFileFind *cFindFile;
	BOOL m_bFind = FALSE;

	cFindFile = new CFileFind();

	m_bFind = cFindFile->FindFile(lpszSrc);	

	cFindFile->Close(); 
	delete cFindFile; 
	cFindFile = NULL;

	return m_bFind;	
}

BOOL CDevice_UserData::IsExistFile( LPCTSTR lpszSrc )
{
	CFileFind *cFindFile;
	BOOL m_bFind = FALSE;

	CString m_strSrcPath,m_strSrcName, strLog;

	cFindFile = new CFileFind();

	m_bFind = cFindFile->FindFile(lpszSrc);

	cFindFile->Close();
	delete cFindFile;
	cFindFile = NULL;


	return m_bFind;	
}

BOOL CDevice_UserData::CopyToCreateFolder( CString strOldPath, CString strNewPath )
{
	HANDLE hSrch;
	WIN32_FIND_DATA wfd;
	BOOL bResult = TRUE;
	TCHAR WildCard[MAX_PATH];
	TCHAR SrcFile[MAX_PATH];
	TCHAR DestFile[MAX_PATH];

	wsprintf(WildCard, "%s\\*.*", strOldPath);
	CreateDirectory(strNewPath, NULL);
	hSrch = FindFirstFile(WildCard, &wfd);
	if(hSrch == INVALID_HANDLE_VALUE)
	{	return FALSE;	}

	while(bResult)
	{
		wsprintf(SrcFile, "%s\\%s", strOldPath, wfd.cFileName);
		wsprintf(DestFile, "%s\\%s", strNewPath, wfd.cFileName);

		if(wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			if(lstrcmp(wfd.cFileName, ".") && lstrcmp(wfd.cFileName, ".."))
			{
				CopyToCreateFolder(SrcFile, DestFile);
			}
		}
		else
		{
			CopyFile(SrcFile, DestFile, FALSE);
		}
		bResult = FindNextFile(hSrch, &wfd);
	}
	FindClose(hSrch);

	return TRUE;
}

BOOL CDevice_UserData::DeleteExistFile(CString strFileRoot, CString strFileName)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	CFileFind FileFind;
	CString strTemp;
	CString strPath = _T(""), strFullPath = _T("");

	try
	{
		strPath.Format(_T("%s\\*"), strFileRoot);

		BOOL bContinue = FileFind.FindFile((LPCTSTR)strPath);

		while(bContinue)
		{
			bContinue = FileFind.FindNextFile();

			if(strFileName != "." && strFileName != "..")
			{
				strFullPath.Format(_T("%s\\%s"), strFileRoot, strFileName);
				DeleteFile(strFullPath);
			}

			pFrame->XSleep(5);
		}
		FileFind.Close();
	}
	catch(...)
	{
		strTemp.Format("[Try_Catch] Delete Folder Fail");
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strTemp);
		return FALSE;
	}

	return TRUE;
}

BOOL CDevice_UserData::DeleteExistAllFile( CString strFileRoot )
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	if(strFileRoot == _T(""))
	{	return FALSE;	}

	CFileFind cFind;
	BOOL bContinue = FALSE;
	CString strDirPath = _T("");
	CString strRoot = _T("");

	strRoot.Format(_T("%s\\*.*"), strFileRoot);

	bContinue = cFind.FindFile(strRoot);

	if(bContinue == FALSE)
	{	cFind.Close();	return bContinue;	}

	while(bContinue)
	{
		bContinue = cFind.FindNextFile();

		if(cFind.IsDots() == FALSE)
		{
			if(cFind.IsDirectory())
			{
				DeleteExistAllFile(cFind.GetFilePath());
			}
			else
			{
				bContinue = DeleteFile(cFind.GetFilePath());
			}
		}

		pFrame->XSleep(5);
	}
	cFind.Close();

	bContinue = RemoveDirectory(strFileRoot);

	return bContinue;
}

BOOL CDevice_UserData::SaveBarcodeDataForCSV( int iHeadNo, int nFolderNo, BarcodeDataCSV *structData )
{
	if(m_ListDataCSV.GetCount() > 0)
	{	m_ListDataCSV.RemoveAll();	}

	//////////////////////////////////////////////////////////////////////////
	CString strFolderRoot = _T(""), strSearchRoot = _T(""), strFileName = _T("");
	CString strTemp;
	CString strDataTypeName = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName;
	int nTotalCount = 0;
	CString *strSumInit, *strSumTest, *strSumEnd;


	//------------------------------------------------------------------------------
	// #Init
	nTotalCount = 18;	//Head(0) + Data(1~13) + Space(14)
	strSumInit = new CString[nTotalCount];

	//Head
	strSumInit[0].Format(_T(""));
	strSumInit[1].Format(_T(""));
	strSumInit[2].Format(_T(""));
	strSumInit[3].Format(_T("#INIT"));

	//Data
	strSumInit[4].Format(_T("MODEL : %s"),		structData->strModel);
	strSumInit[5].Format(_T("P/N : %s"),		structData->strPN);
	strSumInit[6].Format(_T("S/W : %s"),		structData->strSW);
	strSumInit[7].Format(_T("DATE : %s"),		structData->strDate);
	strSumInit[8].Format(_T("TIME : %s"),		structData->strTime);
	strSumInit[9].Format(_T("INSTRUMENT : %s"), structData->strInstrument);
	strSumInit[10].Format(_T("FIRMWARE : %s"),	structData->strFirmware);
	strSumInit[11].Format(_T("JIG : %s"),		structData->strJigNo);
	strSumInit[12].Format(_T("PROGRAM : %s"),		structData->strPGMVer);
	strSumInit[13].Format(_T("INIFILE : %s"),		structData->strInifile);
	strSumInit[14].Format(_T("TESTCODE : %s"),		structData->strTestCode);
	strSumInit[15].Format(_T("LOGVERSION : %s"),	structData->strLOGVer);
	strSumInit[16].Format(_T("HW : %s"),			structData->strHW);

	strSumInit[17].Format(_T("  "));

	//List Data Insert
	for(int i = 0; i < nTotalCount; i++)
	{
		m_ListDataCSV.AddTail(strSumInit[i]);
	}

	delete[] strSumInit;
	strSumInit = NULL;

	//------------------------------------------------------------------------------
	// #TEST
	nTotalCount = 8;	//Head(0) + HeadSub(1~3) + Data(4~6) + Space(7)
	strSumTest = new CString[nTotalCount];

	//Head
	strSumTest[0].Format(_T("#TEST"));

	//HeadSub
	strSumTest[1].Format(_T("/*================================================================================"));
	strSumTest[2].Format(_T("Test Conditions,Measured Value,Lower Limit,Upper Limit,P/F,Sec,Code,Code Lsl,Code Usl"));
	strSumTest[3].Format(_T("================================================================================*/"));

	//Data
	strSumTest[4].Format(_T("Bond weight"));
	for(int i = 0; i < 8; i++)
	{
		CString strTmp = strSumTest[4];
		strSumTest[4].Format(_T("%s,%s"), strTmp, structData->strBondWeightData[i]);
	}
	strSumTest[5].Format(_T("Injection time"));
	for(int i = 0; i < 8; i++)
	{
		CString strTmp = strSumTest[5];
		strSumTest[5].Format(_T("%s,%s"), strTmp, structData->strInjecctionTimeData[i]);
	}
	strSumTest[6].Format(_T("End Time"));
	for(int i = 0; i < 8; i++)
	{
		CString strTmp = strSumTest[6];
		strSumTest[6].Format(_T("%s,%s"), strTmp, structData->strEndTimeData[i]);
	}

	strSumTest[7].Format(_T("  "));

	//List Data Insert
	for(int i = 0; i < nTotalCount; i++)
	{
		m_ListDataCSV.AddTail(strSumTest[i]);
	}

	delete[] strSumTest;
	strSumTest = NULL;

	//------------------------------------------------------------------------------
	// #END

	nTotalCount = 5;	//Head(0) + Data(1~4)
	strSumEnd = new CString[nTotalCount];

	//Head
	strSumEnd[0].Format(_T("#END"));

	//Data
	strSumEnd[1].Format(_T("RESULT : %s"),		structData->strResult);
	strSumEnd[2].Format(_T("TEST-TIME : %s"),	structData->strTestTime);
	strSumEnd[3].Format(_T("FAILITEM : %s"),	structData->strFailItem);
	strSumEnd[4].Format(_T("//Total : %s"),		structData->strTotalCount);

	//List Data Insert
	for(int i = 0; i < nTotalCount; i++)
	{
		m_ListDataCSV.AddTail(strSumEnd[i]);
	}

	delete[] strSumEnd;
	strSumEnd = NULL;

	//------------------------------------------------------------------------------

	//--------------------------------------------------------------------------------------------------
	strTemp = PATH_BARCODE;

	CTime t = CTime::GetCurrentTime();
	//strSearchRoot.Format(_T("%s\\%s\\JIG_%d\\%04d_%02d_%02d\\%02dh"), strTemp, strDataTypeName, iHeadNo+1, t.GetYear(), t.GetMonth(), t.GetDay(), t.GetHour());
	strFolderRoot = strTemp;


// 	if(nFolderNo > 0)
// 	{
// 		strFolderRoot.Format(_T("%s\\%d\\%s"), strSearchRoot, nFolderNo%1000, );
// 		DeleteExistAllFile(strFolderRoot);
// 	}
// 	else
// 	{	return	FALSE;	}
	//--------------------------------------------------------------------------------------------------
	CreateSaveFile_CSV(iHeadNo, strFolderRoot, strDataTypeName, TRUE);

	return TRUE;
}

BOOL CDevice_UserData::CreateSaveFile_CSV(int iHeadNo, CString strFolderRoot, CString strFileName, BOOL bUseTimeName)
{
	int nListCnt = 0;
	nListCnt = static_cast<int>(m_ListDataCSV.GetCount());

	if(nListCnt <= 0)
	{	return FALSE;	}

	if(strFolderRoot == _T("") || strFileName == _T(""))
	{	return FALSE;	}

	EnterCriticalSection(&critical_ListDataCSV);
	//---------------------------------------------------------------------
	CTime t = CTime::GetCurrentTime();
	CString strFolderTmp = _T("");
	CString strFileTmp = _T("");

	strFolderTmp.Format(_T("%s"), strFolderRoot);

	if(bUseTimeName)
	{	strFileTmp.Format(_T("Displaymolding_%s_%04d%02d%02d_%02d.csv"), strFileName, t.GetYear(), t.GetMonth(), t.GetDay(), iHeadNo+1);	}
	else
	{	strFileTmp.Format(_T("%s.csv"), strFileName);	}


	int i = 0; 
	CString* strSumTmp = NULL; 
	POSITION pstTmp = NULL; 
	POSITION pstOldTmp = NULL;

	strSumTmp = new CString[nListCnt];
	pstTmp = m_ListDataCSV.GetHeadPosition();

	for(i = 0; i < nListCnt; i++)
	{
		pstOldTmp = pstTmp;
		strSumTmp[i].Format(_T("%s"), m_ListDataCSV.GetAt(pstTmp));
		m_ListDataCSV.GetNext(pstTmp); m_ListDataCSV.RemoveAt(pstOldTmp);
	}
	//---------------------------------------------------------------------
	LeaveCriticalSection(&critical_ListDataCSV);

	if(IsExistFolder(strFolderTmp) != TRUE)
	{
		if(OnCreateFolder(strFolderTmp) != TRUE)
		{
			delete[] strSumTmp; strSumTmp = NULL;
			return FALSE;
		}
	}
	//---------------------------------------------------------------------

	// w+ : Opens an empty file for both reading and writing. If the given file exists, its contents are destroyed //
	// r+ : Opens for both reading and writing. (The file must exist.) //
	// SEEK_CUR : Current position of file pointer , SEEK_END : End of file , SEEK_SET : Beginning of file //

	CString strTmp = _T("");
	strTmp.Format(_T("%s\\%s"), strFolderTmp, strFileTmp);

	FILE	*hFP = NULL;
	BOOL bExistFile = FALSE;

	if(IsExistFile(strTmp) == FALSE)
	{
		bExistFile = FALSE;
		// VS2008 변환 중 수정함.
		fopen_s(&hFP, LPCTSTR(strTmp),"w+");
		fseek(hFP, 0L, SEEK_END);
		fclose(hFP);

		fopen_s(&hFP, LPCTSTR(strTmp),"r+");

		if(hFP == NULL)
		{
			delete[] strSumTmp;
			strSumTmp = NULL;
			return FALSE;
		}	
	}
	else
	{
		bExistFile = TRUE;
		fopen_s(&hFP, LPCTSTR(strTmp),"r+");

		if(hFP == NULL)
		{
			delete[] strSumTmp;
			strSumTmp = NULL;
			return FALSE;
		}
	}
	//---------------------------------------------------------------------

	POSITION Pos = NULL;
	Pos = m_ListDataCSV.GetHeadPosition();
	for(int i = 0; i < nListCnt; i++)
	{
		if(bExistFile == TRUE && i == 0)
		{	continue;	}

		fseek(hFP, 0L, SEEK_END);
		fprintf(hFP,"%s \n",strSumTmp[i]);
	}
	fclose(hFP);

	delete[] strSumTmp;
	strSumTmp = NULL;


	return TRUE;	
}

