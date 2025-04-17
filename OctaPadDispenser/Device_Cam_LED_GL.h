#pragma once

#include "Device_Comm.h"

class CDevice_Cam_LED
{
public:
	CDevice_Cam_LED(void);
	~CDevice_Cam_LED(void);


public:

	CDevice_Comm m_Comm;

	ULONGLONG m_LastSendTick;		// 마지막 명령을 날린 시간 저장 변수
	ULONGLONG m_CurrentTick;		// 지금 명령을 날리는 시점의 시간 저장 변수

	//---------------------------------------------------------------------------
	// Open
	BOOL Lamp_OpenPort(int nPortNo);

	//---------------------------------------------------------------------------
	// Close
	BOOL Lamp_ClosePort();

	//---------------------------------------------------------------------------
	// Functions
	BOOL AlignLampOn(int iHeadNo, BOOL bOn);
	BOOL AlignLampLightAdjust(int iHeadNo, int nLightAdjustValue, BOOL bSave = FALSE);
	BOOL ReviewLampLightAdjust(int iHeadNo, int nLightAdjustValue, BOOL bSave = FALSE);

};
