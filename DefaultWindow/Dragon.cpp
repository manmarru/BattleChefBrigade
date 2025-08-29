#pragma once
#include "stdafx.h"
#include "Dragon.h"

#include "AbstractFactory.h"
#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "CollisionMgr.h"
#include "ObjMgr.h"
#include "Attack.h"
#include "Phisics.h"
#include "SoundMgr.h"

#include "DragonHeart.h"
#include "DragonShank.h"
#include "DragonSteak.h"


CDragon::CDragon() : m_ePreState(OBJSTATE_END)
{
}

CDragon::~CDragon()
{
}

void CDragon::Initialize()
{
	m_iHp = 15;
	m_tInfo.fCX = 364;
	m_tInfo.fCY = 200;
	m_fXSpeed = 0.f;
	m_fYSpeed = 0.f;
	m_fAggroRange = 600.f;
	m_fFollowRange = 400.f;
	m_fAttackRange = 300.f;
	m_originalSpot = { long(m_tInfo.fX), long(m_tInfo.fY) };
	m_eState = OBJSTATE_IDLE;
	m_eStand = STAND_FALLING;
	m_eMonsterID = MONNSTER_DRAGON;
	m_eDir = LEFT;
	m_pFrameKey = L"DRAGONIDLE";
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Dragon/awake.bmp", L"AWAKE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Dragon/backhand.bmp", L"BACKHAND");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Dragon/fireIntro.bmp", L"FIREINTRO");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Dragon/swipe.bmp", L"SWIPE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Dragon/idle.bmp", L"DRAGONIDLE");
}

int CDragon::Update()
{
#pragma region 사망
	if (m_bDead == true)
	{
		CSoundMgr::Get_Instance()->StopSound(SOUND_DRAGONVOICE);
		CSoundMgr::Get_Instance()->PlaySoundW(L"enem_forest_dragon_die", SOUND_DRAGONVOICE, 1.f);
		ObjMgr->Add_Object(OBJ_FOOD, CAbstractFactory<CDragonHeart>::Create(m_tInfo.fX, m_tInfo.fY + 50, ITEM_FIELD));
		ObjMgr->Add_Object(OBJ_FOOD, CAbstractFactory<CDragonShank>::Create(m_tInfo.fX - 100, m_tInfo.fY + 50, ITEM_FIELD));
		ObjMgr->Add_Object(OBJ_FOOD, CAbstractFactory<CDragonSteak>::Create(m_tInfo.fX + 100, m_tInfo.fY + 50, ITEM_FIELD));
		return OBJ_DEAD;
	}
#pragma endregion

#pragma region 중력
	if (m_eStand != STAND_GROUND)
		m_fYSpeed += 0.2f;
	else if (m_eStand == STAND_GROUND)
		m_fYSpeed = 0.f;
#pragma endregion

	if (m_iCoolTime == 0)
	{
		FindTarget();

		switch (m_eAggro)
		{
		case UNRECOGNIZE:
			m_eState = OBJSTATE_IDLE;
			break;

		case RECOGNIZE:
			Attack();
			break;

		case ATTACK:
			Attack();
			break;
		default:
			break;
		}
	}
	else
		--m_iCoolTime;

	Update_Rect();
	m_tInfo.fY += m_fYSpeed;
	return OBJ_NOEVENT;
}

void CDragon::Late_Update()
{
#pragma region X감속
	m_fXSpeed *= 0.9f;
	if (abs(m_fXSpeed) < 0.1)
	{
		m_fXSpeed = 0.f;
	}
#pragma endregion
	if (m_iHp <= 0)
		m_bDead = true;

}

void CDragon::Render(HDC hDC)
{
	Move_Frame();
	Motion_change();
	//Rectangle(hDC, (int)m_tRect.left + (int)CScrollMgr::Get_Instance()->Get_ScrollX(), (int)m_tRect.top, (int)m_tRect.right + (int)CScrollMgr::Get_Instance()->Get_ScrollX() , (int)m_tRect.bottom);

	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Image(m_pFrameKey);

#pragma region 랜더링

	GdiTransparentBlt(hDC, // 최종적인 그림을 그릴 dc
		(int)m_tRect.left + (int)CScrollMgr::Get_Instance()->Get_ScrollX(),// 복사 받을 위치의 left
		(int)m_tRect.top + (int)CScrollMgr::Get_Instance()->Get_ScrollY(),			 // 복사 받을 위치의 top
		(int)m_tInfo.fCX,			 // 복사 받을 가로 길이
		(int)m_tInfo.fCY,			 // 복사 받을 세로 길이
		hMemDC,					// 비트맵을 가지고 있는 dc
		m_tFrame.iFrameStart * (int)m_tInfo.fCX,	// 출력할 비트맵의 시작 x좌표
		m_tFrame.iMotion * (int)m_tInfo.fCY,		// 출력할 비트맵의 시작 y좌표
		(int)m_tInfo.fCX,			// 출력할 비트맵의 가로 사이즈
		(int)m_tInfo.fCY,			// 출력할 비트맵의 세로 사이즈
		RGB(214, 214, 214));	// 제거할 픽셀의 색상 값
#pragma endregion

#pragma region 디버깅
	//TCHAR szHP[32] = L"";
	//swprintf_s(szHP, L"%i", m_iHp);
	//TextOut(hDC, m_tInfo.fX + CScrollMgr::Get_Instance()->Get_ScrollX()
	//	, m_tInfo.fY + CScrollMgr::Get_Instance()->Get_ScrollY(), szHP, lstrlen(szHP));
#pragma endregion
}

