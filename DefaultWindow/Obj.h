#pragma once

#include "Define.h"

class CObj
{
public:
	CObj();
	virtual ~CObj();

public:
	void			Set_Pos(float _fX, float _fY)
	{
		m_tInfo.fX = _fX;
		m_tInfo.fY = _fY;
	}
	void			Set_Dir(DIRECTION eDir)
	{
		m_eDir = eDir;
	}

	void		Set_PosY(float _fY) { m_tInfo.fY = _fY; }
	void		Set_PosX(float _fX) { m_tInfo.fX = _fX; }
	void		Plus_PosY(float _fY) { m_tInfo.fY += _fY; }
	void		Plus_PosX(float _fX) { m_tInfo.fX += _fX; }
	void		Set_YSpeed(float _YSpeed) { m_fYSpeed = _YSpeed; }
	void		Set_XSpeed(float _XSpeed) { m_fXSpeed = _XSpeed; }
	void		Plus_YSpeed(float _YSpeed) { m_fYSpeed += _YSpeed; }
	void		Plus_XSpeed(float _XSpeed) { m_fXSpeed += _XSpeed; }
	void		Plus_Hp(int _iInput) { m_iHp += _iInput; }
	ATTACKTYPE	Get_AttackType() const { return m_eAttackType; }	// 0315 이재진


	RECT			Get_Rect()		const { return m_tRect; }
	INFO			Get_Info()		const { return m_tInfo; }
	OBJSTATE		GET_Objstate()	const { return m_eState; }
	STANDTYPE		Get_Stand()		const { return m_eStand; }
	MONSTERID		GET_MonsterID() const { return m_eMonsterID; }
	OBJID			Get_ObjID()		const { return m_eObjID; }
	DIRECTION		Get_Dir()		const { return m_eDir; }
	int				Get_Hp()		const { return m_iHp; }
	float			Get_YSpeed()	const { return m_fYSpeed; }
	float			Get_XSpeed()	const { return m_fXSpeed; }
	float			GetSpeed()		const { return m_fSpeed; }
	bool			Get_NowGround() const { return m_bNowGround; }
	bool			Get_Hit()			const { return m_bHit; }
	
	void		Set_Hp(int _iInput) { m_iHp = _iInput; }
	void		Set_Pos(INFO _tInfo) { m_tInfo = _tInfo; }
	void		Set_Info(INFO _info) { m_tInfo = _info; }
	void		Set_Objid(OBJID _objid) { m_eObjID = _objid; }
	void		Set_MonsterID(MONSTERID _MonsterID) { m_eMonsterID = _MonsterID; }
	void		Set_AttackType(ATTACKTYPE _eAttackType) { m_eAttackType = _eAttackType; }
	void		Set_State(OBJSTATE _ObjState) { m_eState = _ObjState; }
	void		Set_Stand(STANDTYPE _stand) { m_eStand = _stand; }
	void		Set_Target(CObj* pTarget) { m_pTarget = pTarget; }
	void		Set_Dead() { m_bDead = true;  }
	void		Set_Hit(bool _hit) { m_bHit = _hit; }
	void		Set_NowGround(bool _Input) { m_bNowGround = _Input; }
	void		Set_cooltime(int _iInput) { m_iCoolTime = _iInput; }

public:
	virtual		void		Initialize()	PURE;
	virtual		int			Update()		PURE;
	virtual		void		Late_Update()	PURE;
	virtual		void		Render(HDC hDC)	PURE;
	virtual		void		Release()		PURE;
	virtual		void		Attacked(int _iInput);

protected:
	void		Update_Rect();
	void		Move_Frame();
	

protected:
	INFO		m_tInfo;
	RECT		m_tRect;
	DIRECTION	m_eDir;
	OBJSTATE	m_eState;
	ATTACKTYPE  m_eAttackType; // 0315 이재진
	MONSTERID	m_eMonsterID;
	OBJID		m_eObjID;
	ANITYPE		m_eAniType;
	STANDTYPE	m_eStand;

	int			m_iHp;
	float		m_fSpeed;
	float		m_fXSpeed;
	float		m_fYSpeed;
	float		m_fTheta;
	bool		m_bDead;
	bool		m_bNowGround;
	int			m_iCoolTime;

	CObj*		m_pTarget;

	FRAME		m_tFrame;
	const TCHAR* m_pFrameKey = L"";

	int			m_iAnimationNum;
	bool		m_bHit;
};

