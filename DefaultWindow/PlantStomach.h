#pragma once
#include "Food.h"
class CPlantStomach :
    public CFood
{
public:
    CPlantStomach();
    virtual ~CPlantStomach();

public:
	virtual		void		Initialize();
	virtual		void		Late_Update();
	virtual		void		Release();

	void	FoodUI();

};

