#pragma once
#include "Obj.h"
class CAttack :
    public CObj
{
public:
	CAttack();
	~CAttack();

	virtual		void		Initialize();
	virtual		int			Update();
	virtual		void		Late_Update();
	virtual		void		Render(HDC hDC);
	virtual		void		Release();


	OBJSTATE m_ePreState;
};

