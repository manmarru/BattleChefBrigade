#pragma once
#include "stdafx.h"
#include "DragonSteak.h"

#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"

CDragonSteak::CDragonSteak()
{
}

CDragonSteak::~CDragonSteak()
{
    Release();
}

void CDragonSteak::Initialize()
{
    m_tInfo.fCX = 74;
	m_tInfo.fCY = 60;
    iShape[0][0] = 0;    iShape[0][1] = 9;    iShape[1][0] = 1;    iShape[1][1] = 0;
    CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Dragon/dragonSteak.bmp", L"DRAGONSTEAK");
	m_pFrameKey = L"DRAGONSTEAK";
	m_eObjID = OBJ_FOOD;
    m_ePlace = ITEM_FIELD;
}

void CDragonSteak::Late_Update()
{
}

void CDragonSteak::Release()
{
    if (m_ePlace == ITEM_FIELD)
        CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CDragonSteak>::Create(0, 0, ITEM_FIELD));
    else if (m_ePlace == ITEM_INVENTORY)
        CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CDragonSteak>::Create(0, 0, ITEM_INVENTORY));
}

void CDragonSteak::FoodUI()
{
}
