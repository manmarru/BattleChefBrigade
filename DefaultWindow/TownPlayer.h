#pragma once
#include "Obj.h"
class CTownPlayer :
    public CObj
{
public:
    CTownPlayer();
    virtual ~CTownPlayer();

public:
	virtual		void		Initialize();
	virtual		int			Update();
	virtual		void		Late_Update();
	virtual		void		Render(HDC _hDC);
	virtual		void		Release();


private:
	OBJSTATE m_ePrestate;
};

