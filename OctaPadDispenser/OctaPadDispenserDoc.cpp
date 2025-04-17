
// OctaPadDispenserDoc.cpp : COctaPadDispenserDoc 클래스의 구현
//

#include "stdafx.h"
#include "OctaPadDispenser.h"

#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"

#include "DefGlobal.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// COctaPadDispenserDoc

IMPLEMENT_DYNCREATE(COctaPadDispenserDoc, CDocument)

BEGIN_MESSAGE_MAP(COctaPadDispenserDoc, CDocument)
END_MESSAGE_MAP()

int nOldTime[HEAD_MAX];

// COctaPadDispenserDoc 생성/소멸

COctaPadDispenserDoc::COctaPadDispenserDoc()
{
}

COctaPadDispenserDoc::~COctaPadDispenserDoc()
{
}

BOOL COctaPadDispenserDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	return TRUE;
}




// COctaPadDispenserDoc serialization

void COctaPadDispenserDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: 여기에 저장 코드를 추가합니다.
	}
	else
	{
		// TODO: 여기에 로딩 코드를 추가합니다.
	}
}


// COctaPadDispenserDoc 진단

#ifdef _DEBUG
void COctaPadDispenserDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void COctaPadDispenserDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// COctaPadDispenserDoc 명령

BOOL COctaPadDispenserDoc::Read_SystemOptionData()
{
	//////////////////////////////////////////////////////////////////////////
	// Option File Open
	CFileFind FileFind;
	CString str			= _T("");
	CString strPath		= _T("");

	char temp[100] = {{0},};

	//strPath.Format(_T("%s%s"), PATH_MAIN, PATH_FILE);
	strPath = PATH_FILE;

	try
	{
		if(!( FileFind.FindFile((LPCTSTR)strPath)))	
		{
			AfxMessageBox(_T("No Option file folder"));
			return FALSE;
		}

		FileFind.Close();
	}
	catch(...)
	{
		str.Format("[Try_Catch] ReadTeachData");
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

		return FALSE;
	}

	strPath += _T("\\System_Option.ini");

	if(m_INIManager.SetINIPath(strPath) == FALSE)
	{
		m_INIManager.Release(); // 파일 닫기
		AfxMessageBox(_T("System_Option.ini file open Error"));
		return FALSE;
	}
	else
	{
		g_pDevice_UserData->m_TesterSystemOption.bTestNotePC						= m_INIManager.GetIntValue(_T("System_Option"), _T("TestNotePC"));				// 0 : 설비PC에서 실행 , 1 : 노트북에서 실행
		g_pDevice_UserData->m_TesterSystemOption.bAgingModeEnable					= m_INIManager.GetIntValue(_T("System_Option"), _T("AgingModeEnable"));			// 0 : 실제 구동	     1 : Aging모드
		g_pDevice_UserData->m_TesterSystemOption.bRetryTest							= m_INIManager.GetIntValue(_T("System_Option"), _T("RetryTest"));				// 0 : Retry Enable	     1 : Retry Disable 
		g_pDevice_UserData->m_TesterSystemOption.bAreaIntelockEnable				= m_INIManager.GetIntValue(_T("System_Option"), _T("AreaIntelockEnable"));			// 1 : Area interlock     0 : Area interlock 해제(Auto Transfer 사용 시)
		g_pDevice_UserData->m_TesterSystemOption.bSafetyBypassEnable				= m_INIManager.GetIntValue(_T("System_Option"), _T("SafetyBypassEnable"));			// 0 : safety 설정	     1 : safety by pass
		g_pDevice_UserData->m_TesterSystemOption.bDoorInterlock_UI_Display			= m_INIManager.GetIntValue(_T("System_Option"), _T("DoorInterlock_UI_Display"));	// 0 : No Display	     1 : Display
	}

	m_INIManager.Release();	// 파일 닫기

	return TRUE;
}

BOOL COctaPadDispenserDoc::Save_SystemOptionData()
{
	CFileFind FileFind;

	CString strDirName	= _T("");
	CString strPath		= _T("");
	CString strPathTemp	= _T("");

	//strPath.Format(_T("%s%s"), PATH_MAIN, PATH_FILE);
	strPath = PATH_FILE;

	try
	{
		if(!( FileFind.FindFile((LPCTSTR)strPath)))	
		{
			CreateDirectory(strPath,NULL);
		}
		FileFind.Close();
	}
	catch(...)
	{
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("[Try_Catch] SaveTeachData"));

		return FALSE;
	}

	strPath += _T("\\System_Option.ini");

	if(m_INIManager.SetINIPath(strPath) == FALSE)
	{
		m_INIManager.Release(); // 파일 닫기
		AfxMessageBox(_T("System_Option.ini file open Error"));
		return FALSE;
	}
	else
	{
		m_INIManager.SetValue(_T("System_Option"), _T("TestNotePC"),				g_pDevice_UserData->m_TesterSystemOption.bTestNotePC);
		m_INIManager.SetValue(_T("System_Option"), _T("AgingModeEnable"),			g_pDevice_UserData->m_TesterSystemOption.bAgingModeEnable);
		m_INIManager.SetValue(_T("System_Option"), _T("RetryTest"),					g_pDevice_UserData->m_TesterSystemOption.bRetryTest);
		m_INIManager.SetValue(_T("System_Option"), _T("AreaIntelockEnable"),			g_pDevice_UserData->m_TesterSystemOption.bAreaIntelockEnable);
		m_INIManager.SetValue(_T("System_Option"), _T("SafetyBypassEnable"),			g_pDevice_UserData->m_TesterSystemOption.bSafetyBypassEnable);
		m_INIManager.SetValue(_T("System_Option"), _T("DoorInterlock_UI_Display"),		g_pDevice_UserData->m_TesterSystemOption.bDoorInterlock_UI_Display);
	}

	m_INIManager.Release(); //파일 닫기

	return TRUE;
}

BOOL COctaPadDispenserDoc::Read_DryRunData()
{
	//////////////////////////////////////////////////////////////////////////
	// Option File Open
	CFileFind FileFind;
	CString str			= _T("");
	CString strPath		= _T("");

	char temp[100] = {{0},};

	//strPath.Format(_T("%s%s"), PATH_MAIN, PATH_FILE);
	strPath = PATH_FILE;

	try
	{
		if(!( FileFind.FindFile((LPCTSTR)strPath)))	
		{
			AfxMessageBox(_T("No Option file folder"));
			return FALSE;
		}

		FileFind.Close();
	}
	catch(...)
	{
		str.Format("[Try_Catch] ReadTeachData");
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

		return FALSE;
	}

	strPath += _T("\\DryRun_Condition.ini");

	if(m_INIManager.SetINIPath(strPath) == FALSE)
	{
		m_INIManager.Release(); // 파일 닫기
		AfxMessageBox(_T("DryRun_Condition.ini file open Error"));
		return FALSE;
	}
	else
	{
		g_pDevice_UserData->m_TesterDryRunCondition.nRepeatCount						= m_INIManager.GetIntValue(_T("DryRun_Condition"), _T("RepeatCount"));
		g_pDevice_UserData->m_TesterDryRunCondition.dX_Pos[0]						= m_INIManager.GetIntValue(_T("DryRun_Condition"), _T("X_Position_1"));
		g_pDevice_UserData->m_TesterDryRunCondition.dX_Pos[1]						= m_INIManager.GetIntValue(_T("DryRun_Condition"), _T("X_Position_2"));
		g_pDevice_UserData->m_TesterDryRunCondition.dY_Pos[0]						= m_INIManager.GetIntValue(_T("DryRun_Condition"), _T("Y_Position_1"));
		g_pDevice_UserData->m_TesterDryRunCondition.dY_Pos[1]						= m_INIManager.GetIntValue(_T("DryRun_Condition"), _T("Y_Position_2"));
		g_pDevice_UserData->m_TesterDryRunCondition.dZ_Pos[0]						= m_INIManager.GetIntValue(_T("DryRun_Condition"), _T("Z_Position_1"));
		g_pDevice_UserData->m_TesterDryRunCondition.dZ_Pos[1]						= m_INIManager.GetIntValue(_T("DryRun_Condition"), _T("Z_Position_2"));
	}

	m_INIManager.Release();	// 파일 닫기

	return TRUE;
}


BOOL COctaPadDispenserDoc::ReadTeachDataAll()
{
	// Teaching data 읽어옴.. /////////////////////////////////////////////////////////////////////////////////////////

	// 수정일자 20160303 // 수정자 : 유건길S // 수정내용 : TeachData Head 별 분리
	// Head 별 분리 필요 없는 항목 : SYSTEM_SETTING_FILE, DEVICE_SETTING_FILE, ALARM_MODE_FILE
	// Head 별 분리 항목 : HEAD_FILE, PROCESS_FILE
	BOOL bRet;
	bRet = FALSE;

	if(ReadTeachData( HEAD_A, SYSTEM_SETTING_FILE , _T(" ")) == FALSE)
	{	AfxMessageBox(_T("Read System Setting Data Error"));		}

	if(ReadTeachData( HEAD_A, DEVICE_SETTING_FILE , _T(" ")) == FALSE)
	{	AfxMessageBox(_T("Read Device Setting Data Error"));		}

	if(ReadTeachData( HEAD_A, ALARM_MODE_FILE , _T(" ")) == FALSE)
	{	AfxMessageBox(_T("Read Alarm Mode Setting Data Error"));	}

	for(int iHeadNo = HEAD_A; iHeadNo < HEAD_MAX; iHeadNo++)
	{	
		if(ReadTeachData( iHeadNo, HEAD_FILE , " ") == TRUE)
		{
			if(ReadTeachData( iHeadNo, PROCESS_FILE , " "))
			{
				bRet = TRUE;
			}
			else 
			{
				AfxMessageBox(_T("Read Head[%d] Process teach Data Error"), iHeadNo);
				bRet = FALSE;
			}
		}
		else 
		{
			AfxMessageBox(_T("Read Head[%d] teach Data Error"), iHeadNo);
			bRet = FALSE;
		}
	}

	return bRet;
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
}

