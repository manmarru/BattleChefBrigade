#include "stdafx.h"
#include "LineMgr.h"
#include "HorLine.h"
#include "VirLine.h"


CLineMgr* CLineMgr::m_pInstance = nullptr;

CLineMgr::CLineMgr() 
{
}

CLineMgr::~CLineMgr()
{
	Release();
}

void CLineMgr::Initialize()
{

}

void CLineMgr::Update()
{
	
}

void CLineMgr::Late_Update()
{
	
}

void CLineMgr::Render(HDC _hDC)
{
	for (auto& Iter : m_LineList)
	{
		Iter->Render(_hDC);
	}
}

void CLineMgr::Release()
{
	for (auto& Iter : m_LineList)
	{
		Safe_Delete<CLine*>(Iter);
	}
	m_LineList.clear();
}

void CLineMgr::Create_Line(fPOINT _fpFirst, fPOINT _fpSecond, LINETYPE _eType)
{
	CLine* LINE;
	switch (_eType)
	{
	case HORIZONTAL:
		LINE = new CHorLine;
		LINE->Initialize();	//타입 설정
		LINE->Set_Line_Info(_fpFirst, _fpSecond);
		break;

	case VIRTICAL:
		LINE = new CVirLine;
		LINE->Initialize();	//타입 설정
		LINE->Set_Line_Info(_fpFirst, _fpSecond);
		break;
	default :
		Safe_Delete<CLine*>(LINE);
		return;
	}

	m_LineList.push_back(LINE);
}

void CLineMgr::Load_Line(const TCHAR* _Stream)
{
	HANDLE hFile = CreateFile(_Stream,		// 파일 경로(이름을 포함)
		GENERIC_READ,			// 파일 접근 모드(GENERIC_READ : 읽기 전용)
		NULL,					// 공유 방식, 파일이 열려 있는 상태에서 다른 프로세서에서 오픈하고자 할 때 허용할 지에 대한 여부(NULL인 경우 공유하지 않음)
		NULL,					// 보안 모드(NULL인 경우 기본 보안 상태)
		OPEN_EXISTING,			// 생성 방식(CREATE_ALWAYS : 파일이 없으면 생성, 있으면 덮어쓰기), (OPEN_EXISTING : 파일이 있을 때만 열기)
		FILE_ATTRIBUTE_NORMAL,  // 파일 속성(아무런 특수 속성이 없는 파일 생성)
		NULL);					// 생성될 파일의 속성을 제공할 템플릿 파일(우리는 사용 안하기 때문에 NULL)


	if (INVALID_HANDLE_VALUE == hFile)
	{
		MessageBox(g_hWnd, _T("Load File"), L"Fail", MB_OK);
		return;
	}

	DWORD	dwByte(0);	// 예외 처리 변수
	LineInfo	tInfo{};

	while (true)
	{
		ReadFile(hFile, &tInfo, sizeof(LineInfo), &dwByte, nullptr);

		if (0 == dwByte)
			break;
		Create_Line(tInfo.fFirst, tInfo.fSecond, tInfo.eType);
	}
	CloseHandle(hFile);
}
