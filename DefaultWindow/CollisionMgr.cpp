#pragma once
#include "stdafx.h"
#include "CollisionMgr.h"
#include "LineMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"
#include "Food.h"
#include "SoundMgr.h"

CCollisionMgr::CCollisionMgr()
{
}


CCollisionMgr::~CCollisionMgr()
{
}

bool CCollisionMgr::Check_Rect(CObj* _Dst, CObj* _Src)
{
	if (abs(_Dst->Get_Info().fX - _Src->Get_Info().fX) <= (_Dst->Get_Info().fCX + _Src->Get_Info().fCX)*0.5
		&& abs(_Dst->Get_Info().fY - _Src->Get_Info().fY) <= (_Dst->Get_Info().fCY + _Src->Get_Info().fCY)*0.5)
	{
		return true;
	}
	return false;
}

DIRECTION CCollisionMgr::Check_Collision_Rect(CObj* _Dst, CObj* _Src)
{
	if (Check_Rect(_Dst, _Src))
	{
#pragma region 0나누기 방지

		if (_Dst->Get_Info().fX == _Src->Get_Info().fX)
		{

			if (_Dst->Get_Info().fY > _Src->Get_Info().fY)
			{
				
				return UP;
			}

			else if (_Dst->Get_Info().fY < _Src->Get_Info().fY)
				return DOWN;

			else
				return UP; //동일한 위치에 있는것도 위에서 충돌로 판정

		}
#pragma endregion

		else
		{

			float fD = (_Dst->Get_Info().fY - _Src->Get_Info().fY)
				/ (_Dst->Get_Info().fX - _Src->Get_Info().fX);


			if ((fD <= 1) && (fD >= -1)) //대각선 충돌도 걍 좌우로 함
			{

				if (_Dst->Get_Info().fX > _Src->Get_Info().fX)
					return LEFT;

				else if (_Dst->Get_Info().fX < _Src->Get_Info().fX)
					return RIGHT;
			}

			else
			{

				if (_Dst->Get_Info().fY >= _Src->Get_Info().fY)
					return DOWN;

				else if (_Dst->Get_Info().fY < _Src->Get_Info().fY)
					return UP;
			}
		}
	}
	return DIR_END;
}

