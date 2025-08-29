#pragma once
#include "Line.h"

class CVirLine : public CLine
{
public :
	CVirLine();
	~CVirLine();

public :
	void Initialize();
	virtual void Release();

	virtual float CalcLine(float _fCriteria);		//직선의 방정식에 따른 값 반환
};
