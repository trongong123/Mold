#include "StdAfx.h"
#include "Device_DIO.h"

#include "Mainfrm.h"


// ++ =======================================================================
// >> AXL(AjineXtek Library) 관련 Header파일 포함
// ※ [CAUTION] 
// --------------------------------------------------------------------------
// #include "Device_Motion/AJIN_RM/include/AXL.h"
// #include "Device_Motion/AJIN_RM/include/AXD.h"
// #include "Device_Motion/AJIN_RM/include/AXM.h"

#include "Device_Motion/AJIN_UC/include/AXL.h"
#include "Device_Motion/AJIN_UC/include/AXD.h"
#include "Device_Motion/AJIN_UC/include/AXM.h"

// ++ =======================================================================
// >> AXL(AjineXtek Library) 관련 Library파일 Link
// ※ [CAUTION] 
// --------------------------------------------------------------------------
// #ifdef  _M_X64
// #pragma comment(lib, "Device_Motion/AJIN_RM/64Bit/AxL.lib")
// 
// #else
// #pragma comment(lib, "Device_Motion/AJIN_RM/32Bit/AxL.lib")
// #endif

#ifdef  _M_X64
#pragma comment(lib, "Device_Motion/AJIN_UC/64Bit/AxL.lib")
#else
#pragma comment(lib, "Device_Motion/AJIN_UC/32Bit/AxL.lib")
#endif


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

CDevice_DIO::CDevice_DIO()
{
	strLog = _T("");
}

CDevice_DIO::~CDevice_DIO()
{
}

BOOL CDevice_DIO::Dio_Board_Init(int iBdNo, BOOL bBdInit)
{		
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	BOOL bRet = FALSE;

	// AxlIsOpened : AxlIsOpened 함수는 라이브러리의 초기화 여부를 확인하는 함수이다. 
	// 이 함수는 에러코드가 아닌 BOOL값을 리턴한다. 라이브러리가 초기화되어 있다면, 
	// TRUE를 반환하고, 초기화되어 있지 않다면 FALSE를 리턴한다.
	if(AxlIsOpened() == FALSE)
	{
		bRet = Dio_Library_Open_Reset();
		if (bRet == TRUE)
		{
			if(bRet = Dio_Module_Check_Exist())
			{
				strLog.Format(_T("AJIN 라이브러리 초기화 성공."));
				g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);

				return TRUE;
			}
			else
			{
				strLog.Format(_T("AJIN 라이브러리 초기화 실패."));
				g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);

				return FALSE;
			}
		}
		else
		{
			strLog.Format(_T("AJIN 라이브러리 초기화 실패."));
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);

			return FALSE;
		}
	}
	else
	{
		pFrame->XSleep(500);
		return TRUE;
	}
	return FALSE;
}

BOOL CDevice_DIO::Dio_Board_Close(int iBdNo)
{		
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();

	BOOL bRet = FALSE;

	// AxlIsOpened : AxlIsOpened 함수는 라이브러리의 초기화 여부를 확인하는 함수이다. 
	// 이 함수는 에러코드가 아닌 BOOL값을 리턴한다. 라이브러리가 초기화되어 있다면, 
	// TRUE를 반환하고, 초기화되어 있지 않다면 FALSE를 리턴한다.
	if(AxlIsOpened() == FALSE)
	{
		bRet = Dio_Library_Close();
		if (bRet == TRUE)
		{
			strLog.Format(_T("AJIN 라이브러리 초기화 성공."));
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, strLog);

			return TRUE;
		}
		else
		{
			strLog.Format(_T("AJIN 라이브러리 초기화 실패."));
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, strLog);

			return FALSE;
		}
	}
	else
	{
		pFrame->XSleep(500);
		return TRUE;
	}
	return FALSE;
}

BOOL CDevice_DIO::Dio_Library_Open_Reset()
{
	// AxlOpen : AxlOpen 함수는 라이브러리를 초기화 하는 함수이다. 
	// 사용자가 인터럽트를 사용할 경우 인터럽트를 처리할 IRQ 번호를 등록한다. 
	// 특히 PCI타입의 베이스보드에서는 IRQ번호를 자동으로 생성하므로 라이브러리 초기화 시 입력한 IRQ번호는 무시된다. 

	// 라이브러리를 초기화 한다.
	// 7은 IRQ를 뜻한다. PCI에서 자동으로 IRQ가 설정되므로 무시되는 값이다.

	if (AxlOpen(7) == AXT_RT_SUCCESS)
	{
//		strLog.Format("AJIN 라이브러리(Reset) 초기화 성공.");
//		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T(strLog));

		return TRUE;
	}

//	strLog.Format("AJIN 라이브러리(Reset) 초기화 실패.");
//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T(strLog));

	return FALSE;
}