void CCollisionMgr::After_Collision_Rect(list<CObj*> _Dst, list<CObj*> _Src)
{
	for (auto Dst : _Dst)
	{
		for (auto Src : _Src)
		{
			DIRECTION dir = Check_Collision_Rect(Dst, Src);

			//몬스터끼리 판정
			if (Dst->Get_ObjID() == OBJ_MONSTER && Src->Get_ObjID() == OBJ_MONSTER)
			{
				if (Dst->GET_MonsterID() == MONSTER_BAUREN && Src->GET_MonsterID() == MONSTER_CHEEPCHI && Dst->GET_Objstate() == OBJSTATE_CHARGE)
				{
					Src->Set_Dead();
					continue;
				}
				else
					continue;
			}


			if (dir == DIR_END) //충돌 안했으면 리턴
				continue;
			else //충돌방향 관계없이 적용할 사항들
			{
				//회피
				if (Dst->GET_Objstate() == OBJSTATE_DODGE && (Src->Get_ObjID() == OBJ_ENEMYATTACK || Src->Get_ObjID() == OBJ_MONSTER))
					Src->Set_Hit(true);
					

				//공격상태 플레이어 -> 몬스터
				if (!Dst->Get_Hit()
					&& Src->Get_ObjID() == OBJ_MONSTER
					&& (Dst->GET_Objstate() == OBJSTATE_JUMPJABA
					|| Dst->GET_Objstate() == OBJSTATE_JUMPJABB
					|| Dst->GET_Objstate() == OBJSTATE_JUMPJABC
					|| Dst->GET_Objstate() == OBJSTATE_JABA
					|| Dst->GET_Objstate() == OBJSTATE_JABB
					|| Dst->GET_Objstate() == OBJSTATE_JABC))
				{
					Src->Plus_XSpeed((Dst->Get_Dir() == LEFT ? -1 : 1));
					Src->Attacked(1);
					Dst->Set_Hit(true);
				}
				
				//드래곤 그랩
				if (Src->GET_Objstate() == OBJSTATE_SWIPE && !Src->Get_Hit() && Src->Get_Hit() == false)
				{
					Src->Set_Hit(true);
					if (Dst->GET_Objstate() != OBJSTATE_DODGE)
					{
						Dst->Plus_XSpeed((Src->Get_Dir() == LEFT ? -50 : 50));
						Dst->Plus_YSpeed(-10);
						Dst->Plus_Hp(-1);
						Dst->Set_Stand(STAND_JUMP);
					}
					else
						Dst->Attacked(0);
				}

				if (Src->GET_Objstate() == OBJSTATE_BACKHAND && !Src->Get_Hit() == Src->Get_Hit() == false)
				{
					Dst->Set_XSpeed((Src->Get_Dir() == LEFT ? -5 : 5));
					Dst->Set_YSpeed(-10);
					Src->Set_Hit(true);
					Dst->Plus_Hp(-1);
					Dst->Set_Stand(STAND_JUMP);
				}

				//드래곤 불
				if (Src->Get_AttackType() == DRAGONFIRE && !Src->Get_Hit())
				{
					Src->Set_Hit(true);
					if (Dst->GET_Objstate() != OBJSTATE_DODGE)
					{
						Dst->Plus_XSpeed((Src->Get_Dir() == LEFT ? -7 : 7));
						Dst->Plus_YSpeed(-1);
						Dst->Plus_Hp(-1);
						Dst->Set_Stand(STAND_JUMP);
						Dst->Attacked(0);
					}
				}
				
				//아르마딜로 가시
				if (Src->Get_AttackType() == ARMADILLOSHOOT && !Src->Get_Hit())
				{
					Src->Set_Dead();
					Src->Set_Hit(true);
					if (Dst->GET_Objstate() == OBJSTATE_DODGE)
						continue;
					Dst->Attacked(1);
					Dst->Plus_XSpeed(Src->Get_Dir() == LEFT ? -15 : 15);
				}

				//식물 물기
				if (Src->Get_AttackType() == PLANTBUGBITE && !Src->Get_Hit())
				{
					if (Dst->GET_Objstate() != OBJSTATE_DODGE)
					{
						Dst->Plus_XSpeed((Src->Get_Dir() == LEFT ? -5 : 5));
						Dst->Plus_YSpeed(-1);
						Dst->Attacked(1);
						Dst->Set_Stand(STAND_JUMP);
					}
					Src->Set_Hit(true);
				}

				if (Dst->Get_ObjID() == OBJ_MONSTER
					&& (!Src->Get_Hit())
					&& (Src->Get_AttackType() == HEAVYATTACK))
				{
					Src->Set_XSpeed(1);
					Src->Attacked(1);
				}

				//바우런 돌진
				if (Src->GET_Objstate() == OBJSTATE_CHARGE && Dst->Get_ObjID() == OBJ_PLAYER)
				{
					Dst->Set_XSpeed(Src->Get_Dir() == LEFT ? -10 : 10);
					Dst->Attacked(0);
				}
				//박치기
				if (Src->GET_Objstate() == OBJSTATE_HEADBUTT && Dst->Get_ObjID() == OBJ_PLAYER && Src->Get_Hit()==false)
				{
					if (Dst->GET_Objstate() != OBJSTATE_DODGE)
					{
						Dst->Attacked(1);
						Dst->Plus_XSpeed((Src->Get_Dir() == LEFT ? -30 : 30));
						Dst->Plus_YSpeed(-10);
						Dst->Set_Stand(STAND_JUMP);
					}
					else
						Dst->Attacked(0);
					Src->Set_Hit(true);
				}
				//플레이어 대공
				if (!Dst->Get_Hit()
					&&Dst->Get_ObjID() == OBJ_PLAYER && (Dst->GET_Objstate() == OBJSTATE_JUMPJABA
						|| Dst->GET_Objstate() == OBJSTATE_JUMPJABB
						|| Dst->GET_Objstate() == OBJSTATE_JUMPJABC))
				{
					Src->Plus_XSpeed((Dst->Get_Dir() == LEFT ? 1 : -1));
					Src->Attacked(1);
				}
				//아르마딜로 팽이
				if (Src->GET_Objstate() == OBJSTATE_SPIN && Dst->Get_ObjID() == OBJ_PLAYER)
				{
					Dst->Plus_XSpeed((Src->Get_Dir() == LEFT ? -5 : 5));
					Dst->Plus_YSpeed(-0.5);
					Src->Set_Hit(true);
					Dst->Attacked(1);
					Dst->Set_Stand(STAND_JUMP);
				}
				
				if (Dst->GET_MonsterID() == MONSTER_ARMADILLO && Src->Get_ObjID() == OBJ_FOOD)
				{
					Dst->Set_Hp(1);
					Dst->Set_State(OBJSTATE_STUN);
				}

				if (Dst->Get_ObjID() == OBJ_PLAYER && Src->Get_ObjID() == OBJ_FOOD)
				{
					//ㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋㅋ
				}
				if (Dst->Get_ObjID() == OBJ_PLAYER && Dst->GET_Objstate() == OBJSTATE_CROUCH && Src->Get_ObjID() == OBJ_FOOD)
				{
					Src->Set_Dead();
				}

			}


			switch (dir) // 충돌방향에 따라 달라지는것들
			{
			case UP:

				continue;

			case DOWN:

				continue;

			case LEFT:

				continue;

			case RIGHT:

				continue;
			}
		}
	}
}

