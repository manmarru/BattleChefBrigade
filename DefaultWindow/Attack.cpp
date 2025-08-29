#include "stdafx.h"
#include "Attack.h"
#include "ScrollMgr.h"
#include "BmpMgr.h"

CAttack::CAttack()
{
}

CAttack::~CAttack()
{
}

void CAttack::Initialize()
{ //이미지 로드 이펙트매니저에서

	m_bHit = false;
	m_tFrame.iFrameStart = 0; //가로시작값
	m_tFrame.dwTime = GetTickCount();
	switch (m_eAttackType)
	{
	case JABA:
		m_bHit = false;
		m_tFrame.iFrameEnd = 4;
		m_tFrame.dwSpeed = 50;
		m_pFrameKey = L"JABAFX";
		m_iCoolTime = 0;
		break;
	case JABB:
		m_bHit = false;
		m_tFrame.iFrameEnd = 6;
		m_tFrame.dwSpeed = 50;
		m_pFrameKey = L"JABBFX";
		m_iCoolTime = 0;
		break;
	case JABC:
		m_bHit = false;
		m_tFrame.iFrameEnd = 5;
		m_tFrame.dwSpeed = 70;
		m_pFrameKey = L"JABCFX";
		m_iCoolTime = 0;
		break;
	case JUMPJABA:
		m_bHit = false;
		m_tFrame.iFrameEnd = 1;
		m_tFrame.dwSpeed = 50;
		m_pFrameKey = L"JUMPJABAFX";
		m_iCoolTime = 0;
		break;
	case JUMPJABB:
		m_bHit = false;
		m_tFrame.iFrameEnd = 2;
		m_tFrame.dwSpeed = 50;
		m_pFrameKey = L"JUMPJABBFX";
		m_iCoolTime = 0;
		break;
	case JUMPJABC:
		m_bHit = false;
		m_tFrame.iFrameEnd = 1;
		m_tFrame.dwSpeed = 50;
		m_pFrameKey = L"JUMPJABCFX";
		m_iCoolTime = 0;
		break;
	case HEAVYATTACK:
		m_bHit = true;
		m_tFrame.iFrameEnd = 11;
		m_tFrame.dwSpeed = 50;
		m_pFrameKey = L"HEAVYATTACKFX";
		m_iCoolTime = 25;
		break;
	case UPPERCUT:
		break;
	case DRAGONFIRE:
		m_tFrame.iFrameEnd = 12;
		m_tFrame.dwSpeed = 10;
		m_pFrameKey = L"FIRE";
		break;
	case SWIPE:
		break;
	case BACKHAND:
		break;
	case CHARGE:
		break;
	case HEADBUTT:
		break;
	case SPIN:
		break;
	case ARMADILLOSHOOT:
		m_tFrame.iFrameEnd = 0;
		m_tFrame.dwSpeed = 900;
		m_pFrameKey = L"SPINE";
		break;
	case PLANTBUGBITE:
		m_bHit = true;
		m_tFrame.iFrameEnd = 6;
		m_tFrame.dwSpeed = 50;
		m_iCoolTime = 15;
		break;
	case ATTACK_END:
		break;
	default:
		break;
	}
}

int CAttack::Update()
{
	
	if (m_bDead == true)
		return OBJ_DEAD;
	m_tInfo.fX += m_fXSpeed;
	m_tInfo.fY += m_fYSpeed;
	return OBJ_NOEVENT;
}

void CAttack::Late_Update()
{
	if (m_iCoolTime == 0)
	{
		m_bHit = false;
		if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
		{
			++m_tFrame.iFrameStart;
			m_tFrame.dwTime = GetTickCount();
		}
		if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
			m_bDead = true;
	}
	else
		--m_iCoolTime;
	Update_Rect();
}

void CAttack::Render(HDC hDC)
{

	//Rectangle(hDC, m_tRect.left + CScrollMgr::Get_Instance()->Get_ScrollX()
	//	, m_tRect.top + CScrollMgr::Get_Instance()->Get_ScrollY()
	//	, m_tRect.right + CScrollMgr::Get_Instance()->Get_ScrollX()
	//	, m_tRect.bottom + CScrollMgr::Get_Instance()->Get_ScrollY());
	HDC hmotionDC = CBmpMgr::Get_Instance()->Find_Image(m_pFrameKey);
	GdiTransparentBlt(hDC, 
		(int)m_tRect.left + (int)CScrollMgr::Get_Instance()->Get_ScrollX(), // 복사 받을 위치의 left
		(int)m_tRect.top + (int)CScrollMgr::Get_Instance()->Get_ScrollY(),	// 복사 받을 위치의 top
		(int)m_tInfo.fCX,			 // 복사 받을 가로 길이
		(int)m_tInfo.fCY,			 // 복사 받을 세로 길이
		hmotionDC,
		m_tFrame.iFrameStart * (int)m_tInfo.fCX,	// 출력할 비트맵의 시작 x좌표
		m_tFrame.iMotion = ((m_eDir == LEFT) ? 0 : 1) * (int)m_tInfo.fCY,		// 출력할 비트맵의 시작 y좌표
		(int)m_tInfo.fCX,			// 출력할 비트맵의 가로 사이즈
		(int)m_tInfo.fCY,			// 출력할 비트맵의 세로 사이즈
		RGB(214, 214, 214));
}

void CAttack::Release()
{
}