void CDragon::Release()
{

}

void CDragon::Attack()
{
	if (m_eDir != CCollisionMgr::Check_Collision_Rect(this, ObjMgr->Get_Player())
		&& CCollisionMgr::Check_Collision_Rect(this, ObjMgr->Get_Player()) != DIR_END)
	{
		//백핸드
	}
	else if (m_iHp > 10)
	{
		m_eState = OBJSTATE_SWIPE;
		m_iCoolTime = 200;
		m_bHit = false;
		return;
	}
	else
	{
		m_eState = OBJSTATE_FIREINTRO;
		ObjMgr->Add_Object(OBJ_ENEMYATTACK
			, CAbstractFactory<CAttack>::Attack(DRAGONFIRE
				, { m_tInfo.fX + 300 * (m_eDir == LEFT ? -1 : 1), m_tInfo.fY - 50, 300,200 }, m_eDir, 0, 0));
		m_iCoolTime = 200;
		return;
	}
}

void CDragon::Motion_change()
{

	if (m_ePreState != m_eState)
	{
		float fPreCY(m_tInfo.fCY);
		m_tFrame.iFrameStart = 0; //가로시작값
		m_tFrame.iMotion = (m_eDir == LEFT) ? 0 : 1; // 세로값
		switch (m_eState)
		{

		case OBJSTATE_IDLE:
			m_tInfo.fCX = 364.f;
			m_tInfo.fCY = 200.f;
			m_tFrame.iFrameEnd = 0;
			m_tFrame.dwSpeed = 0;
			m_tFrame.dwTime = GetTickCount();
			m_pFrameKey = L"DRAGONIDLE";
			m_eAniType = LOOP;
			break;

		case OBJSTATE_FIREINTRO:
			m_tInfo.fCX = 400.f;
			m_tInfo.fCY = 300.f;
			m_tFrame.iFrameEnd = 4;
			m_tFrame.dwSpeed = 100;
			m_tFrame.dwTime = GetTickCount();
			m_pFrameKey = L"FIREINTRO";
			CSoundMgr::Get_Instance()->StopSound(SOUND_DRAGONVOICE);
			CSoundMgr::Get_Instance()->PlaySoundW(L"enem_forest_dragon_fire.wav", SOUND_DRAGONVOICE, 1.f);
			m_eAniType = BACKTOIDLE;
			break;

		case OBJSTATE_SWIPE:
			m_tInfo.fCX = 450.f;
			m_tInfo.fCY = 300.f;
			m_tFrame.iFrameEnd = 4;
			m_tFrame.dwSpeed = 100;
			m_tFrame.dwTime = GetTickCount();
			m_pFrameKey = L"SWIPE";
			CSoundMgr::Get_Instance()->StopSound(SOUND_DRAGONVOICE);
			CSoundMgr::Get_Instance()->PlaySoundW(L"enem_forest_dragon_punch_impact_01.wav", SOUND_DRAGONVOICE, 1.f);
			m_eAniType = BACKTOIDLE;
			break;

		default:
			break;
		}
		m_tInfo.fY += (fPreCY - m_tInfo .fCY) * 0.5;
		Update_Rect();
		m_ePreState = m_eState;
	}
}

void CDragon::Move_Frame()
{
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		m_tFrame.dwTime = GetTickCount();

		switch (m_eAniType)
		{
		case LOOP:
			// 다음 프레임으로 넘어감
			++m_tFrame.iFrameStart;
			// 끝나면 처음으로
			if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
				m_tFrame.iFrameStart = 0;
			break;

		case STOP:
			// 끝나면 멈춤
			break;

		case BACKTOIDLE:
			//끝나면 IDLE로
			++m_tFrame.iFrameStart;

			if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
			{
				m_tFrame.iFrameStart = 0;
				m_eState = OBJSTATE_IDLE;
			}
			break;

		default:
			break;
		}
	}
}


