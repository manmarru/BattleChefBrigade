#pragma once
#include "Food.h"
class CChickenEgg :
    public CFood
{
public:
	CChickenEgg();
	virtual ~CChickenEgg();

public:
	virtual		void		Initialize();
	virtual		void		Late_Update();
	virtual		void		Release();

	void	FoodUI();
};
