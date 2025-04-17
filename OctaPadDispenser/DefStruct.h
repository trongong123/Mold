#ifndef __DEFSTRUCT_H__
#define	__DEFSTRUCT_H__

#include "DefCommon.h"
#include "DefCommon_Motion.h"

#define DispShapeMode_Point		0
#define DispShapeMode_Line		1
#define DispShapeMode_Circle	2
#define DispShapeMode_Squre		3


typedef struct _SKIP_COUNT_INFO {
	int m_nGapHeight;
	int m_nGapHeightNG_Point[100]; //GAP_MAX, 100개 까지 설정할 일은 없을 듯...ㅋㅋ//

} SKIP_COUNT_INFO;

typedef struct _WORK_DATA_INFO {
	int m_nWorkCount;
	int m_nOkCount;
	int m_nNgCount;
	double m_dNgRate;
	double m_dPreTactTime;
	double m_dAverageTactTime;
	double m_dCurrentTactTime;

} WORK_DATA_INFO;

typedef struct _BarcodeDataCSV{

	//#Init
	CString strModel;
	CString strPN;
	CString strSW;
	CString strDate;
	CString strTime;
	CString strInstrument;
	CString strFirmware;
	CString strJigNo;
	CString strPGMVer;
	CString strInifile;
	CString strTestCode;
	CString strLOGVer;
	CString strHW;


	//#Test
	CString strBondWeightData[8];
	CString strInjecctionTimeData[8];
	CString strEndTimeData[8];



	//#End
	CString strResult;
	CString strTestTime;
	CString strFailItem;
	CString strTotalCount;

} BarcodeDataCSV;

typedef struct _MEASURE_DATA_INFO {
	float	m_dMeasuredData[MAX_MEASURED_DATA]; // 측정data를 관리하기위한변수..// adjust에 있는것을 document로..
	CString m_dMeasuredDataDate[MAX_MEASURED_DATA];// 측정data 날짜관리.
	float	m_dAverageFlowrateData[MAX_MEASURED_DATA]; // 측정data를 관리하기위한변수..// adjust에 있는것을 document로..



} MEASURE_DATA_INFO;

typedef struct _LASER_JUDGEMENT_RESULT {
	double result;
	int ResultCnt;
	int Repeat;

	double dFirstSequenceLaserResult;						// 첫번째 SequenceNo 의 Laser값 저장변수 [9/7/2016 Administrator]
	BOOL bOnePointLaserSucces[TRAY_MAX];					// 첫번째 Point Laser 측정 OK유무
	BOOL bTenPointLaserSucces[TRAY_MAX][10];				// 10 Point Laser 측정 OK유무

	double dGapResult[GAP_MAX];
	double dPrevGapResult[GAP_MAX];

	double dLaserMeasurement[LASER_MEASURE_MAX][LASER_POINT_MAX];

} LASER_JUDGEMENT_RESULT;

/////////////////////////////////////////////////////////////////////////////////////////////////
typedef struct _SYSTEM_SETTING {
	int FactoryName;
	int LogFile_Remain_Period;
	int StopSwitchInputEnable;
	int AutoRun_Alarm_Enable;
	int Auto_Transfer_Mode;
	int Auto_Start_Mode;
	double dJogSpeedLvl[6];

	BOOL bAreaSensor_Type;          // PNP : true  NPN : false
	int  nAreaSensor_CheckCount;

	BOOL bUseOldPumpType;
} SYSTEM_SETTING;

typedef struct _PROCESS_TEACH {	
	double Laser_Start_Delay;
	double Laser_ResultMin;
	double Laser_ResultMax;

	BOOL Disp_Down_and_Disp_Enable;		// Z축 다운후 Dispensing 하는 Flag...True면 Down후 토출,False면 토출후 Down [1/6/2017 Administrator]
	double Disp_Z_Down_End_Delay;
	double Disp_End_Delay;
	double Disp_Z_Up_End_Delay;

	double  Disp_First_Z_Up_End_Delay;

	double Disp_Exhaust_Time;
	double Disp_SuckBack_Time;

	int Disp_First_Shot_Wait_Time;		// Dispensing 시작까지 정상 대기 시간 범위, 오버하면 토출량 늘림. // 0 이면 동작 안함. // min
	int Disp_First_Shot_Add_Percent;	// 설정 토출량 대비 추가 토출량의 백분율

	int Disp_CDA_Time_Add_Percent;		// 에폭시의 점도 변화에 따른 토출량 임시 증감을 위한 변수
	double Disp_CDA_Time_compensated[DOTTING_MAX];	// Disp_CDA_Time 을 보정한 후, 실제 토출되는 시간을 계산하여 저장함.

	double Dummy_Disp_Time;				// Dummy Disp Time
	double Dummy_Sealant_Amount;
	double Sealant_Input_Amount;
	double dSyringeExpireTime;
	BOOL   bEnableWarningAmount;
	double Sealant_Warning_Amount;
	int Sealant_LifeTime;
	int Sealant_WariningTime;
	double Base_Nozzle_Offset;;

	int NZL_Clean_Interval;					// Dispensing 후 Nozzle Cleaning 하는 간격 변수
	int NZL_Clean_Stage_Row;				// Nozzle Cleaning stage 위의 clean point 행 수
	int NZL_Clean_Stage_Col;				// Nozzle Cleaning stage 위의 clean point 열 수
	double NZL_Clean_Stage_Row_Interval;	// Nozzle Cleaning stage 위의 clean point 행 간격
	double NZL_Clean_Stage_Col_Interval;	// Nozzle Cleaning stage 위의 clean point 열 간격

	double Laser_PrevResultMin;
	double Laser_PrevResultMax;

	int Auto_CountReset_Time_Hour;
	int Auto_CountReset_Time_Minute;

	double dNiddleSpecMin;
	double dNiddleSpecMax;

} PROCESS_TEACH;	

