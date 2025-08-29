#pragma once
#include "Food.h"
class CBerry :
    public CFood
{
public:
	CBerry();
	virtual ~CBerry();

public:
	virtual		void		Initialize();
	virtual		void		Late_Update();
	virtual		void		Release();

	void	FoodUI();
};