BOOL CDevice_DIO::Dio_Library_Open_NoReset()
{
	// AxlOpenNoReset     : AxlOpenNoReset 함수는 라이브러리를 초기화 하는 함수이다. 
	// AxlOpen함수는 라이브러리 초시화시 내부 설정 값들을 라이브러리 초기 값으로 설정하는 반면, 
	// AxlOpenNoReset은 현재 설정 값을 유지 하기 때문에 
	// 이미 AxlOpen 된 상태에서 추가적인 프로그램 구동시 라이브러리를 사용하기 위하여 사용 한다.

	// 라이브러리를 초기화 한다.
	// 7은 IRQ를 뜻한다. PCI에서 자동으로 IRQ가 설정되므로 무시되는 값이다.

	if (AxlOpenNoReset(7) == AXT_RT_SUCCESS)
	{
//		strLog.Format("AJIN 라이브러리(NoReset) 초기화 성공.");
//		g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T(strLog));

		return TRUE;
	}

//	strLog.Format("AJIN 라이브러리(NoReset) 초기화 실패.");
//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T(strLog));

	return FALSE;
}

BOOL CDevice_DIO::Dio_Library_Close()
{
	// 라이브러리를 종료 한다.

	if (AxlIsOpened())
	{
		if (AxlClose())
		{
			strLog.Format("AJIN 라이브러리 종료 성공.");
			g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T(strLog));

			return TRUE;
		}
		else
		{
			strLog.Format("AJIN 라이브러리 종료 실패.");
			g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T(strLog));

			return FALSE;
		}
	}

	return TRUE;
}

BOOL CDevice_DIO::Dio_Module_Check_Exist()
{
	// AxdInfoIsDIOModule : AxdInfoIsDIOModule함수는 실제 입출력모듈의 존재 여부를 확인하는 함수이다. 
	// 입출력관련 함수를 사용하기 전에 입출력모듈이 있는지를 먼저 확인하기 위해 사용한다. 
	// 입출력관련 모듈의 번호도 확인
	
	DWORD dwStatus;    
	AxdInfoIsDIOModule(&dwStatus);

	
	if (dwStatus == STATUS_EXIST)
	{
		//strLog.Format("[DIO] 입출력모듈 존재확인 완료.");
		//g_pDevice_LogCtrl->SaveLog(LOG_EVENT, STEP_TEMP, _T(strLog));

		//return TRUE;
	}

	//strLog.Format("[DIO] 입출력모듈 존재확인 실패.");
	//g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T(strLog));

	return FALSE;
}

BOOL CDevice_DIO::Dio_Basic_Parameter(int iBdNo)
{
	return FALSE;
}

long CDevice_DIO::GetEtherCATBitOffset(long lModuleNo, unsigned short BitAddr)//YJCHO
{
	long lOffset = 0;

	long lN3ECAT_DI32  = 0; // Input Module No1
	long lN3ECAT_DO32T = 1; // Output Module No

	if(lModuleNo==lN3ECAT_DI32) //N3ECAT-DI32
	{
		(0<=BitAddr && BitAddr<=IO_MODULE_MAX-1)  ? lOffset=BitAddr : lOffset=-1;
	}
	else if(lModuleNo==lN3ECAT_DO32T) //N3ECAT-DO32T
	{
		(0<=BitAddr && BitAddr<=IO_MODULE_MAX-1)  ? lOffset=BitAddr : lOffset=-1;
	}
	else if (lOffset == -1)
	{
		AfxMessageBox("EtherCAT Bit Offset Number Error!!");
	}
	
	return lOffset;
}


BOOL CDevice_DIO::Dio_OutBitWrite(unsigned short BitAddr, BOOL bOnOff)
{
	
	long lN3ECAT_DO32T = 1; // Output Module No

	long lModuleNo = lN3ECAT_DO32T; 
	long lOffset = GetEtherCATBitOffset(lModuleNo, BitAddr);

	if(BitAddr < IO_MODULE_MAX)
	{
		if(bOnOff)
		{
			AxdoWriteOutportBit(lModuleNo, lOffset, TRUE);
		}
		else
		{
			AxdoWriteOutportBit(lModuleNo, lOffset, FALSE);
		}
	}
	else 
	{

	}

	return TRUE;
}

BOOL CDevice_DIO::Dio_InBitRead(unsigned short BitAddr)
{
	long lN3ECAT_DI32  = 0; // Input Module No1
	long lModuleNo = 0; 

	long lOffset = GetEtherCATBitOffset(lModuleNo, BitAddr);
	DWORD upValue;
	BOOL  bOn = false;

	if(BitAddr < IO_MODULE_MAX)
	{
		lModuleNo = lN3ECAT_DI32;
	}
	else
	{
	}

	AxdiReadInportBit(lModuleNo, lOffset, &upValue);
	return upValue;
}

BOOL CDevice_DIO::Dio_OutBitRead(unsigned short BitAddr)
{
	DWORD upValue;

	long lN3ECAT_DO32T = 1; // Output Module No
	long lModuleNo = lN3ECAT_DO32T; 
	long lOffset = GetEtherCATBitOffset(lModuleNo, BitAddr);
	
	AxdoReadOutportBit(lModuleNo, lOffset, &upValue);
	return upValue;
	
}

unsigned short CDevice_DIO::Dio_OutWrite(unsigned short DeviceNumber, unsigned short Value)
{
	return 0;
}

unsigned short CDevice_DIO::Dio_OutRead(unsigned short DeviceNumber)
{
	return 0;
}

unsigned short CDevice_DIO::Dio_InRead(unsigned short DeviceNumber)
{
	return 0;
}

