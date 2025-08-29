#include "stdafx.h"
#include "VirLine.h"

CVirLine::CVirLine()
{
}

CVirLine::~CVirLine()
{
}

void CVirLine::Initialize()
{
	m_LInfo.eType = VIRTICAL;			//타입 지정
}


void CVirLine::Release()
{
}

float CVirLine::CalcLine(float _fCriteria)
{
	//직선의 방정식으로 구한 X값을 반환(수직 라인이기때문에)
	float fReturnX = (m_LInfo.fSecond.fX - m_LInfo.fFirst.fX) / (m_LInfo.fSecond.fY - m_LInfo.fFirst.fY)
		* (_fCriteria - m_LInfo.fFirst.fY) + m_LInfo.fFirst.fX;

	return fReturnX;
}
