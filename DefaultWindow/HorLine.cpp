#include "stdafx.h"
#include "HorLine.h"

CHorLine::CHorLine()
{
}

CHorLine::~CHorLine()
{
}

void CHorLine::Initialize()
{
	m_LInfo.eType = HORIZONTAL;			//타입 지정
}

void CHorLine::Release()
{
}

float CHorLine::CalcLine(float _fCriteria)
{
	//직선의 방정식으로 구한 Y값을 반환(수평 라인이기때문에)
	float fReturnY = (m_LInfo.fSecond.fY - m_LInfo.fFirst.fY) / (m_LInfo.fSecond.fX - m_LInfo.fFirst.fX)
		* (_fCriteria - m_LInfo.fFirst.fX) + m_LInfo.fFirst.fY;

	return fReturnY;
}
