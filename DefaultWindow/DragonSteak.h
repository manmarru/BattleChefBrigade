#pragma once
#include "Food.h"
class CDragonSteak :
    public CFood
{
public:
	CDragonSteak();
	virtual ~CDragonSteak();

public:
	virtual		void		Initialize();
	virtual		void		Late_Update();
	virtual		void		Release();

	void	FoodUI();
	
};


