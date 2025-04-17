#ifndef __DEFCOMMON_H__
#define	__DEFCOMMON_H__


/////////////////////////////////////////////////////////////////////////////////////////
#define WM_POPUP_MSG_ALARM				WM_USER+10
#define WM_POPUP_MSG_NORMAL				WM_USER+11

#define WM_POPUP_START_HOME				WM_USER+20

#define WM_MEASUREDISP					WM_USER+100

#define WM_INIT_ORIGIN					(WM_USER+112)
#define WM_DRAW_MODE_CHANGE				(WM_USER+150)

#define WM_RECIPE_LOAD					(WM_USER+200)

#define WM_VISION_ALIGN_START			(WM_USER+500)
#define WM_VISION_ALIGN_STOP			(WM_USER+501)

#define WM_VISION_FOCUS_START			(WM_USER+502)
#define WM_VISION_FOCUS_STOP			(WM_USER+503)

#define START			1
#define END				0

#define TIME	1001
#define VEL		2001
#define DIST	3001
/////////////////////////////////////////////////////////////

// Summary 관련 ///////////////////////////////////////
#define FAIL			0
#define PASS			1
#define ERR				2

//////////////////////////////////////////////////////////////////////////////////////////////////
#define TRAY_INPUT_1		0
#define TRAY_INPUT_2		1
#define TRAY_MAX			1	// Head당 트레이 갯수

#define MAX_MEASURED_DATA	1000		// 측정된데이타Max
//////////////////////////////////////////////////////////////////////////////////////////////////

#define DOTTING_MAX			500	//
#define LINE_MAX			500	//
#define GAP_MAX				200
#define LASER_MEASURE_MAX	5000
#define LASER_POINT_MAX		50

#define PATTERN_MAX			200

//Jig Status
//0 : Disable, 1 : Ready, 2 : PASS, 3 : Mark Fail, 4 : Edge Fail, 5 : Height Fail, 6 : Vac Fail, 7 : Dispensing Fail
//0 : Disable, 1 : Ready, 2 : PASS, 3 : Height Fail, 4 : Jig Connect Fail, 5 : Dispensing Fail

#define JIG_DISABLE				0
#define JIG_READY_CLAMP			1
#define JIG_READY_UNCLAMP		2
#define JIG_PASS				3
#define JIG_HEIGHT_FAIL			4
#define JIG_PROCESSING			5
//#define JIG_DISP_FAIL			5

/////////////////////////////////////////////////////////////

// Timer ////////////////////////////////////////////////////////////////////////////////
// Auto
#define TIMER_AUTO_MONITOR			1	// seq, button enable 갱신
#define TIMER_AUTO_PROCESS_TIME		2
#define TIMER_AUTO_STATE_MONITOR	3

#define TIMER_SCAN_Device_Motion	10
#define TIMER_BUZZER_OFF			11
#define TIMER_ONLINE_CHECK			12
#define TIMER_PASSFAIL_DISPLAY		13
#define TIMER_WORKING_SET			14
#define TIMER_EXT_IO_MONITOR		15
#define TIMER_DISPLAY_ERROR_STATUS	16


// Process Check
#define TIMER_PROCESS_STATUS       	47
#define TIMER_PROCESS_STATUS_AUTO   50
#define TIMER_PROCESS_STATUS_REINSP	51
#define TIMER_PROCESS_STATUS_REVIEW	52

// IO dlg monitor
#define TIMER_IO_CHECK				60

// Tab Control
// 0 : Workinfo로 전환, 1 : Review로 전환 , 2 : ECSinfo로 전환, 3 : Main IO로 전환
#define TIMER_Tab_Workinfo			70
#define TIMER_Tab_MainIO			73

// Jog dlg 
#define TIMER_JOG_ORG				102
#define TIMER_JOG_RUN				103
#define TIMER_JOG_HEAD_STATUS		107
#define TIMER_JOG_PARA_STATUS		108
#define TIMER_JOG_CHART_STATUS		109

// TesterView
#define TIMER_MOTOR_ALARM_CHECK		150
#define TIMER_SUB_PRG_CHECK			151
#define TIMER_INIT_ORIGIN			152
#define TIMER_EQP_PROCESS_STATUS  	154
#define TIMER_SAVE_LAST_DATA  		155
#define	TIMER_BAL_MEASURE			156
#define TIMER_AREA_SENSOR			158
#define TIMER_BUTTON_CONTROL		159
#define	TIMER_OP_SW_CHECK			160
#define	TIMER_STATUS_RESET			161
#define	TIMER_DOOR_INTERLOCK		162
#define	TIMER_DOOR_INTERLOCK		162
#define TIMER_JIG_STATUS			163

