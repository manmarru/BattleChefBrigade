#include "stdafx.h"
#include "PlantWing.h"

#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"

CPlantWing::CPlantWing()
{
}

CPlantWing::~CPlantWing()
{
	Release();
}

void CPlantWing::Initialize()
{
	m_tInfo.fCX = 78;
	m_tInfo.fCY = 41;
	iShape[0][0] = 9;	iShape[0][1] = 9;
	iShape[1][0] = 1;	iShape[1][1] = 1;
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Plantbug/plantWing.bmp", L"PLANTWING");
	m_pFrameKey = L"PLANTWING";
	m_eObjID = OBJ_FOOD;
}

void CPlantWing::Late_Update()
{
}

void CPlantWing::Release()
{
	if (m_ePlace == ITEM_FIELD)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CPlantWing>::Create(0, 0, m_ePlace));
	else if (m_ePlace == ITEM_INVENTORY)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CPlantWing>::Create(0, 0, m_ePlace));
}

void CPlantWing::FoodUI()
{
}
