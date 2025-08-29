#include "stdafx.h"
#include "ObjMgr.h"

#include "AbstractFactory.h"
#include "CollisionMgr.h"
#include "LineMgr.h"
#include "Player.h"

CObjMgr*		CObjMgr::m_pInstance = nullptr;

CObjMgr::CObjMgr()
{

}


CObjMgr::~CObjMgr()
{
	Release();
}


void CObjMgr::Initialize()
{
	ObjMgr->Add_Object(OBJ_PLAYER, CAbstractFactory<CPlayer>::Create());
}

void CObjMgr::Add_Object(OBJID eID, CObj * pObj)
{
	if (OBJ_END <= eID || nullptr == pObj)
		return;

	m_ObjList[eID].push_back(pObj);
}

void CObjMgr::Update() //모든 객체의 Update 실행
{
	for (size_t i = 0; i < OBJ_END; ++i)
	{
		if (!m_ObjList->empty())
		{
			for (auto iter = m_ObjList[i].begin();
				iter != m_ObjList[i].end(); )
			{
				int		iResult = (*iter)->Update();
				if (OBJ_DEAD == iResult)
				{
					Safe_Delete<CObj*>(*iter);
					iter = m_ObjList[i].erase(iter);
				}
				else
					++iter;
			}
		}
	}
}

void CObjMgr::Late_Update()
{
	CCollisionMgr::After_Collision_Rect(m_ObjList[OBJ_PLAYER], m_ObjList[OBJ_MONSTER]);

	CCollisionMgr::After_Collision_Rect(m_ObjList[OBJ_MONSTER], m_ObjList[OBJ_PLAYERATTACK]);

	CCollisionMgr::After_Collision_Rect(m_ObjList[OBJ_PLAYER], m_ObjList[OBJ_ENEMYATTACK]);

	CCollisionMgr::After_Collision_Rect(m_ObjList[OBJ_PLAYER], m_ObjList[OBJ_FOOD]);

	CCollisionMgr::After_Collision_Rect(m_ObjList[OBJ_MONSTER], m_ObjList[OBJ_FOOD]);

	CCollisionMgr::After_Collision_Rect(m_ObjList[OBJ_MONSTER], m_ObjList[OBJ_MONSTER]);

	Get_Player()->Set_NowGround(false);

	for (auto& elem : CLineMgr::Get_Instance()->Get_LineList())
	{
		if (elem->Get_LineInfo().eType == HORIZONTAL)
		{
			CCollisionMgr::Collision_HorizontalLine(m_ObjList[OBJ_PLAYER].back(), elem);
			for (auto& iter : m_ObjList[OBJ_MONSTER])
				CCollisionMgr::Collision_HorizontalLine(iter, elem);
			for (auto& iter : m_ObjList[OBJ_FOOD])
				CCollisionMgr::Collision_HorizontalLine(iter, elem);
		}
	}

	for (size_t i = 0; i < OBJ_END; ++i)
	{
		for (auto& iter : m_ObjList[i])
			iter->Late_Update();
	}
}

void CObjMgr::Render(HDC hDC)
{

	for (size_t i = 0; i < OBJ_END; ++i)
	{
		for (auto& iter : m_ObjList[i])
			iter->Render(hDC);
	}

}

void CObjMgr::Release()
{
	for (size_t i = 0; i < OBJ_END; ++i)
	{
		for_each(m_ObjList[i].begin(), m_ObjList[i].end(), Safe_Delete<CObj*>);
		m_ObjList[i].clear();
	}
}

void CObjMgr::Release_Monster()
{
	for (auto iter : m_ObjList[OBJ_MONSTER])
		Safe_Delete<CObj*>(iter);
	m_ObjList[OBJ_MONSTER].clear();
}
