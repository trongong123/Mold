#pragma once

#define _MAX_CAM_CNT				2

#define _DEFAULT_CAM_IMG_SIZE_X		2592
#define _DEFAULT_CAM_IMG_SIZE_Y		1944


#ifdef  __cplusplus
extern "C" {
#endif

#ifdef TOPENG_CMT_ALIGN_EXPORT
#define TOPENG_CMT_ALIGN __declspec(dllexport)
#else
#define TOPENG_CMT_ALIGN __declspec(dllimport)
#endif

	typedef struct _tagCMTAlign_Result
	{
		double dX;
		double dY;
		double dtheta;
		double dMatchScore;
		int iX_PixBase; // 마크가 화면 중심으로 부터 떨어진 픽셀 단위 거리. 화면 중심이 0,0
		int iY_PixBase;
	}CMTAlign_Result;

	typedef struct _tagCMTAlign_DrawRectParam
	{
		COLORREF dwLineColor;
		int iLeft_ImgBase;
		int iRight_ImgBase;
		int iTop_ImgBase;
		int iBottom_ImgBase;
	}CMTAlign_DrawRectParam;

	// 도포경로를 그려주는 기능 추가. 2015.08.31. junhyo
	typedef struct _tagCMTAlign_CircleDottingPathDrawParam
	{
		COLORREF dwCircleColor;		// Dotting선 color
		double dCircleThick_RealBase;	// Dotting선 두께
		int iTransparency;			// Dotting선 투명도

		// Dotting 포인트 데이터
		typedef struct _tagCircleParam
		{
			int iPointIndex;			// Dotting 인덱스
			double dXPoint_RealBase;	// Dotting포인트 X좌표(중심으로부터 mm단위)
			double dYPoint_RealBase;	// Dotting포인트 Y좌표(중심으로부터 mm단위)
			BOOL bShot;					// Shot 여부(Shot되는 지점에 점 표시 예정)
			double dDelay;
		}CircleParam;

		CircleParam *pCircleElement;
	}CMTAlign_CircleDottingPathDrawParam;

	// 도포경로를 그려주는 기능 추가. 2015.08.31. junhyo
	typedef struct _tagCMTAlign_LineDottingPathDrawParam
	{
		COLORREF dwLineColor;		// Dotting선 color
		double dLineThick_RealBase;	// Dotting선 두께
		int iTransparency;			// Dotting선 투명도

		// Dotting 포인트 데이터
		typedef struct _tagLineParam
		{
			int iPointIndex;			// Dotting 인덱스
			double dXPoint_RealBase;	// Dotting포인트 X좌표(중심으로부터 mm단위)
			double dYPoint_RealBase;	// Dotting포인트 Y좌표(중심으로부터 mm단위)
			BOOL bShot;					// Shot 여부(Shot되는 지점에 점 표시 예정)
			double dDelay;
		}LineParam;
		
		LineParam *pLineElement;
	}CMTAlign_LineDottingPathDrawParam;

	typedef struct _tagCMTAlign_PointDottingPathDrawParam
	{
		COLORREF dwLineColor;		// Dotting선 color
		double dLineThick_RealBase;	// Dotting선 두께
		int iTransparency;			// Dotting선 투명도

		// Dotting 포인트 데이터
		typedef struct _tagPointParam
		{
			int iPointIndex;			// Dotting 인덱스
			double dPointDegree;		// Dotting포인트의 위치(중심으로부터의 각도)
			double dRadius;				// Dotting포인트의 위치(중심으로부터의 거리)
			BOOL bEnable;
		}PointParam;

		double dDegreeDist;				// Point간 거리

		PointParam *pPointElement;

		typedef struct _tagTwoShotParam
		{
			double dTwoShotPointDegree;
			double dTwoShotDistDegree;
		}TwoShotParam;

		TwoShotParam *pTwoShotElement;
		
	} CMTAlign_PointDottingPathDrawParam;

	// Project Info 전달 기능 추가. 2015.11.18. junhyo
	class TOPENG_CMT_ALIGN CProjectInfoParamForExt
	{
	public:
		CProjectInfoParamForExt();
		virtual ~CProjectInfoParamForExt();

		char m_chVisionLibVersionInfo[MAX_PATH];
	};

	typedef UINT (__stdcall *CMAlign_CallBackFunc_MsgFromLib)(int iMsgCnt, char* pMsg);

	TOPENG_CMT_ALIGN int __stdcall CMTAlign_EngineStart(BOOL bStart, char* chKey=NULL, char* chAlignMarkDataFolder=NULL, BOOL bInvtImgFlag=FALSE);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_SetCamViewDisp(int iDevIdxNum, CWnd* pDispWinPtr, CWnd* pDispWinParentPtr, RECT* pRetMovedPst=NULL);
	TOPENG_CMT_ALIGN void __stdcall CMTAlign_SetCallBackFunc_MsgFromLib(CMAlign_CallBackFunc_MsgFromLib pCallbackPtr);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_GetMovedImgPlanePosition(int DevIdxNum, CRect* pPosition);
	// Monitoring View 추가. 2015.08.25. junhyo
	//TOPENG_CMT_ALIGN int __stdcall CMTAlign_CameraLive(int iDevIdxNum, BOOL bLive);
	//TOPENG_CMT_ALIGN int __stdcall CMTAlign_CameraLivePause(int iDevIdxNum, BOOL bPause);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_CameraLive(int iDevIdxNum, BOOL bLive, BOOL bUseMonitoringView = FALSE);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_CameraLivePause(int iDevIdxNum, BOOL bPause, BOOL bUseMonitoringView = FALSE);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_OpenAlignSetDialog(int iDevIdxNum, BOOL bOpen);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_FindMark(int iDevIdxNum, CMTAlign_Result* pResult);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_SaveLastMarkFindImg(int iDevIdxNum, char* chSaveImgFolder, char* chSaveImgFileName);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_SaveCurrentViewImg(int iDevIdxNum, char* chSaveImgFolder, char* chSaveImgFileName);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_LoadImg(int iDevIdxNum, char* chLoadImgPath);
	
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_SetEnableDrawCenterCircle(int iDevIdxNum, BOOL bEnable);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_SetCenterCircleRadiusRate(int iDevIdxNum, int iRate);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_GetPixToRealScale(int iDevIdxNum, double* dScaleVal);
	
	// 영상의 raw data 를 얻음.
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_GetImgRawData(int iDevIdxNum, BYTE* pImgRawData);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_SetRectDrawPoint(int iDevIdxNum, int iArrCnt, CMTAlign_DrawRectParam* pRectPoint);

	// FOV를 외부에서 입력이 가능하도록 기능 추가. 2015.08.22. junhyo
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_SetFOVValue(int iDevIdxNum, double dFOVX, double dFOVY);

	
	

	// Monitoring View 추가. 2015.08.25. junhyo
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_SetMonitoringViewDisp(int iDevIdxNum, BOOL bInit, CWnd* pDispWinPtr, CWnd* pDispWinParentPtr, RECT* pRetMovedPst=NULL);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_AcqOneShotImageForMonitoringView(int iDevIdxNum);

	// 도포경로를 그려주는 기능 추가. 2015.08.31. junhyo
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_SetCircleDottingPathDrawPoint(int iDevIdxNum, int iArrCnt, CMTAlign_CircleDottingPathDrawParam *pCircleDottingPathDrawParam);
	// 도포경로를 그려주는 기능 추가. 2015.08.31. junhyo
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_SetLineDottingPathDrawPoint(int iDevIdxNum, int iArrCnt, CMTAlign_LineDottingPathDrawParam *pLineDottingPathDrawParam);
	// Point Dotting 위치 그려주는 기능 추가. 2015.09.24. junhyo
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_SetPointDottingPathDrawPoint(int iDevIdxNum, int iArrCnt, CMTAlign_PointDottingPathDrawParam *pPointDottingPathDrawParam);

	// 일반 View에서도 쓸 수 있도록 수정. 2015.11.17. junhyo
	// 외부에서 입력된 텍스트를 출력하는 함수. 2015.09.24. junhyo
	//TOPENG_CMT_ALIGN int __stdcall CMTAlign_DrawTextOnVisionView(int iDrawTextCtrlNum, int iPosX, int iPosY, int iSize, COLORREF dwColor, char* chText);
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_DrawTextOnVisionView(int iDevIdxNum, int iDrawTextCtrlNum, int iPosX, int iPosY, int iSize, COLORREF dwColor, char* chText, BOOL bUseMonitoringView =FALSE);

	// Recipe View 추가. 2016.01.07. junhyo
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_SetRecipeViewDisp(int iDevIdxNum, BOOL bInit, CWnd* pDispWinPtr, CWnd* pDispWinParentPtr, RECT* pRetMovedPst=NULL);


	// Recipe Change 기능
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_SetRecipeName(int iDevIdxNum, char *chRecipeName);			// 외부에서 Recipe명을 정하는 기능 추가. 2015.11.10. junhyo
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_GetMarkModelCnt(int iDevIdxNum);							// Teaching된 Align 마크 파일의 개수를 읽어오는 함수
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_GetMarkModelList(int iDevIdxNum, char** chRetModelName);	// Teaching된 Align 마크 파일 리스트를 읽어오는 함수
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_ChangeMarkModel(int iDevIdxNum, char* chModelName);			// Align Mark Model 선택을 외부에서 할 수 있는 함수

	// Project Info 전달 기능 추가. 2015.11.18. junhyo
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_GetProjectInfoForExt(CProjectInfoParamForExt *pProjectInfoParam);

	// 마지막으로 선택된 Align Mark의 Index를 얻어오는 함수 추가. 2015.11.18. junhyo
	TOPENG_CMT_ALIGN int __stdcall CMTAlign_GetLastAlignMarkModelListIndex( int iDevIdxNum);

#ifdef  __cplusplus
}
#endif