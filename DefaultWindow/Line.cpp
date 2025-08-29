#include "stdafx.h"
#include "Line.h"
#include "HorLine.h"
#include "ScrollMgr.h"

CLine::CLine() : m_fTheta(0.f)
{
	ZeroMemory(&m_LInfo, sizeof(m_LInfo));
}

CLine::~CLine()
{
	Release();
}

void CLine::Render(HDC _hDC)
{
	//ÁÂÇ¥ + ½ºÅ©·Ñ°ª¿¡ ¼± ±ß±â
	MoveToEx(_hDC, m_LInfo.fFirst.fX + CScrollMgr::Get_Instance()->Get_ScrollX() , m_LInfo.fFirst.fY + CScrollMgr::Get_Instance()->Get_ScrollY(), nullptr);
	LineTo(_hDC, m_LInfo.fSecond.fX + CScrollMgr::Get_Instance()->Get_ScrollX(), m_LInfo.fSecond.fY + CScrollMgr::Get_Instance()->Get_ScrollY());
}

void CLine::Release()
{
}

