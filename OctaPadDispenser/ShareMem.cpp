//---------------------------------------------------------------------------
#include "stdafx.h"

//#pragma hdrstop

#include "ShareMem.h"

//---------------------------------------------------------------------------

//#pragma package(smart_init)

#define ADDRESS_SHARED_MEMORY_VISION		"MEMORY_MAPPED_TOP"

CShareMem::CShareMem()
{
//	m_MMFileName = _T("MEMORY_MAPPED_TOP");
//	m_MMFileName = L"MEMORY_MAPPED_TOP";

//	m_MMFileName = ADDRESS_SHARED_MEMORY_VISION;

	m_pShareData = NULL;
	m_MapHandle = NULL;

	Create();
	Open();
}


CShareMem::~CShareMem()
{
	Close();
}


void CShareMem::Create()
{
	int size = sizeof(SHARE_DATA);

	if(m_MapHandle == NULL) {
		m_MapHandle = CreateFileMapping( (HANDLE) 0xFFFFFFFFFFFFFFFF, //공유할 IO맵 핸들 (64비트)    32비트일때:0xFFFFFFFF
										NULL,               //보안속성
										PAGE_READWRITE,     //사용할 맵파일 속성
										0,                  //자료의 상위사이즈
										size,               //자료의 하위사이즈
										ADDRESS_SHARED_MEMORY_VISION);        //맵파일의 고유 이름
	}
	else {
		//MessageBox(_T("이미 파일 맵핑이 생성 되었습니다.!"));
		return;
	}

	if(m_MapHandle == NULL ) {
		//ShowMessage("파일 맵핑을 만들 수 없습니다!");
		return;
	}

	m_pShareData = (SHARE_DATA *)MapViewOfFile(m_MapHandle,            //맵파일 핸들
											   FILE_MAP_ALL_ACCESS,  //맵파일 속성
											   0,
											   0,
											   size);

	if(m_pShareData == NULL) {
		CloseHandle(m_MapHandle);
		//ShowMessage("맵핑된 파일을 볼수가 없습니다. 에러:" + GetLastError());
	}
}


//------------------------------------------------------------------------------
// 메모리맵 열기
//------------------------------------------------------------------------------
void CShareMem::Open()
{
	int size = sizeof(SHARE_DATA);
	m_MapHandle = OpenFileMapping(FILE_MAP_ALL_ACCESS,false,ADDRESS_SHARED_MEMORY_VISION);

	if(m_MapHandle == NULL) {
		//ShowMessage("파일 맵핑을 볼 수 가없습니다. !");
		return;
	}

	m_pShareData = (SHARE_DATA *)MapViewOfFile(m_MapHandle, FILE_MAP_ALL_ACCESS,0,0,size);

	if(m_pShareData == NULL) {
		CloseHandle(m_MapHandle);
		//ShowMessage("맵핑된 파일을 볼수가 없습니다. 에러:" + GetLastError());
	}
}

//------------------------------------------------------------------------------
// 메모리맵 닫기
//------------------------------------------------------------------------------
void CShareMem::Close(void)
{
	UnmapViewOfFile(m_pShareData);
	CloseHandle(m_MapHandle);
	m_pShareData = NULL;
    m_MapHandle = NULL;
}