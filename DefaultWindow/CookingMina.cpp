#include "stdafx.h"
#include "CookingMina.h"
#include "BmpMgr.h"

CCookingMina::CCookingMina() :m_ePrestate(OBJSTATE_END)
{
}

CCookingMina::~CCookingMina()
{
}

void CCookingMina::Initialize()
{
    m_eState = OBJSTATE_IDLE;
	m_tInfo.fY = 430;
	m_tInfo.fX = 491;
}

int CCookingMina::Update()
{

    return 0;
}

void CCookingMina::Late_Update()
{
#pragma region motionChange

	if (m_ePrestate != m_eState)
	{
		//float fPreCY(m_tInfo.fCY);
		m_tFrame.iFrameStart = 0; //가로시작값
		//m_tFrame.iMotion = (m_eDir == LEFT) ? 1 : 0; // 세로값
		m_tFrame.dwTime = GetTickCount();
		if (m_eState == OBJSTATE_IDLE)
		{
			m_tInfo.fCX = 100;
			m_tInfo.fCY = 150;
			m_tFrame.iFrameEnd = 0;
			m_tFrame.dwSpeed = 50;
			m_pFrameKey = L"COOKINGIDLE";
			m_eAniType = SINGLE;
		}
		if (m_eState == OBJSTATE_STIR)
		{
			m_tInfo.fCX = 100;
			m_tInfo.fCY = 150;
			m_tFrame.iFrameEnd = 3;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"COOKINGSTIR";
			m_eAniType = LOOP;
		}
		if (m_eState == OBJSTATE_FLAMEON)
		{
			m_tInfo.fCX = 100;
			m_tInfo.fCY = 150;
			m_tFrame.iFrameEnd = 6;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"FLAMMING";
			m_eAniType = BACKTOIDLE;
		}
		m_ePrestate = m_eState;
		//m_tInfo.fY += (fPreCY - m_tInfo.fCY) * 0.5;
	}
#pragma endregion

#pragma region moveFrame
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		m_tFrame.dwTime = GetTickCount();
		++m_tFrame.iFrameStart;
		if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
			switch (m_eAniType)
			{
			case LOOP:
				m_tFrame.iFrameStart = 0;
				break;
			case SINGLE:
				m_tFrame.iFrameStart = 0;
				break;
			case BACKTOIDLE: //불켜고 볶는 모션으로 전환
				m_eState = OBJSTATE_STIR;
				m_tFrame.iFrameStart = 0;
				break;
			default:
				break;
			}
	}
#pragma endregion

	Update_Rect();
}

void CCookingMina::Render(HDC _hDC)
{
	HDC hPlayerDC;
	//Rectangle(_hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);

	hPlayerDC = CBmpMgr::Get_Instance()->Find_Image(m_pFrameKey);
	GdiTransparentBlt(_hDC, m_tRect.left, m_tRect.top, 100, 150
		, hPlayerDC, m_tFrame.iFrameStart * 100, 0, 100, 150, RGB(214, 214, 214));


}

void CCookingMina::Release()
{
}