BOOL COctaPadDispenserDoc::ReadTeachData(int iHeadNo, int block, CString strName)
{
	//CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	//COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	CFileFind fileFind;

	CString str = _T("");
	CString strPath = _T("");
	//CString strPathTemp = _T("");	

	//int i = 0;	

	//char temp[100] = {{0},};

	strPath.Format(PATH_FILE_TEACH);

	try
	{
		if(!( fileFind.FindFile((LPCTSTR)strPath)))	
		{
			AfxMessageBox("No Teach folder");
			return FALSE;
		}

		fileFind.Close();
	}
	catch(...)
	{
		str.Format("[Try_Catch] ReadTeachData");
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T(str));

		return FALSE;
	}	

	// File Open

	switch(block) 
	{
	case SYSTEM_SETTING_FILE:
		{
			if(strName == " ")	
			{	
				strPath.Format(_T("%s%s"), PATH_FILE_TEACH, _T("\\System_Setting.ini"));
			}
			else
			{			
				strPath.Format(_T("%s%s%s"), PATH_FILE_TEACH, _T("\\"), strName);	// 사용자가 선택한 파일 로딩
			}	

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("System_Setting.ini file open Error"));
				return FALSE;
			}
			else
			{
				m_TesterTeach.System_Setting = g_pDevice_UserData->m_TesterTeach.System_Setting;

				m_TesterTeach.System_Setting.FactoryName = m_INIManager.GetIntValue(_T("System_Setting"), _T("FactoryName"));
				m_TesterTeach.System_Setting.LogFile_Remain_Period = m_INIManager.GetIntValue(_T("System_Setting"), _T("Log_File_Remain_Period"));
				m_TesterTeach.System_Setting.StopSwitchInputEnable = m_INIManager.GetIntValue(_T("System_Setting"), _T("StopSwitchInputEnable"));
				m_TesterTeach.System_Setting.AutoRun_Alarm_Enable = m_INIManager.GetIntValue(_T("System_Setting"), _T("AutoRun_Alarm_Enable"));

				// 기능 추가 시까지 강제 비활성화
// 				m_TesterTeach.System_Setting.Auto_Transfer_Mode = m_INIManager.GetIntValue(_T("System_Setting"), _T("Auto_Transfer_Mode"));
// 				m_TesterTeach.System_Setting.Auto_Start_Mode = m_INIManager.GetIntValue(_T("System_Setting"), _T("Auto_Start_Mode"));
				m_TesterTeach.System_Setting.Auto_Transfer_Mode = 0;
				m_TesterTeach.System_Setting.Auto_Start_Mode = 0;

				m_TesterTeach.System_Setting.dJogSpeedLvl[0] = m_INIManager.GetDblValue(_T("System_Setting"), _T("JogSpeed_Lvl1"));
				m_TesterTeach.System_Setting.dJogSpeedLvl[1] = m_INIManager.GetDblValue(_T("System_Setting"), _T("JogSpeed_Lvl2"));
				m_TesterTeach.System_Setting.dJogSpeedLvl[2] = m_INIManager.GetDblValue(_T("System_Setting"), _T("JogSpeed_Lvl3"));
				m_TesterTeach.System_Setting.dJogSpeedLvl[3] = m_INIManager.GetDblValue(_T("System_Setting"), _T("JogSpeed_Lvl4"));
				m_TesterTeach.System_Setting.dJogSpeedLvl[4] = m_INIManager.GetDblValue(_T("System_Setting"), _T("JogSpeed_Lvl5"));
				m_TesterTeach.System_Setting.dJogSpeedLvl[5] = m_INIManager.GetDblValue(_T("System_Setting"), _T("JogSpeed_Lvl6"));

				//smkang
				m_TesterTeach.System_Setting.bAreaSensor_Type = (BOOL)(m_INIManager.GetIntValue(_T("System_Setting"), _T("bAreaSensor_Type")));
				m_TesterTeach.System_Setting.nAreaSensor_CheckCount = m_INIManager.GetIntValue(_T("System_Setting"), _T("nAreaSensor_CheckCount"));

				m_TesterTeach.System_Setting.bUseOldPumpType = m_INIManager.GetIntValue(_T("System_Setting"), _T("UseOldPumpType"));

				g_pDevice_UserData->m_TesterTeach.System_Setting = m_TesterTeach.System_Setting;
			}
			m_INIManager.Release();	// 파일 닫기
		}
		break;

	case DEVICE_SETTING_FILE:
		{
			if(strName == " ")	
			{	
				strPath.Format(_T("%s%s"), PATH_FILE_TEACH, _T("\\Device_Setting.ini"));
			}
			else
			{			
				strPath.Format(_T("%s%s%s"), PATH_FILE_TEACH, _T("\\"), strName);	// 사용자가 선택한 파일 로딩
			}	

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("Device_Setting.ini file read Error"));
				return FALSE;
			}
			else
			{
				m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

				CString strSection = _T("");

				strSection = _T("Device_Data");
				m_TesterTeach.Device_Setting.SPD_COMPORTNO		= m_INIManager.GetIntValue(strSection, _T("SPD_COMPORTNO"));
				m_TesterTeach.Device_Setting.SPD_BAUDRATE		= m_INIManager.GetIntValue(strSection, _T("SPD_BAUDRATE"));
				m_TesterTeach.Device_Setting.COMPORT_LASER		= m_INIManager.GetIntValue(strSection, _T("COMPORT_LASER"));
				m_TesterTeach.Device_Setting.COMPORT_BALANCE1	= m_INIManager.GetIntValue(strSection, _T("COMPORT_BALANCE1"));
				m_TesterTeach.Device_Setting.COMPORT_BALANCE2	= m_INIManager.GetIntValue(strSection, _T("COMPORT_BALANCE2"));

				m_TesterTeach.Device_Setting.COMPORT_BARCODE[0]	= m_INIManager.GetIntValue(strSection, _T("COMPORT_BARCODE1"));
				m_TesterTeach.Device_Setting.COMPORT_BARCODE[1]	= m_INIManager.GetIntValue(strSection, _T("COMPORT_BARCODE2"));
				m_TesterTeach.Device_Setting.COMPORT_BARCODE[2]	= m_INIManager.GetIntValue(strSection, _T("COMPORT_BARCODE3"));
				m_TesterTeach.Device_Setting.COMPORT_BARCODE[3]	= m_INIManager.GetIntValue(strSection, _T("COMPORT_BARCODE4"));
				
	
				strSection.Format(_T("Head_Motor_X_%d"), HEAD_A);
				m_TesterTeach.Device_Setting.RESOLUTION_1_CYCLE[HEAD_X_A]	= m_INIManager.GetIntValue(strSection, _T("RESOLUTION_1_CYCLE"));
				m_TesterTeach.Device_Setting.DISTANCE_1_CYCLE[HEAD_X_A]		= m_INIManager.GetDblValue(strSection, _T("DISTANCE_1_CYCLE"));
				m_TesterTeach.Device_Setting.ENCODER_USE[HEAD_X_A]			= m_INIManager.GetIntValue(strSection, _T("ENCODER_USE"));

				strSection.Format(_T("Head_Motor_Y_%d"), HEAD_A);	
				m_TesterTeach.Device_Setting.RESOLUTION_1_CYCLE[HEAD_Y_A]	= m_INIManager.GetIntValue(strSection, _T("RESOLUTION_1_CYCLE"));
				m_TesterTeach.Device_Setting.DISTANCE_1_CYCLE[HEAD_Y_A]		= m_INIManager.GetDblValue(strSection, _T("DISTANCE_1_CYCLE"));
				m_TesterTeach.Device_Setting.ENCODER_USE[HEAD_Y_A]			= m_INIManager.GetIntValue(strSection, _T("ENCODER_USE"));

				strSection.Format(_T("Head_Motor_Z_%d"), NOZZLE_1);
				m_TesterTeach.Device_Setting.RESOLUTION_1_CYCLE[HEAD_Z1_A]	= m_INIManager.GetIntValue(strSection, _T("RESOLUTION_1_CYCLE"));
				m_TesterTeach.Device_Setting.DISTANCE_1_CYCLE[HEAD_Z1_A]		= m_INIManager.GetDblValue(strSection, _T("DISTANCE_1_CYCLE"));
				m_TesterTeach.Device_Setting.ENCODER_USE[HEAD_Z1_A]			= m_INIManager.GetIntValue(strSection, _T("ENCODER_USE"));

				strSection.Format(_T("Head_Motor_Z_%d"), NOZZLE_2);
				m_TesterTeach.Device_Setting.RESOLUTION_1_CYCLE[HEAD_Z2_A]	= m_INIManager.GetIntValue(strSection, _T("RESOLUTION_1_CYCLE"));
				m_TesterTeach.Device_Setting.DISTANCE_1_CYCLE[HEAD_Z2_A]		= m_INIManager.GetDblValue(strSection, _T("DISTANCE_1_CYCLE"));
				m_TesterTeach.Device_Setting.ENCODER_USE[HEAD_Z2_A]			= m_INIManager.GetIntValue(strSection, _T("ENCODER_USE"));

				strSection.Format(_T("Head_Motor_Z_%d"), NOZZLE_3);
				m_TesterTeach.Device_Setting.RESOLUTION_1_CYCLE[HEAD_Z3_A]	= m_INIManager.GetIntValue(strSection, _T("RESOLUTION_1_CYCLE"));
				m_TesterTeach.Device_Setting.DISTANCE_1_CYCLE[HEAD_Z3_A]		= m_INIManager.GetDblValue(strSection, _T("DISTANCE_1_CYCLE"));
				m_TesterTeach.Device_Setting.ENCODER_USE[HEAD_Z3_A]			= m_INIManager.GetIntValue(strSection, _T("ENCODER_USE"));

				strSection.Format(_T("Head_Motor_Z_%d"), NOZZLE_4);
				m_TesterTeach.Device_Setting.RESOLUTION_1_CYCLE[HEAD_Z4_A]	= m_INIManager.GetIntValue(strSection, _T("RESOLUTION_1_CYCLE"));
				m_TesterTeach.Device_Setting.DISTANCE_1_CYCLE[HEAD_Z4_A]		= m_INIManager.GetDblValue(strSection, _T("DISTANCE_1_CYCLE"));
				m_TesterTeach.Device_Setting.ENCODER_USE[HEAD_Z4_A]			= m_INIManager.GetIntValue(strSection, _T("ENCODER_USE"));

				for(int iAxisNo = 0; iAxisNo < SPD_AXIS_MAX; iAxisNo++)
				{
					if(iAxisNo < SPD_AXIS_G1)
					{	strSection.Format(_T("SPD_Motor_P_%d"), iAxisNo);	}
					else
					{	strSection.Format(_T("SPD_Motor_G_%d"), iAxisNo - SPD_AXIS_G1);	}

					
					m_TesterTeach.Device_Setting.RESOLUTION_1_CYCLE_SPD[iAxisNo]	= m_INIManager.GetIntValue(strSection, _T("RESOLUTION_1_CYCLE_SPD"));
					m_TesterTeach.Device_Setting.DISTANCE_1_CYCLE_SPD[iAxisNo]		= m_INIManager.GetDblValue(strSection, _T("DISTANCE_1_CYCLE_SPD"));
					m_TesterTeach.Device_Setting.ENCODER_USE_SPD[iAxisNo]			= m_INIManager.GetIntValue(strSection, _T("ENCODER_USE_SPD"));
				}			

				g_pDevice_UserData->m_TesterTeach.Device_Setting = m_TesterTeach.Device_Setting;
			}
		}
		break;

	case HEAD_FILE:
		{
			if(strName == " ")	
			{	
				strPath.Format(_T("%s%s"), PATH_FILE_TEACH, _T("\\Head_Teach_X.ini"));
			}
			else
			{			
				strPath.Format(_T("%s%s%s"), PATH_FILE_TEACH, _T("\\"), strName);	// 사용자가 선택한 파일 로딩
			}	

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("Head_Teach_X.ini file open Error"));
				return FALSE;
			}
			else
			{
				m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

				CString strSection = _T("");

				strSection.Format(_T("Head_Teach_X_%d"), iHeadNo);

				m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_START			= m_INIManager.GetDblValue(strSection, _T("SPEED_START"));
				m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_ACCEL			= m_INIManager.GetDblValue(strSection, _T("SPEED_ACCEL"));
				m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_DECEL			= m_INIManager.GetDblValue(strSection, _T("SPEED_DECEL"));
				m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_MAX			= m_INIManager.GetDblValue(strSection, _T("SPEED_MAX"));
				m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_JOG_START		= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_START"));
				m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_JOG_ACCEL		= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_ACCEL"));
				m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_JOG_DECEL		= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_DECEL"));
				m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_JOG_MAX		= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_MAX"));

				m_TesterTeach.Head_X_Teach[iHeadNo].MoveLimitMaxStroke	= m_INIManager.GetDblValue(strSection, _T("MoveLimitMaxStroke"));
				m_TesterTeach.Head_X_Teach[iHeadNo].MoveLimitMinStroke	= m_INIManager.GetDblValue(strSection, _T("MoveLimitMinStroke"));
				m_TesterTeach.Head_X_Teach[iHeadNo].READY_POS			= m_INIManager.GetDblValue(strSection, _T("READY_POS"));
				m_TesterTeach.Head_X_Teach[iHeadNo].LASER_CAL_XY_POS	= m_INIManager.GetDblValue(strSection, _T("LASER_CAL_XY_POS"));
				m_TesterTeach.Head_X_Teach[iHeadNo].NZL_CAL_XY_POS		= m_INIManager.GetDblValue(strSection, _T("NZL_CAL_XY_POS"));
				m_TesterTeach.Head_X_Teach[iHeadNo].NZL_CLEAN_POS		= m_INIManager.GetDblValue(strSection, _T("NZL_CLEAN_POS"));
				m_TesterTeach.Head_X_Teach[iHeadNo].NZL_TOUCH_POS		= m_INIManager.GetDblValue(strSection, _T("NZL_TOUCH_POS"));
				m_TesterTeach.Head_X_Teach[iHeadNo].NZL_PURGE_POS		= m_INIManager.GetDblValue(strSection, _T("NZL_PURGE_POS"));
				m_TesterTeach.Head_X_Teach[iHeadNo].BAL_MEASURE_POS		= m_INIManager.GetDblValue(strSection, _T("BAL_MEASURE_POS"));
				m_TesterTeach.Head_X_Teach[iHeadNo].Disp_Pos_Offset		= m_INIManager.GetDblValue(strSection, _T("Disp_Pos_Offset"));
				m_TesterTeach.Head_X_Teach[iHeadNo].BAL_MEASURE_POS_H1H3		= m_INIManager.GetDblValue(strSection, _T("BAL_MEASURE_POS_H1H3"));
				m_TesterTeach.Head_X_Teach[iHeadNo].BAL_MEASURE_POS_H2H4		= m_INIManager.GetDblValue(strSection, _T("BAL_MEASURE_POS_H2H4"));

				m_TesterTeach.Head_X_Teach[iHeadNo].MasterJigZ_Zero		= m_INIManager.GetDblValue(strSection, _T("MasterJigZ_Zero"));

				// 출력값 // 상기 값으로 외부에서 계산한 후 저장함 // 외부 참조 변수 //////////////
				///////////////////////////////////////////////////////////////////////////////////

				g_pDevice_UserData->m_TesterTeach.Head_X_Teach[iHeadNo] = m_TesterTeach.Head_X_Teach[iHeadNo];
			}
			m_INIManager.Release();	// 파일 닫기


			if(strName == " ")	
			{	
				strPath.Format(_T("%s%s"), PATH_FILE_TEACH, _T("\\Head_Teach_Y.ini"));
			}
			else
			{			
				strPath.Format(_T("%s%s%s"), PATH_FILE_TEACH, _T("\\"), strName);	// 사용자가 선택한 파일 로딩
			}	

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("Head_Teach_Y.ini file open Error"));
				return FALSE;
			}
			else
			{
				m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

				CString strSection = _T("");

				strSection.Format(_T("Head_Teach_Y_%d"), iHeadNo);

				m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_START			= m_INIManager.GetDblValue(strSection, _T("SPEED_START"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_ACCEL			= m_INIManager.GetDblValue(strSection, _T("SPEED_ACCEL"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_DECEL			= m_INIManager.GetDblValue(strSection, _T("SPEED_DECEL"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_MAX			= m_INIManager.GetDblValue(strSection, _T("SPEED_MAX"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_JOG_START		= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_START"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_JOG_ACCEL		= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_ACCEL"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_JOG_DECEL		= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_DECEL"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_JOG_MAX		= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_MAX"));

				m_TesterTeach.Head_Y_Teach[iHeadNo].MoveLimitMaxStroke	= m_INIManager.GetDblValue(strSection, _T("MoveLimitMaxStroke"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].MoveLimitMinStroke	= m_INIManager.GetDblValue(strSection, _T("MoveLimitMinStroke"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].READY_POS			= m_INIManager.GetDblValue(strSection, _T("READY_POS"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].LASER_CAL_XY_POS	= m_INIManager.GetDblValue(strSection, _T("LASER_CAL_XY_POS"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].NZL_CAL_XY_POS		= m_INIManager.GetDblValue(strSection, _T("NZL_CAL_XY_POS"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].NZL_CLEAN_POS		= m_INIManager.GetDblValue(strSection, _T("NZL_CLEAN_POS"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].NZL_TOUCH_POS		= m_INIManager.GetDblValue(strSection, _T("NZL_TOUCH_POS"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].NZL_PURGE_POS		= m_INIManager.GetDblValue(strSection, _T("NZL_PURGE_POS"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].BAL_MEASURE_POS		= m_INIManager.GetDblValue(strSection, _T("BAL_MEASURE_POS"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].Disp_Pos_Offset		= m_INIManager.GetDblValue(strSection, _T("Disp_Pos_Offset"));

				m_TesterTeach.Head_Y_Teach[iHeadNo].BAL_MEASURE_POS_H1H3		= m_INIManager.GetDblValue(strSection, _T("BAL_MEASURE_POS_H1H3"));
				m_TesterTeach.Head_Y_Teach[iHeadNo].BAL_MEASURE_POS_H2H4		= m_INIManager.GetDblValue(strSection, _T("BAL_MEASURE_POS_H2H4"));

				m_TesterTeach.Head_Y_Teach[iHeadNo].MasterJigZ_Zero		= m_INIManager.GetDblValue(strSection, _T("MasterJigZ_Zero"));

				// 출력값 // 상기 값으로 외부에서 계산한 후 저장함 // 외부 참조 변수 //////////////
				///////////////////////////////////////////////////////////////////////////////////

				g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[iHeadNo] = m_TesterTeach.Head_Y_Teach[iHeadNo];
			}
			m_INIManager.Release();	// 파일 닫기


			if(strName == " ")	
			{	
				strPath.Format(_T("%s%s"), PATH_FILE_TEACH, _T("\\Head_Teach_Z.ini"));
			}
			else
			{			
				strPath.Format(_T("%s%s%s"), PATH_FILE_TEACH, _T("\\"), strName);	// 사용자가 선택한 파일 로딩
			}	

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("Head_Teach_Z.ini file open Error"));
				return FALSE;
			}
			else
			{
				m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

				CString strSection = _T("");

				for(int iNozzleNo = 0; iNozzleNo < NOZZLE_MAX; iNozzleNo++)
				{
					strSection.Format(_T("Head_Teach_Z_%d"), iNozzleNo);

					m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_START				= m_INIManager.GetDblValue(strSection, _T("SPEED_START")			);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_ACCEL				= m_INIManager.GetDblValue(strSection, _T("SPEED_ACCEL")			);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_DECEL				= m_INIManager.GetDblValue(strSection, _T("SPEED_DECEL")			);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_MAX				= m_INIManager.GetDblValue(strSection, _T("SPEED_MAX")				);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_JOG_START			= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_START")		);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_JOG_ACCEL			= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_ACCEL")		);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_JOG_DECEL			= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_DECEL")		);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_JOG_MAX			= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_MAX")			);

					m_TesterTeach.Head_Z_Teach[iNozzleNo].MoveLimitMaxStroke		= m_INIManager.GetDblValue(strSection, _T("MoveLimitMaxStroke")		);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].MoveLimitMinStroke		= m_INIManager.GetDblValue(strSection, _T("MoveLimitMinStroke")		);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].MoveLimitDownSafeArea	= m_INIManager.GetDblValue(strSection, _T("MoveLimitDownSafeArea")	);

					m_TesterTeach.Head_Z_Teach[iNozzleNo].DISP_UP_POS				= m_INIManager.GetDblValue(strSection, _T("DISP_UP_POS")			);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].DISP_DOWN_POS			= m_INIManager.GetDblValue(strSection, _T("DISP_DOWN_POS")			);
// 					m_TesterTeach.Head_Z_Teach[iNozzleNo].LASER_TOUCH_ZERO_POS	= m_INIManager.GetDblValue(strSection, _T("LASER_TOUCH_ZERO_POS")	);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].NZL_CLEAN				= m_INIManager.GetDblValue(strSection, _T("NZL_CLEAN")		);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].NZL_TOUCH_POS			= m_INIManager.GetDblValue(strSection, _T("NZL_TOUCH_POS")			);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].NZL_PURGE_POS			= m_INIManager.GetDblValue(strSection, _T("NZL_PURGE_POS")			);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].NZL_CLEAN_POS			= m_INIManager.GetDblValue(strSection, _T("NZL_CLEAN_POS")			);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].READY_POS				= m_INIManager.GetDblValue(strSection, _T("READY_POS")				);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].FIRST_UP_POS			= m_INIManager.GetDblValue(strSection, _T("FIRST_UP_POS")				);
// 					m_TesterTeach.Head_Z_Teach[iNozzleNo].NZL_CHANGE_POS			= m_INIManager.GetDblValue(strSection, _T("NZL_CHANGE_POS")			);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].BAL_MEASURE_POS			= m_INIManager.GetDblValue(strSection, _T("BAL_MEASURE_POS")			);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].CALIB_LASER_Z_OFFSET	= m_INIManager.GetDblValue(strSection, _T("CALIB_LASER_Z_OFFSET")			);
					m_TesterTeach.Head_Z_Teach[iNozzleNo].NOZZLE_CENTER_FIRST_POS	= m_INIManager.GetDblValue(strSection, _T("NOZZLE_CENTER_FIRST_POS")			);

// 					m_TesterTeach.Head_Z_Teach[iNozzleNo].NZL_TOUCH_ADJUST_POS			= m_INIManager.GetDblValue(strSection, _T("NZL_TOUCH_ADJUST_POS")			);

					g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[iNozzleNo]		= m_TesterTeach.Head_Z_Teach[iNozzleNo];
				}
			}
			m_INIManager.Release();	// 파일 닫기


			// Teaching file을 리딩하지 않을 수도 있으므로, 미리 최종 position 갱신
			g_pDevice_UserData->Get_Position_Table_of_Tray();
		}
		break;

	case PROCESS_FILE:
		{
			// 셋팅 후 호기 전개 시, 복사하여 사용 // 레시피 파일과 같이 복사하기 위해, 레시피 폴더에 둠.
			if(strName == " ")	
			{
				strPath.Format(_T("%s%s"), PATH_FILE_RECIPE, _T("\\Process_Teach.ini"));
			}
			else
			{
				strPath.Format(_T("%s%s%s"), PATH_FILE_RECIPE, _T("\\"), strName);	// 사용자가 선택한 파일 로딩
			}

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("Process_Teach.ini file open Error"));
				return FALSE;
			}
			else
			{
				m_TesterTeach = g_pDevice_UserData->m_TesterTeach;

				CString strSection = _T("");

				strSection.Format(_T("Process_Teach_%d"), iHeadNo);

				m_TesterTeach.Process_Teach[iHeadNo].Laser_Start_Delay					= m_INIManager.GetDblValue(strSection, _T("Laser_Start_Delay")					);
				m_TesterTeach.Process_Teach[iHeadNo].Laser_ResultMin					= m_INIManager.GetDblValue(strSection, _T("Laser_ResultMin")					);
				m_TesterTeach.Process_Teach[iHeadNo].Laser_ResultMax					= m_INIManager.GetDblValue(strSection, _T("Laser_ResultMax")					);

				m_TesterTeach.Process_Teach[iHeadNo].Disp_Down_and_Disp_Enable			= m_INIManager.GetIntValue(strSection, _T("Disp_Down_and_Disp_Enable")			);
				m_TesterTeach.Process_Teach[iHeadNo].Disp_Z_Down_End_Delay				= m_INIManager.GetDblValue(strSection, _T("Disp_Z_Down_End_Delay")				);
				m_TesterTeach.Process_Teach[iHeadNo].Disp_End_Delay						= m_INIManager.GetDblValue(strSection, _T("Disp_End_Delay")						);
				m_TesterTeach.Process_Teach[iHeadNo].Disp_Z_Up_End_Delay				= m_INIManager.GetDblValue(strSection, _T("Disp_Z_Up_End_Delay")				);
				m_TesterTeach.Process_Teach[iHeadNo].Disp_Exhaust_Time					= m_INIManager.GetDblValue(strSection, _T("Disp_Exhaust_Time")					);
				m_TesterTeach.Process_Teach[iHeadNo].Disp_SuckBack_Time					= m_INIManager.GetDblValue(strSection, _T("Disp_SuckBack_Time")					);

				m_TesterTeach.Process_Teach[iHeadNo].Disp_First_Shot_Wait_Time			= m_INIManager.GetIntValue(strSection, _T("Disp_First_Shot_Wait_Time")			);
				m_TesterTeach.Process_Teach[iHeadNo].Disp_First_Shot_Add_Percent		= m_INIManager.GetIntValue(strSection, _T("Disp_First_Shot_Add_Percent")		);

				m_TesterTeach.Process_Teach[iHeadNo].Disp_CDA_Time_Add_Percent			= m_INIManager.GetIntValue(strSection, _T("Disp_CDA_Time_Add_Percent")			);

				m_TesterTeach.Process_Teach[iHeadNo].Dummy_Disp_Time					= m_INIManager.GetDblValue(strSection, _T("Dummy_Disp_Time")						);
				m_TesterTeach.Process_Teach[iHeadNo].Dummy_Sealant_Amount					= m_INIManager.GetDblValue(strSection, _T("Dummy_Sealant_Amount")						);

				m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Interval					= m_INIManager.GetIntValue(strSection, _T("NZL_Clean_Interval")					);
				//m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Vac_Time				= m_INIManager.GetDblValue(strSection, _T("NZL_Clean_Vac_Time")					);
				m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Stage_Row				= m_INIManager.GetIntValue(strSection, _T("NZL_Clean_Stage_Row")				);
				m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Stage_Col				= m_INIManager.GetIntValue(strSection, _T("NZL_Clean_Stage_Col")				);
				m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Stage_Row_Interval		= m_INIManager.GetDblValue(strSection, _T("NZL_Clean_Stage_Row_Interval")		);
				m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Stage_Col_Interval		= m_INIManager.GetDblValue(strSection, _T("NZL_Clean_Stage_Col_Interval")		);

				m_TesterTeach.Process_Teach[iHeadNo].Disp_First_Z_Up_End_Delay			= m_INIManager.GetDblValue(strSection, _T("First_Z_Up_End_Delay")					);
				m_TesterTeach.Process_Teach[iHeadNo].Sealant_Input_Amount				= m_INIManager.GetDblValue(strSection, _T("Sealant_Input_Amount")					);
				m_TesterTeach.Process_Teach[iHeadNo].bEnableWarningAmount				= m_INIManager.GetIntValue(strSection, _T("EnableWarningAmount")					);
				m_TesterTeach.Process_Teach[iHeadNo].Sealant_Warning_Amount				= m_INIManager.GetDblValue(strSection, _T("Sealant_Warning_Amount")					);
				m_TesterTeach.Process_Teach[iHeadNo].Sealant_LifeTime					= m_INIManager.GetIntValue(strSection, _T("Sealant_LifeTime")					);
				m_TesterTeach.Process_Teach[iHeadNo].Sealant_WariningTime				= m_INIManager.GetIntValue(strSection, _T("Sealant_WariningTime")					);
				m_TesterTeach.Process_Teach[iHeadNo].Base_Nozzle_Offset					= m_INIManager.GetDblValue(strSection, _T("Base_Nozzle_ZOffset")					);

				m_TesterTeach.Process_Teach[iHeadNo].Laser_PrevResultMin				= m_INIManager.GetDblValue(strSection, _T("Laser_Previous_ResultMin")					);
				m_TesterTeach.Process_Teach[iHeadNo].Laser_PrevResultMax				= m_INIManager.GetDblValue(strSection, _T("Laser_Previous_ResultMax")					);

				m_TesterTeach.Process_Teach[iHeadNo].Auto_CountReset_Time_Hour			= m_INIManager.GetIntValue(strSection, _T("Auto_CountReset_Time_Hour"));
				m_TesterTeach.Process_Teach[iHeadNo].Auto_CountReset_Time_Minute		= m_INIManager.GetIntValue(strSection, _T("Auto_CountReset_Time_Minute"));

				m_TesterTeach.Process_Teach[iHeadNo].dNiddleSpecMin					= m_INIManager.GetDblValue(strSection, _T("NiddleSpecMin")					);
				m_TesterTeach.Process_Teach[iHeadNo].dNiddleSpecMax					= m_INIManager.GetDblValue(strSection, _T("NiddleSpecMax")					);

				g_pDevice_UserData->m_TesterTeach.Process_Teach[iHeadNo] = m_TesterTeach.Process_Teach[iHeadNo];
			}
			m_INIManager.Release();	// 파일 닫기
		}
		break;

	case ALARM_MODE_FILE:
		{
			strPath.Format(_T("%s%s"), PATH_FILE_TEACH, _T("\\Alarm_Mode_Setting.ini"));

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release();	//	파일 닫기;
				AfxMessageBox(_T("Alarm_Mode_Setting.ini file open Error"));
				return FALSE;
			}
			else
			{
				m_TesterTeach.Device_Alarm_Mode = g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode;

				m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_RED		 = m_INIManager.GetIntValue(_T("INITIALIZE"), _T("FLICKER_RED"));
				m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_WHITE	 = m_INIManager.GetIntValue(_T("INITIALIZE"), _T("FLICKER_WHITE"));
				m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_GREEN	 = m_INIManager.GetIntValue(_T("INITIALIZE"), _T("FLICKER_GREEN"));
				m_TesterTeach.Device_Alarm_Mode.INITIALIZE_RED				 = m_INIManager.GetIntValue(_T("INITIALIZE"), _T("RED"));
				m_TesterTeach.Device_Alarm_Mode.INITIALIZE_WHITE			 = m_INIManager.GetIntValue(_T("INITIALIZE"), _T("WHITE"));
				m_TesterTeach.Device_Alarm_Mode.INITIALIZE_GREEN			 = m_INIManager.GetIntValue(_T("INITIALIZE"), _T("GREEN"));
				m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_1			 = m_INIManager.GetIntValue(_T("INITIALIZE"), _T("BUZZER_1"));
				m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_2			 = m_INIManager.GetIntValue(_T("INITIALIZE"), _T("BUZZER_2"));
				m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_3			 = m_INIManager.GetIntValue(_T("INITIALIZE"), _T("BUZZER_3"));

				m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_RED			     = m_INIManager.GetIntValue(_T("RUN"), _T("FLICKER_RED"));
				m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_WHITE			 = m_INIManager.GetIntValue(_T("RUN"), _T("FLICKER_WHITE"));
				m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_GREEN			 = m_INIManager.GetIntValue(_T("RUN"), _T("FLICKER_GREEN"));
				m_TesterTeach.Device_Alarm_Mode.RUN_RED						 = m_INIManager.GetIntValue(_T("RUN"), _T("RED"));
				m_TesterTeach.Device_Alarm_Mode.RUN_WHITE					 = m_INIManager.GetIntValue(_T("RUN"), _T("WHITE"));
				m_TesterTeach.Device_Alarm_Mode.RUN_GREEN					 = m_INIManager.GetIntValue(_T("RUN"), _T("GREEN"));
				m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_1				 = m_INIManager.GetIntValue(_T("RUN"), _T("BUZZER_1"));
				m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_2				 = m_INIManager.GetIntValue(_T("RUN"), _T("BUZZER_2"));
				m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_3				 = m_INIManager.GetIntValue(_T("RUN"), _T("BUZZER_3"));

				m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_RED			 = m_INIManager.GetIntValue(_T("FINISH"), _T("FLICKER_RED"));
				m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_WHITE		 = m_INIManager.GetIntValue(_T("FINISH"), _T("FLICKER_WHITE"));
				m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_GREEN		 = m_INIManager.GetIntValue(_T("FINISH"), _T("FLICKER_GREEN"));
				m_TesterTeach.Device_Alarm_Mode.FINISH_RED					 = m_INIManager.GetIntValue(_T("FINISH"), _T("RED"));
				m_TesterTeach.Device_Alarm_Mode.FINISH_WHITE				 = m_INIManager.GetIntValue(_T("FINISH"), _T("WHITE"));
				m_TesterTeach.Device_Alarm_Mode.FINISH_GREEN				 = m_INIManager.GetIntValue(_T("FINISH"), _T("GREEN"));
				m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_1				 = m_INIManager.GetIntValue(_T("FINISH"), _T("BUZZER_1"));
				m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_2				 = m_INIManager.GetIntValue(_T("FINISH"), _T("BUZZER_2"));
				m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_3				 = m_INIManager.GetIntValue(_T("FINISH"), _T("BUZZER_3"));

				m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_RED			 = m_INIManager.GetIntValue(_T("STOP"), _T("FLICKER_RED"));
				m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_WHITE			 = m_INIManager.GetIntValue(_T("STOP"), _T("FLICKER_WHITE"));
				m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_GREEN			 = m_INIManager.GetIntValue(_T("STOP"), _T("FLICKER_GREEN"));
				m_TesterTeach.Device_Alarm_Mode.STOP_RED					 = m_INIManager.GetIntValue(_T("STOP"), _T("RED"));
				m_TesterTeach.Device_Alarm_Mode.STOP_WHITE					 = m_INIManager.GetIntValue(_T("STOP"), _T("WHITE"));
				m_TesterTeach.Device_Alarm_Mode.STOP_GREEN					 = m_INIManager.GetIntValue(_T("STOP"), _T("GREEN"));
				m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_1				 = m_INIManager.GetIntValue(_T("STOP"), _T("BUZZER_1"));
				m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_2				 = m_INIManager.GetIntValue(_T("STOP"), _T("BUZZER_2"));
				m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_3				 = m_INIManager.GetIntValue(_T("STOP"), _T("BUZZER_3"));

				m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_RED		 = m_INIManager.GetIntValue(_T("EMERGENCY"), _T("FLICKER_RED"));
				m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_WHITE		 = m_INIManager.GetIntValue(_T("EMERGENCY"), _T("FLICKER_WHITE"));
				m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_GREEN		 = m_INIManager.GetIntValue(_T("EMERGENCY"), _T("FLICKER_GREEN"));
				m_TesterTeach.Device_Alarm_Mode.EMERGENCY_RED				 = m_INIManager.GetIntValue(_T("EMERGENCY"), _T("RED"));
				m_TesterTeach.Device_Alarm_Mode.EMERGENCY_WHITE				 = m_INIManager.GetIntValue(_T("EMERGENCY"), _T("WHITE"));
				m_TesterTeach.Device_Alarm_Mode.EMERGENCY_GREEN				 = m_INIManager.GetIntValue(_T("EMERGENCY"), _T("GREEN"));
				m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_1			 = m_INIManager.GetIntValue(_T("EMERGENCY"), _T("BUZZER_1"));
				m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_2			 = m_INIManager.GetIntValue(_T("EMERGENCY"), _T("BUZZER_2"));
				m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_3			 = m_INIManager.GetIntValue(_T("EMERGENCY"), _T("BUZZER_3"));

				m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_RED			 = m_INIManager.GetIntValue(_T("HOME"), _T("FLICKER_RED"));
				m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_WHITE			 = m_INIManager.GetIntValue(_T("HOME"), _T("FLICKER_WHITE"));
				m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_GREEN			 = m_INIManager.GetIntValue(_T("HOME"), _T("FLICKER_GREEN"));
				m_TesterTeach.Device_Alarm_Mode.HOME_RED					 = m_INIManager.GetIntValue(_T("HOME"), _T("RED"));
				m_TesterTeach.Device_Alarm_Mode.HOME_WHITE					 = m_INIManager.GetIntValue(_T("HOME"), _T("WHITE"));
				m_TesterTeach.Device_Alarm_Mode.HOME_GREEN					 = m_INIManager.GetIntValue(_T("HOME"), _T("GREEN"));
				m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_1				 = m_INIManager.GetIntValue(_T("HOME"), _T("BUZZER_1"));
				m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_2				 = m_INIManager.GetIntValue(_T("HOME"), _T("BUZZER_2"));
				m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_3				 = m_INIManager.GetIntValue(_T("HOME"), _T("BUZZER_3"));

				m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_RED			 = m_INIManager.GetIntValue(_T("ERROR"), _T("FLICKER_RED"));
				m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_WHITE			 = m_INIManager.GetIntValue(_T("ERROR"), _T("FLICKER_WHITE"));
				m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_GREEN			 = m_INIManager.GetIntValue(_T("ERROR"), _T("FLICKER_GREEN"));
				m_TesterTeach.Device_Alarm_Mode.ERROR_RED					 = m_INIManager.GetIntValue(_T("ERROR"), _T("RED"));
				m_TesterTeach.Device_Alarm_Mode.ERROR_WHITE					 = m_INIManager.GetIntValue(_T("ERROR"), _T("WHITE"));
				m_TesterTeach.Device_Alarm_Mode.ERROR_GREEN					 = m_INIManager.GetIntValue(_T("ERROR"), _T("GREEN"));
				m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_1				 = m_INIManager.GetIntValue(_T("ERROR"), _T("BUZZER_1"));
				m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_2				 = m_INIManager.GetIntValue(_T("ERROR"), _T("BUZZER_2"));
				m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_3				 = m_INIManager.GetIntValue(_T("ERROR"), _T("BUZZER_3"));

				// 수정일자 201602017 // 수정자 : 유건길S // 수정내용 : TowerLamp 작동 Time 추가
				m_TesterTeach.Device_Alarm_Mode.BUZZER_TIME					 = m_INIManager.GetIntValue(_T("OPERATOR_CALL_TIME"), _T("BUZZER_TIME"));

				g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode = m_TesterTeach.Device_Alarm_Mode;
			}
			m_INIManager.Release();	// 파일 닫기
		}
		break;

		//default:
		//	break;
	}

	return TRUE;
}


