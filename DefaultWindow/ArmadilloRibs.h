#pragma once
#include "Food.h"
class CArmadilloRibs :
    public CFood
{
public:
	CArmadilloRibs();
	virtual ~CArmadilloRibs();

public:
	virtual		void		Initialize();
	virtual		void		Late_Update();
	virtual		void		Release();

	void	FoodUI();
};

