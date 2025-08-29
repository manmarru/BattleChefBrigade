#include "stdafx.h"
#include "Obj.h"


CObj::CObj()
	: m_fSpeed(0.f)
	, m_iHp(0)
	, m_bNowGround(false)
	, m_bDead(false)

	, m_iAnimationNum(0)
	, m_iCoolTime(0)
	, m_eDir(DIR_END)
	, m_eState(OBJSTATE_END)
	, m_eStand(STAND_END)
	, m_eObjID(OBJ_END)
	, m_eAniType(ANI_END)
	, m_eAttackType(ATTACK_END)
	, m_eMonsterID(MONSTER_END)
	, m_bHit(true)
{
	ZeroMemory(&m_tInfo, sizeof(INFO));
	ZeroMemory(&m_tRect, sizeof(RECT));
}

CObj::~CObj()
{
}

void CObj::Attacked(int _iInput)
{
	m_iHp -= _iInput;
}

void CObj::Update_Rect()
{
	m_tRect.left	= long(m_tInfo.fX - (m_tInfo.fCX * 0.5f));
	m_tRect.top		= long(m_tInfo.fY - (m_tInfo.fCY * 0.5f));
	m_tRect.right	= long(m_tInfo.fX + (m_tInfo.fCX * 0.5f));
	m_tRect.bottom	= long(m_tInfo.fY + (m_tInfo.fCY * 0.5f));
}

void CObj::Move_Frame()
{
	// 넘길 때 되면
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
				m_tFrame.iFrameStart;
			}
			else if (m_tFrame.iFrameStart == m_tFrame.iFrameEnd)
			{
				m_tFrame.dwSpeed += 9999999;
			}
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