BOOL COctaPadDispenserDoc::SaveTeachData(int iHeadNo, int block)
{
	//CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	//COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	CFileFind fileFind;
	//FILE *fp;		

	//CString strDirName = _T("");

	CString str = _T("");
	CString strPath = _T("");
	//CString strPathTemp = _T("");

	//int i = 0;	

	strPath.Format(PATH_FILE_TEACH);

	/////////////////////////////////////////////////////////////////////////////////////////////////	

	try
	{
		if(!( fileFind.FindFile((LPCTSTR)strPath)))	
		{
			CreateDirectory(strPath,NULL);
		}

		fileFind.Close();
	}
	catch(...)
	{
		str.Format("[Try_Catch] SaveTeachData");
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T(str));

		return FALSE;
	}	
	/////////////////////////////////////////////////////////////////////////////////////////////////

	switch(block) 
	{
	case SYSTEM_SETTING_FILE:
		{
			strPath.Format(_T("%s%s"), PATH_FILE_TEACH, _T("\\System_Setting.ini"));

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("System_Setting.ini file open Error"));
				return FALSE;
			}
			else 
			{				
				m_INIManager.SetValue(_T("System_Setting"), _T("FactoryName"),					 m_TesterTeach.System_Setting.FactoryName);
				m_INIManager.SetValue(_T("System_Setting"), _T("Log_File_Remain_Period"),		 m_TesterTeach.System_Setting.LogFile_Remain_Period);
				m_INIManager.SetValue(_T("System_Setting"), _T("StopSwitchInputEnable"),		 m_TesterTeach.System_Setting.StopSwitchInputEnable);
				m_INIManager.SetValue(_T("System_Setting"), _T("AutoRun_Alarm_Enable"),			 m_TesterTeach.System_Setting.AutoRun_Alarm_Enable);
				m_INIManager.SetValue(_T("System_Setting"), _T("Auto_Transfer_Mode"),	     	 0); //m_TesterTeach.System_Setting.Auto_Transfer_Mode);
				m_INIManager.SetValue(_T("System_Setting"), _T("Auto_Start_Mode"),			  	 0); //m_TesterTeach.System_Setting.Auto_Start_Mode);
				m_INIManager.SetValue(_T("System_Setting"), _T("JogSpeed_Lvl1"),			  	 m_TesterTeach.System_Setting.dJogSpeedLvl[0]);
				m_INIManager.SetValue(_T("System_Setting"), _T("JogSpeed_Lvl2"),			  	 m_TesterTeach.System_Setting.dJogSpeedLvl[1]);
				m_INIManager.SetValue(_T("System_Setting"), _T("JogSpeed_Lvl3"),			  	 m_TesterTeach.System_Setting.dJogSpeedLvl[2]);
				m_INIManager.SetValue(_T("System_Setting"), _T("JogSpeed_Lvl4"),			  	 m_TesterTeach.System_Setting.dJogSpeedLvl[3]);
				m_INIManager.SetValue(_T("System_Setting"), _T("JogSpeed_Lvl5"),			  	 m_TesterTeach.System_Setting.dJogSpeedLvl[4]);
				m_INIManager.SetValue(_T("System_Setting"), _T("JogSpeed_Lvl6"),			  	 m_TesterTeach.System_Setting.dJogSpeedLvl[5]);

				//smkang
				m_INIManager.SetValue(_T("System_Setting"), _T("bAreaSensor_Type"),			  	 m_TesterTeach.System_Setting.bAreaSensor_Type);
				m_INIManager.SetValue(_T("System_Setting"), _T("nAreaSensor_CheckCount"),			  	 m_TesterTeach.System_Setting.nAreaSensor_CheckCount);

				// TRUE : Dispensing 시 실시간 압력값을 로그에 저장
				m_INIManager.SetValue(_T("System_Setting"), _T("UseOldPumpType"),		 m_TesterTeach.System_Setting.bUseOldPumpType);
			}
			m_INIManager.Release(); //파일 닫기

			g_pDevice_UserData->m_TesterTeach.System_Setting = m_TesterTeach.System_Setting;
		}
		break;
	case DEVICE_SETTING_FILE:
		{
			strPath.Format(_T("%s%s"), PATH_FILE_TEACH, _T("\\Device_Setting.ini"));

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("Device_Setting.ini file open Error"));
				return FALSE;
			}
			else 
			{
				CString strSection = _T("");

				strSection = _T("Device_Data");
				m_INIManager.SetValue(strSection, _T("COMPORT_BALANCE1"),				m_TesterTeach.Device_Setting.COMPORT_BALANCE1);
				m_INIManager.SetValue(strSection, _T("COMPORT_BALANCE2"),				m_TesterTeach.Device_Setting.COMPORT_BALANCE2);

				m_INIManager.SetValue(strSection, _T("COMPORT_BARCODE1"),				m_TesterTeach.Device_Setting.COMPORT_BARCODE[0]);
				m_INIManager.SetValue(strSection, _T("COMPORT_BARCODE2"),				m_TesterTeach.Device_Setting.COMPORT_BARCODE[1]);
				m_INIManager.SetValue(strSection, _T("COMPORT_BARCODE3"),				m_TesterTeach.Device_Setting.COMPORT_BARCODE[2]);
				m_INIManager.SetValue(strSection, _T("COMPORT_BARCODE4"),				m_TesterTeach.Device_Setting.COMPORT_BARCODE[3]);


// 				m_TesterTeach.Device_Setting.SPD_COMPORTNO		= m_INIManager.GetIntValue(strSection, _T("SPD_COMPORTNO"));
// 				m_TesterTeach.Device_Setting.SPD_BAUDRATE		= m_INIManager.GetIntValue(strSection, _T("SPD_BAUDRATE"));
// 				m_TesterTeach.Device_Setting.COMPORT_LASER		= m_INIManager.GetIntValue(strSection, _T("COMPORT_LASER"));
			}
			m_INIManager.Release(); //파일 닫기

			g_pDevice_UserData->m_TesterTeach.Device_Setting = m_TesterTeach.Device_Setting;
		}
		break;

	case HEAD_FILE:
		{
			// Head X
			strPath.Format(_T("%s%s"), PATH_FILE_TEACH, _T("\\Head_Teach_X.ini"));

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("Head_Teach_X.ini file open Error"));
				return FALSE;
			}
			else 
			{				
				CString strSection = _T("");

				strSection.Format(_T("Head_Teach_X_%d"), iHeadNo);

				m_INIManager.SetValue(strSection, _T("SPEED_START"			), m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_START			);
				m_INIManager.SetValue(strSection, _T("SPEED_ACCEL"			), m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_ACCEL			);
				m_INIManager.SetValue(strSection, _T("SPEED_DECEL"			), m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_DECEL			);
				m_INIManager.SetValue(strSection, _T("SPEED_MAX"			), m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_MAX			);
				m_INIManager.SetValue(strSection, _T("SPEED_JOG_START"		), m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_JOG_START		);
				m_INIManager.SetValue(strSection, _T("SPEED_JOG_ACCEL"		), m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_JOG_ACCEL		);
				m_INIManager.SetValue(strSection, _T("SPEED_JOG_DECEL"		), m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_JOG_DECEL		);
				m_INIManager.SetValue(strSection, _T("SPEED_JOG_MAX"		), m_TesterTeach.Head_X_Teach[iHeadNo].SPEED_JOG_MAX		);

				m_INIManager.SetValue(strSection, _T("MoveLimitMaxStroke"	), m_TesterTeach.Head_X_Teach[iHeadNo].MoveLimitMaxStroke	);
				m_INIManager.SetValue(strSection, _T("MoveLimitMinStroke"	), m_TesterTeach.Head_X_Teach[iHeadNo].MoveLimitMinStroke	);

				m_INIManager.SetValue(strSection, _T("READY_POS"			), m_TesterTeach.Head_X_Teach[iHeadNo].READY_POS			);
				m_INIManager.SetValue(strSection, _T("LASER_CAL_XY_POS"		), m_TesterTeach.Head_X_Teach[iHeadNo].LASER_CAL_XY_POS		);
				m_INIManager.SetValue(strSection, _T("NZL_CAL_XY_POS"		), m_TesterTeach.Head_X_Teach[iHeadNo].NZL_CAL_XY_POS		);
				m_INIManager.SetValue(strSection, _T("NZL_CLEAN_POS"		), m_TesterTeach.Head_X_Teach[iHeadNo].NZL_CLEAN_POS		);
				m_INIManager.SetValue(strSection, _T("NZL_TOUCH_POS"		), m_TesterTeach.Head_X_Teach[iHeadNo].NZL_TOUCH_POS		);
				m_INIManager.SetValue(strSection, _T("NZL_PURGE_POS"		), m_TesterTeach.Head_X_Teach[iHeadNo].NZL_PURGE_POS		);
				m_INIManager.SetValue(strSection, _T("BAL_MEASURE_POS"		), m_TesterTeach.Head_X_Teach[iHeadNo].BAL_MEASURE_POS		);
				m_INIManager.SetValue(strSection, _T("Disp_Pos_Offset"		), m_TesterTeach.Head_X_Teach[iHeadNo].Disp_Pos_Offset		);

				m_INIManager.SetValue(strSection, _T("BAL_MEASURE_POS_H1H3"		), m_TesterTeach.Head_X_Teach[iHeadNo].BAL_MEASURE_POS_H1H3		);
				m_INIManager.SetValue(strSection, _T("BAL_MEASURE_POS_H2H4"		), m_TesterTeach.Head_X_Teach[iHeadNo].BAL_MEASURE_POS_H2H4		);

				m_INIManager.SetValue(strSection, _T("MasterJigZ_Zero"		), m_TesterTeach.Head_X_Teach[iHeadNo].MasterJigZ_Zero		);

				g_pDevice_UserData->m_TesterTeach.Head_X_Teach[iHeadNo] = m_TesterTeach.Head_X_Teach[iHeadNo];
			}
			m_INIManager.Release(); //파일 닫기

			// Head Y
			strPath.Format(_T("%s%s"), PATH_FILE_TEACH, _T("\\Head_Teach_Y.ini"));

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("Head_Teach_Y.ini file open Error"));
				return FALSE;
			}
			else 
			{				
				CString strSection = _T("");

				strSection.Format(_T("Head_Teach_Y_%d"), iHeadNo);

				m_INIManager.SetValue(strSection, _T("SPEED_START"			), m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_START			);
				m_INIManager.SetValue(strSection, _T("SPEED_ACCEL"			), m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_ACCEL			);
				m_INIManager.SetValue(strSection, _T("SPEED_DECEL"			), m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_DECEL			);
				m_INIManager.SetValue(strSection, _T("SPEED_MAX"			), m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_MAX			);
				m_INIManager.SetValue(strSection, _T("SPEED_JOG_START"		), m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_JOG_START		);
				m_INIManager.SetValue(strSection, _T("SPEED_JOG_ACCEL"		), m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_JOG_ACCEL		);
				m_INIManager.SetValue(strSection, _T("SPEED_JOG_DECEL"		), m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_JOG_DECEL		);
				m_INIManager.SetValue(strSection, _T("SPEED_JOG_MAX"		), m_TesterTeach.Head_Y_Teach[iHeadNo].SPEED_JOG_MAX		);

				m_INIManager.SetValue(strSection, _T("MoveLimitMaxStroke"	), m_TesterTeach.Head_Y_Teach[iHeadNo].MoveLimitMaxStroke	);
				m_INIManager.SetValue(strSection, _T("MoveLimitMinStroke"	), m_TesterTeach.Head_Y_Teach[iHeadNo].MoveLimitMinStroke	);

				m_INIManager.SetValue(strSection, _T("READY_POS"			), m_TesterTeach.Head_Y_Teach[iHeadNo].READY_POS			);
				m_INIManager.SetValue(strSection, _T("LASER_CAL_XY_POS"		), m_TesterTeach.Head_Y_Teach[iHeadNo].LASER_CAL_XY_POS		);
				m_INIManager.SetValue(strSection, _T("NZL_CAL_XY_POS"		), m_TesterTeach.Head_Y_Teach[iHeadNo].NZL_CAL_XY_POS		);
				m_INIManager.SetValue(strSection, _T("NZL_CLEAN_POS"		), m_TesterTeach.Head_Y_Teach[iHeadNo].NZL_CLEAN_POS		);
				m_INIManager.SetValue(strSection, _T("NZL_TOUCH_POS"		), m_TesterTeach.Head_Y_Teach[iHeadNo].NZL_TOUCH_POS		);
				m_INIManager.SetValue(strSection, _T("NZL_PURGE_POS"		), m_TesterTeach.Head_Y_Teach[iHeadNo].NZL_PURGE_POS		);
				m_INIManager.SetValue(strSection, _T("BAL_MEASURE_POS"		), m_TesterTeach.Head_Y_Teach[iHeadNo].BAL_MEASURE_POS		);
				m_INIManager.SetValue(strSection, _T("Disp_Pos_Offset"		), m_TesterTeach.Head_Y_Teach[iHeadNo].Disp_Pos_Offset		);

				m_INIManager.SetValue(strSection, _T("BAL_MEASURE_POS_H1H3"		), m_TesterTeach.Head_Y_Teach[iHeadNo].BAL_MEASURE_POS_H1H3		);
				m_INIManager.SetValue(strSection, _T("BAL_MEASURE_POS_H2H4"		), m_TesterTeach.Head_Y_Teach[iHeadNo].BAL_MEASURE_POS_H2H4		);

				m_INIManager.SetValue(strSection, _T("MasterJigZ_Zero"		),	m_TesterTeach.Head_Y_Teach[iHeadNo].MasterJigZ_Zero		);

				g_pDevice_UserData->m_TesterTeach.Head_Y_Teach[iHeadNo] = m_TesterTeach.Head_Y_Teach[iHeadNo];
			}
			m_INIManager.Release(); //파일 닫기

			// Head Z
			strPath.Format(_T("%s%s"), PATH_FILE_TEACH, _T("\\Head_Teach_Z.ini"));

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("Head_Teach_Z.ini file open Error"));
				return FALSE;
			}
			else 
			{				
				CString strSection = _T("");

				for(int iNozzleNo = 0; iNozzleNo < NOZZLE_MAX; iNozzleNo++)
				{
					strSection.Format(_T("Head_Teach_Z_%d"), iNozzleNo);

					m_INIManager.SetValue(strSection, _T("SPEED_START"					), m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_START				);
					m_INIManager.SetValue(strSection, _T("SPEED_ACCEL"					), m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_ACCEL				);
					m_INIManager.SetValue(strSection, _T("SPEED_DECEL"					), m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_DECEL				);
					m_INIManager.SetValue(strSection, _T("SPEED_MAX"					), m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_MAX				);
					m_INIManager.SetValue(strSection, _T("SPEED_JOG_START"				), m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_JOG_START			);
					m_INIManager.SetValue(strSection, _T("SPEED_JOG_ACCEL"				), m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_JOG_ACCEL			);
					m_INIManager.SetValue(strSection, _T("SPEED_JOG_DECEL"				), m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_JOG_DECEL			);
					m_INIManager.SetValue(strSection, _T("SPEED_JOG_MAX"				), m_TesterTeach.Head_Z_Teach[iNozzleNo].SPEED_JOG_MAX			);

					m_INIManager.SetValue(strSection, _T("MoveLimitMaxStroke"			), m_TesterTeach.Head_Z_Teach[iNozzleNo].MoveLimitMaxStroke		);
					m_INIManager.SetValue(strSection, _T("MoveLimitMinStroke"			), m_TesterTeach.Head_Z_Teach[iNozzleNo].MoveLimitMinStroke		);
					m_INIManager.SetValue(strSection, _T("MoveLimitDownSafeArea"		), m_TesterTeach.Head_Z_Teach[iNozzleNo].MoveLimitDownSafeArea	);

					m_INIManager.SetValue(strSection, _T("DISP_UP_POS"					), m_TesterTeach.Head_Z_Teach[iNozzleNo].DISP_UP_POS				);
					m_INIManager.SetValue(strSection, _T("DISP_DOWN_POS"				), m_TesterTeach.Head_Z_Teach[iNozzleNo].DISP_DOWN_POS			);
// 					m_INIManager.SetValue(strSection, _T("LASER_TOUCH_ZERO_POS"			), m_TesterTeach.Head_Z_Teach[iNozzleNo].LASER_TOUCH_ZERO_POS		);
					m_INIManager.SetValue(strSection, _T("NZL_CLEAN"					), m_TesterTeach.Head_Z_Teach[iNozzleNo].NZL_CLEAN				);
					m_INIManager.SetValue(strSection, _T("NZL_TOUCH_POS"				), m_TesterTeach.Head_Z_Teach[iNozzleNo].NZL_TOUCH_POS			);
					m_INIManager.SetValue(strSection, _T("NZL_PURGE_POS"				), m_TesterTeach.Head_Z_Teach[iNozzleNo].NZL_PURGE_POS			);
					m_INIManager.SetValue(strSection, _T("NZL_CLEAN_POS"				), m_TesterTeach.Head_Z_Teach[iNozzleNo].NZL_CLEAN_POS			);
					m_INIManager.SetValue(strSection, _T("READY_POS"					), m_TesterTeach.Head_Z_Teach[iNozzleNo].READY_POS				);

					m_INIManager.SetValue(strSection, _T("FIRST_UP_POS"					), m_TesterTeach.Head_Z_Teach[iNozzleNo].FIRST_UP_POS			);
// 					m_INIManager.SetValue(strSection, _T("NZL_CHANGE_POS"				), m_TesterTeach.Head_Z_Teach[iNozzleNo].NZL_CHANGE_POS			);	
					m_INIManager.SetValue(strSection, _T("BAL_MEASURE_POS"				), m_TesterTeach.Head_Z_Teach[iNozzleNo].BAL_MEASURE_POS			);	
					m_INIManager.SetValue(strSection, _T("CALIB_LASER_Z_OFFSET"			), m_TesterTeach.Head_Z_Teach[iNozzleNo].CALIB_LASER_Z_OFFSET			);	
					m_INIManager.SetValue(strSection, _T("NOZZLE_CENTER_FIRST_POS"			), m_TesterTeach.Head_Z_Teach[iNozzleNo].NOZZLE_CENTER_FIRST_POS	);

// 					m_INIManager.SetValue(strSection, _T("NZL_TOUCH_ADJUST_POS"				), m_TesterTeach.Head_Z_Teach[iNozzleNo].NZL_TOUCH_ADJUST_POS			);

					g_pDevice_UserData->m_TesterTeach.Head_Z_Teach[iNozzleNo] = m_TesterTeach.Head_Z_Teach[iNozzleNo];
				}
			}
			m_INIManager.Release(); //파일 닫기


			// Teaching file을 리딩하지 않을 수도 있으므로, 미리 최종 position 갱신
			g_pDevice_UserData->Get_Position_Table_of_Tray();
		}
		break;

	case PROCESS_FILE:
		{
			// 셋팅 후 호기 전개 시, 복사하여 사용 // 레시피 파일과 같이 복사하기 위해, 레시피 폴더에 둠.
			strPath.Format(_T("%s%s"), PATH_FILE_RECIPE, _T("\\Process_Teach.ini"));

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("Process_Teach.ini file open Error"));
				return FALSE;
			}
			else 
			{				
				CString strSection = _T("");

				strSection.Format(_T("Process_Teach_%d"), iHeadNo);

				m_INIManager.SetValue(strSection, _T("Laser_Start_Delay"					), m_TesterTeach.Process_Teach[iHeadNo].Laser_Start_Delay					);
				m_INIManager.SetValue(strSection, _T("Laser_ResultMin"						), m_TesterTeach.Process_Teach[iHeadNo].Laser_ResultMin						);
				m_INIManager.SetValue(strSection, _T("Laser_ResultMax"						), m_TesterTeach.Process_Teach[iHeadNo].Laser_ResultMax						);
				m_INIManager.SetValue(strSection, _T("Disp_Down_and_Disp_Enable"			), m_TesterTeach.Process_Teach[iHeadNo].Disp_Down_and_Disp_Enable			);
				m_INIManager.SetValue(strSection, _T("Disp_Z_Down_End_Delay"				), m_TesterTeach.Process_Teach[iHeadNo].Disp_Z_Down_End_Delay				);

				m_INIManager.SetValue(strSection, _T("Disp_End_Delay"						), m_TesterTeach.Process_Teach[iHeadNo].Disp_End_Delay						);
				m_INIManager.SetValue(strSection, _T("Disp_Z_Up_End_Delay"					), m_TesterTeach.Process_Teach[iHeadNo].Disp_Z_Up_End_Delay					);
				m_INIManager.SetValue(strSection, _T("Disp_Exhaust_Time"					), m_TesterTeach.Process_Teach[iHeadNo].Disp_Exhaust_Time					);
				m_INIManager.SetValue(strSection, _T("Disp_SuckBack_Time"					), m_TesterTeach.Process_Teach[iHeadNo].Disp_SuckBack_Time					);

				m_INIManager.SetValue(strSection, _T("Disp_First_Shot_Wait_Time"			), m_TesterTeach.Process_Teach[iHeadNo].Disp_First_Shot_Wait_Time			);
				m_INIManager.SetValue(strSection, _T("Disp_First_Shot_Add_Percent"			), m_TesterTeach.Process_Teach[iHeadNo].Disp_First_Shot_Add_Percent			);

				m_INIManager.SetValue(strSection, _T("Disp_CDA_Time_Add_Percent"			), m_TesterTeach.Process_Teach[iHeadNo].Disp_CDA_Time_Add_Percent			);

				m_INIManager.SetValue(strSection, _T("Dummy_Disp_Time"						), m_TesterTeach.Process_Teach[iHeadNo].Dummy_Disp_Time						);
				m_INIManager.SetValue(strSection, _T("Dummy_Sealant_Amount"					), m_TesterTeach.Process_Teach[iHeadNo].Dummy_Sealant_Amount			);
				
				m_INIManager.SetValue(strSection, _T("NZL_Clean_Interval"					), m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Interval					);
				m_INIManager.SetValue(strSection, _T("NZL_Clean_Stage_Row"					), m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Stage_Row					);
				m_INIManager.SetValue(strSection, _T("NZL_Clean_Stage_Col"					), m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Stage_Col					);
				m_INIManager.SetValue(strSection, _T("NZL_Clean_Stage_Row_Interval"			), m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Stage_Row_Interval		);
				m_INIManager.SetValue(strSection, _T("NZL_Clean_Stage_Col_Interval"			), m_TesterTeach.Process_Teach[iHeadNo].NZL_Clean_Stage_Col_Interval		);

				m_INIManager.SetValue(strSection, _T("First_Z_Up_End_Delay"					), m_TesterTeach.Process_Teach[iHeadNo].Disp_First_Z_Up_End_Delay			);
				m_INIManager.SetValue(strSection, _T("Sealant_Input_Amount"					), m_TesterTeach.Process_Teach[iHeadNo].Sealant_Input_Amount			);
				m_INIManager.SetValue(strSection, _T("EnableWarningAmount"					), m_TesterTeach.Process_Teach[iHeadNo].bEnableWarningAmount			);
				m_INIManager.SetValue(strSection, _T("Sealant_Warning_Amount"				), m_TesterTeach.Process_Teach[iHeadNo].Sealant_Warning_Amount			);

				m_INIManager.SetValue(strSection, _T("Sealant_LifeTime"						), m_TesterTeach.Process_Teach[iHeadNo].Sealant_LifeTime				);
				m_INIManager.SetValue(strSection, _T("Sealant_WariningTime"					), m_TesterTeach.Process_Teach[iHeadNo].Sealant_WariningTime			);

				m_INIManager.SetValue(strSection, _T("Base_Nozzle_ZOffset"					), m_TesterTeach.Process_Teach[iHeadNo].Base_Nozzle_Offset					);
			
				m_INIManager.SetValue(strSection, _T("Laser_Previous_ResultMin"				), m_TesterTeach.Process_Teach[iHeadNo].Laser_PrevResultMin						);
				m_INIManager.SetValue(strSection, _T("Laser_Previous_ResultMax"				), m_TesterTeach.Process_Teach[iHeadNo].Laser_PrevResultMax						);

				m_INIManager.SetValue(strSection, _T("Auto_CountReset_Time_Hour"			), m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Hour);
				m_INIManager.SetValue(strSection, _T("Auto_CountReset_Time_Minute"			), m_TesterTeach.Process_Teach[0].Auto_CountReset_Time_Minute);

				m_INIManager.SetValue(strSection, _T("NiddleSpecMin"						), m_TesterTeach.Process_Teach[iHeadNo].dNiddleSpecMin						);
				m_INIManager.SetValue(strSection, _T("NiddleSpecMax"						), m_TesterTeach.Process_Teach[iHeadNo].dNiddleSpecMax						);

				g_pDevice_UserData->m_TesterTeach.Process_Teach[iHeadNo] = m_TesterTeach.Process_Teach[iHeadNo];
			}

			m_INIManager.Release(); //파일 닫기
		}
		break;

	case ALARM_MODE_FILE:
		{
			strPath.Format(_T("%s%s"), PATH_FILE_TEACH, _T("\\Alarm_Mode_Setting.ini"));

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("Alarm_Mode_Setting.ini file open Error"));
				return FALSE;
			}
			else
			{
				m_INIManager.SetValue(_T("INITIALIZE"), _T("FLICKER_RED"),		m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_RED);
				m_INIManager.SetValue(_T("INITIALIZE"), _T("FLICKER_WHITE"),    m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_WHITE);
				m_INIManager.SetValue(_T("INITIALIZE"), _T("FLICKER_GREEN"),	m_TesterTeach.Device_Alarm_Mode.INITIALIZE_FLICKER_GREEN);
				m_INIManager.SetValue(_T("INITIALIZE"), _T("RED"),				m_TesterTeach.Device_Alarm_Mode.INITIALIZE_RED);
				m_INIManager.SetValue(_T("INITIALIZE"), _T("WHITE"),			m_TesterTeach.Device_Alarm_Mode.INITIALIZE_WHITE);
				m_INIManager.SetValue(_T("INITIALIZE"), _T("GREEN"),			m_TesterTeach.Device_Alarm_Mode.INITIALIZE_GREEN);
				m_INIManager.SetValue(_T("INITIALIZE"), _T("BUZZER_1"),			m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_1);
				m_INIManager.SetValue(_T("INITIALIZE"), _T("BUZZER_2"),			m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_2);
				m_INIManager.SetValue(_T("INITIALIZE"), _T("BUZZER_3"),			m_TesterTeach.Device_Alarm_Mode.INITIALIZE_BUZZER_3);

				m_INIManager.SetValue(_T("RUN"), _T("FLICKER_RED"),		m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_RED);
				m_INIManager.SetValue(_T("RUN"), _T("FLICKER_WHITE"),   m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_WHITE);
				m_INIManager.SetValue(_T("RUN"), _T("FLICKER_GREEN"),	m_TesterTeach.Device_Alarm_Mode.RUN_FLICKER_GREEN);
				m_INIManager.SetValue(_T("RUN"), _T("RED"),				m_TesterTeach.Device_Alarm_Mode.RUN_RED);
				m_INIManager.SetValue(_T("RUN"), _T("WHITE"),			m_TesterTeach.Device_Alarm_Mode.RUN_WHITE);
				m_INIManager.SetValue(_T("RUN"), _T("GREEN"),			m_TesterTeach.Device_Alarm_Mode.RUN_GREEN);
				m_INIManager.SetValue(_T("RUN"), _T("BUZZER_1"),		m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_1);
				m_INIManager.SetValue(_T("RUN"), _T("BUZZER_2"),		m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_2);
				m_INIManager.SetValue(_T("RUN"), _T("BUZZER_3"),		m_TesterTeach.Device_Alarm_Mode.RUN_BUZZER_3);

				m_INIManager.SetValue(_T("FINISH"), _T("FLICKER_RED"),		m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_RED);
				m_INIManager.SetValue(_T("FINISH"), _T("FLICKER_WHITE"),	m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_WHITE);
				m_INIManager.SetValue(_T("FINISH"), _T("FLICKER_GREEN"),	m_TesterTeach.Device_Alarm_Mode.FINISH_FLICKER_GREEN);
				m_INIManager.SetValue(_T("FINISH"), _T("RED"),				m_TesterTeach.Device_Alarm_Mode.FINISH_RED);
				m_INIManager.SetValue(_T("FINISH"), _T("WHITE"),			m_TesterTeach.Device_Alarm_Mode.FINISH_WHITE);
				m_INIManager.SetValue(_T("FINISH"), _T("GREEN"),			m_TesterTeach.Device_Alarm_Mode.FINISH_GREEN);
				m_INIManager.SetValue(_T("FINISH"), _T("BUZZER_1"),			m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_1);
				m_INIManager.SetValue(_T("FINISH"), _T("BUZZER_2"),			m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_2);
				m_INIManager.SetValue(_T("FINISH"), _T("BUZZER_3"),			m_TesterTeach.Device_Alarm_Mode.FINISH_BUZZER_3);

				m_INIManager.SetValue(_T("STOP"), _T("FLICKER_RED"),	m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_RED);
				m_INIManager.SetValue(_T("STOP"), _T("FLICKER_WHITE"),  m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_WHITE);
				m_INIManager.SetValue(_T("STOP"), _T("FLICKER_GREEN"),	m_TesterTeach.Device_Alarm_Mode.STOP_FLICKER_GREEN);
				m_INIManager.SetValue(_T("STOP"), _T("RED"),			m_TesterTeach.Device_Alarm_Mode.STOP_RED);
				m_INIManager.SetValue(_T("STOP"), _T("WHITE"),			m_TesterTeach.Device_Alarm_Mode.STOP_WHITE);
				m_INIManager.SetValue(_T("STOP"), _T("GREEN"),			m_TesterTeach.Device_Alarm_Mode.STOP_GREEN);
				m_INIManager.SetValue(_T("STOP"), _T("BUZZER_1"),		m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_1);
				m_INIManager.SetValue(_T("STOP"), _T("BUZZER_2"),		m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_2);
				m_INIManager.SetValue(_T("STOP"), _T("BUZZER_3"),		m_TesterTeach.Device_Alarm_Mode.STOP_BUZZER_3);

				m_INIManager.SetValue(_T("EMERGENCY"), _T("FLICKER_RED"),	 m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_RED);
				m_INIManager.SetValue(_T("EMERGENCY"), _T("FLICKER_WHITE"),	 m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_WHITE);
				m_INIManager.SetValue(_T("EMERGENCY"), _T("FLICKER_GREEN"),	 m_TesterTeach.Device_Alarm_Mode.EMERGENCY_FLICKER_GREEN);
				m_INIManager.SetValue(_T("EMERGENCY"), _T("RED"),			 m_TesterTeach.Device_Alarm_Mode.EMERGENCY_RED);
				m_INIManager.SetValue(_T("EMERGENCY"), _T("WHITE"),			 m_TesterTeach.Device_Alarm_Mode.EMERGENCY_WHITE);
				m_INIManager.SetValue(_T("EMERGENCY"), _T("GREEN"),			 m_TesterTeach.Device_Alarm_Mode.EMERGENCY_GREEN);
				m_INIManager.SetValue(_T("EMERGENCY"), _T("BUZZER_1"),		 m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_1);
				m_INIManager.SetValue(_T("EMERGENCY"), _T("BUZZER_2"),		 m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_2);
				m_INIManager.SetValue(_T("EMERGENCY"), _T("BUZZER_3"),		 m_TesterTeach.Device_Alarm_Mode.EMERGENCY_BUZZER_3);

				m_INIManager.SetValue(_T("HOME"), _T("FLICKER_RED"),	 m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_RED);
				m_INIManager.SetValue(_T("HOME"), _T("FLICKER_WHITE"),   m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_WHITE);
				m_INIManager.SetValue(_T("HOME"), _T("FLICKER_GREEN"),	 m_TesterTeach.Device_Alarm_Mode.HOME_FLICKER_GREEN);
				m_INIManager.SetValue(_T("HOME"), _T("RED"),			 m_TesterTeach.Device_Alarm_Mode.HOME_RED);
				m_INIManager.SetValue(_T("HOME"), _T("WHITE"),			 m_TesterTeach.Device_Alarm_Mode.HOME_WHITE);
				m_INIManager.SetValue(_T("HOME"), _T("GREEN"),			 m_TesterTeach.Device_Alarm_Mode.HOME_GREEN);
				m_INIManager.SetValue(_T("HOME"), _T("BUZZER_1"),		 m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_1);
				m_INIManager.SetValue(_T("HOME"), _T("BUZZER_2"),		 m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_2);
				m_INIManager.SetValue(_T("HOME"), _T("BUZZER_3"),		 m_TesterTeach.Device_Alarm_Mode.HOME_BUZZER_3);

				m_INIManager.SetValue(_T("ERROR"), _T("FLICKER_RED"),	 m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_RED);
				m_INIManager.SetValue(_T("ERROR"), _T("FLICKER_WHITE"),  m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_WHITE);
				m_INIManager.SetValue(_T("ERROR"), _T("FLICKER_GREEN"),	 m_TesterTeach.Device_Alarm_Mode.ERROR_FLICKER_GREEN);
				m_INIManager.SetValue(_T("ERROR"), _T("RED"),			 m_TesterTeach.Device_Alarm_Mode.ERROR_RED);
				m_INIManager.SetValue(_T("ERROR"), _T("WHITE"),			 m_TesterTeach.Device_Alarm_Mode.ERROR_WHITE);
				m_INIManager.SetValue(_T("ERROR"), _T("GREEN"),			 m_TesterTeach.Device_Alarm_Mode.ERROR_GREEN);
				m_INIManager.SetValue(_T("ERROR"), _T("BUZZER_1"),		 m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_1);
				m_INIManager.SetValue(_T("ERROR"), _T("BUZZER_2"),		 m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_2);
				m_INIManager.SetValue(_T("ERROR"), _T("BUZZER_3"),		 m_TesterTeach.Device_Alarm_Mode.ERROR_BUZZER_3);

				// 수정일자 201602017 // 수정자 : 유건길S // 수정내용 : TowerLamp 작동 Time 추가
				m_INIManager.SetValue(_T("OPERATOR_CALL_TIME"), _T("BUZZER_TIME"), m_TesterTeach.Device_Alarm_Mode.BUZZER_TIME);
			}
			m_INIManager.Release(); //파일 닫기

			g_pDevice_UserData->m_TesterTeach.Device_Alarm_Mode = m_TesterTeach.Device_Alarm_Mode;
		}
		break;

	default:
		break;
	}

	return TRUE;
}

