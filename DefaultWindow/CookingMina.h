#pragma once
#include "Obj.h"
class CCookingMina :
    public CObj
{
public:
	CCookingMina();
	virtual ~CCookingMina();

public:
	virtual		void		Initialize();
	virtual		int			Update();
	virtual		void		Late_Update();
	virtual		void		Render(HDC _hDC);
	virtual		void		Release();


private:
	OBJSTATE m_ePrestate;
};

