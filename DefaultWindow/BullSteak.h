#pragma once
#include "Food.h"
class CBullSteak :
    public CFood
{
public:
	CBullSteak();
	virtual ~CBullSteak();

public:
	virtual		void		Initialize();
	virtual		void		Late_Update();
	virtual		void		Release();

	void	FoodUI();
};