//=================================================================================================
// System Option Define
//=================================================================================================
typedef struct _SYSTEM_OPTION {
	/////////////////////////////////////////////////////////////////////////////////////////////////
	// 설비 구동 Option 조건 설정
	BOOL    bTestNotePC;					// 0 : 설비PC에서 실행 , 1 : 노트북에서 실행 
	BOOL	bAgingModeEnable;				// 0 : 실제 구동  , 1 : Aging모드
	BOOL	bRetryTest;						// 0 : 미사용 , 1 : 사용
	BOOL	bAreaIntelockEnable;            // 0 : Interlock 미사용(maker teaching), 1 : Interlock 사용(normal status)
	BOOL	bSafetyBypassEnable;			// 0 : Safety 설정, 1 : Safety Bypass 설정
	BOOL	bTeaching_DoorInterlock;		// 0 : DoorInterlock 미 설정, 1 : Door Interlock 설정 [InI 미 저장]
	BOOL	bDoorInterlock_UI_Display;		// 0 : No Display, 1: Display
} SYSTEM_OPTION;


//=================================================================================================
// Dry Run Condition Define
//=================================================================================================
typedef struct _DRYRUN_CONDITION {
	/////////////////////////////////////////////////////////////////////////////////////////////////
	int     nRepeatCount;
	double  dX_Pos[2];
	double  dY_Pos[2];
	double  dZ_Pos[2];
} DRYRUN_CONDITION;


//=================================================================================================
// Head - Point Draw Data
//=================================================================================================
typedef struct _TESTER_RECIPE_HEAD_POINT_LIST {
	int nDottingCount;

	double dPos_ZAfterPullUp;//

	double dPos_Z[DOTTING_MAX];
	double dPos_X[DOTTING_MAX];
	double dPos_Y[DOTTING_MAX];

	double dSpeed_X[DOTTING_MAX];
	double dSpeed_Y[DOTTING_MAX];
	double dSpeed_Z[DOTTING_MAX];

	BOOL bDispEnablePoint[DOTTING_MAX];				// Dispensing 해야할 포인트 지정

	double Delay_Time[DOTTING_MAX];

	double dPos_Cal_Bottom_Z;
    double dSpeed_Cal_Z;

} TESTER_RECIPE_HEAD_POINT_LIST;

//=================================================================================================
// Head - Line Draw Data
//=================================================================================================
typedef struct _TESTER_RECIPE_HEAD_LINE_LIST {
	int nLineCount;
	double dPos_ZAfterPullUp;//

	double dPos_Z_First[DOTTING_MAX];
	double dSpeed_Z[DOTTING_MAX];

	double dPos_X[DOTTING_MAX];
	double dPos_Y[DOTTING_MAX];
	double dSpeed_Line[DOTTING_MAX];

	double dPos_Cir_Center_X[DOTTING_MAX];
	double dPos_Cir_Center_Y[DOTTING_MAX];
	double dPos_Cir_Angle[DOTTING_MAX];

	BOOL bShot[DOTTING_MAX];
	double dShotDelay[DOTTING_MAX];
	int nCirInter[DOTTING_MAX];

	int nPattern[DOTTING_MAX];
	int nGapPoint[DOTTING_MAX];
	int nVisionPoint[DOTTING_MAX];
	int nInspectDir[DOTTING_MAX];

	BOOL bZ_Ctrl[DOTTING_MAX];
	double dWeight_Ratio[DOTTING_MAX];


	//temp//vision trace recipe
	int nTempLineCount;

	double dTempPos_Z_First[DOTTING_MAX];
	double dTempSpeed_Z[DOTTING_MAX];

	double dTempPos_X[DOTTING_MAX];
	double dTempPos_Y[DOTTING_MAX];
	double dTempSpeed_Line[DOTTING_MAX];

	double dTempPos_Cir_Center_X[DOTTING_MAX];
	double dTempPos_Cir_Center_Y[DOTTING_MAX];
	double dTempPos_Cir_Angle[DOTTING_MAX];

	BOOL bTempShot[DOTTING_MAX];
	double dTempShotDelay[DOTTING_MAX];
	int nTempCirInter[DOTTING_MAX];

	int nTempGapPoint[DOTTING_MAX];
	int nTempVisionPoint[DOTTING_MAX];
	int nTempInspectDir[DOTTING_MAX];

	BOOL bTempZ_Ctrl[DOTTING_MAX];
	double dTempWeight_Ratio[DOTTING_MAX];

} TESTER_RECIPE_HEAD_LINE_LIST;


