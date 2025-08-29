#pragma once
#include "Food.h"
class CDragonHeart :
    public CFood
{
public:
    CDragonHeart();
    virtual ~CDragonHeart();

public:
	virtual		void		Initialize();
	virtual		void		Late_Update();
	virtual		void		Render(HDC _hDC); //얜 크기조정해야돼서 랜더함수 따로 상속받음
	virtual		void		Release();

	void	FoodUI();
};

