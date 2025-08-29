#pragma once
#include "stdafx.h"
#include "DragonHeart.h"

#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"

CDragonHeart::CDragonHeart()
{
}

CDragonHeart::~CDragonHeart()
{
	Release();
}

void CDragonHeart::Initialize()
{
    m_tInfo.fCX = 47;
    m_tInfo.fCY = 54;
    iShape[0][0] = 9;    iShape[0][1] = 9;    iShape[1][0] = 3;    iShape[1][1] = 3;
    CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Dragon/dragonHeart.bmp", L"DRAGONHEART");
    m_pFrameKey = L"DRAGONHEART";
	m_eObjID = OBJ_FOOD;
}

void CDragonHeart::Late_Update()
{
}

void CDragonHeart::Render(HDC _hDC)
{
    HDC hMemDC = CBmpMgr::Get_Instance()->Find_Image(L"DRAGONHEART");
    if (m_ePlace == ITEM_FIELD)
    {
        GdiTransparentBlt(_hDC,
            (int)m_tRect.left + CScrollMgr::Get_Instance()->Get_ScrollX(),
            (int)m_tRect.top + CScrollMgr::Get_Instance()->Get_ScrollY(),
            (int)m_tInfo.fCX,
            (int)m_tInfo.fCY,
            hMemDC,
            0, 0,
            (int)m_tInfo.fCX,
            (int)m_tInfo.fCY,
            RGB(214, 214, 214));
    }
    else if (m_ePlace == ITEM_STORAGE)
    {
        GdiTransparentBlt(_hDC,
            (int)m_tRect.left + 20,
            (int)m_tRect.top,
            (int)m_tInfo.fCX,
            (int)m_tInfo.fCY,
            hMemDC,
            0, 0,
            (int)m_tInfo.fCX,
            (int)m_tInfo.fCY,
            RGB(214, 214, 214));
    }
    else
    {
        GdiTransparentBlt(_hDC,
            (int)m_tRect.left,
            (int)m_tRect.top,
            (int)m_tInfo.fCX,
            (int)m_tInfo.fCY,
            hMemDC,
            0, 0,
            (int)m_tInfo.fCX,
            (int)m_tInfo.fCY,
            RGB(214, 214, 214));
    }
}

void CDragonHeart::Release()
{
    if (m_ePlace == ITEM_FIELD)
	    CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CDragonHeart>::Create(0, 0, m_ePlace)); // PLACE_FIELD -> inventory에 저장함
    else if(m_ePlace == ITEM_INVENTORY)
        CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CDragonHeart>::Create(0, 0, m_ePlace));
}

void CDragonHeart::FoodUI()
{
}
