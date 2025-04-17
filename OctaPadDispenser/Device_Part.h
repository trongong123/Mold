// Device_Part.h: interface for the CDevice_Part class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_Device_Part_H__268A46F5_726A_45A4_A5A3_C15B0F08F06C__INCLUDED_)
#define AFX_Device_Part_H__268A46F5_726A_45A4_A5A3_C15B0F08F06C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// Dispensing Return ////////////////////////////////////////////////////////////////////
#define RETURN_ERROR_DISP_LASER_LIMIT		-1
#define RETURN_ERROR_DISP_MOTION			-2
#define RETURN_ERROR_DISP_VAC				-3
/////////////////////////////////////////////////////////////////////////////////////////

// Switch Lamp Control Define ///////////////////////////////////////////////////////////
#define	SWITCH_LAMP_ALL_OFF				21
#define	SWITCH_LAMP_RUN					22
#define	SWITCH_LAMP_TRAY_CHANGE			23
#define	SWITCH_LAMP_STOP				24
#define	SWITCH_LAMP_WORKING_READY		25

/////////////////////////////////////////////////////////////////////////////////////////

//TOWER & BUZZER ////////////////////////////////////////
#define LAMP_INITIALIZE		1
#define LAMP_RUN			2
#define LAMP_FINISH			3
#define LAMP_STOP			4
#define LAMP_EMERGENCY		5
#define LAMP_HOME			6
#define LAMP_ERROR			7
#define LAMP_OPERATOR_CALL	8
#define LAMP_ALL_OFF		9

#define BUZZER_STOP			10
#define BUZZER_OP_CALL		11
#define BUZZER_INIT			12
#define BUZZER_WARNING		13
#define BUZZER_ERROR		14
/////////////////////////////////////////////////////////////////////////////////////////


class CDevice_Part
{
public:
	TESTER_RECIPE m_TesterRecipe;

	CString strLog;
	double dCurrentPos_X[HEAD_MAX];
	double dCurrentPos_Y[HEAD_MAX];

	void ButtonLED_Control(int iSwitchLampMode);
	void TowerLampControl(int iStatus, int iHeadNo=HEAD_A);// Vaccum OnOff때문에 Head인자 추가 [10/29/2016 Administrator]

	BOOL CheckInterlock(int InterlockBlock);

	BOOL Check_AreaSensorOn();
	BOOL Check_EMS_Switch();

	BOOL CheckStopInputEvent(int iHeadNo);

	BOOL Check_MotionServoLimit();
	BOOL Check_MotionServoAlarm();

	BOOL Head_Z_Move_Up_Pos(int iHeadNo, BOOL wait, BOOL bSkipCheck=FALSE, BOOL bDownSpeed=FALSE);
	BOOL Single_Head_Z_Move_Up_Pos(int iHeadNo, BOOL wait);

	BOOL Head_Z_Move_DryRun_Pos(int nPoint, BOOL wait);

	BOOL Head_Z_Move_Laser_Zero_Pos(int iHeadNo, BOOL wait, double *dOffset);	
	BOOL Head_Z_Move_Auto_Laser_Zero_Pos(int iHeadNo, BOOL wait, double *dOffset, int nPatNo, int iGapMeasurePoint);		

	int  Head_Z_Move_Dispensing_Pos(int iHeadNo, BOOL bUpPosi, BOOL wait, BOOL bNzlTouchCalEnable=TRUE, BOOL bLaserRangeCheckEnable=TRUE, double dDispOffset=0.0, BOOL bCalib=TRUE, BOOL bFirstZUpMoveUse=FALSE, BOOL bProcessingUse=FALSE, int nPatNo = 0, int nPointNo = 0, BOOL bFirstPointDownSpeed = FALSE);	
	BOOL Head_Z_Move_Nzl_Clean_Pos(int iHeadNo, BOOL wait);	
	BOOL Head_Z_Move_Nzl_Touch_Pos(int iHeadNo, BOOL wait, double dOffset=0.0);	
	BOOL Head_Z_Move_Nozzle_Clean_Pos(int iHeadNo, BOOL wait);
	BOOL Head_Z_Move_Epoxy_Purge_Pos(int iHeadNo, BOOL wait);

