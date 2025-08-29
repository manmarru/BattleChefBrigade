#pragma once
#include "stdafx.h"
#include "ChickenBreast.h"

#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"
CChickenBreast::CChickenBreast()
{
}

CChickenBreast::~CChickenBreast()
{

    Release();
}

void CChickenBreast::Initialize()
{
    m_tInfo.fCX = 75;
    m_tInfo.fCY = 46;
    iShape[0][0] = 9;    iShape[0][1] = 9;    iShape[1][0] = 2;    iShape[1][1] = 2;
    CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Cheepchi/chickenBreast.bmp", L"CHICKENBREST");
    m_pFrameKey = L"CHICKENBREST";
    m_eObjID = OBJ_FOOD;
}

void CChickenBreast::Late_Update()
{
}

void CChickenBreast::Release()
{
    if (m_ePlace == ITEM_FIELD)
        CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CChickenBreast>::Create(0, 0, m_ePlace));
    else if (m_ePlace == ITEM_INVENTORY)
        CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CChickenBreast>::Create(0, 0, m_ePlace));
}

void CChickenBreast::FoodUI()
{
}
