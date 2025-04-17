#ifndef __DEFCOMMON_MOTION_H__
#define	__DEFCOMMON_MOTION_H__

/////////////////////////////////////////////////////////////////////////////////////////
////////////	MOTOR Motion วาด็ 
/////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////	
//#define AJIN_CorlNo_First		0
//#define AJIN_CorlNo_Second	1

#define NO_AXIS			1000

#define AXIS_CNT_ALL	6 
#define AXIS_CNT_GROUP	6 

#define MAX_MODULE_IO_NO 32

#define HEAD_A			0
#define HEAD_MAX		1

#define NOZZLE_1		0
#define NOZZLE_2		1
#define NOZZLE_3		2
#define NOZZLE_4		3
#define NOZZLE_MAX		4

#define HEAD_X_A		0
#define HEAD_Y_A		1
#define HEAD_Z1_A		2
#define HEAD_Z2_A		3
#define HEAD_Z3_A		4
#define HEAD_Z4_A		5

#define RUN_AUTO				0
#define RUN_PASS_WITH_LASER		1
#define RUN_PASS_NO_LASER		2
#define RUN_DRY					3
#define RUN_DISP_TEST			4

// 1: +PLIM // 2: +NLIM  // 3: +- All LIM
#define LIMIT_NO		0
#define LIMIT_P			1
#define LIMIT_N			2
#define LIMIT_ALL		3


#define SPD_AXIS_P1		0
#define SPD_AXIS_P2		1
#define SPD_AXIS_P3		2
#define SPD_AXIS_P4		3
#define SPD_AXIS_G1		4
#define SPD_AXIS_G2		5
#define SPD_AXIS_G3		6
#define SPD_AXIS_G4		7
#define SPD_AXIS_MAX	8
	



#endif