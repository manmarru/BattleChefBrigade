#include "stdafx.h"
#include "TownPlayer.h"
#include "BmpMgr.h"

CTownPlayer::CTownPlayer() :m_ePrestate(OBJSTATE_END)
{
}

CTownPlayer::~CTownPlayer()
{
}

void CTownPlayer::Initialize()
{
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/walk.bmp", L"MINAWALK");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/minaNPC_Neutral.bmp", L"MINAIDLE");
	m_eState = OBJSTATE_IDLE;
	m_tFrame = { 0,0,0,100,GetTickCount() };
}

int CTownPlayer::Update()
{

	return 0;
}

void CTownPlayer::Late_Update()
{
#pragma region motionChange

	if (m_ePrestate != m_eState)
	{
		float fPreCY(m_tInfo.fCY);
		m_tFrame.iFrameStart = 0; //가로시작값
		m_tFrame.iMotion = (m_eDir == LEFT) ? 1 : 0; // 세로값
		m_tFrame.dwTime = GetTickCount();
		if (m_eState == OBJSTATE_IDLE)
		{
			m_tInfo.fCX = 100;
			m_tInfo.fCY = 500;
			m_tFrame.iFrameEnd = 0;
			m_tFrame.dwSpeed = 50;
			m_pFrameKey = L"MINAIDLE";
			m_eAniType = SINGLE;
		}
		if (m_eState == OBJSTATE_RUN)
		{
			m_tInfo.fCX = 351;
			m_tInfo.fCY = 500;
			m_tFrame.iFrameEnd = 7;
			m_tFrame.dwSpeed = 150;
			m_pFrameKey = L"MINAWALK";
			m_eAniType = LOOP;
		}
		m_ePrestate = m_eState;
		m_tInfo.fY += (fPreCY - m_tInfo.fCY) * 0.5;
	}
#pragma endregion

#pragma region moveFrame
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		m_tFrame.dwTime = GetTickCount();
		++m_tFrame.iFrameStart;
		if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
			m_tFrame.iFrameStart = 0;
	}
#pragma endregion

	Update_Rect();
}

void CTownPlayer::Render(HDC _hDC)
{
	HDC hPlayerDC;
	//Rectangle(_hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);

	switch (m_eState)
	{
	case OBJSTATE_IDLE:
		hPlayerDC = CBmpMgr::Get_Instance()->Find_Image(L"MINAIDLE");
		GdiTransparentBlt(_hDC
			, m_tRect.left
			, m_tRect.top
			, 100, 500
			, hPlayerDC
			, m_tFrame.iFrameStart * m_tInfo.fCX
			, m_tFrame.iMotion * m_tInfo.fCY
			, 100, 500
			, RGB(214, 214, 214));
		break;
	case OBJSTATE_RUN:
		hPlayerDC = CBmpMgr::Get_Instance()->Find_Image(L"MINAWALK");
		GdiTransparentBlt(_hDC
			, m_tRect.left
			, m_tRect.top
			, 351, 500
			, hPlayerDC
			, m_tFrame.iFrameStart * m_tInfo.fCX
			, m_tFrame.iMotion * m_tInfo.fCY
			, 351, 500
			, RGB(214, 214, 214));
		break;
		
	default:
		break;
	}
}

void CTownPlayer::Release()
{
}
