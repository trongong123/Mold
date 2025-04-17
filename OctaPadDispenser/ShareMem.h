//---------------------------------------------------------------------------

#ifndef ShareMemH
#define ShareMemH
//---------------------------------------------------------------------------



#define MAX_TOTAL_NUM 500
#define MAX_STEP_NUM 20

#define MAX_HEAD 2
#define MAX_CHAR 100

#define IMG_W 2448
#define IMG_H 2048

enum {UI_ALIGN=0, UI_SETTING, UI_RECIPE, UI_MONITORING};

//#pragma pack(push,1)

typedef struct
{
	bool bExit;               // Vision 종료
	bool bAuto[MAX_HEAD];     // Auto Mode On/Off

	bool bShow[MAX_HEAD];     //  비전 화면 보이기/숨기기

	int UI_Type[MAX_HEAD];    // ALIGN, SCALE, SETTING, RECIPE, MONITORING

	RECT DispArea[MAX_HEAD];  // Display할 영역   DispArea1.left=100;  DispArea1.top=100;  DispArea1.right=300;  DispArea1.bottom=300;

	//------ 제어 -> 비전
	int iStart[MAX_HEAD];                    // 1, 2
	int iAlignType[MAX_HEAD]; //1 : mark, 2 : edge + white mark, 3  : edge, 4 : width inspect

	int iInspectStart[MAX_HEAD];

	bool bInspectEnable[MAX_HEAD];

	int iInspectDir[MAX_HEAD]; //선폭 검사 방향 0 : 가로, 1: 세로

	//------ Vision -> 제어
	bool bComplete[MAX_HEAD];
	bool bInspectComplete[MAX_HEAD];

	//----- 데이터
	double XPos[MAX_HEAD][MAX_TOTAL_NUM];
	double YPos[MAX_HEAD][MAX_TOTAL_NUM];
	double Theta[MAX_HEAD][MAX_TOTAL_NUM];

	//카메라 중심과 도포라인 중심까지의 거리 추가//2019.05.01
	double Epoxy_Distance_X[MAX_HEAD][MAX_TOTAL_NUM];      //카메라 중심과 도포라인중심까지의 거리 X
	double Epoxy_Distance_Y[MAX_HEAD][MAX_TOTAL_NUM];      //카메라 중심과 도포라인중심까지의 거리 Y

	double XDist[MAX_HEAD][MAX_TOTAL_NUM];
	double YDist[MAX_HEAD][MAX_TOTAL_NUM];

	//----- 결과
	int iResult[MAX_HEAD][MAX_TOTAL_NUM];    // -1:검사안함  0:제품없음  1:OK   2~ :NG
	int iInspectResult[MAX_HEAD][50];        // 각 Point별 검사 결과, -1(검사 안함), 0(제품 없음), 1(OK), 2(NG)


	int iRecipeType[MAX_HEAD];                   // Point=0, Line=1
	bool bSetDraw[MAX_HEAD][50];                 // 0:삭제,  1:Draw

	//======================================================= Recipe Dot정보 표시
	double DotRadius[MAX_HEAD][50];        // Dot Type 각 Index별 반지름
	double DotAngle[MAX_HEAD][50];         // Dot Type 각 Index별 각도
	bool   bDotEnable[MAX_HEAD][50];
	int iNozzleType[MAX_HEAD];             // Dot Type Nozzle 종류 (1 : 1nozzle, 2 : 2nozzle, 4 : 4nozzle)

	double dInterval_2Nozzle_X[MAX_HEAD];  // Dot Type 2Nozzle X 간격
	double dInterval_4Nozzle_X[MAX_HEAD];  // Dot Type 4Nozzle X 간격
	double dInterval_4Nozzle_Y[MAX_HEAD];  // Dot Type 4Nozzle Y간격

	//======================================================= Recipe Line 정보 표기///////////
	double Line_X_Pos[MAX_HEAD][50];       // Line Type X 거리
	double Line_Y_Pos[MAX_HEAD][50];       // Line Type Y 거리

	//======================================================= Recipe Name
	bool bLoadRecipe[MAX_HEAD];
	bool bLoadFullData[MAX_HEAD];          // 전체 파라메타를 불러올지, 조명값만 불러올지 선택함(true면 전체 데이터 불러옴)

	char RecipeNameA[128];
	char RecipeNameB[128];

}SHARE_DATA;

//#pragma pack(pop)


class CShareMem
{
public:
	CShareMem();
	~CShareMem();

protected:
	//===================================================
	HANDLE m_MapHandle;
	wchar_t *m_MMFileName;


public:
	//===================================================
	SHARE_DATA *m_pShareData;

protected:
	void Create();
	void Open();
	void Close();
};

#endif
