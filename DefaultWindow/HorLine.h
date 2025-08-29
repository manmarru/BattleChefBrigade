#pragma once
#include "Line.h"

class CHorLine : public CLine
{
public :
	CHorLine();
	virtual ~CHorLine();

public :
	void Initialize();
	virtual void Release();

	virtual float CalcLine(float _fCriteria);		//직선의 방정식에 따른 값 반환



};

