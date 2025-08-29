#pragma once
#include "stdafx.h"
#include "Plantbug.h"

#include "AbstractFactory.h"
#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "CollisionMgr.h"
#include "ObjMgr.h"
#include "Attack.h"
#include "Phisics.h"
#include "SoundMgr.h"

#include "PlantStomach.h"
#include "PlantWing.h"

CPlantbug::CPlantbug(){}

CPlantbug::~CPlantbug(){}

void CPlantbug::Initialize()
{
	m_iHp = 10;
	m_tInfo.fCX = 100;
	m_tInfo.fCY = 132;
	m_fSpeed = 0.f;
	m_fXSpeed = 0;
	m_fYSpeed = 0;
	m_fAggroRange = 300.f;
	m_fFollowRange = 250.f;
	m_fAttackRange = 150.f;
	m_iCoolTime = 0;
	m_originalSpot = { long(m_tInfo.fX), long(m_tInfo.fY) };
	m_eState = OBJSTATE_IDLE;
	m_eStand = STAND_FALLING;
	m_eMonsterID = MONSTER_PLANTBUG;
	m_eDir = LEFT;
	m_pFrameKey = L"PLANTBUGIDLE";
#pragma region 이미지 로드

	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Plantbug/bite.bmp", L"PLANTBUGBITE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Plantbug/hitground.bmp", L"PLANTBUGATTACKED");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Plantbug/idle.bmp", L"PLANTBUGIDLE");
#pragma endregion

}

int CPlantbug::Update()
{
#pragma region 사망
	if (m_bDead == true)
	{
		CSoundMgr::Get_Instance()->StopSound(SOUND_PLANTBUGVOICE);
		CSoundMgr::Get_Instance()->PlaySoundW(L"enem_forest_plant_hurt", SOUND_PLANTBUGVOICE, 1.f);
		ObjMgr->Add_Object(OBJ_FOOD, CAbstractFactory<CPlantStomach>::Create(m_tInfo.fX - 50, m_tInfo.fY + 50, ITEM_FIELD));
		ObjMgr->Add_Object(OBJ_FOOD, CAbstractFactory<CPlantWing>::Create(m_tInfo.fX + 50, m_tInfo.fY + 50, ITEM_FIELD));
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
			m_eState = OBJSTATE_IDLE;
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

void CPlantbug::Late_Update()
{
	if (m_iHp <= 0)
		m_bDead = true;
}

void CPlantbug::Render(HDC hDC)
{
	Motion_change();
	Move_Frame();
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

	Move_Frame();

	//TCHAR szHP[32] = L"";
	//swprintf_s(szHP, L"%i", m_iHp);
	//TextOut(hDC, m_tInfo.fX + CScrollMgr::Get_Instance()->Get_ScrollX()
	//	, m_tInfo.fY + CScrollMgr::Get_Instance()->Get_ScrollY(), szHP, lstrlen(szHP));
}

void CPlantbug::Release(){}

void CPlantbug::Attack()
{
	m_eState = OBJSTATE_BITE;
	m_iCoolTime = 100;
	ObjMgr->Add_Object(OBJ_ENEMYATTACK, CAbstractFactory<CAttack>::Attack(PLANTBUGBITE
		, {m_tInfo.fX, m_tInfo.fY, 200, 150}, m_eDir, 0, 0));
	m_bHit = false;
	return;

}

void CPlantbug::Attacked(int _iInput)
{
	CSoundMgr::Get_Instance()->StopSound(SOUND_PLANTBUGVOICE);
	CSoundMgr::Get_Instance()->PlaySoundW(L"enem_forest_planet_gets_hit.wav", SOUND_PLANTBUGVOICE, 1.f);
	m_iCoolTime = 100;
	m_eState = OBJSTATE_ATTACKED;
	m_iHp -= _iInput;
}

void CPlantbug::Motion_change()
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
			m_tInfo.fCX = 100;
			m_tInfo.fCY = 132;
			m_tFrame.iFrameEnd = 8;
			m_tFrame.dwSpeed = 50;
			m_pFrameKey = L"PLANTBUGIDLE";
			m_eAniType = LOOP;
			break;

		case OBJSTATE_BITE:
			m_tInfo.fCX = 200;
			m_tInfo.fCY = 150;
			m_tFrame.iFrameEnd = 9;
			m_tFrame.dwSpeed = 50;
			m_pFrameKey = L"PLANTBUGBITE";
			CSoundMgr::Get_Instance()->StopSound(SOUND_PLANTBUGVOICE);
			CSoundMgr::Get_Instance()->PlaySoundW(L"enem_forest_plant_attack.wav", SOUND_PLANTBUGVOICE, 1.f);
			m_eAniType = BACKTOIDLE;
			break;

		case OBJSTATE_ATTACKED:
			m_tInfo.fCX = 100;
			m_tInfo.fCY = 150;
			m_tFrame.iFrameEnd = 2;
			m_tFrame.dwSpeed = 70;
			m_pFrameKey = L"PLANTBUGATTACKED";
			m_eAniType = BACKTOIDLE;
			break;
		}
		m_tInfo.fY += (fPreCY - m_tInfo.fCY) * 0.5;
		Update_Rect();
		m_ePreState = m_eState;
	}
}

void CPlantbug::Move_Frame()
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
			if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
			{
				++m_tFrame.iFrameStart;
			}
			break;

		case BACKTOIDLE:
			//끝나면 IDLE로
			++m_tFrame.iFrameStart;

			if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
			{
				m_tFrame.iFrameStart = 0;
				m_eState = OBJSTATE_IDLE;
				m_eAniType = LOOP;
			}
			break;

		default:
			break;
		}
	}
}