BOOL COctaPadDispenserDoc::ReadRecipeData(CString strRecipeName, int block)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	CFileFind FileFind;

	CString str = _T("");
	CString strPath = _T("");

 	strPath.Format(PATH_FILE_RECIPE);

	try
	{
		if(!( FileFind.FindFile((LPCTSTR)strPath)))	
		{
			AfxMessageBox(_T("No Recipe Folder"));
			return FALSE;
		}

		FileFind.Close();
	}
	catch(...)
	{
		str.Format("[Try_Catch] Read Recipe Data");
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

		// 상태표시
		pView->Func_MC_ResultDisplay(ALIGNCENTER, MIDRED, "ERROR");

		return FALSE;
	}	

	switch(block) 
	{
	case RECIPE_FILE:
		{
			if(strRecipeName == "")	
			{
				strPath.Format("%s\\%s\\Recipe_Data.ini", PATH_FILE_RECIPE, _T("Default"));
			}
			else
			{
				// 사용자가 선택한 파일 로딩
				strPath.Format("%s\\%s\\Recipe_Data.ini", PATH_FILE_RECIPE, strRecipeName);
			}

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("Recipe_Data.ini File Open Error"));
				return FALSE;
			}
			else
			{
				m_TesterRecipe = g_pDevice_UserData->m_TesterRecipe;

				CString strSection = _T("");

				strSection.Format(_T("Disp_Data"));

				m_TesterRecipe.Recipe_Information.iDispShapeMode					= m_INIManager.GetIntValue(strSection, _T("iDispShapeMode")		);
				m_TesterRecipe.Recipe_Information.bLaserCheckEnable					= m_INIManager.GetIntValue(strSection, _T("bLaserCheckEnable")	);
				m_TesterRecipe.Recipe_Information.iNozzleModelNo					= m_INIManager.GetIntValue(strSection, _T("iNozzleModelNo")		);
				m_TesterRecipe.Recipe_Information.dNiddleDepth_Z					= m_INIManager.GetDblValue(strSection, _T("dNiddleDepth_Z")		);
				m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_1]				= m_INIManager.GetIntValue(strSection, _T("bUsedHead_Z1")		);
				m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_2]				= m_INIManager.GetIntValue(strSection, _T("bUsedHead_Z2")		);
				m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_3]				= m_INIManager.GetIntValue(strSection, _T("bUsedHead_Z3")		);
				m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_4]				= m_INIManager.GetIntValue(strSection, _T("bUsedHead_Z4")		);
				m_TesterRecipe.Recipe_Information.nTotalPatternNo					= m_INIManager.GetIntValue(strSection, _T("nTotalPatternNo")	);

				// 한번 작업 할 때 생산되는 모듈 갯수 //한꺼번에 2개 이상의 모듈을 생산할 때 사용
				m_TesterRecipe.Recipe_Information.nModuleCountForOneWork				= m_INIManager.GetIntValue(strSection, _T("nModuleCountForOneWork")		);
				if(m_TesterRecipe.Recipe_Information.nModuleCountForOneWork <= 0)
				{	m_TesterRecipe.Recipe_Information.nModuleCountForOneWork = 1;	}

				m_TesterRecipe.Recipe_Information.bEnableIdlePurge			= m_INIManager.GetIntValue(strSection, _T("EnableIdlePurge")		);
				m_TesterRecipe.Recipe_Information.nIdlePurgeCount			= m_INIManager.GetIntValue(strSection, _T("IdlePurgeCount")			);
				m_TesterRecipe.Recipe_Information.dIdlePurgeCycleTime		= m_INIManager.GetDblValue(strSection, _T("IdlePurgeCycleTime")		);

				m_TesterRecipe.Recipe_Information.bEnableVacAirCheck		= m_INIManager.GetIntValue(strSection, _T("EnableVacAirCheck")		);

				m_TesterRecipe.Recipe_Information.bDummyDispIdle			= m_INIManager.GetIntValue(strSection, _T("bDummyDispIdle")		);
				m_TesterRecipe.Recipe_Information.nGapCountTotal			= m_INIManager.GetIntValue(strSection, _T("nGapCountTotal")		);

				m_TesterRecipe.Recipe_Information.dDummyDispWaitTime_Idle	= m_INIManager.GetDblValue(strSection, _T("dDummyDispWaitTime_Idle")	);
				m_TesterRecipe.Recipe_Information.dDummyDispTime_Idle		= m_INIManager.GetDblValue(strSection, _T("dDummyDispTime_Idle")			);
				

				m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_1]	= m_INIManager.GetDblValue(strSection, _T("nDispPressureA")		);
				m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_2]	= m_INIManager.GetDblValue(strSection, _T("nDispPressureB")		);	
				m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_3]	= m_INIManager.GetDblValue(strSection, _T("nDispPressureC")		);
				m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_4]	= m_INIManager.GetDblValue(strSection, _T("nDispPressureD")		);	

				m_TesterRecipe.Recipe_Information.bUsedJigDetect							= m_INIManager.GetIntValue(strSection, _T("bUsedJigDetect")		);
				// Jig 감지센서 중, 센서 1로 Head1,2 대응, 센서 3으로 Head3,4 대응함.
