#pragma once
#include "Stage.h"
class CTitle :
    public CStage
{
public:
	CTitle();
	virtual ~CTitle();

public:
	virtual void Initialize();
	virtual void Release();
	virtual void Update();
	virtual void Render(HDC _hDC);
	virtual void Late_Update();
	virtual void Enter() {}
};

