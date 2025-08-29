#pragma once
#include "Obj.h"
class CMonster : public CObj
{
public:
	CMonster();
	virtual ~CMonster();

public:
	virtual void Initialize() override;
	virtual int Update() override;
	virtual void Late_Update() override;
	virtual void Render(HDC hDC) override;
	virtual void Release() override;

#pragma region 고준호 추가
public:
	void FindTarget();	// 일정 거리 다가오면 타겟으로의 각도 구하고 참 반환.
	void FollowTarget();
	void BackToOriginalSpot();
	virtual void Attack();
	// 어그로 범위, 추적 범위, 공격 범위 측정.
	void SetRange(float _aggro, float _follow, float _attack)
	{
		m_fAggroRange = _aggro;
		m_fFollowRange = _follow;
		m_fAttackRange = _attack;
	}

	void SetOriginalSpot(POINT _origin)
	{
		m_originalSpot = _origin;
	}

protected:
	float	m_fTargetDistance;		// 타겟과의 거리
	float	m_fAggroRange;			// 어그로 범위
	float	m_fFollowRange;			// 추적 범위
	float	m_fTargetAngle;			// 타겟으로의 각도

	float	m_fAttackRange;			// 공격 범위
	DWORD	m_DWTime;

	AGGROLEVEL	m_eAggro;	// 어그로 유무

	POINT	m_originalSpot;	// 본래 위치
	
#pragma endregion
};

