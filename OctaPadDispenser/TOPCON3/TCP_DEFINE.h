
#pragma once

//----------------------------------------------------------------
//           DEFINITIONS
static const int	PACKET_SIZE			= 3;

static const int	MAX_DISPENSER		= 32;
// static const int	MAX_SWINFO_LENGTH	= 255;
static const int	MAX_STATE			= 5;
static const int	MAX_ERROR			= 7;

static const int	MAX_FLASH_RWSIZE	= 64;

enum _STATE {
	STATE_VACUUMCONTROL = 1,
	STATE_SAMPLING,
	STATE_DISPENSING,
	STATE_SETVACUUM,
	STATE_SETZERO
};

static const BYTE	ERROR_VACUUM		= 0x01;
static const BYTE	ERROR_EXHAUST		= 0x02;
static const BYTE	ERROR_FLUIDVALUE	= 0x04;
static const BYTE	ERROR_REMOTE		= 0x08;
static const BYTE	ERROR_PRESSURELOW	= 0x10;
static const BYTE	ERROR_SBLOW			= 0x20;
static const BYTE	ERROR_CHANNELERR	= 0x40;

enum _SOCKET {
	SOCKET_CONNECTED = 0,		// 연결되었음.. 잘 통신중..
	SOCKET_TRYCONN,				// 연결 시도 중... 결과가 나오겠지..
	SOCKET_UNPLUGED,			// 응답이 없음.
	SOCKET_DISCONN,				// Close 메세지를 받음.
	SOCKET_BEFORECONN,			// 연결 시도 전.
	SOCKET_CLOSE,				// shutdown 실행 함.
	SOCKET_EXIT					// 완전 종료.
};

#define SENSER_MESURETEMPER		0x03
#define SENSER_MESUREHUMID		0x05
#define SENSER_READREGISTER		0x07
#define SENSER_WRITEREGISTER	0x06
#define SENSER_SOFTRESET		0x1E


static const BYTE	MODE_PULSEORCONT		= 0x80;
static const BYTE	MODE_REMAININGCHECK		= 0x40;
static const BYTE	MODE_VACUUMCONTROL		= 0x20;
static const BYTE	MODE_SBCREMAINING		= 0x10;

static const BYTE	MODE_CONTROLRISING		= 0x08;
static const BYTE	MODE_CONTROLFALLING		= 0x04;
static const BYTE	MODE_EXHORVACUUM		= 0x01;


static LPCTSTR MODETXT_CONTINUOUS		= _T("Continuous");
static LPCTSTR MODETXT_PULSE			= _T("Pulse");
static LPCTSTR MODETXT_ON				= _T("ON");
static LPCTSTR MODETXT_OFF				= _T("OFF");

static LPCTSTR MODETXT_VACUUMCONTROL	= _T("ON");
static LPCTSTR MODETXT_VACOPEN			= _T("SOL_CLOSE");
static LPCTSTR MODETXT_EXHOPEN			= _T("EHX_OPEN");

static LPCTSTR BTNTXT_STARTDISPENSING	= _T("START DISPENSING");
static LPCTSTR BTNTXT_STOPDISPENSING	= _T("STOP DISPENSING");
static LPCTSTR BTNTXT_STARTSETVACUUM	= _T("START\nSET VACUUM");
static LPCTSTR BTNTXT_STOPSETVACUUM		= _T("STOP\nSET VACUUM");

//----------------------------------------------------------------
//           STRUCTURE
#pragma pack(1)

