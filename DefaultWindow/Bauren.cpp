#pragma once
#include "stdafx.h"
#include "Bauren.h"

#include "AbstractFactory.h"
#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "CollisionMgr.h"
#include "ObjMgr.h"
#include "Attack.h"
#include "Phisics.h"
#include "SoundMgr.h"

#include "BullRibs.h"
#include "BullSteak.h"
CBauren::CBauren() : m_ePreState(OBJSTATE_END)
{
}

CBauren::~CBauren()
{
}

void CBauren::Initialize()
{
	m_iHp = 7;
	m_tInfo.fCX = 415;
	m_tInfo.fCY = 225;
	m_fXSpeed = 0;
	m_fYSpeed = 0;
	m_fAggroRange = 600.f;
	m_fFollowRange = 500.f;
	m_fAttackRange = 415;
	m_iCoolTime = 0;
	m_originalSpot = { long(m_tInfo.fX), long(m_tInfo.fY) };
	m_eState = OBJSTATE_IDLE;
	m_eStand = STAND_FALLING;
	m_eMonsterID = MONSTER_BAUREN;
	m_eDir = LEFT;
	m_pFrameKey = L"BAURENIDLE";
#pragma region bauren 이미지 로드

	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Bauren/walk.bmp", L"BAURENWALK");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Bauren/idle.bmp", L"BAURENIDLE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Bauren/headbutt.bmp", L"BAURENHEADBUTT");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Bauren/charge.bmp", L"BAURENCHARGE");
#pragma endregion
}

int CBauren::Update()
{
#pragma region 사망
	if (m_bDead == true)
	{
		ObjMgr->Add_Object(OBJ_FOOD, CAbstractFactory<CBullRibs>::Create(m_tInfo.fX - 50, m_tInfo.fY + 50, ITEM_FIELD));
		ObjMgr->Add_Object(OBJ_FOOD, CAbstractFactory<CBullSteak>::Create(m_tInfo.fX + 50, m_tInfo.fY + 50, ITEM_FIELD));
		return OBJ_DEAD;
	}
#pragma endregion

#pragma region 중력
	if (m_eStand != STAND_GROUND)
		m_fYSpeed += 0.2f;
	else if (m_eStand == STAND_GROUND)
		m_fYSpeed = 0.f;
#pragma endregion
	if (m_eState == OBJSTATE_CHARGE)
	{
		m_fXSpeed += 3 * (m_eDir == LEFT) ? -1 : 1;
	}
	if (m_iCoolTime == 0)
	{
		FindTarget();

		switch (m_eAggro)
		{
		case UNRECOGNIZE:
			//패트롤
			m_tFrame.iMotion = (m_eDir == LEFT) ? 0 : 1;//패트롤아님?
			m_eState = OBJSTATE_IDLE;
			break;

		case RECOGNIZE:
			if (m_iHp < 7)
			{
				Charge();
			}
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
	m_tInfo.fX += m_fXSpeed;
	m_tInfo.fY += m_fYSpeed;
	return OBJ_NOEVENT;
}

void CBauren::Late_Update()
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

void CBauren::Render(HDC hDC)
{
	Motion_change();
	Move_Frame();
	//Rectangle(hDC
	//	, (int)m_tRect.left + (int)CScrollMgr::Get_Instance()->Get_ScrollX()
	//	, (int)m_tRect.top + (int)CScrollMgr::Get_Instance()->Get_ScrollY()
	//	, (int)m_tRect.right + (int)CScrollMgr::Get_Instance()->Get_ScrollX()
	//	, (int)m_tRect.bottom + (int)CScrollMgr::Get_Instance()->Get_ScrollY());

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



	//TCHAR szHP[32] = L"";
	//swprintf_s(szHP, L"%i", m_iHp);
	//TextOut(hDC, m_tInfo.fX + CScrollMgr::Get_Instance()->Get_ScrollX()
	//	, m_tInfo.fY + CScrollMgr::Get_Instance()->Get_ScrollY(), szHP, lstrlen(szHP));
}

void CBauren::Release()
{
}

void CBauren::Attack()
{

	m_eState = OBJSTATE_HEADBUTT;
	m_iCoolTime =200;
	m_bHit = false;
	return;

}

void CBauren::Charge()
{
	m_eState = OBJSTATE_CHARGE;
	m_iCoolTime = 100;
	m_bHit = false;
	return;
}


void CBauren::Motion_change()
{
	if (m_ePreState != m_eState)
	{
		float fPreCY(m_tInfo.fCY);
		m_tFrame.iFrameStart = 0; //가로시작값
		m_tFrame.iMotion = (m_eDir == LEFT) ? 0 : 1; // 세로값
		m_tFrame.dwTime = GetTickCount();
		switch (m_eState)
		{
		case OBJSTATE_HEADBUTT:
			m_tInfo.fCX = 450;
			m_tInfo.fCY = 277.5;
			m_tFrame.iFrameEnd = 6;
			m_tFrame.dwSpeed = 50;
			m_pFrameKey = L"BAURENHEADBUTT";
			CSoundMgr::Get_Instance()->StopSound(SOUND_BAURENVOICE);
			CSoundMgr::Get_Instance()->PlaySoundW(L"Enem_Forest_Bull_HornThrust.wav", SOUND_BAURENVOICE, 1.f);
			m_eAniType = BACKTOIDLE;
			break;
			
		case OBJSTATE_CHARGE:
			m_tInfo.fCX = 550;
			m_tInfo.fCY = 229;
			m_tFrame.iFrameEnd = 3;
			m_tFrame.dwSpeed = 50;
			m_pFrameKey = L"BAURENCHARGE";
			CSoundMgr::Get_Instance()->StopSound(SOUND_BAURENVOICE);
			CSoundMgr::Get_Instance()->PlaySoundW(L"enem_forest_bull_chargeinflict.wav", SOUND_BAURENVOICE, 1.f);
			m_eAniType = LOOP;
			break;
			
		case OBJSTATE_IDLE:
			m_tInfo.fCX = 415;
			m_tInfo.fCY = 225;
			m_tFrame.iFrameEnd = 0;
			m_tFrame.dwSpeed = 0;
			m_pFrameKey = L"BAURENIDLE";
			m_eAniType = STOP;
			break;

		case OBJSTATE_RUN:
			m_tInfo.fCX = 400;
			m_tInfo.fCY = 250;
			m_tFrame.iFrameEnd = 3;
			m_tFrame.dwSpeed = 50;
			m_pFrameKey = L"BAURENWALK";
			m_eAniType = LOOP;
			break;
		}
		m_tInfo.fY += (fPreCY - m_tInfo.fCY) * 0.5;
		Update_Rect();
		m_ePreState = m_eState;
	}
}

void CBauren::Move_Frame()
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
			if (m_tFrame.iFrameStart < m_tFrame.iFrameEnd)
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
