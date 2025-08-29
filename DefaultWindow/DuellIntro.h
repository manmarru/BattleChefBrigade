#pragma once
#include "Stage.h"
class CDuellIntro :
    public CStage
{
public:
    CDuellIntro();
    virtual ~CDuellIntro();

public:
	virtual void Initialize();
	virtual void Release();
	virtual void Update();
	virtual void Render(HDC _hDC);
	virtual void Late_Update();
	virtual void Enter();

	void		 key_input();

private:
	int iScrept;
};