	BOOL Head_XY_Move_Epoxy_Purge_Pos(int iHeadNo, BOOL wait);
	BOOL Head_XY_Move_Air_Purge_Pos(int iHeadNo, BOOL wait);
// 	BOOL Head_XYZ_Move_Nozzle_Change_Pos(int iHeadNo, BOOL wait, BOOL bDownSpeed=FALSE);

	BOOL Head_XYZ_Move_Ready_Pos(int iHeadNo, BOOL wait, BOOL bDownSpeed=FALSE);
	BOOL Head_XY_Move_Laser_Touch_Pos(int iHeadNo, BOOL wait);
//	BOOL Head_XY_Move_Laser_CM_Pos(int iHeadNo, int iTrayNo, int iSeqNo, int iGapMeasurePoint, BOOL wait);
//	BOOL Head_XY_Move_Laser_CM_Pos(int iHeadNo, int iTrayNo, int iSeqNo, int iGapMeasurePoint, BOOL wait, double X_Offset, double Y_Offset);
	BOOL Head_XY_Move_Laser_Point_Auto(int iHeadNo, int iTrayNo, int iSeqNo, int iGapMeasurePoint, BOOL wait);
	BOOL Head_XY_Move_Disp_Drop_Pos(int iHeadNo, int iPatNo, int iTrayNo, int iSeqNo, int iCornerPosition, BOOL bAlign_Enable, BOOL wait);// n1Point2ShotMode // 0:사용안함.  // 1:2shot 중 첫번째 // 2:2shot 중 두번째
	BOOL Head_XY_Move_Disp_First_Pos(int iHeadNo, int nPatternNo, int iTrayNo, int iSeqNo, BOOL bAlign_Enable, BOOL wait);
	BOOL Head_XY_Move_Disp_Line_Repeat_Pos(int iHeadNo, int iTrayNo, int iSeqNo, BOOL bAlign_Enable, BOOL wait, double dXOffset=0.0, double dYOffset=0.0, double dZOffset=0.0, double dLineSpeed=0.0);
	BOOL Head_XY_Move_Disp_Line_First_Pos_interpolation(int iHeadNo, int nPatternNo, int iTrayNo, int iSeqNo, BOOL bAlign_Enable, BOOL wait, int nNode, int nVisionIndex = 0);
	
	BOOL Head_XY_Move_MasterJigZ_Zero_Pos(int iHeadNo, BOOL bwait);
	BOOL Head_XY_Move_Niddle_Zero_Pos(int iHeadNo, int iTrayNo, int iSeqNo, BOOL wait, BOOL bDownSpeed=FALSE,double dAlignX=0.0,double dAlignY=0.0);
	BOOL Head_Z_Move_Align_XY_Pos(int iHeadNo, BOOL bUpPosi, BOOL wait);
	BOOL Head_XY_Move_Laser_Jig_Z_Zero_Pos(int iHeadNo, BOOL wait);

	BOOL Head_XY_Move_Bal_Measure_Pos(int iHeadNo, int nIndex, BOOL wait);
	BOOL Head_Z_Move_Bal_Measure_Pos(int iHeadNozzleNo, BOOL wait);


	BOOL Head_XYZ_Move_Conti_Interpolation_Pos(int iHeadNo, int nPatternNo, int iTrayNo, int iSeqNo, BOOL bAlign_Enable, BOOL wait, double dXOffset=0.0, double dYOffset=0.0, double dZOffset=0.0, 
		double dCirCenter_XOffset = 0.0, double dCirCenter_YOffset=0.0, double dCir_AngleOffset=0.0, double dLineSpeed=0.0, int nCirInter=FALSE, int nIndex=0, int nVisionIndex = 0, int nGapIndex = 0);

	BOOL Head_XY_Move_Nzl_Clean_Pos(int iHeadNo, int iCleanCount, BOOL wait, BOOL bDownSpeed=FALSE);
	BOOL Head_XY_Move_Nzl_Touch_Pos(int iHeadNo, BOOL wait);
	BOOL Head_XY_Move_Nozzle_Clean_Pos(int iHeadNo, int iCleanCount, BOOL wait);
	//BOOL Head_XY_Move_Nzl_Cal_XY_Pos(int iHeadNo, double dOffsetX, double dOffsetY, BOOL wait);
	BOOL Head_XY_Move_DryRun_Pos(int nPoint, BOOL wait);

	void SetBeginNode(int iHeadNo);
	void SetEndNode(int iHeadNo);	

	void SetBeginNode_4Axis(int iHeadNo); //YJCHO
	void SetEndNode_4Axis(int iHeadNo);	//YJCHO

