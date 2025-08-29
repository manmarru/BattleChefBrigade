#pragma once
#include "Food.h"
class CPlantWing :
    public CFood
{
public:
	CPlantWing();
	virtual ~CPlantWing();
public:
	virtual		void		Initialize();
	virtual		void		Late_Update();
	virtual		void		Release();

	void	FoodUI();
};



