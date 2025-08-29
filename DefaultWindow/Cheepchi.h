#pragma once
#include "Monster.h"
class CCheepchi :
    public CMonster
{
public:
	CCheepchi();
	virtual ~CCheepchi();

public:
	virtual		void		Initialize() override;
	virtual		int			Update() override;
	virtual		void		Late_Update() override;
	virtual		void		Render(HDC hDC) override;
	virtual		void		Release() override;

	virtual		void		Attacked(int _iInput) override;
	void					FollowTarget();
	void					Running_away();
	
private:
	void		Motion_change();
	void		Move_Frame();

	OBJSTATE		m_ePreState;
};