typedef struct
{
	BYTE	mode;
	LONG	staticpressure;
	DWORD	dispensingtime;
	LONG	full_ref;
	LONG	empty_ref;
	LONG	empty_vacuum;
	WORD	fluid_alarm;
	WORD	full_sbtime;
	WORD	empty_sbtime;

	WORD	exh_beforesb;
	WORD	exh_aftersb;
	WORD	vacuum_deadzone;

	WORD	Vac_Ctrl_Time;
	WORD	Vac_Set_Time;
	WORD	Vac_Err_Time;
	WORD	Exh_Err_Time;
	WORD	Pressure_Div;
	WORD	Time_Mul;
	WORD	Err_Mask;

	LONG	Fluid_Checklength;
	WORD	Time_Aftercheck;
	WORD	Time_Falling;
	LONG	EndPressure;
	BYTE	VVTime_Full;
	BYTE	VVTime_Emtpy;

	short	PressureGradient;

	LONG	ChangePressure/*valueAAA*/;
	USHORT	CtrlTime_To_ChangePressure/*valueBBB*/;
	USHORT	CtrlTime_To_StaticPressure/*valueCCC*/;
	USHORT	CtrlTime_At_ChangePressure/*valueDDD*/;
	USHORT	valueEEE;

	USHORT	CtrlTime_At_StartPressure/*valueFFF*/;
	USHORT	SB_Before_Disp/*valueGGG*/;

	USHORT	valueHHH;
	USHORT	valueIII;

	LONG	VacPressure/*TOP2 추가 Vacuum 설정압*/;
	short	SB_StartPressure/*TOP2 추가 SB시작압*/;
	short	LowVacPressure/*TOP2 추가 Low Vacuum 설정압*/;
	BYTE	OpenDelayTime/*TOP2 추가 Sol Open Delay Time*/;

	LONG	ChangePressure2/*valueAAA*/;
	USHORT	CtrlTime_To_ChangePressure2/*valueBBB*/;
	USHORT	CtrlTime_To_StaticPressure2/*valueCCC*/;
	USHORT	CtrlTime_At_ChangePressure2/*valueDDD*/;

	short	ScrewSolVacPressure;
	USHORT	ScrewVacTime;
	BYTE	DrawType;

	short	ScrewFirstVacPressure;		//ehji 171012
	BYTE	ScrewFirstVacTime;				//ehji 171012

	BYTE	DropBlock1PressPercent;
	BYTE	DropBlock2PressPercent;
	BYTE	DropBlock3PressPercent;
	BYTE	UseDropBlock;
	BYTE	RiseBlock1PressPercent;
	BYTE	RiseBlock2PressPercent;
	BYTE	RiseBlock3PressPercent;
	BYTE	UseRiseBlock;
	BYTE	StartBlock1PressPercent;
	BYTE	StartBlock2PressPercent;
	BYTE	StartBlock3PressPercent;

	LONG	ChangePressure3/*valueAAA*/;
	USHORT	CtrlTime_To_ChangePressure3/*valueBBB*/; // kylee 170209 type change
	USHORT	CtrlTime_To_StaticPressure3/*valueCCC*/; 
	USHORT	CtrlTime_At_ChangePressure3/*valueDDD*/;

	LONG	ChangePressure4/*valueAAA*/;
	USHORT	CtrlTime_To_ChangePressure4/*valueBBB*/; // kylee 170209 type change
	USHORT	CtrlTime_To_StaticPressure4/*valueCCC*/; 
	USHORT	CtrlTime_At_ChangePressure4/*valueDDD*/;

	LONG	ChangePressure5/*valueAAA*/;
	USHORT	CtrlTime_To_ChangePressure5/*valueBBB*/; // kylee 170209 type change
	USHORT	CtrlTime_To_StaticPressure5/*valueCCC*/; 
	USHORT	CtrlTime_At_ChangePressure5/*valueDDD*/;

	LONG	ChangePressure6/*valueAAA*/;
	USHORT	CtrlTime_To_ChangePressure6/*valueBBB*/; // kylee 170209 type change
	USHORT	CtrlTime_To_StaticPressure6/*valueCCC*/; 
	USHORT	CtrlTime_At_ChangePressure6/*valueDDD*/;

	USHORT Spare[15];

} PARAM, *LPPARAM;

typedef struct 
{
	WORD	program_no;
	PARAM	param;
} PARAM_EX, *LPPARAM_EX;

typedef struct 
{
	BYTE	state;
	BYTE	error;

	LONG	pressure;
	WORD	fluidvalue;
	DWORD	dispcount;
	LONG	a_reg_value;
	LONG	v_reg_value;
	WORD	presscont_count;
} CURRSTATE, *LPCURRSTATE;

typedef struct
{
	LONG	StartAddr;
	BYTE	ArraySize;
	BYTE	DataArray[MAX_FLASH_RWSIZE][2];
} FLASHBLOCK, *LPFLASHBLOCK;

