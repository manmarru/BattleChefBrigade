#pragma once
#include "Stage.h"

class CBrigadeTown :
    public CStage
{
public:
	CBrigadeTown();
	virtual ~CBrigadeTown();

public:
	virtual void Initialize();
	virtual void Release();
	virtual void Update();
	virtual void Render(HDC _hDC);
	virtual void Late_Update();
	virtual void Enter();

	void		 key_input();
private:
	CObj* Mina;
	float m_fScrollx;
	bool bTutorial;
};

 