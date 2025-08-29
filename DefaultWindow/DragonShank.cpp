#include "stdafx.h"
#include "DragonShank.h"

#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"

CDragonShank::CDragonShank()
{
}

CDragonShank::~CDragonShank()
{
	Release();
}

void CDragonShank::Initialize()
{
    m_tInfo.fCX = 105;
    m_tInfo.fCY = 55;
    iShape[0][0] = 9;    iShape[0][1] = 9;
	iShape[1][0] = 3;    iShape[1][1] = 0;
    CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Dragon/dragonShank.bmp", L"DRAGONSHANK");
	m_pFrameKey = L"DRAGONSHANK";
	m_eObjID = OBJ_FOOD;
}

void CDragonShank::Late_Update()
{
}

void CDragonShank::Release()
{
	if (m_ePlace == ITEM_FIELD)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CDragonShank>::Create(0, 0, ITEM_FIELD));
	else if (m_ePlace == ITEM_INVENTORY)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CDragonShank>::Create(0, 0, ITEM_INVENTORY));
}

void CDragonShank::FoodUI()
{
}
