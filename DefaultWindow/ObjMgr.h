#pragma once

#include "Obj.h"
#include "Define.h"

class CObjMgr
{
private:
	CObjMgr();
	~CObjMgr();

public:
	list<CObj*>&	Get_PlayerList() { return m_ObjList[OBJ_PLAYER]; }
	CObj*			Get_Player() { return m_ObjList[OBJ_PLAYER].front(); }
	CObj*			Get_Monster() { return m_ObjList[OBJ_MONSTER].front(); }
	list<CObj*>&	Get_MonsterList() { return m_ObjList[OBJ_MONSTER]; }

public:
	void		Initialize();
	void		Add_Object(OBJID eID, CObj* pObj);
	void		Update();
	void		Late_Update();
	void		Render(HDC hDC);
	void		Release();
	void		Release_Monster();

private:
	list<CObj*>	m_ObjList[OBJ_END];

public:
	static CObjMgr*		Get_Instance()
	{
		if (!m_pInstance)
			m_pInstance = new CObjMgr;

		return m_pInstance;
	}
	static void		Destroy()
	{
		if (m_pInstance)
		{
			delete m_pInstance;
			m_pInstance = nullptr;
		}
	}

private:
	static CObjMgr*		m_pInstance;

};