//=================================================================================================
//Transform Data
//=================================================================================================
typedef struct PointDef_Value
{
	double dPoint[CoorindateDefine::MAX_XYZ_ID];
	double dPointCirMid[CoorindateDefine::MAX_XYZ_ID];
	double dPointCirEnd[CoorindateDefine::MAX_XYZ_ID];
	double nPointCirInter[DOTTING_MAX];

	PointDef_Value()
	{
		memset(dPoint, 0, sizeof(double)*CoorindateDefine::MAX_XYZ_ID);
		memset(dPointCirMid, 0, sizeof(double)*CoorindateDefine::MAX_XYZ_ID);
		memset(dPointCirEnd, 0, sizeof(double)*CoorindateDefine::MAX_XYZ_ID);
		memset(nPointCirInter, 0, sizeof(double)*DOTTING_MAX);
	}
} TOPEngPoint_t, *pTOPEngPoint_t, *lpTOPEngPoint_t;

typedef struct PointOptionDef_Value
{	
	PointOptionDef_Value()
	{

	}
} TOPEngPointOption_t, *pTOPEngPointOption_t, *lpTOPEngPointOption_t;

typedef struct LineDef_Value
{
	TOPEngPoint_t startPoint;
	TOPEngPoint_t endPoint;

	LineDef_Value()
	{

	}
} TOPEngLine_t, *pTOPEngLine_t, *lpTOPEngLine_t;

typedef struct LineDefOption_Value
{
	bool bEnable[CoorindateDefine::MAX_XYZ_ID];
	int nVelocity[CoorindateDefine::MAX_XYZ_ID];

	LineDefOption_Value()
	{

	}
} TOPEngLineOption_t, *pTOPEngLineOption_t, *lpTOPEngLineOption_t;

typedef struct PatternDef_Value
{
	int nPatternNo;
	int nPointCount;

	TOPEngPoint_t pointData[LINE_MAX];
	TOPEngLine_t lineData[LINE_MAX];

	TOPEngPointOption_t pointDataOption[LINE_MAX];
	TOPEngLineOption_t lineDataOption[LINE_MAX];

	PatternDef_Value()
	{
		nPatternNo = 0;
		nPointCount = 0;
	}
} TOPEngPattern_t, *pTOPEngPattern_t, *lpTOPEngPattern_t;


//=================================================================================================
// Head - Circle Draw Data
//=================================================================================================
typedef struct _TESTER_RECIPE_HEAD_CIRCLE_LIST {

	// AxmCircleCenterMove 함수 사용 : 종료점과 중심을 입력받아 현재위치에서부터  원호 보간구동을 한다. 
	// 세 점의 위치를 이용하여 원호를 계산하는 방법이므로 정확한 중심점과 종료점을 입력하여야 원을 구성할수 있고 함수가 작동된다.

	BOOL bShot;
	double dPos_X;
	double dPos_Y;
	double dSpeed_Circle;
	double dShotDelay;
	double dAngle;

} TESTER_RECIPE_HEAD_CIRCLE_LIST;

//=================================================================================================
// Head - Gap Measure Data
//=================================================================================================
typedef struct _TESTER_RECIPE_HEAD_GAP_DOT_LIST {
	int nGapCount;

	double dPos_X[GAP_MAX];
	double dPos_Y[GAP_MAX];
	double dPos_Z[GAP_MAX];

	BOOL bGapDisable[GAP_MAX];

} TESTER_RECIPE_HEAD_GAP_DOT_LIST;