typedef struct 
{
	BYTE	Mode;
	WORD	wProfileLength;
} CORNER_PARAM, *LPCORNER_PARAM;

typedef struct 
{
	LONG	lProfileBuffer[50];		// 50 x 20 = 1000 data
} CORNER_PROFILE, *LPCORNER_PROFILE;


#pragma pack()

//----------------------------------------------------------------
//           CUSTOM MESSAGES

static const int	WSAERR_USER			= 1000;

static const int	WSAERR_SOCKETERR	= (WSAERR_USER + 1);
static const int	WSAERR_CONNERR		= (WSAERR_USER + 2);

//----------------------------------------------------------------
//           FRAME TYPE

static const BYTE	FRAME_GETSWINFO				= 0x00;
static const BYTE	FRAME_GETPROGRAM			= 0x01;
static const BYTE	FRAME_SAVEPROGRAM			= 0x02;
static const BYTE	FRAME_GETPARAMETER			= 0x03;
static const BYTE	FRAME_SETPARAMETER			= 0x04;
static const BYTE	FRAME_SETZEROPRESSURE		= 0x05;
static const BYTE	FRAME_STARTSETVACUUM		= 0x06;
static const BYTE	FRAME_STOPSETVACUUM			= 0x07;
static const BYTE	FRAME_SAMPLING				= 0x08;
static const BYTE	FRAME_DISPENSINGSTART		= 0x09;
static const BYTE	FRAME_DISPENSINGSTOP		= 0x0A;
static const BYTE	FRAME_RESETCOUNTER			= 0x0B;
static const BYTE	FRAME_CURRENTSTATE			= 0x0C;
static const BYTE	FRAME_TEST					= 0x0D;
static const BYTE	FRAME_GETSYSPARAMETER		= 0x0E;
static const BYTE	FRAME_SETSYSPARAMETER		= 0x0F;

static const BYTE	FRAME_ERASEREBOOT			= 0x10;
// static const BYTE	FRAME_WRITEFLASH			= 0x11;
static const BYTE	FRAME_READFLASH				= 0x12;

static const BYTE	FRAME_REBOOT				= 0x13;
static const BYTE	FRAME_TEST5001				= 0x14;

static const BYTE	FRAME_RESETERRORS			= 0x15;
static const BYTE	FRAME_DISPENABLE			= 0x30;	//ssh 090922 IO 토출 Enable/Disable

static const BYTE	FRAME_CORNERMETHOD			= 0x32;
static const BYTE	FRAME_CORNERPROFILE1		= 0x33;	// 0x33 - 0x46, 50 x 20 = 1000 data (1000msec에 대한 data)

#define FRAME_SENSERCOMMAND			0xA5
#define FRAME_SENSERCOMMAND2		0xA6

//----------------------------------------------------------------
//           PING 

static const int	DEF_PACKET_SIZE		= 32;
static const int	MAX_PACKET_SIZE		= 1024;

static const int	ICMP_MIN		= 8;
static const int	ICMP_ECHO		= 8;
static const int	ICMP_ECHOREPLY	= 0;

/////////////////////////////////////////////////////////////////////////////
// IpHeader

typedef struct
{
	unsigned int h_len:4;          // length of the header
	unsigned int version:4;        // Version of IP
	unsigned char tos;             // Type of service
	unsigned short total_len;      // total length of the packet
	unsigned short ident;          // unique identifier
	unsigned short frag_and_flags; // flags
	unsigned char ttl; 
	unsigned char proto;           // protocol (TCP, UDP etc)
	unsigned short checksum;       // IP checksum
	unsigned int sourceIP;
	unsigned int destIP;
} IPHEADER;

/////////////////////////////////////////////////////////////////////////////
// IcmpHeader

typedef struct
{
	BYTE i_type;
	BYTE i_code;				   // type sub code
	USHORT i_cksum;
	USHORT i_id;
	USHORT i_seq;
} ICMPHEADER;

typedef struct
{
	ICMPHEADER ipHeader;
	char dataPart[MAX_PACKET_SIZE];
} PINGPACKET;

