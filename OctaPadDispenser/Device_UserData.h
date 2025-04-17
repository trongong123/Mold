// Device_UserData.h: interface for the CDevice_UserData class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_Device_UserData_H__2845B214_B9A6_419C_85F2_23DB44396EDF__INCLUDED_)
#define AFX_Device_UserData_H__2845B214_B9A6_419C_85F2_23DB44396EDF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DefStruct.h"

#define HEAD_X	0
#define HEAD_Y	1


class CDevice_UserData  
{
public:

	/////////////////////////////////////////////////////////////////////////////////////////////////
	SKIP_COUNT_INFO			m_SkipCount[NOZZLE_MAX];		
// 	MEASURE_DATA_INFO		m_BalMeasured[NOZZLE_MAX];		// LaserJudgement 보정 후 결과값 저장 변수

	LASER_JUDGEMENT_RESULT	m_LaserJudgementResult[NOZZLE_MAX];		// LaserJudgement 보정 후 결과값 저장 변수

	//Work Data Info//
	WORK_DATA_INFO			m_WorkDataInfo[NOZZLE_MAX];

	//Barcode Data
	CRITICAL_SECTION	critical_ListDataCSV;
	CStringList			m_ListDataCSV;
	BarcodeDataCSV		structBarcodeDataCSV[NOZZLE_MAX];

	/////////////////////////////////////////////////////////////////////////////////////////////////
	TESTER_RECIPE		m_TesterRecipe;
	SYSTEM_OPTION		m_TesterSystemOption;
	TESTER_TEACH		m_TesterTeach;
	DRYRUN_CONDITION	m_TesterDryRunCondition;

	CM_TEST_DATA		m_Cm_Test_Data[HEAD_MAX][1];

	// 레이져 측정 좌표
	double				dGap_Pos_X[GAP_MAX];
	double				dGap_Pos_Y[GAP_MAX];
	double				dGap_Pos_Z[GAP_MAX];
	BOOL				bGapDisable[GAP_MAX];

	double				m_dBalanceLastValue[NOZZLE_MAX];

	int					m_iCleanCount[NOZZLE_MAX];

	CString				m_strPassword;

	CString				strLastSyringeChangeTime[NOZZLE_MAX];

	BOOL				ReadRecipeName();

	int					HexConvert(CString lHexData);
	long				HexToVal(CString lData);

	void				Get_Position_Table_of_Tray();

	double				Convert_roundXL(double x, int digits);

	void				DataMerging_Transform_Gap_Point();

	BYTE HexToByte(CString strHex);
	BYTE HexTo8Bits(CString strHex);

	BOOL OnCreateFolder(CString strFolderPath);
	BOOL IsExistFolder(LPCTSTR lpszSrc);
	BOOL IsExistFile(LPCTSTR lpszSrc);
	BOOL CopyToCreateFolder(CString strOldPath, CString strNewPath);
	BOOL DeleteExistFile(CString strFileRoot, CString strFileName);
	BOOL DeleteExistAllFile( CString strFileRoot );

	BOOL SaveBarcodeDataForCSV(int iHeadNo, int nFolderNo, BarcodeDataCSV *structData);
	BOOL CreateSaveFile_CSV(int iHeadNo, CString strFolderRoot, CString strFileName, BOOL bUseTimeName);


	CDevice_UserData();
	virtual ~CDevice_UserData();	
};

#endif // !defined(AFX_Device_UserData_H__2845B214_B9A6_419C_85F2_23DB44396EDF__INCLUDED_)
