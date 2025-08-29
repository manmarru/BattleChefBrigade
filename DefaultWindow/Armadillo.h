#pragma once
#include "Monster.h"
class CArmadillo :
    public CMonster
{
public:
	CArmadillo();
	virtual ~CArmadillo();


public:
	virtual		void		Initialize() override;
	virtual		int			Update() override;
	virtual		void		Late_Update() override;
	virtual		void		Render(HDC hDC) override;
	virtual		void		Release() override;

	virtual		void		Attack() override;
	virtual		void		follow();
				void		Spin();
	virtual		void		Attacked(int _iInput) override;

private:
	void		Motion_change();
	void		Move_Frame();
	OBJSTATE		m_ePreState;
};