#define	TIMER_COUNT_RESET			164
#define	TIMER_COUNT_SAVE_LOG		165
#define TIMER_SW_LED_SYNC			166
#define	TIMER_DISP_PRESSURE_LOG		167

#define TIMER_DISP_TIME_CHECK_H1	200
#define TIMER_DISP_TIME_CHECK_H2	201
#define TIMER_DISP_TIME_CHECK_H3	202
#define TIMER_DISP_TIME_CHECK_H4	203


// Dlg_HandlerHandlerEasySetting
#define TIMER_MOTOR_POS_STATS_FAS	250

#define TIMER_TOTAL_SUM				300

#define TIMER_DLG_SETUP				400

#define TIMER_LASER_COM_CHECK		500		// COM Port 통신 Check

/////////////////////////////////////////////////////////////////////////////////////////
//Process Status
#define SYS_AUTO     	0x1000
#define SYS_MANUAL   	0x2000
#define SYS_ERROR    	0x3000


// Error ///////////////////////////////////////////////
#define ERR_WARNING   	0x0010
#define ERR_SOFTALARM 	0x0020	// 변경 #define ERROR_LIGHT		0
#define ERR_HARDALARM 	0x0030	// 변경 #define ERR_HARDALARM		1

// 0: +PLIM // 1: +MLIM  // 2: +- All LIM
#define ERR_P_LIMIT		0x0040
#define ERR_N_LIMIT		0x0050
#define ERR_ALL_LIMIT	0x0060

/////////////////////////////////////////////////////////////////////////////////////////
#define ALIGNLEFT		0
#define ALIGNCENTER		1
#define ALIGNRIGHT		2

/////////////////////////////////////////////////////////////////////////////////////////
#define SQRT 1.414

/////////////////////////////////////////////////////////////////////////////////////////
#define VISION_ALIGN_RESULT_ERROR				19
#define LASER_RESULT_ERROR						21


/////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////

// Home flag ///////////////////////////////////////////////
#define HomeStatusSetREADY			0
#define HomeStatusSetPROCESSING		1
#define HomeStatusSetERROR			2
#define HomeStatusSetFINISH			3
/////////////////////////////////////////////////////////////////////////////////////////

#define MOTION_DISP_MOVE_LOAD			11
#define MOTION_DISP_MOVE_ALIGN			13

/////////////////////////////////////////////////////////////////////////////////////////

#define INTERLOCK_MOTION_HEAD					1
#define INTERLOCK_DIO_TURN						2
#define INTERLOCK_DIO_AREASENSOR				3
#define INTERLOCK_DIO_AREASENSOR_NO_SKIP		4
#define INTERLOCK_CLEAN_CYL_OPEN				5
/////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////
#define Display_Alarm_MC_EMG				1
#define Display_Alarm_MC_DoorOpen			2
#define Display_Alarm_MC_ModDrop			3
#define Display_Alarm_MC_DropCylDetect		4
#define Display_Alarm_MC_Z_Axis_AirCyl		5
#define Display_Alarm_MC_CCLinkFail			6
#define Display_Alarm_MC_GripperVacuumFail	7

#define Display_Alarm_Motor_AmpFault		11
#define Display_Alarm_Motor_Enable			12
#define Display_Alarm_Motor_AxisStatus		13
#define Display_Alarm_Motor_LimitDetect		14
#define Display_Alarm_Motor_HomeFlag		15
/////////////////////////////////////////////////////////////////////////////////////////

#define DISPLAY_HEAD_NO	1
#define DISPLAY_TRAY_NO	2
#define DISPLAY_SEQUENCE_NO	3

#define POSITION_1			0
#define POSITION_2			1
#define POSITION_ALL		2
#define POSITION_UNKNOWN	-1

#define LEFT	1
#define RIGHT	2
#define UP		3
#define DOWN	4

#define	Thread_DISP		0
#define Thread_MAIN		1
#define	Thread_EXTN		2
#define Thread_Last		3

//transfrom
namespace CoorindateDefine
{
	enum XYZ_ID
	{
		X = 0,
		Y = 1,
		MAX_XYZ_ID
	};
}

namespace TOPEngDefine
{
	enum ALIGN_ID
	{
		LT_RB = 0,
		LB_RT,
		LT_RB_LB_RT
	};
}

//////////////////////////////////////////////////////////////////////////


#define SPD_H1			0
#define SPD_H2			1
#define SPD_H3			2
#define SPD_H4			3
#define SPD_HEAD_MAX	4

#define RETURN_ERROR		-1
#define RETURN_CONTINUE		0
#define RETURN_END			1

#define CYL_UP_POS		0
#define CYL_DOWN_POS	1

#define G_OPEN_POS		0
#define G_CLOSE_POS		1

#endif
