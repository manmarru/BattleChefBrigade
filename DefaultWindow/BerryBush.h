#pragma once
#include "Monster.h"
class CBerryBush :
    public CMonster
{
public:
	CBerryBush();
	virtual ~CBerryBush();

public:
	virtual		void		Initialize() override;
	virtual		int			Update() override;
	virtual		void		Late_Update() override;
	virtual		void		Render(HDC hDC) override;
	virtual		void		Release() override;

	virtual		void		Attacked(int _iInput) override;


private:
	bool		bScared;
	OBJSTATE		m_ePreState;
};

