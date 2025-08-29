#include "stdafx.h"
#include "Stage.h"
#include "Monster.h"
#include "LineMgr.h"
#include "ObjMgr.h"

CStage::CStage() : m_iNumber(0)
{
	
}

CStage::~CStage()
{
}

void CStage::CreateMonster(float _fX, float _fY)//생성하려는 몬스터의 이넘값같은걸 받아서 만들기?
{
	CObj* MONSTER = new CMonster;			//동적할당
	MONSTER->Set_Pos(_fX, _fY);				//위치지정
	MONSTER->Set_Target(CObjMgr::Get_Instance()->Get_Player());	//타겟지정
	MONSTER->Initialize();					//몬스터마다 지정하는 기준이 다를 수 도 있어서 뒤늦게 이니셜라이즈
	CObjMgr::Get_Instance()->Add_Object(OBJ_MONSTER, MONSTER);	//생성한 개채 리스트에 푸쉬
}