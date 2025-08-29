#pragma once
#include "Monster.h"
class CDragon :
    public CMonster
{
public:
	CDragon();
	virtual ~CDragon();

public:
	virtual		void		Initialize() override;
	virtual		int			Update() override;
	virtual		void		Late_Update() override;
	virtual		void		Render(HDC hDC) override;
	virtual		void		Release() override;

	virtual		void		Attack() override;

private:
	void		Motion_change();
	void		Move_Frame();
	OBJSTATE		m_ePreState;
};

