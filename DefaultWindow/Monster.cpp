#include "stdafx.h"
#include "Monster.h"
#include "ScrollMgr.h"

CMonster::CMonster()
	: m_fTargetDistance(0.f)
	, m_fAggroRange(0.f)
	, m_fFollowRange(0.f)
	, m_fTargetAngle(0.f)
	, m_fAttackRange(0.f)
{
	m_eObjID = OBJ_MONSTER;
}

CMonster::~CMonster()
{
	Release();
}

void CMonster::Initialize()
{
	m_tInfo = { 200.f, 200.f, 50.f, 50.f };
	m_fSpeed = 3.f;
	m_fAggroRange = 150.f;
	m_fFollowRange = 200.f;
	m_fAttackRange = 100.f;
	m_originalSpot = {600, 400};
	m_eAggro = UNRECOGNIZE;
	Update_Rect();
}

int CMonster::Update()
{
	if (m_bDead)
		return OBJ_DEAD;

	FindTarget();
	
	switch (m_eAggro)
	{
	case UNRECOGNIZE:
		BackToOriginalSpot();
		break;

	case RECOGNIZE:
		FollowTarget();
		break;

	case ATTACK:
		Attack();
		break;
	}


	
	return OBJ_NOEVENT;
}

void CMonster::Late_Update()
{

	__super::Update_Rect();
}

void CMonster::Render(HDC hDC)
{
	//Rectangle(hDC, m_tRect.left + CScrollMgr::Get_Instance()->Get_ScrollX(), m_tRect.top, m_tRect.right + CScrollMgr::Get_Instance()->Get_ScrollX(), m_tRect.bottom);

}

void CMonster::Release()
{
}

// 타겟과의 거리 측정 후 어그로 상태 변경
void CMonster::FindTarget()
{
	float xRange = m_pTarget->Get_Info().fX - m_tInfo.fX;
	float yRange = m_pTarget->Get_Info().fY - m_tInfo.fY;
	if (xRange > 0)
		m_eDir = RIGHT;
	else if (xRange < 0)
		m_eDir = LEFT;

	m_fTargetDistance = sqrt(pow(xRange, 2) + pow(yRange, 2));

	m_fTargetAngle = acosf(xRange / m_fTargetDistance);
	if (yRange > 0)
	{
		m_fTargetAngle *= -1;
	}

	//윗시아에 안보이면 어그로 해제
	if (yRange > m_tInfo.fCY)
	{
		m_eAggro = UNRECOGNIZE;
		return;
	}

	if (m_fTargetDistance < m_fAggroRange)
	{
		m_eAggro = RECOGNIZE;
	}

	if (m_fTargetDistance < m_fAttackRange && m_eAggro == RECOGNIZE)
	{
		m_eAggro = ATTACK;
	}

	if (m_fTargetDistance > m_fFollowRange)
	{
		m_eAggro = UNRECOGNIZE;
	}
}

// 추적
void CMonster::FollowTarget()
{
	m_tInfo.fX += m_fSpeed * cos(m_fTargetAngle);
	
	//if (STAND_FLYING == m_eStand) 이겜에 공중몹 없다
	//{
	//	m_tInfo.fY -= m_fSpeed * sin(m_fTargetAngle);
	//}
}

// 공격
void CMonster::Attack()
{

}

// 어그로 해제 시 복귀
void CMonster::BackToOriginalSpot()
{
	float xRange = m_originalSpot.x - m_tInfo.fX;
	float yRange = m_originalSpot.y - m_tInfo.fY;

	float distance = sqrt(pow(xRange, 2) + pow(yRange, 2));

	if (10 < distance && 0 != distance)
	{
		float angle = acos(xRange / distance);

		if (yRange > 0)
			angle *= -1;

		m_tInfo.fX += m_fSpeed * cos(angle);
		m_tInfo.fY -= m_fSpeed * sin(angle);
	}
}