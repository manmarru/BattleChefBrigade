#pragma once
#include "Food.h"
class CArmadilloHeart :
    public CFood
{
public:
	CArmadilloHeart();
	virtual ~CArmadilloHeart();

public:
	virtual		void		Initialize();
	virtual		void		Late_Update();
	virtual		void		Release();

	void	FoodUI();
};

