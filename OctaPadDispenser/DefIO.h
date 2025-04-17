#ifndef __DEFIO_H__
#define	__DEFIO_H__

//#define	CONVEYOR_ON
/////////////////////////////////////////////////////////////////////////////////////////
////////////	IO define 할당 
/////////////////////////////////////////////////////////////////////////////////////////

#define IO_MODULE_MAX							32

//		<<		DISPENSER PC	 >>

//-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*//
//////////////////////////////////////////////////////////////////////////
	// Ajin N3CAT DI32 INPUT MODULE #1
#define	IN_SW_STOP							0 
#define	IN_SW_LEFT_START					1 
#define	IN_SW_RIGHT_START			     	2 
// #define IN_SPARE_1							3
#define	IN_SW_CONTROL_POWER					4 
#define	IN_SW_SERVO_POWER					5 
#define	IN_ACC_EMG							6
#define	IN_AREA_SENSOR						7
#define	IN_FRONT_DOOR						8
#define	IN_SIDE_DOOR						9
#define IN_MAIN_AIR_CHECK					10
#define	IN_RESET_SW							11	
#define	IN_NOZZLE_TOUCH_1					12
#define	IN_NOZZLE_TOUCH_2					13
#define	IN_NOZZLE_TOUCH_3					14
#define	IN_NOZZLE_TOUCH_4					15
#define	IN_NOZZLE1_CLEAN_ON					16
#define	IN_NOZZLE2_CLEAN_ON					17
#define	IN_NOZZLE3_CLEAN_ON					18
#define	IN_NOZZLE4_CLEAN_ON					19
#define	IN_JIG_DETECT_1						20
#define	IN_JIG_DETECT_2						21
#define	IN_JIG_DETECT_3						22
#define	IN_JIG_DETECT_4						23
#define	IN_JIG1_CLAMP_ON					24
#define	IN_JIG2_CLAMP_ON					25
#define	IN_JIG3_CLAMP_ON					26
#define	IN_JIG4_CLAMP_ON					27
// #define IN_									28
// #define IN_									29
// #define IN_									30
#define	IN_SW_OP_START						31 
			
//////////////////////////////////////////////////////////////////////////
// Ajin N3CAT DO32T OUTPUT MODULE
#define OUT_SW_STOP							0	
#define OUT_SW_LEFT_START					1	
#define OUT_SW_RIGHT_START					2	
#define OUT_SW_RESET						3	
#define	OUT_BUZZER_1						4
#define	OUT_BUZZER_2						5
#define	OUT_BUZZER_3						6
#define	OUT_BUZZER_4						7
#define	OUT_DISPENSING_START_1				8
#define	OUT_DISPENSING_START_2				9
#define	OUT_DISPENSING_START_3				10
#define	OUT_DISPENSING_START_4				11
#define	OUT_TOPCON_VAC_SOL					12
// #define OUT_									13
// #define OUT_									14
// #define OUT_									15
#define OUT_DOOR_BY_PASS					16
// #define OUT_									17
#define OUT_NOZZLE_CLEAN_H1_H2				18
#define OUT_NOZZLE_CLEAN_H3_H4				19
#define OUT_JIG1_CLAMP_1					20
#define OUT_JIG2_CLAMP_2					21
#define OUT_JIG3_CLAMP_3					22
#define OUT_JIG4_CLAMP_4					23
#define OUT_ROBOT_TRANSFER_SP1				24
#define OUT_ROBOT_TRANSFER_SP2				25
#define OUT_ROBOT_TRANSFER_SP3				26
#define OUT_ROBOT_TRANSFER_SP4				27
// #define OUT_									28
// #define OUT_									29
// #define OUT_									30
#define OUT_SW_OP_START						31
//-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*//

//-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*//
//////////////////////////////////////////////////////////////////////////
//SPD IO (Fastech)

//--------------------------// INPUT //--------------------------//
//P축 - Start
#define IN_SPD_P1_CYL_UP_POS		0
#define IN_SPD_P1_CYL_DOWN_POS		1
#define IN_SPD_P1_GATE_OPEN_POS		2
#define IN_SPD_P1_GATE_CLOSE_POS	3
#define IN_SPD_P1_ASSEMBLE_CHECK	4
#define IN_SPD_P1_SYRINGE_CHECK		5
#define IN_SPD_P1_SUCTION_VAC		6
#define IN_SPD_P1_SYRINGE_AIR		7
#define IN_SPD_P1_SPARE_3			8

#define IN_SPD_P2_CYL_UP_POS		9
#define IN_SPD_P2_CYL_DOWN_POS		10
#define IN_SPD_P2_GATE_OPEN_POS		11
#define IN_SPD_P2_GATE_CLOSE_POS	12
#define IN_SPD_P2_ASSEMBLE_CHECK	13
#define IN_SPD_P2_SYRINGE_CHECK		14
#define IN_SPD_P2_SUCTION_VAC		15
#define IN_SPD_P2_SYRINGE_AIR		16
#define IN_SPD_P2_SPARE_3			17

