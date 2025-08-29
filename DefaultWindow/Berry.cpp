#include "stdafx.h"
#include "Berry.h"

#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"

CBerry::CBerry()
{
}

CBerry::~CBerry()
{
	Release();
}

void CBerry::Initialize()
{
    m_tInfo.fCX = 44;
    m_tInfo.fCY = 60;
    iShape[0][0] = 1;    iShape[0][1] = 9;    iShape[1][0] = 2;    iShape[1][1] = 9;
    CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/BerryBush/berry.bmp", L"BERRY");
    m_pFrameKey = L"BERRY";
    m_eObjID = OBJ_FOOD;
}


void CBerry::Late_Update()
{
}

void CBerry::Release()
{
    if (m_ePlace == ITEM_FIELD)
        CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CBerry>::Create(0, 0, m_ePlace));
    else if (m_ePlace == ITEM_INVENTORY)
        CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CBerry>::Create(0, 0, m_ePlace));
}

void CBerry::FoodUI()
{
}
