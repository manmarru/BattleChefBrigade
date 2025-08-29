#pragma once
#include "stdafx.h"
#include "Gem.h"
#include "BmpMgr.h"


CGem::CGem(int _Jamtype, int _y, int _x)
{
	iGemtype = _Jamtype;
	m_tinfo = { float(_x), float(_y), 0,0 };
	m_tFrame.iFrameStart = 0;
	m_tFrame.iMotion = 0;
	m_tFrame.iFrameEnd = 3;
	m_tFrame.dwSpeed = 100;
	m_tFrame.dwTime = GetTickCount();
}

CGem::CGem() {}//´õ¹Ì

CGem::~CGem() {}

void CGem::Initialize() { make_Framekey(); }

void CGem::Update() {}

void CGem::Late_Update()
{
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		m_tFrame.dwTime = GetTickCount();
		++m_tFrame.iFrameStart;
		if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
		{
			m_tFrame.iFrameStart = 0;
		}
	}
}

void CGem::Render(HDC _hDC)
{
	if (iGemtype == 9)
		return;
	HDC hJamDC = CBmpMgr::Get_Instance()->Find_Image(m_pFrameKey);
	if (m_tinfo.fX < 9)
	{
		GdiTransparentBlt(_hDC, 410 + 38 * m_tinfo.fX, 560 + 35 * m_tinfo.fY, 30, 30, hJamDC,
			m_tFrame.iFrameStart * m_tinfo.fCX, 0,
			m_tinfo.fCX, m_tinfo.fCY,
			RGB(214, 214, 214));
	}
	else
	{
		GdiTransparentBlt(_hDC, m_tinfo.fX - m_tinfo.fCX * 0.5
			, m_tinfo.fY - m_tinfo.fCY * 0.5, 30, 30, hJamDC,
			m_tFrame.iFrameStart * m_tinfo.fCX, 0,
			m_tinfo.fCX, m_tinfo.fCY,
			RGB(214, 214, 214));
	}
}

void CGem::Release(){}

void CGem::Render_Outro(HDC _hDC)
{
	HDC hJamDC = CBmpMgr::Get_Instance()->Find_Image(m_pFrameKey);
	GdiTransparentBlt(_hDC, 380 + 37 * m_tinfo.fX, 580 + 35 * m_tinfo.fY, 30, 30, hJamDC,
		m_tFrame.iFrameStart * m_tinfo.fCX, 0,
		m_tinfo.fCX, m_tinfo.fCY,
		RGB(214, 214, 214));
}

void CGem::make_Framekey()
{
	switch (iGemtype)
	{
	case 0:
		m_pFrameKey = L"lv1FIRE";
		m_tinfo.fCX = 58;
		m_tinfo.fCY = 63;
		break;
	case 1:
		m_pFrameKey = L"lv1EARTH";
		m_tinfo.fCX = 58;
		m_tinfo.fCY = 63;
		break;
	case 2:
		m_pFrameKey = L"lv1WATER";
		m_tinfo.fCX = 58;
		m_tinfo.fCY = 63;
		break;

	case 3:
		m_pFrameKey = L"lv2FIRE";
		m_tinfo.fCX = 100;
		m_tinfo.fCY = 100;
		break;
	case 4:
		m_pFrameKey = L"lv2EARTH";
		m_tinfo.fCX = 100;
		m_tinfo.fCY = 100;
		break;
	case 5:
		m_pFrameKey = L"lv2WATER";
		m_tinfo.fCX = 100;
		m_tinfo.fCY = 100;
		break;

	case 6:
		m_pFrameKey = L"lv3FIRE";
		m_tinfo.fCX = 100;
		m_tinfo.fCY = 112;
		break;
	case 7:
		m_pFrameKey = L"lv3EARTH";
		m_tinfo.fCX = 100;
		m_tinfo.fCY = 100;
		break;
	case 8:
		m_pFrameKey = L"lv3WATER";
		m_tinfo.fCX = 100;
		m_tinfo.fCY = 100;
		break;
	default:
		break;
	}
	return;
}