#define IN_SPD_P3_CYL_UP_POS		18
#define IN_SPD_P3_CYL_DOWN_POS		19
#define IN_SPD_P3_GATE_OPEN_POS		20
#define IN_SPD_P3_GATE_CLOSE_POS	21
#define IN_SPD_P3_ASSEMBLE_CHECK	22
#define IN_SPD_P3_SYRINGE_CHECK		23
#define IN_SPD_P3_SUCTION_VAC		24
#define IN_SPD_P3_SYRINGE_AIR		25
#define IN_SPD_P3_SPARE_3			26

#define IN_SPD_P4_CYL_UP_POS		27
#define IN_SPD_P4_CYL_DOWN_POS		28
#define IN_SPD_P4_GATE_OPEN_POS		29
#define IN_SPD_P4_GATE_CLOSE_POS	30
#define IN_SPD_P4_ASSEMBLE_CHECK	31
#define IN_SPD_P4_SYRINGE_CHECK		32
#define IN_SPD_P4_SUCTION_VAC		33
#define IN_SPD_P4_SYRINGE_AIR		34
#define IN_SPD_P4_SPARE_3			35

//P축 - End

//G축 - Start
#define IN_SPD_G1_SPARE_1		36
#define IN_SPD_G1_SPARE_2		37
#define IN_SPD_G1_SPARE_3		38
#define IN_SPD_G1_SPARE_4		39
#define IN_SPD_G1_SPARE_5		40
#define IN_SPD_G1_SPARE_6		41
#define IN_SPD_G1_SPARE_7		42

#define IN_SPD_G2_SPARE_1		43
#define IN_SPD_G2_SPARE_2		44
#define IN_SPD_G2_SPARE_3		45
#define IN_SPD_G2_SPARE_4		46
#define IN_SPD_G2_SPARE_5		47
#define IN_SPD_G2_SPARE_6		48
#define IN_SPD_G2_SPARE_7		49

#define IN_SPD_G3_SPARE_1		50
#define IN_SPD_G3_SPARE_2		51
#define IN_SPD_G3_SPARE_3		52
#define IN_SPD_G3_SPARE_4		53
#define IN_SPD_G3_SPARE_5		54
#define IN_SPD_G3_SPARE_6		55
#define IN_SPD_G3_SPARE_7		56

#define IN_SPD_G4_SPARE_1		57
#define IN_SPD_G4_SPARE_2		58
#define IN_SPD_G4_SPARE_3		59
#define IN_SPD_G4_SPARE_4		60
#define IN_SPD_G4_SPARE_5		61
#define IN_SPD_G4_SPARE_6		62
#define IN_SPD_G4_SPARE_7		63

//G축 - End
//--------------------------// OUTPUT //--------------------------//

//P축 - Start
#define OUT_SPD_P1_CYL_UP		0
#define OUT_SPD_P1_CYL_DOWN		1
#define OUT_SPD_G1_PURGE_ON		2
#define OUT_SPD_P1_SPARE_2		3
#define OUT_SPD_P1_SPARE_3		4
#define OUT_SPD_P1_SPARE_4		5
#define OUT_SPD_P1_SPARE_5		6
#define OUT_SPD_P1_SPARE_6		7
#define OUT_SPD_P1_SPARE_7		8

#define OUT_SPD_P2_CYL_UP		9
#define OUT_SPD_P2_CYL_DOWN		10
#define OUT_SPD_G2_PURGE_ON		11
#define OUT_SPD_P2_SPARE_2		12
#define OUT_SPD_P2_SPARE_3		13
#define OUT_SPD_P2_SPARE_4		14
#define OUT_SPD_P2_SPARE_5		15
#define OUT_SPD_P2_SPARE_6		16
#define OUT_SPD_P2_SPARE_7		17

#define OUT_SPD_P3_CYL_UP		18
#define OUT_SPD_P3_CYL_DOWN		19
#define OUT_SPD_G3_PURGE_ON		20
#define OUT_SPD_P3_SPARE_2		21
#define OUT_SPD_P3_SPARE_3		22
#define OUT_SPD_P3_SPARE_4		23
#define OUT_SPD_P3_SPARE_5		24
#define OUT_SPD_P3_SPARE_6		25
#define OUT_SPD_P3_SPARE_7		26

#define OUT_SPD_P4_CYL_UP		27
#define OUT_SPD_P4_CYL_DOWN		28
#define OUT_SPD_G4_PURGE_ON		29
#define OUT_SPD_P4_SPARE_2		30
#define OUT_SPD_P4_SPARE_3		31
#define OUT_SPD_P4_SPARE_4		32
#define OUT_SPD_P4_SPARE_5		33
#define OUT_SPD_P4_SPARE_6		34
#define OUT_SPD_P4_SPARE_7		35


//P축 - End

//G축 - Start
// #define OUT_SPD_G1_PURGE_ON		36
// #define OUT_SPD_G2_PURGE_ON		37
// #define OUT_SPD_G3_PURGE_ON		38
// #define OUT_SPD_G4_PURGE_ON		39


//G축 - End
//-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*//
#endif