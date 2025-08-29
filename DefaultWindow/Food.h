#pragma once
#include "Obj.h"
class CFood :
    public CObj
{
public:
	CFood();
	~CFood();

	virtual		void		Initialize();
	virtual		int			Update();
	virtual		void		Late_Update();
	virtual		void		Render(HDC hDC);
	virtual		void		Release();
	void					SmallRender(HDC _hDC);
	void					FieldRender(HDC _hDC);
	void					IngredientRender(HDC _hDC, POINT _point);
	void					DropRender(HDC _hDC, int _pot, int _DropPoint);

	ITEMPLACE				get_Place() { return m_ePlace; }
	void					set_Place(ITEMPLACE _PLACE) { m_ePlace = _PLACE; }
	int						get_shape(int _y, int _x) { return iShape[_y][_x]; }

protected:
	int iShape[2][2];//RGB
	ITEMPLACE m_ePlace;
};