//=================================================================================================
// Tray Information Parameter
//=================================================================================================
typedef struct _TESTER_RECIPE_HEAD {

	TESTER_RECIPE_HEAD_LINE_LIST Line_Data;
	TESTER_RECIPE_HEAD_POINT_LIST Point_Data;
	TESTER_RECIPE_HEAD_GAP_DOT_LIST Gap_Data_Dot;


	//TESTER_RECIPE_HEAD_GAP_LIST Gap_Data;
	//TESTER_RECIPE_HEAD_VISION_LIST Vision_Data;
	//TESTER_RECIPE_HEAD_TRANSFORM_LINE_LIST Transform_Line_Data;
	//TESTER_RECIPE_HEAD_MARK_ALIGN Mark_Align_Data;
	//TESTER_RECIPE_HEAD_VISION_TRANSFORM_LIST Transform_Vision_Data;
	//TESTER_RECIPE_HEAD_GAP_TRANSFORM_LIST Transform_Gap_Data;
	//TESTER_RECIPE_HEAD_GAP_GATHERING_LIST Gap_Gathering_Data;
	//TESTER_RECIPE_HEAD_DIVIDE_LINE_LIST Divide_Line_Data;

} TESTER_RECIPE_HEAD;


typedef struct _TESTER_RECIPE_INFO {

	CString strAlignPatternName;
	
	int iDispShapeMode;					// 0:DispShapeMode_Point:점 // 1:DispShapeMode_Line:선 // 2:DispShapeMode_Circle:원 // 3:DispShapeMode_Squre:사각형
	BOOL bLaserCheckEnable;				// Laser Check 실행 여부
	int iNozzleModelNo;					// Nozzle 종류 // 1: 1 Nozzle // 3: 3 Nozzle // 4: 4 Nozzle
										// Nozzle 종류 // 0: 멀티노즐, CM 센터 토출 // 1: CM edge 1 point // 4: 사각 4 point

	int nLightAdjustValue;				// Align LED 조명값
	//  [9/5/2016 Administrator]
	int nLaser_Check_Method;			// 0 : All Point 측정, 1: 10 Point 측정, 2: 1 Point 측정

	// 출력값 // 외부 참조 변수 /////////////////////////////////////////
	CString strRecipeName;				// 컨트롤러로 넘겨주는 레시피명
	/////////////////////////////////////////////////////////////////////

	double dALIGN_POS_FIRST_X[HEAD_MAX];
	double dALIGN_POS_FIRST_Y[HEAD_MAX];
// 	double dALIGN_POS_FIRST_Z[NOZZLE_MAX];

// 	double dALIGN_LASER_TOUCH_BASE_Z_OFFSET[NOZZLE_MAX];
// 	double dALIGN_LASER_BASE_X[HEAD_MAX];
// 	double dALIGN_LASER_BASE_Y[HEAD_MAX];


	double dNiddleDepth_Z;
	int nTotalPatternNo;
	int nModuleCountForOneWork;	// 한번 작업 할 때 생산되는 모듈 갯수 //한꺼번에 2개의 모듈을 생산할 때 사용


	BOOL bUsedHead[NOZZLE_MAX]; //사용 Head

	//IDLE Dummy Disp
	BOOL bDummyDispIdle;

	BOOL bUsedJigDetect;				// Jig 감지센서 사용
	BOOL bUsedJigDetectSensorOnly13;	// Jig 감지센서 중, 센서 1로 Head1,2 대응, 센서 3으로 Head3,4 대응함.

	BOOL bUsedEpoxyDetect;

	BOOL bEnableBarcode;
	BOOL bEnableBarcodeSaveCSV;

	BOOL bEnableSeqDoneBuzzer;
	int nSeqDoneBuzzerTime;
	int nSeqDoneBuzzerType;

	BOOL bAirPurgeEnable;
	int nAirPurgeCycleCount;	
	double dAirPurgeTime;

	BOOL bNiddleCleanEnable;
	int nNiddleCleanCycleCount;
	double dNiddleCleanShiftDist;
	int nNiddleCleanShiftCount;

	
	double dPathWeight[PATTERN_MAX];
	double dRealPathSpeed[PATTERN_MAX];

	double dDummyDispWaitTime_Idle;
	double dDummyDispTime_Idle;
	

	int nDispPressure[NOZZLE_MAX];
	double dDispLowVac[NOZZLE_MAX];
	double dDispSuckBack[NOZZLE_MAX];

	BOOL bDispensingVac;     // Dispensing 후 VAC 사용 여부 true : 사용 / False : 미사용
	BOOL bDisp_On_Off[NOZZLE_MAX];

	int nDipping_Offset_Col;
	int nDipping_Offset_Interval;

	BOOL bLaserMeasurementDirection;// 0 : forward direction 1 : reverse direction

// 	double dGapPos_X[PATTERN_MAX];
// 	double dGapPos_Y[PATTERN_MAX];
// 	double dGapPos_Z[PATTERN_MAX];
	int nPatNo_GapPoint[PATTERN_MAX];

	int nGapCountTotal;

	BOOL bPatternDisable[PATTERN_MAX];

	double dNiddlePitchDistance;	//Watch 용

	BOOL bEnableIdlePurge;
	int	nIdlePurgeCount;
	double dIdlePurgeCycleTime;

	BOOL bEnableVacAirCheck;

	double dMoldSpecTarget;
	double dMoldSpecGap;
	double dMoldSpecTime;
	

} TESTER_RECIPE_INFO;

