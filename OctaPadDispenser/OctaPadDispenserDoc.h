
// OctaPadDispenserDoc.h : COctaPadDispenserDoc 클래스의 인터페이스
//

#pragma once

#include <fstream>
#include <iostream>
#include <iosfwd>

using namespace std;


#ifdef  _M_X64
#include "Control_ETC/Control_INI/Control_INI.h"
#ifndef  _DEBUG
#pragma comment(lib, "Control_ETC/Control_INI/Control_INI_x64.lib")
#else
#pragma comment(lib, "Control_ETC/Control_INI/Control_INI_x64D.lib")
#endif//  _DEBUG
#else//  _M_X86
#include "Control_ETC/Control_INI/Control_INI.h"
#ifndef  _DEBUG
#pragma comment(lib, "Control_ETC/Control_INI/Control_INI_x32.lib")
#else
#pragma comment(lib, "Control_ETC/Control_INI/Control_INI_x32D.lib")
#endif//  _DEBUG
#endif

/////////////////////////////////////////////////////////////////////////////////////////


#define PATH_MAIN									"D:\\TOP\\WATCH_MOLDING"

#define PATH_LOG									"D:\\TOP\\WATCH_MOLDING_LOG"
#define PATH_LOG_LOG								"D:\\TOP\\WATCH_MOLDING_LOG\\LOG"
#define PATH_LOG_LOG_ERROR							"D:\\TOP\\WATCH_MOLDING_LOG\\LOG_ERROR"
#define PATH_LOG_LOG_ERROR_VISION					"D:\\TOP\\WATCH_MOLDING_LOG\\LOG_ERROR_VISION"
#define PATH_LOG_LOG_COUNTDATA						"D:\\TOP\\WATCH_MOLDING_LOG\\COUNT_DATA"
#define PATH_LOG_LOG_LASER_DATA						"D:\\TOP\\WATCH_MOLDING_LOG\\LASER_MEASUREMENT"
#define PATH_LOG_MOTION_SERIAL						"D:\\TOP\\WATCH_MOLDING_LOG\\LOG_MOTION_SERIAL"

#define PATH_LOG_LOG_RT								"D:\\TOP\\WATCH_MOLDING_LOG\\LOG_RT"
#define PATH_LOG_LOG_MEASURE						"D:\\TOP\\WATCH_MOLDING_LOG\\LOG_MEASURE"

#define PATH_FILE									"D:\\TOP\\WATCH_MOLDING\\FILE"
#define PATH_FILE_TEACH								"D:\\TOP\\WATCH_MOLDING\\FILE\\TEACH"
#define PATH_FILE_RECIPE							"D:\\TOP\\WATCH_MOLDING\\FILE\\RECIPE"

#define PATH_BARCODE								"C:\\DGS\\LOGS"

// #define PATH_VISION_ALIGN_IMEGE						"D:\\TOP\\CIPG_BONDING_IMAGE\\VISION_ALIGN_IMAGE"



/////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////
// file 저장 관련 //////////////////////////
#define HEAD_FILE					1
#define SYSTEM_SETTING_FILE			2
#define PROCESS_FILE				3
#define ALARM_MODE_FILE				5
#define DEVICE_SETTING_FILE			6

// Recipe File 저장 관련 //////////////////////////
#define RECIPE_FILE					11
#define TRAY_INFORMATION_FILE		12
#define RECIPE_SPD_FILE				13
/////////////////////////////////////////////////////////////////////////////////////////

class COctaPadDispenserDoc : public CDocument
{
protected: // serialization에서만 만들어집니다.
	COctaPadDispenserDoc();
	DECLARE_DYNCREATE(COctaPadDispenserDoc)

	// 특성입니다.
public:
	TESTER_RECIPE m_TesterRecipe;
	TESTER_TEACH  m_TesterTeach;

	// .ini file 입출력 관련 컨트롤
	CControl_INI m_INIManager;

	// 작업입니다.
public:
	BOOL Read_SystemOptionData();
	BOOL Save_SystemOptionData();

	BOOL Read_DryRunData();

	BOOL ReadTeachDataAll();

	BOOL ReadRecipeData(CString strRecipeName, int block);
	BOOL SaveRecipeData(CString strRecipeName, int block);

	BOOL SaveAllRecipeFirstAlignPosition(int iHeadNo);// 모든 레시피에 저장 [11/18/2016 TOP_CM]

	BOOL ReadTeachData(int iHeadNo, int block, CString name = _T(" "));
	BOOL SaveTeachData(int iHeadNo, int block);	

	BOOL ReadLastData(BOOL bUpdateDispCount);
	BOOL SaveLastData(BOOL bUpdateDispCount);
	BOOL ReadCountData(BOOL bHead, BOOL bTime, CString strTimeText, BOOL bDir=FALSE);

	BOOL ReadScrewData();

	BOOL ReadWorkInfoData();
	BOOL SaveWorkInfoData();

	BOOL	SaveLaserMeasureData(int nCycle);	// measured data를 저장..

	void DataSorting_Calibration_Z();



	// 재정의입니다.
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

	// 구현입니다.
public:
	virtual ~COctaPadDispenserDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

	// 생성된 메시지 맵 함수
protected:
	DECLARE_MESSAGE_MAP()
};