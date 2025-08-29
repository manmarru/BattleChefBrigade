#pragma once
#include "stdafx.h"
#include "Cheepchi.h"

#include "AbstractFactory.h"
#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "CollisionMgr.h"
#include "ObjMgr.h"
#include "Attack.h"
#include "SoundMgr.h"

#include "ChickenBreast.h"
#include "ChickenEgg.h"

CCheepchi::CCheepchi()
{
}

CCheepchi::~CCheepchi()
{
}

void CCheepchi::Initialize()
{
	m_iHp = 5;
	m_tInfo.fCX = 67.2;
	m_tInfo.fCY = 109.5;
	m_fXSpeed = 0.f;
	m_fYSpeed = 0.f;
	m_fAggroRange = 800.f;	m_fFollowRange = 600.f;	m_fAttackRange = 300.f;
	m_originalSpot = { long(m_tInfo.fX), long(m_tInfo.fY) };
	m_eState = OBJSTATE_IDLE;
	m_eStand = STAND_FALLING;
	m_eMonsterID = MONSTER_CHEEPCHI;
	m_eDir = LEFT;
	m_pFrameKey = L"CHEEPCHIIDLE";
	m_iCoolTime = 0;
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Cheepchi/idle.bmp", L"CHEEPCHIIDLE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Cheepchi/run.bmp", L"CHEEPCHIRUN");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Cheepchi/hit.bmp", L"CHEEPCHIATTACKED");
}

int CCheepchi::Update()
{
	if (m_bDead == true)
	{
		CSoundMgr::Get_Instance()->StopSound(SOUND_CHEEPCHIVOICE);
		CSoundMgr::Get_Instance()->PlaySoundW(L"enem_forest_bird_die.wav", SOUND_CHEEPCHIVOICE, 1.f);
		ObjMgr->Add_Object(OBJ_FOOD, CAbstractFactory<CChickenBreast>::Create(m_tInfo.fX - 50, m_tInfo.fY + 50, ITEM_FIELD));
		ObjMgr->Add_Object(OBJ_FOOD, CAbstractFactory<CChickenEgg>::Create(m_tInfo.fX + 50, m_tInfo.fY + 50, ITEM_FIELD));
		return OBJ_DEAD;
	}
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
			m_tFrame.iMotion = (m_eDir == LEFT) ? 0 : 1;
			m_eState = OBJSTATE_IDLE;
			break;

		case RECOGNIZE:
			FollowTarget();
			break;

		case ATTACK:
			if (m_iHp != 5)
				Running_away();
			break;
		default:
			break;
		}
	}
	else
		--m_iCoolTime;

	Update_Rect();
	m_tInfo.fX += m_fXSpeed;
	m_tInfo.fY += m_fYSpeed;
	return OBJ_NOEVENT;
}

void CCheepchi::Late_Update()
{
#pragma region X감속
	m_fXSpeed *= 0.9f;
	if (abs(m_fXSpeed) < 0.1)
	{
		m_fXSpeed = 0.f;
	}
#pragma endregion

	if (m_eState != OBJSTATE_ATTACKED || m_iCoolTime == 0)
	{
		if (m_fXSpeed != 0)
			m_eState = OBJSTATE_RUN;
		else
			m_eState = OBJSTATE_IDLE;
	}

	if (m_iHp <= 0)
		m_bDead = true;
	m_eDir = (m_fXSpeed < 0) ? LEFT : RIGHT;
	m_tFrame.iMotion = (m_eDir == LEFT) ? 0 : 1;
	Motion_change();
	Move_Frame();
}