//=================================================================================================
// SPD Dispenser Parameter - 김범수K 추가
//=================================================================================================
typedef struct _tagDROPCONDITION {

	int nSpeed;				 
	int nDelay;				
	int nDropCount;
	int nLoopCount;
	double dGateMotorSpeed;
	double dMaxCupWeight;
	double dTargetWeight;
	double dSubTargetWeight;	
	double dTargetError;
	
	double dAccTime;
	double dDecTime;
	double dStartSpeed;

	BOOL bDropping;
	int nSpecInCount;
	int nMeasureCycle;
	int nMeasurePerDrop;


} DROPCONDITION;

typedef struct _tagINITCONDITION {

	double dDummySpeed;
	int nDummyCount;
	int nDummyLoop;
	
	double dSuctionSpeed;
	double dShotSpeed;
	double dTargetShotTime;

	int nRemovalCount;
	int nSupplyCount;
	int nGateOffset;
	
	int nSuctionOffSet;
	int nDegasSuctionSpeed;
	int nDegasDischargeSpeed;
	
// 	int m_nPumpType;
// 	int m_nBaseType;
	double m_dErrorRange;
	double m_dMMPerVolume;
	double dRemainPulse;


} INITCONDITION;

typedef struct _TEACH_POSITION_P {

	double SPEED_JOG_START;
	double SPEED_JOG_ACCEL;
	double SPEED_JOG_DECEL;

	double SPEED_START;
	double SPEED_ACCEL;
	double SPEED_DECEL;

// 	double dReadyPosition;
	double dAssemblePosition;
	double dDropBasePosition;

	double dAdjustPosition;
	double dSuctionPosition;
	double dRemoveBubblePos;


} TEACH_POSITION_P;

typedef struct _TEACH_POSITION_G {

	double SPEED_JOG_START;
	double SPEED_JOG_ACCEL;
	double SPEED_JOG_DECEL;

	double SPEED_START;
	double SPEED_ACCEL;
	double SPEED_DECEL;

	double dOpenPosition;
	double dClosePosition;


} TEACH_POSITION_G;


typedef struct _TESTER_RECIPE_SPD_PARAM {

	DROPCONDITION		DropCondition;
	INITCONDITION		InitCondition;
	TEACH_POSITION_P	SPD_P_Teach;
	TEACH_POSITION_G	SPD_G_Teach;

} TESTER_RECIPE_SPD_PARAM;


//=================================================================================================
// Tray Information Parameter
//=================================================================================================
typedef struct _TESTER_RECIPE_TRAY {
	int		nTray_Row_Max;
	int		nTray_Col_Max;
	double	dTray_CM_Row_Interval;	// 단위:mm
	double	dTray_CM_Col_Interval;

	double	dTray_Interval_from_Before;	// 이전 Tray로 부터의 반복 거리, Tray 길이 포함.

	// 출력값 // 외부 참조 변수 /////////////////////////////////////////
	int		nTray_Slot_Max;
	/////////////////////////////////////////////////////////////////////
} TESTER_RECIPE_TRAY;

// _TESTER_RECIPE ///////////////////////////////////
typedef struct _TESTER_RECIPE {
	TESTER_RECIPE_HEAD 			Head_Information[PATTERN_MAX]; //PATTERN_MAX
	TESTER_RECIPE_TRAY 			Tray_Information[HEAD_MAX][TRAY_MAX];
	TESTER_RECIPE_INFO			Recipe_Information;
	TESTER_RECIPE_SPD_PARAM		SPD_Parameter[SPD_HEAD_MAX];

	CString strCameraModuleName[100];	// 검사 대상 카메라 모듈명

	/*double dALIGN_POS_FIRST_X[HEAD_MAX];
	double dALIGN_POS_FIRST_Y[HEAD_MAX];*/

	// 출력값 // 외부 참조 변수 /////////////////////////////////////////
	int		nCameraModuleNum;		// Recipe 갯수
	/////////////////////////////////////////////////////////////////////
} TESTER_RECIPE;

//=================================================================================================
// CM Test Status Parameter
//=================================================================================================
typedef struct _CM_TEST_DATA {
	// 출력값 // Recipe, Teaching 값을 이용하여 외부에서 계산한 후 결과값을 아래에 저장함 // 외부 참조 변수 //////////////
	int		iTray_Slot_Number_bySeq[100];	// [seq] // [0~99]
	double	dCM_Align_AbsPos_bySeq[1][2];	// [seq][X,Y]
	double	dCM_Laser_AbsPos_bySeq[1][2];	// [seq][X,Y][GAP_POINT]		// Align 결과 미반영된 위치값 // 실제 구동시, Align 결과 반영하여 구동해야 함.
	double	dCM_Disp_AbsPos_bySeq[1][2];	// [seq][X,Y]		// Align 결과 미반영된 위치값 // 실제 구동시, Align 결과 반영하여 구동해야 함.
	int		nSeq_Max;
	///////////////////////////////////////////////////////////////////////////////////
}CM_TEST_DATA;

