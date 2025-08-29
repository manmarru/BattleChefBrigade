#include "stdafx.h"
#include "PlantStomach.h"

#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"

CPlantStomach::CPlantStomach()
{
}

CPlantStomach::~CPlantStomach()
{
	Release();
}

void CPlantStomach::Initialize()
{
	m_tInfo.fCX = 56;
	m_tInfo.fCY = 61;
	iShape[0][0] = 1;	iShape[0][1] = 1;
	iShape[1][0] = 0;	iShape[1][1] = 2;
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Plantbug/plantStomach.bmp", L"PLANTSTOMACH");
	m_pFrameKey = L"PLANTSTOMACH";
	m_eObjID = OBJ_FOOD;
}

void CPlantStomach::Late_Update()
{
}

void CPlantStomach::Release()
{
	if (m_ePlace == ITEM_FIELD)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CPlantStomach>::Create(0, 0, m_ePlace));
	else if (m_ePlace == ITEM_INVENTORY)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CPlantStomach>::Create(0, 0, m_ePlace));
}

void CPlantStomach::FoodUI()
{
}
