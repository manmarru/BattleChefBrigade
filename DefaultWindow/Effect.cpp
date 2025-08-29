#include "stdafx.h"
#include "Effect.h"

#include "BmpMgr.h"

CEffect::CEffect() : m_tRect{ 0,0,0,0 }, m_bEnd(false)
{
}

CEffect::~CEffect()
{
}

void CEffect::Initialize()
{
	if (!lstrcmp(m_pFrameKey ,L"COOKINGFLAMEINTRO"))
	{
		m_eAnitype = INTRO;
	}
	else if (!lstrcmp(m_pFrameKey,L"COOKINGFLAME"))
	{
		m_eAnitype = LOOP;
	}
}

int CEffect::Update()
{
	if (m_bEnd)
	{
		return OBJ_DEAD;
	}
	return OBJ_NOEVENT;
}

void CEffect::Late_Update()
{
	Motion_Change();
	Move_frame();
	m_tRect.left = long(m_tInfo.fX - (m_tInfo.fCX * 0.5f));
	m_tRect.top = long(m_tInfo.fY - (m_tInfo.fCY * 0.5f));
	m_tRect.right = long(m_tInfo.fX + (m_tInfo.fCX * 0.5f));
	m_tRect.bottom = long(m_tInfo.fY + (m_tInfo.fCY * 0.5f));
}

void CEffect::Render(HDC _hDC)
{
	//Rectangle(_hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
	HDC heffectDC = CBmpMgr::Get_Instance()->Find_Image(m_pFrameKey);
	GdiTransparentBlt(_hDC
		, m_tRect.left, m_tRect.top, m_tInfo.fCX, m_tInfo.fCY
		, heffectDC, m_tFrame.iFrameStart * m_tInfo.fCX, m_tFrame.iMotion * m_tInfo.fCY, m_tInfo.fCX, m_tInfo.fCY
		, RGB(214, 214, 214));
}

void CEffect::Release()
{
}

void CEffect::Move_frame()
{
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		m_tFrame.dwTime = GetTickCount();
		++m_tFrame.iFrameStart;
		if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
		{
			switch (m_eAnitype)
			{
			case LOOP:
				m_tFrame.iFrameStart = 0;
				break;
			case INTRO:
				Release();
				m_bEnd = true;
				break;
			case OUTTRO:
				m_bEnd = true;
				break;

			default:
				break;
			}
		}
	}
}

void CEffect::Motion_Change()
{
	
}