// MOTOR_HX_TEACH ///////////////////////////////////
typedef struct _MOTOR_HX_TEACH {
	double SPEED_START;
	double SPEED_ACCEL;
	double SPEED_DECEL;
	double SPEED_MAX;

	double SPEED_JOG_START;
	double SPEED_JOG_ACCEL;
	double SPEED_JOG_DECEL;
	double SPEED_JOG_MAX;

	double MoveLimitMaxStroke;
	double MoveLimitMinStroke;

	double READY_POS;

	//double LASER_TOUCH_POS;
	double LASER_CAL_XY_POS;		//홀 기준으로 Laser 위치값
	double NZL_TOUCH_POS;			//Touch시 위치값 
	double NZL_PURGE_POS;
	double NZL_CLEAN_POS;

	double NZL_CAL_XY_POS;			//홀 기준으로 Nozzle 위치값
	//double NZL_CHANGE_POS;			//Nozzle 교체 위치
	double BAL_MEASURE_POS;			//측정 위치
	double Disp_Pos_Offset;			//dispensing 위치 offset

	double BAL_MEASURE_POS_H1H3;			//측정 위치
	double BAL_MEASURE_POS_H2H4;			//측정 위치

	double MasterJigZ_Zero;
	// 출력값 // 상기 값으로 외부에서 계산한 후 저장함 // 외부 참조 변수 //////////////
	///////////////////////////////////////////////////////////////////////////////////
} MOTOR_HX_TEACH;	// 1mm 단위 

// MOTOR_HY_TEACH ///////////////////////////////////
typedef struct _MOTOR_HY_TEACH {
	double SPEED_START;
	double SPEED_ACCEL;
	double SPEED_DECEL;
	double SPEED_MAX;

	double SPEED_JOG_START;
	double SPEED_JOG_ACCEL;
	double SPEED_JOG_DECEL;
	double SPEED_JOG_MAX;

	double MoveLimitMaxStroke;
	double MoveLimitMinStroke;

	double READY_POS;
	

	//double LASER_TOUCH_POS;
	double LASER_CAL_XY_POS;
	double NZL_TOUCH_POS;
	double NZL_PURGE_POS;
	double NZL_CLEAN_POS;
	double NZL_CAL_XY_POS;
	//double NZL_CHANGE_POS;			//Nozzle 교체 위치
	double BAL_MEASURE_POS;			//측정 위치
	double Disp_Pos_Offset;			//dispensing 위치 offset

	double BAL_MEASURE_POS_H1H3;			//측정 위치
	double BAL_MEASURE_POS_H2H4;			//측정 위치

	double MasterJigZ_Zero;
	// 출력값 // 상기 값으로 외부에서 계산한 후 저장함 // 외부 참조 변수 //////////////
	///////////////////////////////////////////////////////////////////////////////////
} MOTOR_HY_TEACH;	// 1mm 단위 

// MOTOR_HZ_TEACH ///////////////////////////////////
typedef struct _MOTOR_HZ_TEACH {
	double SPEED_START;
	double SPEED_ACCEL;
	double SPEED_DECEL;
	double SPEED_MAX;

	double SPEED_JOG_START;
	double SPEED_JOG_ACCEL;
	double SPEED_JOG_DECEL;
	double SPEED_JOG_MAX;

	double MoveLimitMaxStroke;
	double MoveLimitMinStroke;

	double MoveLimitDownSafeArea;	// 간섭 없이 Head down 할 수 있는 위치

	double NZL_PURGE_POS;
	double NZL_CLEAN;
	double NZL_CLEAN_POS;

	//double LASER_TOUCH_ZERO_POS;
	double NZL_TOUCH_POS;

	double DISP_UP_POS;
	double DISP_DOWN_POS;

	double READY_POS;

	double FIRST_UP_POS;

	//double NZL_CHANGE_POS; 

	double BAL_MEASURE_POS;
	double CALIB_LASER_Z_OFFSET;
	double NOZZLE_CENTER_FIRST_POS;

} MOTOR_HZ_TEACH;	// 1mm 단위 

// MOTOR_HZ_TEACH ///////////////////////////////////
typedef struct _MOTOR_HS_TEACH {
	double SPEED_START;
	double SPEED_ACCEL;
	double SPEED_DECEL;
	double SPEED_MAX;

	double SPEED_JOG_START;
	double SPEED_JOG_ACCEL;
	double SPEED_JOG_DECEL;
	double SPEED_JOG_MAX;

} MOTOR_HS_TEACH;	// 1mm 단위 


