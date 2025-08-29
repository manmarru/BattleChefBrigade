#pragma once
#include "Line.h"
class CLineMgr
{
private:
	CLineMgr();
	~CLineMgr();

public:
	void Initialize();
	void Update();
	void Late_Update();
	void Render(HDC _hDC);
	void Release();
	list<CLine*> Get_LineList() { return m_LineList; }

	//라인 매니저 호출, 삭제
	static CLineMgr* Get_Instance()
	{
		if (!m_pInstance)
		{
			m_pInstance = new CLineMgr;
		}
		return m_pInstance;		//매니저 반환
	}
	static void Destroy()
	{
		if (m_pInstance)
		{
			delete m_pInstance;
			m_pInstance = nullptr;
		}
	}


	void Create_Line(fPOINT _fpFirst, fPOINT _fpSecond, LINETYPE _eType);	//선 생성 이넘으로 조절
	//LInfo에 있는 변수 3개 기입;
	void Load_Line(const TCHAR* _Stream);


private:
	static CLineMgr* m_pInstance;	//호출될, 생성될 라인 매니저
	list<CLine*>	m_LineList;		//그려진 라인들 관리할 리스트


};