	CDevice_Part();
	virtual ~CDevice_Part();	
	
	BOOL Dispensing_Start(int iHeadNo, BOOL bWait = TRUE, double dDispTime = 1.0);
	BOOL Dispensing_Stop(int iHeadNo);
	BOOL Dispensing_All_Stop();
	BOOL Motion_Dispensing_Line(int iHeadNo, int nPatternNo, int iTrayNo, int iSeqNo, BOOL bUseAlign, double WaitTime);		// 1개의 노즐핀으로 Line dispensing 할 경우


	BOOL Motion_Nozzle_Clean(int iHeadNo);

	int Motion_Dispensing_Point(int iHeadNo, int nPatternNo, int iTrayNo, int iSeqNo, BOOL bUseAlign); //, double WaitTime);
	BOOL Head_Z_Moving_Up_Dispensing(int iHeadNo, int nPatternNo, BOOL wait, int nIndex, int nMode);


	BOOL CheckDoorInterlock();

	BOOL NozzleClean_CYL_On(int iHeadNo, BOOL bOn, BOOL bwait);
	BOOL Check_NozzleCleanOn(int iHeadNo, BOOL bOn, BOOL bwait);

	BOOL JigClamp_On(int iHeadNo, BOOL bOn, BOOL bwait);
	BOOL Check_JigClamp_On(int iHeadNo, BOOL bOn, BOOL bwait);

	//-------------------------------------------------------------------
	//SPD 관련 함수 추가 - 김범수K
	BOOL Head_Z_Move_Nzl_BaseTouch_Pos(int iHeadNozzleNo, BOOL wait);

	BOOL Suction_Start_SPD(BOOL bwait, BOOL bBubbleUse=FALSE, int nAutoBalanceTypeNo=-1);
	BOOL Dispensing_Start_SPD( BOOL bwait, BOOL bDummyUse=FALSE, BOOL bPosCheck=TRUE, int nAutoBalanceTypeNo=-1);
	BOOL Pump_StopCheck_SPD(int nCheckPos, BOOL bDummyUse=FALSE, int nAutoBalanceTypeNo=-1);

	BOOL Move_SPD_P_AbsMove(int iHeadNo, double dDist);
	BOOL Move_SPD_G_AbsMove(int iHeadNo, double dDist);
	BOOL Move_SPD_P_IncMove(int iHeadNo, double dDist);
	BOOL Move_SPD_G_IncMove(int iHeadNo, double dDist);
	BOOL Move_SPD_P_ReadyPos(int iHeadNo, BOOL bwait);									//토출 시작 위치 (Sucktion End 위치)
	BOOL Move_SPD_P_SuctionPos_Multi(BOOL bwait, BOOL bBubbleUse=FALSE, int nAutoBalanceTypeNo=-1);
	BOOL Move_SPD_P_BaseDropEndPos(int iHeadNo, BOOL bwait, BOOL bDummyUse=FALSE);		//토출 완료 위치
	BOOL Move_SPD_P_BaseDropEndPos_Multi(BOOL bwait, BOOL bDummyUse=FALSE, int nAutoBalanceTypeNo=-1);				//토출 완료 위치
	BOOL Move_SPD_P_AssemblePos(int iHeadNo, BOOL bwait);								//조립 위치
	
	BOOL Move_SPD_G_GatePos(int iHeadNo, int iPosition, BOOL bwait);
	BOOL Move_SPD_G_GatePos_Multi( int iPosition, BOOL bwait, int nAutoBalanceTypeNo=-1 );

	BOOL SPD_Piston_CYL_Move(int iHeadNo, int iCylPos, BOOL bwait);

	BOOL Check_SPD_G_Position(int iHeadNo, int iPosition, BOOL bwait);
	BOOL Check_SPD_Piston_CYL_Pos(int iHeadNo, int iCylPos, BOOL bwait);
	BOOL Check_SPD_PumpDetect(int iHeadNo);
	BOOL Check_SPD_SyringeDetect(int iHeadNo);
	BOOL Check_SPD_SyringeAir(int iHeadNo);
	BOOL Check_SPD_VacSensor(int iHeadNo, BOOL bOn, BOOL bwait);
};

#endif // !defined(AFX_Device_Part_H__268A46F5_726A_45A4_A5A3_C15B0F08F06C__INCLUDED_)