// DEVICE_SETTING /////////////////////////////////////////////////////////////////////////
typedef struct _DEVICE_SETTING {

	// [LASER_SETTING]
	int COMPORT_LASER;
	int COMPORT_BALANCE1;
	int COMPORT_BALANCE2;

	int COMPORT_BARCODE[4];

	
	// [MOTOR]
	int RESOLUTION_1_CYCLE[AXIS_CNT_ALL];
	double DISTANCE_1_CYCLE[AXIS_CNT_ALL];
	BOOL ENCODER_USE[AXIS_CNT_ALL];

	// [SPD - PlusR]
	int SPD_COMPORTNO;
	int SPD_BAUDRATE;

	// [SPD - Motor]
	int RESOLUTION_1_CYCLE_SPD[SPD_AXIS_MAX];
	double DISTANCE_1_CYCLE_SPD[SPD_AXIS_MAX];
	BOOL ENCODER_USE_SPD[SPD_AXIS_MAX];

} DEVICE_SETTING;	


// MOTOR_HX_PARAMETER /////////////////////////////////////////////////////////////////////////
typedef struct _MOTOR_HX_PARA {
	int HOME_SIGNAL;
	BOOL HOME_DIRECT;
	int HOME_STOP_MODE;

	float HOME_SPEED;
	float HOME_ACCEL;

	float PER_PULSE;
	int PULSE_MODE;

	BOOL M_SIGNAL_PulseEndLimit;
	BOOL M_SIGNAL_MinusEndLimit;
	BOOL M_SIGNAL_PlusSlowLimit;
	BOOL M_SIGNAL_MinusSlowLimit;
	BOOL M_SIGNAL_Inposition;
	BOOL M_SIGNAL_Alarm;
	BOOL IO_SIGNAl;
} MOTOR_HX_PARA;	// 1mm 단위 

// MOTOR_HY_PARAMETER /////////////////////////////////////////////////////////////////////////
typedef struct _MOTOR_HY_PARA {
	int HOME_SIGNAL;
	BOOL HOME_DIRECT;
	int HOME_STOP_MODE;

	float HOME_SPEED;
	float HOME_ACCEL;

	float PER_PULSE;
	int PULSE_MODE;

	BOOL M_SIGNAL_PulseEndLimit;
	BOOL M_SIGNAL_MinusEndLimit;
	BOOL M_SIGNAL_PlusSlowLimit;
	BOOL M_SIGNAL_MinusSlowLimit;
	BOOL M_SIGNAL_Inposition;
	BOOL M_SIGNAL_Alarm;
	BOOL IO_SIGNAl;
} MOTOR_HY_PARA;	// 1mm 단위 

// MOTOR_HZ_PARAMETER /////////////////////////////////////////////////////////////////////////
typedef struct _MOTOR_HZ_PARA {
	int HOME_SIGNAL;
	BOOL HOME_DIRECT;
	int HOME_STOP_MODE;

	float HOME_SPEED;
	float HOME_ACCEL;

	float PER_PULSE;
	int PULSE_MODE;

	BOOL M_SIGNAL_PulseEndLimit;
	BOOL M_SIGNAL_MinusEndLimit;
	BOOL M_SIGNAL_PlusSlowLimit;
	BOOL M_SIGNAL_MinusSlowLimit;
	BOOL M_SIGNAL_Inposition;
	BOOL M_SIGNAL_Alarm;
	BOOL IO_SIGNAl;

	float DIST_PER_DEG;
} MOTOR_HZ_PARA;	// 1mm 단위 
//////////////////////////////////////////////////////////////////////////////////////////////

