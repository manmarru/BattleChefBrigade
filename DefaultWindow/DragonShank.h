#pragma once
#include "Food.h"
class CDragonShank :
    public CFood
{
public:
	CDragonShank();
	virtual ~CDragonShank();

public:
	virtual		void		Initialize();
	virtual		void		Late_Update();
	virtual		void		Release();

	void	FoodUI();
};