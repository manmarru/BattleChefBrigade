#pragma once
#include "stdafx.h"
#include "Phisics.h"
#include "Obj.h"


CPhisics::CPhisics() : m_fGravity(0.2f), m_fFirction(0.9)
{
}

CPhisics::~CPhisics()
{
}

void CPhisics::Initialize()
{
}

void CPhisics::DownGravity(CObj* _Obj)
{
	if (_Obj->Get_Stand() != STAND_GROUND)
		_Obj->Set_YSpeed(m_fGravity);
	else if (_Obj->Get_Stand() == STAND_GROUND)
		_Obj->Set_YSpeed(0.f);
}

void CPhisics::Friction(CObj* _Obj)
{
	_Obj->Set_XSpeed(_Obj->Get_XSpeed() * 0.9f) ;
	if (abs(_Obj->Get_XSpeed()) < 0.1)
	{
		_Obj->Set_XSpeed(0.f);
	}
}
