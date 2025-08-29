#pragma once
#include "Food.h"
class CArmadilloLiver :
    public CFood
{
public:
	CArmadilloLiver();
	virtual ~CArmadilloLiver();

public:
	virtual		void		Initialize();
	virtual		void		Late_Update();
	virtual		void		Release();

	void	FoodUI();
};