// 				m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13				= m_INIManager.GetIntValue(strSection, _T("bUsedJigDetectSensorOnly13")	);
				m_TesterRecipe.Recipe_Information.bUsedJigDetectSensorOnly13				= FALSE;

				m_TesterRecipe.Recipe_Information.bEnableBarcode							= m_INIManager.GetIntValue(strSection, _T("EnableBarcode")			);
				m_TesterRecipe.Recipe_Information.bEnableBarcodeSaveCSV						= m_INIManager.GetIntValue(strSection, _T("EnableBarcodeSaveCSV")	);

				m_TesterRecipe.Recipe_Information.bUsedEpoxyDetect							= m_INIManager.GetIntValue(strSection, _T("UsedEpoxyDetect")		);

				m_TesterRecipe.Recipe_Information.bEnableSeqDoneBuzzer						= m_INIManager.GetIntValue(strSection, _T("EnableSeqDoneBuzzer")	);
				m_TesterRecipe.Recipe_Information.nSeqDoneBuzzerTime						= m_INIManager.GetIntValue(strSection, _T("SeqDoneBuzzerTime")		);
				m_TesterRecipe.Recipe_Information.nSeqDoneBuzzerType						= m_INIManager.GetIntValue(strSection, _T("SeqDoneBuzzerType")		);

				m_TesterRecipe.Recipe_Information.bAirPurgeEnable							= m_INIManager.GetIntValue(strSection, _T("AirPurgeEnable")			);
				m_TesterRecipe.Recipe_Information.nAirPurgeCycleCount						= m_INIManager.GetIntValue(strSection, _T("AirPurgeCycleCount")		);
				m_TesterRecipe.Recipe_Information.dAirPurgeTime								= m_INIManager.GetDblValue(strSection, _T("AirPurgeTime")			);
				//221003 smkang
				m_TesterRecipe.Recipe_Information.bLaserMeasurementDirection				= m_INIManager.GetIntValue(strSection, _T("bLaserMeasurementDirection")	);

				m_TesterRecipe.Recipe_Information.bNiddleCleanEnable						= m_INIManager.GetIntValue(strSection, _T("NiddleCleanEnable")			);
				m_TesterRecipe.Recipe_Information.nNiddleCleanCycleCount					= m_INIManager.GetIntValue(strSection, _T("NiddleCleanCycleCount")		);
				m_TesterRecipe.Recipe_Information.dNiddleCleanShiftDist						= m_INIManager.GetDblValue(strSection, _T("NiddleCleanShiftDist")		);
				m_TesterRecipe.Recipe_Information.nNiddleCleanShiftCount					= m_INIManager.GetIntValue(strSection, _T("NiddleCleanShiftCount")		);


				//220608 smkang
				m_TesterRecipe.Recipe_Information.nDipping_Offset_Col				= m_INIManager.GetIntValue(strSection, _T("nDipping_Offset_Col")		);
				m_TesterRecipe.Recipe_Information.nDipping_Offset_Interval			= m_INIManager.GetIntValue(strSection, _T("nDipping_Offset_Interval")	);

				m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_1]				= m_INIManager.GetDblValue(strSection, _T("dDispLowVacA")				);
				m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_2]				= m_INIManager.GetDblValue(strSection, _T("dDispLowVacB")				);	
				m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_3]				= m_INIManager.GetDblValue(strSection, _T("dDispLowVacC")				);
				m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_4]				= m_INIManager.GetDblValue(strSection, _T("dDispLowVacD")				);	

				m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_1]			= m_INIManager.GetDblValue(strSection, _T("dDispSuckBackA")				);
				m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_2]			= m_INIManager.GetDblValue(strSection, _T("dDispSuckBackB")				);	
				m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_3]			= m_INIManager.GetDblValue(strSection, _T("dDispSuckBackC")				);
				m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_4]			= m_INIManager.GetDblValue(strSection, _T("dDispSuckBackD")				);	
				
				//220628 smkang
				m_TesterRecipe.Recipe_Information.bDispensingVac					= m_INIManager.GetIntValue(strSection, _T("bDispensingVac")				);
				//220718 smkang
				m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_1]			= m_INIManager.GetIntValue(strSection, _T("bDisp_On_Off_HEAD1")			);
				m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_2]			= m_INIManager.GetIntValue(strSection, _T("bDisp_On_Off_HEAD2")			);
				m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_3]			= m_INIManager.GetIntValue(strSection, _T("bDisp_On_Off_HEAD3")			);
				m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_4]			= m_INIManager.GetIntValue(strSection, _T("bDisp_On_Off_HEAD4")			);

				
				//Z_Cal 위치<- 1번 패턴 중 가강 낮은 포인트 Z좌표 //CIPG
				m_TesterRecipe.Head_Information[0].Point_Data.dPos_Cal_Bottom_Z		 = m_INIManager.GetDblValue(strSection, _T("dPos_Z_Cal")	);
				m_TesterRecipe.Head_Information[0].Point_Data.dSpeed_Cal_Z			 = m_INIManager.GetDblValue(strSection, _T("dSpeed_Z_Cal")	);

				strSection.Format(_T("HEAD_Align_First_Pos_Data"));

				m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[HEAD_A]					= m_INIManager.GetDblValue(strSection, _T("dAlign_Pos_First_X_A")		);
				m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[HEAD_A]					= m_INIManager.GetDblValue(strSection, _T("dAlign_Pos_First_Y_A")		);

				strSection.Format(_T("HEAD_Align_Laser_Base_Pos_Data"));

