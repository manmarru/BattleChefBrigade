#pragma once
#include "stdafx.h"
#include "Food.h"
#include "BmpMgr.h"
#include "ScrollMgr.h"

CFood::CFood()
{
    m_eStand = STAND_FALLING;
    m_fYSpeed = 0;   m_fXSpeed = 0;
    //m_bDead = false;
}

CFood::~CFood()
{
}

void CFood::Initialize()
{
}

int CFood::Update()
{
    
#pragma region 중력
    if (m_ePlace == ITEM_FIELD)
    {
        if (m_eStand != STAND_GROUND)
            m_fYSpeed += 0.2f;
        else if (m_eStand == STAND_GROUND)
            m_fYSpeed = 0.f;
    }
#pragma endregion

#pragma region X마찰
    m_fXSpeed *= 0.9f;
    if (abs(m_fXSpeed) < 0.1)
    {
        m_fXSpeed = 0.f;
    }
#pragma endregion
    m_tInfo.fY += m_fYSpeed;
    if (m_bDead == true)
        return OBJ_DEAD;
    Update_Rect();
    return 0;
}

void CFood::Late_Update()
{
}

void CFood::Render(HDC hDC)
{
    HDC hMemDC = CBmpMgr::Get_Instance()->Find_Image(m_pFrameKey);
    if (m_ePlace == ITEM_FIELD)
    {
        GdiTransparentBlt(hDC,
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
        GdiTransparentBlt(hDC,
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
    else
    {
        GdiTransparentBlt(hDC,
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

void CFood::Release()
{
}

void CFood::SmallRender(HDC _hDC)
{
    HDC hminiDC = NULL;
    for (int i = 0; i < 4; ++i)
    {
        switch (iShape[i % 2][i / 2])
        {
        case 0:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemRed1");
            break;
        case 1:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemGreen1");
            break;
        case 2:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemBlue1");
            break;
        case 3:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemRed2");
            break;
        case 4:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemGreen2");
            break;
        case 5:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemBlue2");
            break;
        case 6:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemRed3");
            break;
        case 7:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemGreen3");
            break;
        case 8:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemBlue3");
            break;
        default:
            continue;
        }
        if (hminiDC != NULL)
        {
            GdiTransparentBlt(_hDC, (int)m_tInfo.fX + 23 * ((i / 2) - 1)
                , (int)m_tInfo.fY + 23 * (i % 2 - 1)
                , 23, 23, hminiDC, 0, 0, 33, 33, RGB(214, 214, 214));
        }
    }
}

void CFood::FieldRender(HDC _hDC)
{
    HDC hminiDC = NULL;
    //아이템UI부분인데 좀 구리네
    //HDC hinfoDC = CBmpMgr::Get_Instance()->Find_Image(L"ITEMINFO");
    //GdiTransparentBlt(_hDC, (int)m_tInfo.fX, (int)m_tInfo.fY
    //    , 84, 116, hinfoDC, 0, 0, 84, 116, RGB(214, 214, 214));
    for (int i = 0; i < 4; ++i)
    {
        switch (iShape[i / 2][i % 2])
        {
        case 0:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemRed1");
            break;
        case 1:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemGreen1");
            break;
        case 2:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemBlue1");
            break;
        case 3:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemRed2");
            break;
        case 4:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemGreen2");
            break;
        case 5:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemBlue2");
            break;
        case 6:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemRed3");
            break;
        case 7:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemGreen3");
            break;
        case 8:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemBlue3");
            break;
        }
        if (hminiDC != NULL)
        {
            GdiTransparentBlt(_hDC, (int)m_tInfo.fX + 23 * ((i / 2) - 1)
                , (int)m_tInfo.fY + 23 * (i % 2 - 1)
                , 23, 23, hminiDC, 0, 0, 33, 33, RGB(214, 214, 214));
        }
    }
}

void CFood::IngredientRender(HDC _hDC, POINT _point)
{
    HDC hFoodDC = CBmpMgr::Get_Instance()->Find_Image(m_pFrameKey);
    GdiTransparentBlt(_hDC, 260 + _point.x * 110, 170 + _point.y * 110
        , m_tInfo.fCX, m_tInfo.fCY, hFoodDC, 0, 0, m_tInfo.fCX, m_tInfo.fCY
        , RGB(214, 214, 214));
    HDC hminiDC = NULL;
    for (int i = 0; i < 4; ++i)
    {
        switch (iShape[i % 2][i / 2])
        {
        case 0:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemRed1");
            break;
        case 1:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemGreen1");
            break;
        case 2:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemBlue1");
            break;
        case 3:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemRed2");
            break;
        case 4:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemGreen2");
            break;
        case 5:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemBlue2");
            break;
        case 6:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemRed3");
            break;
        case 7:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemGreen3");
            break;
        case 8:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemBlue3");
            break;
        default:
            continue;
        }
        if (hminiDC != NULL)
        {
            GdiTransparentBlt(_hDC, 283 + _point.x * 110 + 23 * ((i / 2)-1)
                , 183 + _point.y * 110 + 23 * ((i % 2) - 1)
                , 23, 23, hminiDC, 0, 0, 33, 33, RGB(214, 214, 214));
        }
    }
}

void CFood::DropRender(HDC _hDC, int _pot, int _DropPoint)
{
    HDC hminiDC = NULL;
    for (int i = 0; i < 4; ++i)
    {
        switch (iShape[i % 2][i / 2])
        {
        case 0:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemRed1");
            break;
        case 1:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemGreen1");
            break;
        case 2:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemBlue1");
            break;
        case 3:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemRed2");
            break;
        case 4:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemGreen2");
            break;
        case 5:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemBlue2");
            break;
        case 6:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemRed3");
            break;
        case 7:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemGreen3");
            break;
        case 8:
            hminiDC = CBmpMgr::Get_Instance()->Find_Image(L"smallGemBlue3");
            break;
        default:
            continue;
        }
        if (hminiDC != NULL)
        {
			GdiTransparentBlt(_hDC, 405 + _pot * 160 + 38 * (i / 2) + _DropPoint*38
				, 521 + 35 * (i % 2 - 1), 23, 23, hminiDC, 0, 0, 33, 33
				, RGB(214, 214, 214));
        }
    }
}
