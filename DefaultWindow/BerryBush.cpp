#pragma once
#include "stdafx.h"
#include "BerryBush.h"
#include "Berry.h"

#include "AbstractFactory.h"
#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "CollisionMgr.h"
#include "ObjMgr.h"
#include "Attack.h"
#include "SoundMgr.h"

CBerryBush::CBerryBush()
{
}

CBerryBush::~CBerryBush()
{
}

void CBerryBush::Initialize()
{
	m_iHp = 0;
	m_tInfo.fCX = 215;
	m_tInfo.fCY = 197;
	m_fXSpeed = 0.f;
	m_fYSpeed = 0.f;
	m_eState = OBJSTATE_IDLE;
	m_eStand = STAND_FALLING;
	m_eMonsterID = MONSTER_BERRYBUSH;
	m_eDir = LEFT;

	m_tFrame = { 0,0,0,0,0 };
	m_pFrameKey = L"CHEEPCHIIDLE";

	m_pFrameKey = L"BERRYBUSH";
	m_iCoolTime = 0;
	bScared = false;
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/BerryBush/BerryBush.bmp", L"BERRYBUSH");

}

int CBerryBush::Update()
{
#pragma region ม฿ทย
	if (m_eStand != STAND_GROUND)
		m_fYSpeed += 0.2f;
	else if (m_eStand == STAND_GROUND)
		m_fYSpeed = 0.f;
#pragma endregion
	Update_Rect();
	return OBJ_NOEVENT;
}

void CBerryBush::Late_Update()
{
}

void CBerryBush::Render(HDC hDC)
{
	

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

	TCHAR szHP[32] = L"";
	swprintf_s(szHP, L"%i", m_iHp);
	TextOut(hDC, m_tInfo.fX + CScrollMgr::Get_Instance()->Get_ScrollX(), m_tInfo.fY, szHP, lstrlen(szHP));
}

void CBerryBush::Release()
{
}

void CBerryBush::Attacked(int _iInput)
{
	CSoundMgr::Get_Instance()->StopSound(SOUND_BERRYBUSH);
	CSoundMgr::Get_Instance()->PlaySoundW(L"enem_caverns_slime_convert", SOUND_BERRYBUSH, 1.f);
	ObjMgr->Add_Object(OBJ_FOOD, CAbstractFactory<CBerry>::Create(m_tInfo.fX + 50, m_tInfo.fY, ITEM_FIELD));
}


