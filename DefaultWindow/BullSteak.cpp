#include "stdafx.h"
#include "BullSteak.h"

#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"

CBullSteak::CBullSteak()
{
}

CBullSteak::~CBullSteak()
{
	Release();
}

void CBullSteak::Initialize()
{
	m_tInfo.fCX = 85;
	m_tInfo.fCY = 53;
	iShape[0][0] = 9;	iShape[0][1] = 9;
	iShape[1][0] = 0;	iShape[1][1] = 0;
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Bauren/bullSteak.bmp", L"BULLSTEAK");
	m_pFrameKey = L"BULLSTEAK";
	m_eObjID = OBJ_FOOD;
}

void CBullSteak::Late_Update()
{
}

void CBullSteak::Release()
{
	if (m_ePlace == ITEM_FIELD)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CBullSteak>::Create(0, 0, m_ePlace));
	else if (m_ePlace == ITEM_INVENTORY)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CBullSteak>::Create(0, 0, m_ePlace));
}

void CBullSteak::FoodUI()
{
}