void CCheepchi::Render(HDC hDC)
{
	//Rectangle(hDC, (int)m_tRect.left + (int)CScrollMgr::Get_Instance()->Get_ScrollX()
	//	, (int)m_tRect.top + (int)CScrollMgr::Get_Instance()->Get_ScrollY()
	//	, (int)m_tRect.right + (int)CScrollMgr::Get_Instance()->Get_ScrollX()
	//	, (int)m_tRect.bottom + (int)CScrollMgr::Get_Instance()->Get_ScrollY());

	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Image(m_pFrameKey);

	GdiTransparentBlt(hDC,
		(int)m_tRect.left + (int)CScrollMgr::Get_Instance()->Get_ScrollX(),
		(int)m_tRect.top + (int)CScrollMgr::Get_Instance()->Get_ScrollY(),
		(int)m_tInfo.fCX,
		(int)m_tInfo.fCY,
		hMemDC,
		m_tFrame.iFrameStart * (int)m_tInfo.fCX,
		m_tFrame.iMotion * (int)m_tInfo.fCY,
		(int)m_tInfo.fCX,
		(int)m_tInfo.fCY,
		RGB(214, 214, 214));
	Move_Frame();

	//TCHAR szHP[32] = L"";
	//swprintf_s(szHP, L"%i", m_iHp);
	//TextOut(hDC, m_tInfo.fX + CScrollMgr::Get_Instance()->Get_ScrollX(), m_tInfo.fY + (int)CScrollMgr::Get_Instance()->Get_ScrollY(), szHP, lstrlen(szHP));
}

void CCheepchi::Release()
{
}

void CCheepchi::Attacked(int _iInput)
{
	m_iCoolTime = 30;
	m_eState = OBJSTATE_ATTACKED;
	m_iHp -= _iInput;
}

void CCheepchi::FollowTarget()
{
	m_iCoolTime += 10;
	m_fXSpeed = (m_pTarget->Get_Info().fX - m_tInfo.fX < 0) ? -10 : 10;
}

void CCheepchi::Running_away()
{
	m_iCoolTime += 10;
	m_fXSpeed = (m_pTarget->Get_Info().fX - m_tInfo.fX < 0) ? 10 : -10;
}

void CCheepchi::Motion_change()
{
	if (m_ePreState != m_eState)
	{
		float fPreCY(m_tInfo.fCY);
		m_tFrame.iFrameStart = 0; //가로시작값
		m_tFrame.iMotion = (m_eDir == LEFT) ? 0 : 1; // 세로값
		m_tFrame.dwTime = GetTickCount();
		switch (m_eState)
		{

		case OBJSTATE_IDLE:
			m_tInfo.fCX = 67.2;
			m_tInfo.fCY = 109.5;
			m_tFrame.iFrameEnd = 4;
			m_tFrame.dwSpeed = 50;
			m_pFrameKey = L"CHEEPCHIIDLE";
			m_eAniType = LOOP;
			break;

		case OBJSTATE_RUN:
			m_tInfo.fCX = 183;
			m_tInfo.fCY = 147.5;
			m_tFrame.iFrameEnd = 11;
			m_tFrame.dwSpeed = 50;
			m_pFrameKey = L"CHEEPCHIRUN";
			m_eAniType = LOOP;
			break;

		case OBJSTATE_ATTACKED:
			m_tInfo.fCX = 147;
			m_tInfo.fCY = 144;
			m_tFrame.iFrameEnd = 0;
			m_tFrame.dwSpeed = 0;
			m_pFrameKey = L"CHEEPCHIATTACKED";
			CSoundMgr::Get_Instance()->StopSound(SOUND_CHEEPCHIVOICE);
			CSoundMgr::Get_Instance()->PlaySoundW(L"enem_forest_bird_hit.wav", SOUND_CHEEPCHIVOICE, 1.f);
			m_eAniType = STOP;
			break;

		default:
			break;
		}
		m_tInfo.fY += (fPreCY - m_tInfo.fCY) * 0.5;
		Update_Rect();
		m_ePreState = m_eState;
	}
}

void CCheepchi::Move_Frame()
{
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		m_tFrame.dwTime = GetTickCount();

		switch (m_eAniType)
		{
		case LOOP:
			++m_tFrame.iFrameStart;
			if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
				m_tFrame.iFrameStart = 0;
			break;

		case STOP:
			// 끝나면 멈춤
			if (m_tFrame.iFrameStart < m_tFrame.iFrameEnd)
			{
				++m_tFrame.iFrameStart;
			}
			break;

		case BACKTOIDLE:
			//끝나면 IDLE로
			++m_tFrame.iFrameStart;

			if (m_tFrame.iFrameStart == m_tFrame.iFrameEnd)
			{
				m_tFrame.iFrameStart = 0;
				m_eState = OBJSTATE_IDLE;
				m_pFrameKey = L"CHEEPCHIIDLE";
				m_eAniType = LOOP;
			}
			break;

		default:
			break;
		}
	}
}