void CCollisionMgr::Collision_Sphere(list<CObj*> _Dst, list<CObj*> _Src)
{
	for (auto& Dst : _Dst)
	{
		for (auto& Src : _Src)
		{
			if (Check_Sphere(Dst, Src))
			{
				Dst->Set_Dead();
				Src->Set_Dead();
			}
		}
	}
}

bool CCollisionMgr::Check_Sphere(CObj * pDst, CObj * pSrc)
{
	float	fWidth  = abs(pDst->Get_Info().fX - pSrc->Get_Info().fX);
	float	fHeight	= abs(pDst->Get_Info().fY - pSrc->Get_Info().fY);

	float	fDiagonal = sqrt(fWidth * fWidth + fHeight  * fHeight);

	float	fRadius = (pDst->Get_Info().fCX + pSrc->Get_Info().fCX) * 0.5f;
		
	return fRadius >= fDiagonal;
}

bool CCollisionMgr::Collision_HorizontalLine(CObj* _Dst, CLine* _Src)
{
	if (//x범위 안에 있을 경우
		(_Dst->Get_Stand() != STAND_JUMP)
		&& ((float(_Dst->Get_Rect().right) >= _Src->Get_LineInfo().fFirst.fX && float(_Dst->Get_Rect().right) <= _Src->Get_LineInfo().fSecond.fX)
			||
			(float(_Dst->Get_Rect().left) >= _Src->Get_LineInfo().fFirst.fX && float(_Dst->Get_Rect().left) <= _Src->Get_LineInfo().fSecond.fX))
		)
	{
		//y범위 체크
		//if (abs(float(_Dst->Get_Rect().bottom) - _Src->CalcLine(_Dst->Get_Info().fX)) <= _Dst->Get_Info().fCY * 0.3f
 	//		&& _Dst->Get_Rect().bottom <= _Src->CalcLine(_Dst->Get_Info().fX))
		if(_Dst->Get_Rect().bottom >= _Src->CalcLine(_Dst->Get_Info().fX)
			&& _Dst->Get_Rect().bottom <= _Src->CalcLine(_Dst->Get_Info().fX) + _Dst->Get_Info().fCY * 0.1f)
		{

			if (_Dst->Get_Stand() != STAND_JUMP)
			{
				_Dst->Set_NowGround(true);
				_Dst->Set_Stand(STAND_GROUND);
				_Dst->Set_YSpeed(0);
			}
			//_Dst->Set_PosY(_Src->CalcLine(_Dst->Get_Rect().right) - _Dst->Get_Info().fCY * 0.5f);
			_Dst->Set_PosY(_Src->CalcLine(_Dst->Get_Info().fX) - _Dst->Get_Info().fCY * 0.5f);
			return true;

		}
		else if (_Dst->Get_Rect().bottom > _Src->CalcLine(_Dst->Get_Info().fX))// 아래 어딘가에 발판이 존재하면
		{

			//하향점프 가능에 true
			if (!_Dst->Get_NowGround())
			{
				_Dst->Set_Stand(STAND_FALLING);
			}
			return false;

		}
		else if (_Dst->Get_Rect().bottom <= _Src->CalcLine(_Dst->Get_Info().fX)) //캐릭터보다 높이 있는 발판인 경우
		{

			if (_Dst->Get_NowGround() == false )
			{
				_Dst->Set_Stand(STAND_FALLING);
			}
			return false;

		}
	}
	if (!_Dst->Get_NowGround() && _Dst->Get_Stand() == STAND_GROUND && _Dst->Get_YSpeed() > 0) //충돌상태가 아닌데 ground면 falling
	{
		_Dst->Set_Stand(STAND_FALLING);
	}
	return false;
}

bool CCollisionMgr::Collision_VarticleLine(CObj* _Dst, CLine* _Src)
{
	if (
		_Dst->Get_Rect().right >= _Src->Get_LineInfo().fFirst.fX
		&& _Dst->Get_Rect().left <= _Src->Get_LineInfo().fFirst.fX
		&& ((_Dst->Get_Rect().top >= _Src->Get_LineInfo().fSecond.fY && _Dst->Get_Rect().top <= _Src->Get_LineInfo().fFirst.fY)
			||
			(_Dst->Get_Rect().bottom >= _Src->Get_LineInfo().fSecond.fY && _Dst->Get_Rect().bottom <= _Src->Get_LineInfo().fFirst.fY)
			)
		)
	{
		_Dst->Plus_PosX(_Dst->Get_Info().fX - _Src->Get_LineInfo().fFirst.fX);
		// 충돌하면 어디에다 돌려놓을지 코드부분인데 준호형 이동코드 좀 읽어보고 생각해볼게용!
		return true;
	}
	return false;
}

void CCollisionMgr::Knockback(CObj* _Dst, int _iLevel, DIRECTION _eDir)
{
	switch (_eDir)
	{
	case LEFT:
		_Dst->Set_XSpeed(-10 * _iLevel);
		break;
	case RIGHT:
		_Dst->Set_XSpeed(10 * _iLevel);
		break;
	}
}
