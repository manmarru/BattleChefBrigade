#pragma once

#include "Obj.h"

class CPlayer :	public CObj
{
public:
	CPlayer();
	virtual ~CPlayer();
	
public:
	virtual void	Initialize() override;
	void			Enter(float _fx, float _fy);
	virtual int		Update() override;
	virtual void	Late_Update()override;
	virtual void	Render(HDC hDC) override;
	virtual void	Release() override;

	virtual void	Attacked(int _iInput);
	void		SetStageNum(int _num) { m_iStage = _num; }
	void		Reset_state(); //맵이동시


private:
	void		Key_Input();
	void		Offset();
	void		Motion_Change();

private:
	float		m_fTime;
	bool		m_bCanDown;	// 떨어질 수 있는지
	bool		m_bDoubleJump;
	DWORD		m_DWTime;

	OBJSTATE		m_ePreState;

	// 테스트용
	int m_iStage;
};