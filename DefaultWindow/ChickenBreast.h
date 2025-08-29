#pragma once
#include "Food.h"
class CChickenBreast :
    public CFood
{
public:
	CChickenBreast();
	virtual ~CChickenBreast();

public:
	virtual		void		Initialize();
	virtual		void		Late_Update();
	virtual		void		Release();

	void	FoodUI();
};

