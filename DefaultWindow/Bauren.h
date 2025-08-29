#pragma once
#include "Monster.h"
class CBauren :
    public CMonster
{
public:
	CBauren();
	virtual ~CBauren();

public:
	virtual		void		Initialize() override;
	virtual		int			Update() override;
	virtual		void		Late_Update() override;
	virtual		void		Render(HDC hDC) override;
	virtual		void		Release() override;

	virtual		void		Attack() override;
	void					Charge();

private:
	void		Motion_change();
	void		Move_Frame();
	OBJSTATE		m_ePreState;
};