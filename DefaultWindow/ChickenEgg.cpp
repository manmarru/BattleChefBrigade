#include "stdafx.h"
#include "ChickenEgg.h"

#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"
CChickenEgg::CChickenEgg()
{
}

CChickenEgg::~CChickenEgg()
{
    Release();
}

void CChickenEgg::Initialize()
{
    m_tInfo.fCX = 50;
    m_tInfo.fCY = 50;
    iShape[0][0] = 9;    iShape[0][1] = 2;
    iShape[1][0] = 2;    iShape[1][1] = 1;
    CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Cheepchi/chickenEgg.bmp", L"CHICKENEGG");
    m_pFrameKey = L"CHICKENEGG";
    m_eObjID = OBJ_FOOD;
}

void CChickenEgg::Late_Update()
{
}

void CChickenEgg::Release()
{
    if (m_ePlace == ITEM_FIELD)
        CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CChickenEgg>::Create(0, 0, m_ePlace));
    else if (m_ePlace == ITEM_INVENTORY)
        CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CChickenEgg>::Create(0, 0, m_ePlace));
} 

void CChickenEgg::FoodUI()
{
}