// 				m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_X[HEAD_A]					= m_INIManager.GetDblValue(strSection, _T("dAlign_Pos_Laser_Base_X")								);
// 				m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Y[HEAD_A]					= m_INIManager.GetDblValue(strSection, _T("dAlign_Pos_Laser_Base_Y")								);
// 			
// 				m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[NOZZLE_1]					= m_INIManager.GetDblValue(strSection, _T("dAlign_Pos_Laser_Base_Nozzle1")								);
// 				m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[NOZZLE_2]					= m_INIManager.GetDblValue(strSection, _T("dAlign_Pos_Laser_Base_Nozzle2")								);
// 				m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[NOZZLE_3]					= m_INIManager.GetDblValue(strSection, _T("dAlign_Pos_Laser_Base_Nozzle3")								);
// 				m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[NOZZLE_4]					= m_INIManager.GetDblValue(strSection, _T("dAlign_Pos_Laser_Base_Nozzle4")								);

				strSection.Format(_T("HEAD_Laser_Measure_Method"));
				m_TesterRecipe.Recipe_Information.nLaser_Check_Method				= m_INIManager.GetIntValue(strSection, _T("nLaser_Measure_Method"));

				strSection.Format(_T("Air_Epoxy_Niddle_Pitch"));
				m_TesterRecipe.Recipe_Information.dNiddlePitchDistance				= m_INIManager.GetDblValue(strSection, _T("NiddlePitchDistance"));

				strSection.Format(_T("Molding_Spec"));
				m_TesterRecipe.Recipe_Information.dMoldSpecTarget			= m_INIManager.GetDblValue(strSection, _T("MoldSpecTarget"));
				m_TesterRecipe.Recipe_Information.dMoldSpecGap				= m_INIManager.GetDblValue(strSection, _T("MoldSpecGap"));
				m_TesterRecipe.Recipe_Information.dMoldSpecTime				= m_INIManager.GetDblValue(strSection, _T("MoldSpecTime"));



				for(int nPat = 0; nPat < m_TesterRecipe.Recipe_Information.nTotalPatternNo; nPat++)
				{
					strSection.Format(_T("Pattern_%d_Path_Data"), nPat);

					m_TesterRecipe.Recipe_Information.dPathWeight[nPat]	= m_INIManager.GetDblValue(strSection, _T("dPathWeight")						);
					m_TesterRecipe.Recipe_Information.dRealPathSpeed[nPat]	= m_INIManager.GetDblValue(strSection, _T("dRealPathSpeed")						);

					m_TesterRecipe.Recipe_Information.bPatternDisable[nPat]	= (BOOL)(m_INIManager.GetIntValue(strSection, _T("bPatternDisable")						));
				}

				for(int nPat = 0; nPat < m_TesterRecipe.Recipe_Information.nTotalPatternNo; nPat++)
				{
					strSection.Format(_T("Pattern_Data_%d"), nPat);
					m_TesterRecipe.Head_Information[nPat].Line_Data.nLineCount				= m_INIManager.GetIntValue(strSection, _T("nLineDataCount")								);
					m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_ZAfterPullUp			= m_INIManager.GetDblValue(strSection, _T("dLineDataAfter_Pull_Up")							);				
					for (int nLineCount = 0; nLineCount < m_TesterRecipe.Head_Information[nPat].Line_Data.nLineCount; nLineCount++)
					{
						strSection.Format(_T("Pattern_%d_Process_Data_Line_Draw_%d"), nPat, nLineCount);

						m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Z_First[nLineCount]		= m_INIManager.GetDblValue(strSection, _T("dPos_Z_First")							);					
						m_TesterRecipe.Head_Information[nPat].Line_Data.dSpeed_Z[nLineCount]			= m_INIManager.GetDblValue(strSection, _T("dSpeed_Z")								);

						m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_X[nLineCount]			= m_INIManager.GetDblValue(strSection, _T("dPos_X")									);
						m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Y[nLineCount]			= m_INIManager.GetDblValue(strSection, _T("dPos_Y")									);
						m_TesterRecipe.Head_Information[nPat].Line_Data.dSpeed_Line[nLineCount]		= m_INIManager.GetDblValue(strSection, _T("dSpeed_Line")							);

						m_TesterRecipe.Head_Information[nPat].Line_Data.bShot[nLineCount]			= m_INIManager.GetIntValue(strSection, _T("bShot")									);
						
						m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Cir_Center_X[nLineCount]	= m_INIManager.GetDblValue(strSection, _T("dPos_Cir_Center_X")						);
						m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Cir_Center_Y[nLineCount]	= m_INIManager.GetDblValue(strSection, _T("dPos_Cir_Center_Y")						);
						m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Cir_Angle[nLineCount]	= m_INIManager.GetDblValue(strSection, _T("dPos_Cir_Angle")						);
						
						m_TesterRecipe.Head_Information[nPat].Line_Data.nCirInter[nLineCount]		= m_INIManager.GetIntValue(strSection, _T("nCirInter")								);
					
						m_TesterRecipe.Head_Information[nPat].Line_Data.nGapPoint[nLineCount]		= m_INIManager.GetIntValue(strSection, _T("nGap_Point")								);
						m_TesterRecipe.Head_Information[nPat].Line_Data.nVisionPoint[nLineCount]		= m_INIManager.GetIntValue(strSection, _T("nVision_Point")								);
						m_TesterRecipe.Head_Information[nPat].Line_Data.nInspectDir[nLineCount]		= m_INIManager.GetIntValue(strSection, _T("nInspect_Dir")								);		

						m_TesterRecipe.Head_Information[nPat].Line_Data.bZ_Ctrl[nLineCount]			= m_INIManager.GetIntValue(strSection, _T("bZ_Ctrl")									);
						m_TesterRecipe.Head_Information[nPat].Line_Data.dWeight_Ratio[nLineCount]		= m_INIManager.GetDblValue(strSection, _T("dWeight_Ratio")							);					
					}
				}

				for(int nPat = 0; nPat < m_TesterRecipe.Recipe_Information.nTotalPatternNo; nPat++)
				{
					strSection.Format(_T("Pattern_Data_%d"), nPat);
					m_TesterRecipe.Head_Information[nPat].Point_Data.nDottingCount				= m_INIManager.GetIntValue(strSection, _T("nDottingDataCount")								);	

					m_TesterRecipe.Head_Information[nPat].Point_Data.dPos_ZAfterPullUp			= m_INIManager.GetDblValue(strSection, _T("dDottingDataAfter_Pull_Up")							);				

					for (int nDottingCount = 0; nDottingCount < m_TesterRecipe.Head_Information[nPat].Point_Data.nDottingCount; nDottingCount++)
					{
						strSection.Format(_T("Pattern_%d_Process_Data_Point_Draw_%d"), nPat, nDottingCount);
					
						m_TesterRecipe.Head_Information[nPat].Point_Data.dSpeed_X[nDottingCount]		= m_INIManager.GetDblValue(strSection, _T("dX_Speed")					);
						m_TesterRecipe.Head_Information[nPat].Point_Data.dSpeed_Y[nDottingCount]		= m_INIManager.GetDblValue(strSection, _T("dY_Speed")				);
						m_TesterRecipe.Head_Information[nPat].Point_Data.dSpeed_Z[nDottingCount]		= m_INIManager.GetDblValue(strSection, _T("dZ_Speed")							);

						m_TesterRecipe.Head_Information[nPat].Point_Data.dPos_X[nDottingCount]		= m_INIManager.GetDblValue(strSection, _T("dX_Pos")					);
						m_TesterRecipe.Head_Information[nPat].Point_Data.dPos_Y[nDottingCount]		= m_INIManager.GetDblValue(strSection, _T("dY_Pos")				);
						m_TesterRecipe.Head_Information[nPat].Point_Data.dPos_Z[nDottingCount]		= m_INIManager.GetDblValue(strSection, _T("dZ_Pos")							);
	
						m_TesterRecipe.Head_Information[nPat].Point_Data.bDispEnablePoint[nDottingCount]	= m_INIManager.GetDblValue(strSection, _T("End_Disp_Enable")			);
					
						m_TesterRecipe.Head_Information[nPat].Point_Data.Delay_Time[nDottingCount]		= m_INIManager.GetDblValue(strSection, _T("Delay_Time")							);
					}
				}

				for(int nPat = 0; nPat < m_TesterRecipe.Recipe_Information.nTotalPatternNo; nPat++)
				{
					strSection.Format(_T("Pattern_Data_%d"), nPat);
					m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.nGapCount					= m_INIManager.GetIntValue(strSection, _T("nGapDataCount")							);

					for (int nGapCount = 0; nGapCount < m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.nGapCount; nGapCount++)
					{
						strSection.Format(_T("Process_Data_Gap_Dot_Measure_%d_%d"), nPat, nGapCount);

						m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.dPos_X[nGapCount]			= m_INIManager.GetDblValue(strSection, _T("dPos_X_Gap_Point")									);
						m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.dPos_Y[nGapCount]			= m_INIManager.GetDblValue(strSection, _T("dPos_Y_Gap_Point")									);
						m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.dPos_Z[nGapCount]			= m_INIManager.GetDblValue(strSection, _T("dPos_Z_Gap_Point")									);

						m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.bGapDisable[nGapCount]			= m_INIManager.GetDblValue(strSection, _T("bGapDisable")									);
					}
				}

				// 레시피로 저장하지는 않으나, 미리 계산하는 변수에 대해 값을 갱신함.
				if(strRecipeName == _T(""))	
				{	m_TesterRecipe.Recipe_Information.strRecipeName = _T("Default");		}
				else
				{	m_TesterRecipe.Recipe_Information.strRecipeName = strRecipeName;		}	// 사용자가 선택한 파일

			}
			m_INIManager.Release();	// 파일 닫기

			g_pDevice_UserData->m_TesterRecipe = m_TesterRecipe;
			g_pDevice_UserData->m_TesterTeach.Process_Teach[HEAD_A] = m_TesterTeach.Process_Teach[HEAD_A];

			// 레이져 측정 포인트 정보를, 1차원 변수에 저장해 놓는다.//
			g_pDevice_UserData->DataMerging_Transform_Gap_Point();

			// Teaching file을 리딩하지 않을 수도 있으므로, 미리 최종 position 갱신
			g_pDevice_UserData->Get_Position_Table_of_Tray();

			// Head 사용 변수 초기화
			for(int iHeadNo = 0; iHeadNo < NOZZLE_MAX; iHeadNo++)
			{
				if(m_TesterRecipe.Recipe_Information.bUsedHead[iHeadNo] == TRUE )
					//&& m_TesterRecipe.Recipe_Information.bDisp_On_Off[iHeadNo] == TRUE )
				{	g_prcMain.m_bUse_or_Not[iHeadNo] = TRUE;	}
				else
				{	g_prcMain.m_bUse_or_Not[iHeadNo] = FALSE;	}
			}

		}
		break;
	case RECIPE_SPD_FILE:
		{
			if(strRecipeName == "")	
			{
				strPath.Format("%s\\%s\\SPD_Setting_Param.ini", PATH_FILE_RECIPE, _T("Default"));
			}
			else
			{
				// 사용자가 선택한 파일 로딩
				strPath.Format("%s\\%s\\SPD_Setting_Param.ini", PATH_FILE_RECIPE, strRecipeName);
			}

			g_ctritcal_FileOpen.Lock();

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				g_ctritcal_FileOpen.Unlock();
				AfxMessageBox(_T("SPD_Setting_Param.ini File Open Error"));
				return FALSE;
			}
			else
			{
				CString strSection = _T("");

				for(int iHeadNo = 0; iHeadNo < SPD_HEAD_MAX; iHeadNo++)
				{
					m_TesterRecipe.SPD_Parameter[iHeadNo] = g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo];

					//////////////////////////////////////////////////////////////////////////
					//Setting Position
					strSection.Format(_T("H%d_SPD_P_SPEED"), iHeadNo+1);
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.SPEED_JOG_START	= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_START"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.SPEED_JOG_ACCEL	= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_ACCEL"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.SPEED_JOG_DECEL	= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_DECEL"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.SPEED_START		= m_INIManager.GetDblValue(strSection, _T("SPEED_START"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.SPEED_ACCEL		= m_INIManager.GetDblValue(strSection, _T("SPEED_ACCEL"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.SPEED_DECEL		= m_INIManager.GetDblValue(strSection, _T("SPEED_DECEL"));

					strSection.Format(_T("H%d_SPD_G_SPEED"), iHeadNo+1);
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_G_Teach.SPEED_JOG_START	= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_START"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_G_Teach.SPEED_JOG_ACCEL	= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_ACCEL"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_G_Teach.SPEED_JOG_DECEL	= m_INIManager.GetDblValue(strSection, _T("SPEED_JOG_DECEL"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_G_Teach.SPEED_START		= m_INIManager.GetDblValue(strSection, _T("SPEED_START"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_G_Teach.SPEED_ACCEL		= m_INIManager.GetDblValue(strSection, _T("SPEED_ACCEL"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_G_Teach.SPEED_DECEL		= m_INIManager.GetDblValue(strSection, _T("SPEED_DECEL"));

					strSection.Format(_T("H%d_SPD_P_TEACH"), iHeadNo+1);
// 					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dReadyPosition	= m_INIManager.GetDblValue(strSection, _T("ReadyPosition"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dAdjustPosition	= m_INIManager.GetDblValue(strSection, _T("AdjustPosition"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dSuctionPosition	= m_INIManager.GetDblValue(strSection, _T("SuctionPosition"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dDropBasePosition	= m_INIManager.GetDblValue(strSection, _T("DropPosition"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dAssemblePosition	= m_INIManager.GetDblValue(strSection, _T("AssemblePosition"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dRemoveBubblePos	= m_INIManager.GetDblValue(strSection, _T("RemoveBubblePos"));

					strSection.Format(_T("H%d_SPD_G_TEACH"), iHeadNo+1);
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_G_Teach.dOpenPosition		= m_INIManager.GetDblValue(strSection, _T("OpenPosition"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_G_Teach.dClosePosition	= m_INIManager.GetDblValue(strSection, _T("ClosePosition"));

					//Target, Gap, Time 은 Recipe Info 정보로 활용 변경
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetWeight = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMoldSpecTarget;
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetError = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMoldSpecGap;
					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dTargetShotTime = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMoldSpecTime;

					//////////////////////////////////////////////////////////////////////////
					//Init Condition
					strSection.Format(_T("H%d_INIT_CONDITION"), iHeadNo+1);
					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dDummySpeed	= m_INIManager.GetDblValue(strSection, _T("DummySpeed"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nDummyCount	= m_INIManager.GetIntValue(strSection, _T("DummyCount"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nDummyLoop	= m_INIManager.GetIntValue(strSection, _T("DummyLoop"));

					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dSuctionSpeed	= m_INIManager.GetDblValue(strSection, _T("SuctionSpeed"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dShotSpeed		= m_INIManager.GetDblValue(strSection, _T("ShotSpeed"));
					//m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dTargetShotTime	= m_INIManager.GetDblValue(strSection, _T("TargetShotTime"));

					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nRemovalCount	= m_INIManager.GetIntValue(strSection, _T("RemovalCount"));

					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nSupplyCount	= m_INIManager.GetIntValue(strSection, _T("SupplyCount"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nGateOffset		= m_INIManager.GetIntValue(strSection, _T("GateOffset"));

					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nSuctionOffSet			= m_INIManager.GetIntValue(strSection, _T("SuctionOffSet"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nDegasSuctionSpeed		= m_INIManager.GetIntValue(strSection, _T("DegasSuctionSpeed"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nDegasDischargeSpeed	= m_INIManager.GetIntValue(strSection, _T("DegasDischargeSpeed"));

					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.m_dErrorRange	= m_INIManager.GetDblValue(strSection, _T("ErrorRange"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.m_dMMPerVolume	= m_INIManager.GetDblValue(strSection, _T("MMPerVolume"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dRemainPulse	= m_INIManager.GetDblValue(strSection, _T("RemainPulse"));


					//////////////////////////////////////////////////////////////////////////
					//Drop Condition
					strSection.Format(_T("H%d_DROP_CONDITION"), iHeadNo+1);
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nSpeed	= m_INIManager.GetIntValue(strSection, _T("Speed"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nDelay	= m_INIManager.GetIntValue(strSection, _T("Delay"));

					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nDropCount	= m_INIManager.GetIntValue(strSection, _T("DropCount"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nLoopCount	= m_INIManager.GetIntValue(strSection, _T("LoopCount"));

					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dGateMotorSpeed		= m_INIManager.GetDblValue(strSection, _T("GateMotorSpeed"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dMaxCupWeight		= m_INIManager.GetDblValue(strSection, _T("MaxCupWeight"));
// 					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetWeight		= m_INIManager.GetDblValue(strSection, _T("TargetWeight"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dSubTargetWeight	= m_INIManager.GetDblValue(strSection, _T("SubTargetWeight"));
// 					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetError		= m_INIManager.GetDblValue(strSection, _T("TargetError"));

					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dAccTime			= m_INIManager.GetDblValue(strSection, _T("AccTime"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dDecTime			= m_INIManager.GetDblValue(strSection, _T("DecTime"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dStartSpeed			= m_INIManager.GetDblValue(strSection, _T("StartSpeed"));

					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.bDropping		= m_INIManager.GetIntValue(strSection, _T("Dropping"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nSpecInCount	= m_INIManager.GetIntValue(strSection, _T("SpecInCount"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nMeasureCycle	= m_INIManager.GetIntValue(strSection, _T("MeasureCycle"));
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nMeasurePerDrop	= m_INIManager.GetIntValue(strSection, _T("MeasurePerDrop"));

					g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo] = m_TesterRecipe.SPD_Parameter[iHeadNo];
				}
				m_INIManager.Release();	// 파일 닫기
				g_ctritcal_FileOpen.Unlock();
			}
		}
		break;

	default:
		break;
	}
	return TRUE;
}


BOOL COctaPadDispenserDoc::SaveAllRecipeFirstAlignPosition(int iHeadNo)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();
	
	CFileFind FileFind;

	CString strDirName = _T("");
	CString str = _T("");
	CString strPath = _T("");
	CString strPathTemp = _T("");

	//recipe list////////////////////////////////////////////////////////////////////////
	// Recipe 목록 갱신..
	g_pDevice_UserData->ReadRecipeName();

	for (int i = 0; i < g_pDevice_UserData->m_TesterRecipe.nCameraModuleNum; i++)
	{
		strDirName = g_pDevice_UserData->m_TesterRecipe.strCameraModuleName[i];

		strPath.Format(_T("%s\\%s\\Recipe_Data.ini"), PATH_FILE_RECIPE, strDirName);

		if(m_INIManager.SetINIPath(strPath) == FALSE)
		{
			m_INIManager.Release(); // 파일 닫기
			AfxMessageBox(_T("Recipe_Data.ini File Open Error"));
			return FALSE;
		}
		else
		{
			CString strSection = _T("");

			strSection.Format(_T("HEAD_Align_First_Pos_Data"));

			m_INIManager.SetValue(strSection, _T("dAlign_Pos_First_X_A"),				m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[HEAD_A]);
			m_INIManager.SetValue(strSection, _T("dAlign_Pos_First_Y_A"),				m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[HEAD_A]);

		}
		m_INIManager.Release(); //파일 닫기
	
	}

	return TRUE;
}


void COctaPadDispenserDoc::DataSorting_Calibration_Z()
{
	int GapData_Count_Max = 0;
	int nCount = 0;

	double dCalPosition_Z = 0.0;
	double dCalSpeed_Z = 0.0;

	//Dotting일 경우,

	dCalPosition_Z = m_TesterRecipe.Head_Information[0].Point_Data.dPos_Z[0];
	dCalSpeed_Z = m_TesterRecipe.Head_Information[0].Point_Data.dSpeed_Z[0];

	for (int nDataCount = 0; nDataCount < m_TesterRecipe.Head_Information[0].Point_Data.nDottingCount; nDataCount++)
	{
		if(m_TesterRecipe.Head_Information[0].Point_Data.dPos_Z[nDataCount] >= dCalPosition_Z)
		{
			dCalPosition_Z = m_TesterRecipe.Head_Information[0].Point_Data.dPos_Z[nDataCount];
			dCalSpeed_Z = m_TesterRecipe.Head_Information[0].Point_Data.dSpeed_Z[nDataCount];
		}
	}

	m_TesterRecipe.Head_Information[0].Point_Data.dPos_Cal_Bottom_Z = dCalPosition_Z;
	m_TesterRecipe.Head_Information[0].Point_Data.dSpeed_Cal_Z = dCalSpeed_Z;
}

BOOL COctaPadDispenserDoc::SaveRecipeData(CString strRecipeName, int block)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	CFileFind FileFind;

	CString strDirName = _T("");
	CString str = _T("");
	CString strPath = _T("");
	CString strPathTemp = _T("");

	strPath.Format(_T("%s\\%s"), PATH_FILE_RECIPE, strRecipeName);

	try
	{
		if(!( FileFind.FindFile((LPCTSTR)strPath)))	
		{
			CreateDirectory(strPath,NULL);
		}
		FileFind.Close();
	}
	catch(...)
	{
		str.Format("[Try_Catch] Recipe Data");
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

		// 상태표시
		pView->Func_MC_ResultDisplay(ALIGNCENTER, MIDRED, "ERROR");

		return FALSE;
	}

	/////////////////////////////////////////////////////////////////////////////////////////////////

	switch(block) 
	{
	case RECIPE_FILE:			
		{
			// dPos_Cal_Bottom_Z, dSpeed_Cal_Z 갱신 필요
			DataSorting_Calibration_Z();
			//

			strPath.Format(_T("%s\\%s\\Recipe_Data.ini"), PATH_FILE_RECIPE, strRecipeName);

			if (g_pDevice_LogCtrl->IsExistFile(strPath)==FALSE)
			{
				FILE	*hFP = NULL;
				fopen_s(&hFP, (const char*)(LPCTSTR)strPath, (LPCSTR)(LPCTSTR)("w+"));
				fclose(hFP);
			}

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				AfxMessageBox(_T("Recipe_Data.ini File Open Error"));
				return FALSE;
			}
			else
			{
				// nGapCountTotal 계산하여 입력	// SaveRecipeData() 실행 이전에는 DataCount_Gap_Point_Dot() 내부 코드에서 Count 계산 수행
				int GapData_Count_Max = 0;
				for(int iPatternNo = 0; iPatternNo < m_TesterRecipe.Recipe_Information.nTotalPatternNo; iPatternNo++)
				{	
					GapData_Count_Max += m_TesterRecipe.Head_Information[iPatternNo].Gap_Data_Dot.nGapCount;
				}
				m_TesterRecipe.Recipe_Information.nGapCountTotal = GapData_Count_Max;
				//

				CString strSection = _T("");

				m_TesterRecipe.Recipe_Information.iNozzleModelNo = _1_NOZZLE;
//				m_TesterRecipe.Recipe_Information.iDispShapeMode = DispShapeMode_Line;

				strSection.Format(_T("Disp_Data"));

				m_INIManager.SetValue(strSection, _T("iDispShapeMode"),			m_TesterRecipe.Recipe_Information.iDispShapeMode);
				m_INIManager.SetValue(strSection, _T("iNozzleModelNo"),			m_TesterRecipe.Recipe_Information.iNozzleModelNo);
				m_INIManager.SetValue(strSection, _T("bLaserCheckEnable"),	    m_TesterRecipe.Recipe_Information.bLaserCheckEnable);
				m_INIManager.SetValue(strSection, _T("dNiddleDepth_Z"),			m_TesterRecipe.Recipe_Information.dNiddleDepth_Z);

				m_INIManager.SetValue(strSection, _T("bUsedHead_Z1"),					 m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_1]);
				m_INIManager.SetValue(strSection, _T("bUsedHead_Z2"),					 m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_2]);
				m_INIManager.SetValue(strSection, _T("bUsedHead_Z3"),					 m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_3]);
				m_INIManager.SetValue(strSection, _T("bUsedHead_Z4"),					 m_TesterRecipe.Recipe_Information.bUsedHead[NOZZLE_4]);

				m_INIManager.SetValue(strSection, _T("nTotalPatternNo"),			m_TesterRecipe.Recipe_Information.nTotalPatternNo);
				m_INIManager.SetValue(strSection, _T("nModuleCountForOneWork"),	m_TesterRecipe.Recipe_Information.nModuleCountForOneWork);

				m_INIManager.SetValue(strSection, _T("EnableIdlePurge"),		m_TesterRecipe.Recipe_Information.bEnableIdlePurge);
				m_INIManager.SetValue(strSection, _T("IdlePurgeCount"),			m_TesterRecipe.Recipe_Information.nIdlePurgeCount);
				m_INIManager.SetValue(strSection, _T("IdlePurgeCycleTime"),		m_TesterRecipe.Recipe_Information.dIdlePurgeCycleTime);

				m_INIManager.SetValue(strSection, _T("EnableVacAirCheck"),		m_TesterRecipe.Recipe_Information.bEnableVacAirCheck);

				m_INIManager.SetValue(strSection, _T("bDummyDispIdle"),			m_TesterRecipe.Recipe_Information.bDummyDispIdle);
				m_INIManager.SetValue(strSection, _T("nGapCountTotal"),			m_TesterRecipe.Recipe_Information.nGapCountTotal);
				
				m_INIManager.SetValue(strSection, _T("dDummyDispWaitTime_Idle"),		m_TesterRecipe.Recipe_Information.dDummyDispWaitTime_Idle);
				m_INIManager.SetValue(strSection, _T("dDummyDispTime_Idle"),		m_TesterRecipe.Recipe_Information.dDummyDispTime_Idle);
				
	
				m_INIManager.SetValue(strSection, _T("nDispPressureA"),			m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_1]);
				m_INIManager.SetValue(strSection, _T("nDispPressureB"),			m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_2]);
				m_INIManager.SetValue(strSection, _T("nDispPressureC"),			m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_3]);
				m_INIManager.SetValue(strSection, _T("nDispPressureD"),			m_TesterRecipe.Recipe_Information.nDispPressure[NOZZLE_4]);

				m_INIManager.SetValue(strSection, _T("bUsedJigDetect"),					m_TesterRecipe.Recipe_Information.bUsedJigDetect);
				m_INIManager.SetValue(strSection, _T("bUsedJigDetectSensorOnly13"),		FALSE);

				m_INIManager.SetValue(strSection, _T("EnableBarcode"),				m_TesterRecipe.Recipe_Information.bEnableBarcode);
				m_INIManager.SetValue(strSection, _T("EnableBarcodeSaveCSV"),		m_TesterRecipe.Recipe_Information.bEnableBarcodeSaveCSV);

				m_INIManager.SetValue(strSection, _T("UsedEpoxyDetect"),		m_TesterRecipe.Recipe_Information.bUsedEpoxyDetect);

				m_INIManager.SetValue(strSection, _T("EnableSeqDoneBuzzer"),	m_TesterRecipe.Recipe_Information.bEnableSeqDoneBuzzer);
				m_INIManager.SetValue(strSection, _T("SeqDoneBuzzerTime"),		m_TesterRecipe.Recipe_Information.nSeqDoneBuzzerTime);
				m_INIManager.SetValue(strSection, _T("SeqDoneBuzzerType"),		m_TesterRecipe.Recipe_Information.nSeqDoneBuzzerType);

				m_INIManager.SetValue(strSection, _T("AirPurgeEnable"),			m_TesterRecipe.Recipe_Information.bAirPurgeEnable);
				m_INIManager.SetValue(strSection, _T("AirPurgeCycleCount"),		m_TesterRecipe.Recipe_Information.nAirPurgeCycleCount);
				m_INIManager.SetValue(strSection, _T("AirPurgeTime"),			m_TesterRecipe.Recipe_Information.dAirPurgeTime);

				m_INIManager.SetValue(strSection, _T("NiddleCleanEnable"),			m_TesterRecipe.Recipe_Information.bNiddleCleanEnable);
				m_INIManager.SetValue(strSection, _T("NiddleCleanCycleCount"),		m_TesterRecipe.Recipe_Information.nNiddleCleanCycleCount);
				m_INIManager.SetValue(strSection, _T("NiddleCleanShiftDist"),		m_TesterRecipe.Recipe_Information.dNiddleCleanShiftDist);
				m_INIManager.SetValue(strSection, _T("NiddleCleanShiftCount"),		m_TesterRecipe.Recipe_Information.nNiddleCleanShiftCount);

				//221003 smkang
				m_INIManager.SetValue(strSection, _T("bLaserMeasurementDirection"),			m_TesterRecipe.Recipe_Information.bLaserMeasurementDirection);

				//220608 smkang 
				m_INIManager.SetValue(strSection, _T("nDipping_Offset_Col"),			m_TesterRecipe.Recipe_Information.nDipping_Offset_Col);
				m_INIManager.SetValue(strSection, _T("nDipping_Offset_Interval"),			m_TesterRecipe.Recipe_Information.nDipping_Offset_Interval);

				m_INIManager.SetValue(strSection, _T("dDispLowVacA"),		m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_1]);
				m_INIManager.SetValue(strSection, _T("dDispLowVacB"),		m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_2]);
				m_INIManager.SetValue(strSection, _T("dDispLowVacC"),		m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_3]);
				m_INIManager.SetValue(strSection, _T("dDispLowVacD"),		m_TesterRecipe.Recipe_Information.dDispLowVac[NOZZLE_4]);
				//220609 smkang
				m_INIManager.SetValue(strSection, _T("dDispSuckBackA"),		m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_1]);
				m_INIManager.SetValue(strSection, _T("dDispSuckBackB"),		m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_2]);
				m_INIManager.SetValue(strSection, _T("dDispSuckBackC"),		m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_3]);
				m_INIManager.SetValue(strSection, _T("dDispSuckBackD"),		m_TesterRecipe.Recipe_Information.dDispSuckBack[NOZZLE_4]);

				//220628 smkang
				m_INIManager.SetValue(strSection, _T("bDispensingVac"),     m_TesterRecipe.Recipe_Information.bDispensingVac);
				//220718 smkang
				m_INIManager.SetValue(strSection, _T("bDisp_On_Off_HEAD1"),					 m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_1]);
				m_INIManager.SetValue(strSection, _T("bDisp_On_Off_HEAD2"),					 m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_2]);
				m_INIManager.SetValue(strSection, _T("bDisp_On_Off_HEAD3"),					 m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_3]);
				m_INIManager.SetValue(strSection, _T("bDisp_On_Off_HEAD4"),					 m_TesterRecipe.Recipe_Information.bDisp_On_Off[NOZZLE_4]);


				//Z_Cal 위치<- 1번 패턴 중 가강 낮은 포인트 Z좌표 //CIPG
				m_INIManager.SetValue(strSection, _T("dPos_Z_Cal"),			m_TesterRecipe.Head_Information[0].Point_Data.dPos_Cal_Bottom_Z);
				m_INIManager.SetValue(strSection, _T("dSpeed_Z_Cal"),			m_TesterRecipe.Head_Information[0].Point_Data.dSpeed_Cal_Z);

				strSection.Format(_T("HEAD_Align_First_Pos_Data"));

				m_INIManager.SetValue(strSection, _T("dAlign_Pos_First_X_A"),				m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_X[HEAD_A]);
				m_INIManager.SetValue(strSection, _T("dAlign_Pos_First_Y_A"),				m_TesterRecipe.Recipe_Information.dALIGN_POS_FIRST_Y[HEAD_A]);

				strSection.Format(_T("HEAD_Align_Laser_Base_Pos_Data"));

// 				m_INIManager.SetValue(strSection, _T("dAlign_Pos_Laser_Base_X"),				m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_X[HEAD_A]);
// 				m_INIManager.SetValue(strSection, _T("dAlign_Pos_Laser_Base_Y"),				m_TesterRecipe.Recipe_Information.dALIGN_LASER_BASE_Y[HEAD_A]);
// 
// 				m_INIManager.SetValue(strSection, _T("dAlign_Pos_Laser_Base_Nozzle1"),				m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[NOZZLE_1]);
// 				m_INIManager.SetValue(strSection, _T("dAlign_Pos_Laser_Base_Nozzle2"),				m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[NOZZLE_2]);
// 				m_INIManager.SetValue(strSection, _T("dAlign_Pos_Laser_Base_Nozzle3"),				m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[NOZZLE_3]);
// 				m_INIManager.SetValue(strSection, _T("dAlign_Pos_Laser_Base_Nozzle4"),				m_TesterRecipe.Recipe_Information.dALIGN_LASER_TOUCH_BASE_Z_OFFSET[NOZZLE_4]);

				strSection.Format(_T("HEAD_Laser_Measure_Method"));
				m_INIManager.SetValue(strSection, _T("nLaser_Measure_Method"),			m_TesterRecipe.Recipe_Information.nLaser_Check_Method);


				strSection.Format(_T("Air_Epoxy_Niddle_Pitch"));
				m_INIManager.SetValue(strSection, _T("NiddlePitchDistance"),			m_TesterRecipe.Recipe_Information.dNiddlePitchDistance);

				strSection.Format(_T("Molding_Spec"));
				m_INIManager.SetValue(strSection, _T("MoldSpecTarget"),			m_TesterRecipe.Recipe_Information.dMoldSpecTarget);
				m_INIManager.SetValue(strSection, _T("MoldSpecGap"),			m_TesterRecipe.Recipe_Information.dMoldSpecGap);
				m_INIManager.SetValue(strSection, _T("MoldSpecTime"),			m_TesterRecipe.Recipe_Information.dMoldSpecTime);

				for(int nPat = 0; nPat < m_TesterRecipe.Recipe_Information.nTotalPatternNo; nPat++)
				{
					strSection.Format(_T("Pattern_%d_Path_Data"), nPat);

					m_INIManager.SetValue(strSection, _T("dPathWeight"),			m_TesterRecipe.Recipe_Information.dPathWeight[nPat]);
					m_INIManager.SetValue(strSection, _T("dRealPathSpeed"),			m_TesterRecipe.Recipe_Information.dRealPathSpeed[nPat]);

					//m_INIManager.SetValue(strSection, _T("dGapPos_X"),			m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.dPos_X[0]);
					//m_INIManager.SetValue(strSection, _T("dGapPos_Y"),			m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.dPos_Y[0]);
					//m_INIManager.SetValue(strSection, _T("dGapPos_Z"),			m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.dPos_Z[0]);
					m_INIManager.SetValue(strSection, _T("bPatternDisable"),			(int)(m_TesterRecipe.Recipe_Information.bPatternDisable[nPat]));

				}

				for(int nPat = 0; nPat < m_TesterRecipe.Recipe_Information.nTotalPatternNo; nPat++)
				{
					strSection.Format(_T("Pattern_Data_%d"), nPat);
					m_INIManager.SetValue(strSection, _T("nLineDataCount"),					m_TesterRecipe.Head_Information[nPat].Line_Data.nLineCount);
					m_INIManager.SetValue(strSection, _T("dLineDataAfter_Pull_Up"),			m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_ZAfterPullUp);
					for (int nLineCount = 0; nLineCount < m_TesterRecipe.Head_Information[nPat].Line_Data.nLineCount; nLineCount++)
					{
						strSection.Format(_T("Pattern_%d_Process_Data_Line_Draw_%d"), nPat, nLineCount);

						m_INIManager.SetValue(strSection, _T("dPos_Z_First"),			m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Z_First[nLineCount]);
						m_INIManager.SetValue(strSection, _T("dSpeed_Z"),				m_TesterRecipe.Head_Information[nPat].Line_Data.dSpeed_Z[nLineCount]);

						m_INIManager.SetValue(strSection, _T("dPos_X"),					m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_X[nLineCount]);
						m_INIManager.SetValue(strSection, _T("dPos_Y"),					m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Y[nLineCount]);
						m_INIManager.SetValue(strSection, _T("dSpeed_Line"),			m_TesterRecipe.Head_Information[nPat].Line_Data.dSpeed_Line[nLineCount]);

						m_INIManager.SetValue(strSection, _T("bShot"),					m_TesterRecipe.Head_Information[nPat].Line_Data.bShot[nLineCount]);

						m_INIManager.SetValue(strSection, _T("dPos_Cir_Center_X"),			m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Cir_Center_X[nLineCount]);
						m_INIManager.SetValue(strSection, _T("dPos_Cir_Center_Y"),			m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Cir_Center_Y[nLineCount]);
						m_INIManager.SetValue(strSection, _T("dPos_Cir_Angle"),			m_TesterRecipe.Head_Information[nPat].Line_Data.dPos_Cir_Angle[nLineCount]);
						m_INIManager.SetValue(strSection, _T("nCirInter"),				m_TesterRecipe.Head_Information[nPat].Line_Data.nCirInter[nLineCount]);

						m_INIManager.SetValue(strSection, _T("nGap_Point"),				m_TesterRecipe.Head_Information[nPat].Line_Data.nGapPoint[nLineCount]);
						m_INIManager.SetValue(strSection, _T("nVision_Point"),			m_TesterRecipe.Head_Information[nPat].Line_Data.nVisionPoint[nLineCount]);
						m_INIManager.SetValue(strSection, _T("nInspect_Dir"),			m_TesterRecipe.Head_Information[nPat].Line_Data.nInspectDir[nLineCount]);

						m_INIManager.SetValue(strSection, _T("bZ_Ctrl"),					m_TesterRecipe.Head_Information[nPat].Line_Data.bZ_Ctrl[nLineCount]);
						m_INIManager.SetValue(strSection, _T("dWeight_Ratio"),			m_TesterRecipe.Head_Information[nPat].Line_Data.dWeight_Ratio[nLineCount]);
					}
				}

				for(int nPat = 0; nPat < m_TesterRecipe.Recipe_Information.nTotalPatternNo; nPat++)
				{
					strSection.Format(_T("Pattern_Data_%d"), nPat);
					m_INIManager.SetValue(strSection, _T("nDottingDataCount"),					m_TesterRecipe.Head_Information[nPat].Point_Data.nDottingCount);
					m_INIManager.SetValue(strSection, _T("dDottingDataAfter_Pull_Up"),					m_TesterRecipe.Head_Information[nPat].Point_Data.dPos_ZAfterPullUp);

					for (int nDottingCount = 0; nDottingCount < m_TesterRecipe.Head_Information[nPat].Point_Data.nDottingCount; nDottingCount++)
					{
						strSection.Format(_T("Pattern_%d_Process_Data_Point_Draw_%d"), nPat, nDottingCount);

						m_INIManager.SetValue(strSection, _T("dX_Pos"),			m_TesterRecipe.Head_Information[nPat].Point_Data.dPos_X[nDottingCount]);
						m_INIManager.SetValue(strSection, _T("dY_Pos"),		m_TesterRecipe.Head_Information[nPat].Point_Data.dPos_Y[nDottingCount]);
						m_INIManager.SetValue(strSection, _T("dZ_Pos"),			m_TesterRecipe.Head_Information[nPat].Point_Data.dPos_Z[nDottingCount]);

						m_INIManager.SetValue(strSection, _T("dX_Speed"),			m_TesterRecipe.Head_Information[nPat].Point_Data.dSpeed_X[nDottingCount]);
						m_INIManager.SetValue(strSection, _T("dY_Speed"),			m_TesterRecipe.Head_Information[nPat].Point_Data.dSpeed_Y[nDottingCount]);
						m_INIManager.SetValue(strSection, _T("dZ_Speed"),			m_TesterRecipe.Head_Information[nPat].Point_Data.dSpeed_Z[nDottingCount]);

						m_INIManager.SetValue(strSection, _T("End_Disp_Enable"),	m_TesterRecipe.Head_Information[nPat].Point_Data.bDispEnablePoint[nDottingCount]);

						m_INIManager.SetValue(strSection, _T("Delay_Time"),			m_TesterRecipe.Head_Information[nPat].Point_Data.Delay_Time[nDottingCount]);					
					}
				}

				for(int nPat = 0; nPat < m_TesterRecipe.Recipe_Information.nTotalPatternNo; nPat++)
				{
					strSection.Format(_T("Pattern_Data_%d"), nPat);
					m_INIManager.SetValue(strSection, _T("nGapDataCount"),					m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.nGapCount);

					for (int nGapCount = 0; nGapCount < m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.nGapCount; nGapCount++)
					{
						strSection.Format(_T("Process_Data_Gap_Dot_Measure_%d_%d"), nPat, nGapCount);

						m_INIManager.SetValue(strSection, _T("dPos_X_Gap_Point"),					m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.dPos_X[nGapCount]);
						m_INIManager.SetValue(strSection, _T("dPos_Y_Gap_Point"),					m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.dPos_Y[nGapCount]);
						m_INIManager.SetValue(strSection, _T("dPos_Z_Gap_Point"),					m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.dPos_Z[nGapCount]);

						m_INIManager.SetValue(strSection, _T("bGapDisable"),						m_TesterRecipe.Head_Information[nPat].Gap_Data_Dot.bGapDisable[nGapCount]);
					}
				}
			}
			m_INIManager.Release(); //파일 닫기

			g_pDevice_UserData->m_TesterRecipe = m_TesterRecipe;

			// 레이져 측정 포인트 정보를, 1차원 변수에 저장해 놓는다.//
			g_pDevice_UserData->DataMerging_Transform_Gap_Point();

			// Teaching file을 리딩하지 않을 수도 있으므로, 미리 최종 position 갱신
			g_pDevice_UserData->Get_Position_Table_of_Tray();

			// 화면 dispensing done check UI 갱신
			//pView->ResetDispDoneStatus();
		}
		break;

	case TRAY_INFORMATION_FILE:			
		{
		}

		break;
	case RECIPE_SPD_FILE:
		{
			if(strRecipeName == "")	
			{
				strPath.Format("%s\\%s\\SPD_Setting_Param.ini", PATH_FILE_RECIPE, _T("Default"));
			}
			else
			{
				// 사용자가 선택한 파일 로딩
				strPath.Format("%s\\%s\\SPD_Setting_Param.ini", PATH_FILE_RECIPE, strRecipeName);
			}

			g_ctritcal_FileOpen.Lock();

			if(m_INIManager.SetINIPath(strPath) == FALSE)
			{
				m_INIManager.Release(); // 파일 닫기
				g_ctritcal_FileOpen.Unlock();
				AfxMessageBox(_T("SPD_Setting_Param.ini File Open Error"));
				return FALSE;
			}
			else
			{
				CString strSection = _T("");
				for(int iHeadNo = 0; iHeadNo < SPD_HEAD_MAX; iHeadNo++)
				{
					//Target, Gap, Time 은 Recipe Info 정보로 활용 변경
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetWeight = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMoldSpecTarget;
					m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetError = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMoldSpecGap;
					m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dTargetShotTime = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.dMoldSpecTime;

					//////////////////////////////////////////////////////////////////////////
					//Setting Position
					strSection.Format(_T("H%d_SPD_P_TEACH"), iHeadNo+1);
// 					m_INIManager.SetValue(strSection, _T("ReadyPosition"),		m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dReadyPosition);
					m_INIManager.SetValue(strSection, _T("AdjustPosition"),		m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dAdjustPosition);
					m_INIManager.SetValue(strSection, _T("SuctionPosition"),	m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dSuctionPosition);
					m_INIManager.SetValue(strSection, _T("DropPosition"),		m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dDropBasePosition);
					m_INIManager.SetValue(strSection, _T("AssemblePosition"),	m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dAssemblePosition);
					m_INIManager.SetValue(strSection, _T("RemoveBubblePos"),	m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_P_Teach.dRemoveBubblePos);

					strSection.Format(_T("H%d_SPD_G_TEACH"), iHeadNo+1);
					m_INIManager.SetValue(strSection, _T("OpenPosition"),	m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_G_Teach.dOpenPosition);
					m_INIManager.SetValue(strSection, _T("ClosePosition"),	m_TesterRecipe.SPD_Parameter[iHeadNo].SPD_G_Teach.dClosePosition);

					//////////////////////////////////////////////////////////////////////////
					//Init Condition
					strSection.Format(_T("H%d_INIT_CONDITION"), iHeadNo+1);
					m_INIManager.SetValue(strSection, _T("DummySpeed"),	m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dDummySpeed);
					m_INIManager.SetValue(strSection, _T("DummyCount"),	m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nDummyCount);
					m_INIManager.SetValue(strSection, _T("DummyLoop"),	m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nDummyLoop);

					m_INIManager.SetValue(strSection, _T("SuctionSpeed"),		m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dSuctionSpeed);
					m_INIManager.SetValue(strSection, _T("ShotSpeed"),			m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dShotSpeed);
					m_INIManager.SetValue(strSection, _T("TargetShotTime"),		m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dTargetShotTime);

					m_INIManager.SetValue(strSection, _T("RemovalCount"),	m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nRemovalCount);

					m_INIManager.SetValue(strSection, _T("SupplyCount"),	m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nSupplyCount);
					m_INIManager.SetValue(strSection, _T("GateOffset"),		m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nGateOffset);

					m_INIManager.SetValue(strSection, _T("SuctionOffSet"),			m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nSuctionOffSet);
					m_INIManager.SetValue(strSection, _T("DegasSuctionSpeed"),		m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nDegasSuctionSpeed);
					m_INIManager.SetValue(strSection, _T("DegasDischargeSpeed"),	m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.nDegasDischargeSpeed);

					m_INIManager.SetValue(strSection, _T("ErrorRange"),			m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.m_dErrorRange);
					m_INIManager.SetValue(strSection, _T("MMPerVolume"),		m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.m_dMMPerVolume);
					m_INIManager.SetValue(strSection, _T("RemainPulse"),		m_TesterRecipe.SPD_Parameter[iHeadNo].InitCondition.dRemainPulse);

					//////////////////////////////////////////////////////////////////////////
					//Drop Condition
					strSection.Format(_T("H%d_DROP_CONDITION"), iHeadNo+1);
					m_INIManager.SetValue(strSection, _T("Speed"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nSpeed);
					m_INIManager.SetValue(strSection, _T("Delay"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nDelay);

					m_INIManager.SetValue(strSection, _T("DropCount"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nDropCount);
					m_INIManager.SetValue(strSection, _T("LoopCount"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nLoopCount);

					m_INIManager.SetValue(strSection, _T("GateMotorSpeed"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dGateMotorSpeed);
					m_INIManager.SetValue(strSection, _T("MaxCupWeight"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dMaxCupWeight);
					m_INIManager.SetValue(strSection, _T("TargetWeight"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetWeight);
					m_INIManager.SetValue(strSection, _T("SubTargetWeight"),	m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dSubTargetWeight);
					m_INIManager.SetValue(strSection, _T("TargetError"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dTargetError);

					m_INIManager.SetValue(strSection, _T("AccTime"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dAccTime);
					m_INIManager.SetValue(strSection, _T("DecTime"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dDecTime);
					m_INIManager.SetValue(strSection, _T("StartSpeed"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.dStartSpeed);

					m_INIManager.SetValue(strSection, _T("Dropping"),			m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.bDropping);
					m_INIManager.SetValue(strSection, _T("SpecInCount"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nSpecInCount);
					m_INIManager.SetValue(strSection, _T("MeasureCycle"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nMeasureCycle);
					m_INIManager.SetValue(strSection, _T("MeasurePerDrop"),		m_TesterRecipe.SPD_Parameter[iHeadNo].DropCondition.nMeasurePerDrop);
				

					g_pDevice_UserData->m_TesterRecipe.SPD_Parameter[iHeadNo] = m_TesterRecipe.SPD_Parameter[iHeadNo];
				}
			}
			m_INIManager.Release(); //파일 닫기
			g_ctritcal_FileOpen.Unlock();


		}
		break;

	default:
		break;
	}

	return TRUE;
}

BOOL COctaPadDispenserDoc::ReadLastData(BOOL bUpdateDispCount)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	CFileFind FileFind;

	CString strDirName = _T("");

	CString str = _T("");
	CString strPath = _T("");
	CString strPathTemp = _T("");

	int i = 0;

	char temp[100] = {{0},};

	strPath.Format(PATH_FILE);

	try
	{
		if(!( FileFind.FindFile((LPCTSTR)strPath)))	
		{
			AfxMessageBox(_T("No File Folder"));
			return FALSE;
		}
		FileFind.Close();
	}
	catch(...)
	{
		str.Format("[Try_Catch] Read Last Data");
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

		// 상태표시
		pView->Func_MC_ResultDisplay(ALIGNCENTER, MIDRED, "ERROR");

		return FALSE;
	}	

	// Last 화일 열기
	strPath.Format(_T("%s%s"), PATH_FILE, _T("\\Last_Data.ini"));

	if(m_INIManager.SetINIPath(strPath) == FALSE)
	{
		m_INIManager.Release(); // 파일 닫기
		AfxMessageBox(_T("Last Data file read Error"));
		return FALSE;
	}
	else
	{
		CString strCount = _T("");
		CString strSection = _T("");
		CString strPassword = _T("");


		for(int i = NOZZLE_1; i < NOZZLE_MAX; i++)
		{
			strSection.Format(_T("LastDisp_%d"), i);
			if(bUpdateDispCount == TRUE)
			{
				strCount = m_INIManager.GetStrValue(strSection, _T("SealantAmount"));
				pView->m_ctrlElblView_SealantAmount[i].SetCaption(strCount);
			}
			g_pDevice_UserData->m_iCleanCount[i] = m_INIManager.GetIntValue(strSection, _T("NZL_Clean_Count"));

			// 실린지 교체 시간 저장 (교체 후 누적시간 측정을 위함)
			strCount = m_INIManager.GetStrValue(strSection, _T("LastSyringeChangeTime"));
			if((strCount ==_T("")) || (atoi(strCount)<0) || (atoi(strCount)>1000000000000))
			{	g_pDevice_UserData->strLastSyringeChangeTime[i] = _T("202303020800");			}
			else
			{	g_pDevice_UserData->strLastSyringeChangeTime[i] = strCount;	}	// yyyymmddhhmn // 실린지 교체 시간 저장 (교체 후 누적시간 측정을 위함)

			if(i == NOZZLE_1)
			{
				strSection.Format(_T("LastRecipe_%d"), i);
				m_TesterRecipe.Recipe_Information.strRecipeName = m_INIManager.GetStrValue(strSection, _T("LastRecipeName"));

				// 값을 갱신함.
				g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName = m_TesterRecipe.Recipe_Information.strRecipeName;
			}
		}
		
		strSection.Format(_T("LastPassword"));
		strPassword = m_INIManager.GetStrValue(strSection, _T("Password"));
		g_pDevice_UserData->m_strPassword = strPassword;

	}
	m_INIManager.Release();	// 파일 닫기

	return TRUE;
}



BOOL COctaPadDispenserDoc::SaveLastData(BOOL bUpdateDispCount)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	CFileFind FileFind;

	CString strDirName = _T("");
	CString str = _T("");
	CString strPath = _T("");
	CString strPathTemp = _T("");
	CString strPassword = _T("");


	int i = 0;	

	strPath.Format(PATH_FILE);

	/////////////////////////////////////////////////////////////////////////////////////////////////	

	try
	{
		if(!( FileFind.FindFile((LPCTSTR)strPath)))	
		{
			CreateDirectory(strPath,NULL);
		}
		FileFind.Close();
	}
	catch(...)
	{
		str.Format("[Try_Catch] Last Data");
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

		// 상태표시
		pView->Func_MC_ResultDisplay(ALIGNCENTER, MIDRED, "ERROR");

		return FALSE;
	}

	strPath += "\\Last_Data.ini";

	if(m_INIManager.SetINIPath(strPath) == FALSE)
	{
		m_INIManager.Release(); // 파일 닫기
		AfxMessageBox(_T("Last_Data.ini File Open Error"));
		return FALSE;
	}
	else
	{
		CString strSection = _T("");

		for(int i = NOZZLE_1; i < NOZZLE_MAX; i++)
		{
			strSection.Format(_T("LastDisp_%d"), i);
			if(bUpdateDispCount == TRUE)
			{
				str = pView->m_ctrlElblView_SealantAmount[i].GetCaption();

				m_INIManager.SetValue(strSection, _T("SealantAmount"), atof(str));
			}

			// 실린지 교체 시간 저장 (교체 후 누적시간 측정을 위함)	// yyyymmddhhmn
			m_INIManager.SetValue(strSection, _T("LastSyringeChangeTime"), g_pDevice_UserData->strLastSyringeChangeTime[i]);

			m_INIManager.SetValue(strSection, _T("NZL_Clean_Count"), g_pDevice_UserData->m_iCleanCount[i]);

			if(i == NOZZLE_1)
			{
				m_TesterRecipe.Recipe_Information.strRecipeName = g_pDevice_UserData->m_TesterRecipe.Recipe_Information.strRecipeName;
				strSection.Format(_T("LastRecipe_%d"), i);
				m_INIManager.SetValue(strSection, _T("LastRecipeName"), m_TesterRecipe.Recipe_Information.strRecipeName);
			}
		}
		strPassword = g_pDevice_UserData->m_strPassword;
		strSection.Format(_T("LastPassword"));
		m_INIManager.SetValue(strSection, _T("Password"),strPassword);
	}

	m_INIManager.Release(); //파일 닫기

	return TRUE;
}

BOOL COctaPadDispenserDoc::ReadCountData(BOOL bHead, BOOL bTime, CString strTimeText, BOOL bDir)
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView *)pFrame->GetActiveView();

	CFileFind FileFind;

	CTime t = CTime::GetCurrentTime();

	CString strDirName = _T("");

	CString str = _T("");
	CString strPath = _T("");
	CString strPath1 = _T("");
	CString strPathTemp = _T("");

	int i = 0;

	char temp[100] = {{0},};

	strPath.Format(PATH_LOG);

	try
	{
		if(!( FileFind.FindFile((LPCTSTR)strPath)))	
		{
			AfxMessageBox(_T("No File Folder"));
			return FALSE;
		}
		FileFind.Close();
	}
	catch(...)
	{
		str.Format("[Try_Catch] Read Count Data");
		g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, str);

		// 상태표시
		pView->Func_MC_ResultDisplay(ALIGNCENTER, MIDRED, "ERROR");

		return FALSE;
	}	
	
	if (bDir)
	{
		for (i=0;i<7300;i++)
		{
			pView->m_strCountDirName[i]=_T("");
		}
		FileFind.FindFile((LPCTSTR)(PATH_LOG_LOG_COUNTDATA"\\*.*"));
		BOOL bContinue =TRUE;
		i=0;
		//루프 - While 
		while (bContinue)
		{
			//다음 파일 / 폴더 가 존재하면다면 TRUE 반환
			bContinue = FileFind.FindNextFile();

			//디렉터리 일때
			if (FileFind.IsDirectory())
			{
				//작업

				strDirName= FileFind.GetFileName();
				if (strDirName == "." || strDirName == "..")
				{
					continue;
				}
				else
				{
					pView->m_strCountDirName[i] =strDirName;
					i++;
				}
			}
		}
	}


	// Last 화일 열기
	if (bTime) //현재시간의 Data
		strPath1.Format("\\%d-%02d-%02d", t.GetYear(), t.GetMonth(), t.GetDay());
	else		//이전시간의 Data
		strPath1  = "\\"+strTimeText;
	if (bHead == HEAD_A)
		strPath += strPath1 + "\\Head_A_Count_Data.ini";
	else
		strPath += strPath1 + "\\Head_B_Count_Data.ini";


	if(m_INIManager.SetINIPath(strPath) == FALSE)
	{
		m_INIManager.Release(); // 파일 닫기
		//AfxMessageBox(_T("Last Data file read Error"));
		return FALSE;
	}
	else
	{
		CString strCount = _T("");
		CString strSection = _T("");

		if (bTime) //현재시간의 Data
		{
			
			//strSection.Format(_T("%02d"), t.GetHour());
			//nOldTime[bHead] = t.GetHour();
			//strSection.Format(_T("%02d"), t.Format("%H"));
			strSection = t.Format("%H");
			nOldTime[bHead] = atoi(t.Format("%H"));
			strCount = m_INIManager.GetStrValue(strSection, _T("DispDropCount"));
//			pView->m_ctrlEdtCount[bHead].SetWindowText(strCount);

			strCount = m_INIManager.GetStrValue(strSection, _T("DispDropCountTotal"));
//			pView->m_ctrlEdtCountTotal[bHead].SetWindowText(strCount);
		
 		} 
// 		else	//이전시간의 Data
 		{
			for(int i=0; i<24; i++)	//24시간
				pView->m_strCountDisplay[bHead][i] = pView->m_strCountTotalDisplay[bHead][i] = _T("");

			for(int i=0; i<24; i++)	//24시간
			{
				strSection.Format(_T("%02d"), i);

				pView->m_strCountDisplay[bHead][i] = m_INIManager.GetStrValue(strSection, _T("DispDropCount"));

				pView->m_strCountTotalDisplay[bHead][i]= m_INIManager.GetStrValue(strSection, _T("DispDropCountTotal"));
			}
		}
	
	}
	m_INIManager.Release();	// 파일 닫기

	return TRUE;
}

BOOL COctaPadDispenserDoc::SaveLaserMeasureData(int nCycle)
{
	int i = 0;
	int j = 0;

	FILE *fp;
	CString strPathName = _T("");
	CString strPath = _T("");
	strPath.Format(PATH_LOG_LOG_LASER_DATA);

	strPathName.Format("%s\\LaserMeasurement.txt", strPath);
	fp = fopen((char *)(LPCSTR)strPathName, "wt");

	if(fp==NULL) return FALSE;
	else
	{
		for(int i = 0; i < nCycle + 1 ; i++)
		{
			fprintf(fp, "Cycle %d\t",i+1);
			
			for(int j = 0; j < m_TesterRecipe.Recipe_Information.nGapCountTotal; j++)
			{
				fprintf(fp, "Point %d\t",j+1);

				for(int iHead = 0; iHead < NOZZLE_MAX; iHead++)
				{
					fprintf(fp, "Head %d\t%.3f\t",iHead+1, g_pDevice_UserData->m_LaserJudgementResult[iHead].dLaserMeasurement[i][j]);
				}
			}
			fprintf(fp, "\n");
		}
		
		fclose(fp);
		return TRUE;
	}
}

BOOL COctaPadDispenserDoc::SaveWorkInfoData()
{
	int i = 0;
	int j = 0;

	FILE *fp;
	CString strPathName = _T("");
	CString strPath = _T("");
	strPath.Format(PATH_FILE);

	strPathName.Format("%s\\WorkInfo.dat", strPath);
	fp = fopen((char *)(LPCSTR)strPathName, "wt");

	if(fp==NULL) return FALSE;
	else
	{
		for(i = 0; i < NOZZLE_MAX; i++)
		{
			fprintf(fp, "%d\n",g_pDevice_UserData->m_WorkDataInfo[i].m_nWorkCount);
			fprintf(fp, "%d\n",g_pDevice_UserData->m_WorkDataInfo[i].m_nOkCount);
			fprintf(fp, "%d\n",g_pDevice_UserData->m_WorkDataInfo[i].m_nNgCount);
			fprintf(fp, "%.3f\n",g_pDevice_UserData->m_WorkDataInfo[i].m_dNgRate);
			fprintf(fp, "%.3f\n",g_pDevice_UserData->m_WorkDataInfo[i].m_dPreTactTime);
			fprintf(fp, "%.3f\n",g_pDevice_UserData->m_WorkDataInfo[i].m_dAverageTactTime);
			fprintf(fp, "%.3f\n",g_pDevice_UserData->m_WorkDataInfo[i].m_dCurrentTactTime);
		}
		
		fclose(fp);
		return TRUE;
	}
}

BOOL COctaPadDispenserDoc::ReadWorkInfoData()
{
	int i = 0;
	int j = 0;

	std::ifstream fi;
	CString strPathName = _T("");
	CString strPath = _T("");
	strPath.Format(PATH_FILE);

	strPathName.Format("%s\\WorkInfo.dat", strPath);

	fi.open(strPathName, std::ios::in);

	if(fi.is_open())
	{
		for(i = 0;i < NOZZLE_MAX; i++)
		{
			fi >> g_pDevice_UserData->m_WorkDataInfo[i].m_nWorkCount;
			fi >> g_pDevice_UserData->m_WorkDataInfo[i].m_nOkCount;
			fi >> g_pDevice_UserData->m_WorkDataInfo[i].m_nNgCount;
			fi >> g_pDevice_UserData->m_WorkDataInfo[i].m_dNgRate;
			fi >> g_pDevice_UserData->m_WorkDataInfo[i].m_dPreTactTime;
			fi >> g_pDevice_UserData->m_WorkDataInfo[i].m_dAverageTactTime;
			fi >> g_pDevice_UserData->m_WorkDataInfo[i].m_dCurrentTactTime;
		}


	}
	else
		return FALSE;

	fi.close();
	return TRUE;
}