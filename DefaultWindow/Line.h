#pragma once
#include "Define.h"

class CLine
{
public :
	CLine();
	virtual ~CLine();
	//생성시 Set_Line_Info 호출해야 함,

public :
	virtual void Initialize()PURE;
	void Render(HDC _hDC);
	virtual void Release();

	//셋함수
	void Set_Line_Info(fPOINT _fpFirst, fPOINT _fpSecond)			//선의 두 점 지정
	{
		m_LInfo.fFirst = _fpFirst; m_LInfo.fSecond = _fpSecond;

		float m_fDotDisX = m_LInfo.fFirst.fX - m_LInfo.fSecond.fX;
		float m_fDotDisY = m_LInfo.fFirst.fY - m_LInfo.fSecond.fY;

		m_fTheta = (float)atan(m_fDotDisX / m_fDotDisY);				//밑변,높이로 구한 세타 값 저장,
	}
	

	//겟함수
	LineInfo Get_LineInfo() { return m_LInfo; };	//선 정보

	virtual float CalcLine(float _fCriteria)PURE;	//각 라인의 식에 맞는 값 반환을 위한 순수가상함수


protected :
	LineInfo m_LInfo;		//선의 두 점 위치정보 + Type정보 구조체
	float m_fTheta;			//계산할때 필요한 각도 세타


};