// ALARM_MODE /////////////////////////////////////////////////////////////////////////
typedef struct _ALARM_MODE {

	// [ALARM_MODE]
	BOOL INITIALIZE_FLICKER_GREEN;
	BOOL INITIALIZE_FLICKER_RED;
	BOOL INITIALIZE_FLICKER_WHITE;
	BOOL INITIALIZE_GREEN;
	BOOL INITIALIZE_RED;
	BOOL INITIALIZE_WHITE;
	BOOL INITIALIZE_BUZZER_1;
	BOOL INITIALIZE_BUZZER_2;
	BOOL INITIALIZE_BUZZER_3;
	BOOL INITIALIZE_BUZZER_4;

	BOOL RUN_FLICKER_GREEN;
	BOOL RUN_FLICKER_RED;
	BOOL RUN_FLICKER_WHITE;
	BOOL RUN_RED;
	BOOL RUN_WHITE;
	BOOL RUN_GREEN;
	BOOL RUN_BUZZER_1;
	BOOL RUN_BUZZER_2;
	BOOL RUN_BUZZER_3;
	BOOL RUN_BUZZER_4;

	BOOL FINISH_FLICKER_GREEN;
	BOOL FINISH_FLICKER_RED;
	BOOL FINISH_FLICKER_WHITE;
	BOOL FINISH_GREEN;
	BOOL FINISH_RED;
	BOOL FINISH_WHITE;
	BOOL FINISH_BUZZER_1;
	BOOL FINISH_BUZZER_2;
	BOOL FINISH_BUZZER_3;
	BOOL FINISH_BUZZER_4;

	BOOL STOP_FLICKER_GREEN;
	BOOL STOP_FLICKER_RED;
	BOOL STOP_FLICKER_WHITE;
	BOOL STOP_GREEN;
	BOOL STOP_RED;
	BOOL STOP_WHITE;
	BOOL STOP_BUZZER_1;
	BOOL STOP_BUZZER_2;
	BOOL STOP_BUZZER_3;
	BOOL STOP_BUZZER_4;

	BOOL EMERGENCY_FLICKER_GREEN;
	BOOL EMERGENCY_FLICKER_RED;
	BOOL EMERGENCY_FLICKER_WHITE;
	BOOL EMERGENCY_GREEN;
	BOOL EMERGENCY_RED;
	BOOL EMERGENCY_WHITE;
	BOOL EMERGENCY_BUZZER_1;
	BOOL EMERGENCY_BUZZER_2;
	BOOL EMERGENCY_BUZZER_3;
	BOOL EMERGENCY_BUZZER_4;

	BOOL HOME_FLICKER_GREEN;
	BOOL HOME_FLICKER_RED;
	BOOL HOME_FLICKER_WHITE;
	BOOL HOME_GREEN;
	BOOL HOME_RED;
	BOOL HOME_WHITE;
	BOOL HOME_BUZZER_1;
	BOOL HOME_BUZZER_2;
	BOOL HOME_BUZZER_3;
	BOOL HOME_BUZZER_4;

	BOOL ERROR_FLICKER_GREEN;
	BOOL ERROR_FLICKER_RED;
	BOOL ERROR_FLICKER_WHITE;
	BOOL ERROR_GREEN;
	BOOL ERROR_RED;
	BOOL ERROR_WHITE;
	BOOL ERROR_BUZZER_1;
	BOOL ERROR_BUZZER_2;
	BOOL ERROR_BUZZER_3;
	BOOL ERROR_BUZZER_4;

	// 수정일자 201602017 // 수정자 : 유건길S // 수정내용 : TowerLamp 작동 Time 추가
	int BUZZER_TIME;

} ALARM_MODE;

typedef struct _TESTER_TEACH {
	SYSTEM_SETTING System_Setting;	

	//////////////////////////////////////////////////////////////////////////
	MOTOR_HX_TEACH Head_X_Teach[HEAD_MAX];
	MOTOR_HY_TEACH Head_Y_Teach[HEAD_MAX];
	MOTOR_HZ_TEACH Head_Z_Teach[NOZZLE_MAX];	

	PROCESS_TEACH Process_Teach[HEAD_MAX];

	//////////////////////////////////////////////////////////////////////////
	DEVICE_SETTING	Device_Setting;
	ALARM_MODE		Device_Alarm_Mode;

} TESTER_TEACH;

//////////////////////////////////////////////////////////////////////////

// AJIN 콘트롤러
typedef struct _COMM_SET_AJIN_FIRST{
	int CommType;				// 0 - serial, 1 - ethernet, 2 - PCI bus, 3 -simulator
	HANDLE Handle;				// communication handle
	CString ConnectionString;	
	int SerialPort;	
	int SerialRate;
	CString EthernetAddress;
	int EthernetConnection;
} COMM_SET_ACS_FIRST;

typedef struct _COMM_SET_AJIN_SECOND{
	int CommType;				// 0 - serial, 1 - ethernet, 2 - PCI bus, 3 -simulator
	HANDLE Handle;				// communication handle
	CString ConnectionString;	
	int SerialPort;	
	int SerialRate;
	CString EthernetAddress;
	int EthernetConnection;
} COMM_SET_ACS_SECOND;
//

typedef struct {
	char Application[100];				// Application Name
	HANDLE Handle;						// Channel's Handle
	DWORD ProcessId;
} COMM_AJIN_CONNECTION_DESC;


typedef struct _IO_LIST {
	CString		IO_No[352][352];
	CString		IO_Define[352][352];
} IO_LIST;

typedef struct {
	BOOL ExitFlag;			// Thread exit flag
	UINT nJobStep;			// 상위 precess step flag
	//UINT nJobStep_Sub;		// 하위 precess step flag
} THREADDATA;


#endif