#pragma once

#include "Obj.h"

template<typename T>
class CAbstractFactory
{
public:
	static CObj*		Create()
	{
		CObj*		pObj = new T;
		pObj->Initialize();

		return pObj;
	}

	static CObj*		Create(float _fX, float _fY)
	{
		CObj*		pObj = new T;
		pObj->Set_Pos(_fX, _fY);
		pObj->Initialize();

		return pObj;
	}

	static CObj* Create(float _fX, float _fY, ITEMPLACE _Src)
	{
		CObj* pObj = new T;
		pObj->Set_Pos(_fX, _fY);
		pObj->Initialize();
		static_cast<CFood*>(pObj)->set_Place(_Src);

		return pObj;
	}

	static CObj* Attack(ATTACKTYPE _attacktype, INFO _info, DIRECTION _dir,float _Xspeed, float _Yspeed)
	{
		CObj* pObj = new T;
		pObj->Set_AttackType(_attacktype);
		pObj->Initialize();
		
		pObj->Set_Dir(_dir);
		pObj->Set_Info(_info);
		pObj->Set_XSpeed(_Xspeed);
		pObj->Set_YSpeed(_Yspeed);
		return pObj;
	}

	// 0317
	static CObj* Create(float _fX, float _fY, MONSTERID _MonsterID)
	{
		CObj* pObj = new T;
		pObj->Set_MonsterID(_MonsterID);
		pObj->Initialize();
		pObj->Set_Pos(_fX, _fY);

		return pObj;
	}

public:
	CAbstractFactory(){}
	~CAbstractFactory(){}
};

