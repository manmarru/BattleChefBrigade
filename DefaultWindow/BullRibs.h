#pragma once
#include "Food.h"
class CBullRibs :
    public CFood
{
public:
	CBullRibs();
	virtual ~CBullRibs();

public:
	virtual		void		Initialize();
	virtual		void		Late_Update();
	virtual		void		Release();

	void	FoodUI();
};



