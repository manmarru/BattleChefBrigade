#include "stdafx.h"
#include "ArmadilloLiver.h"

#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"
CArmadilloLiver::CArmadilloLiver()
{
}

CArmadilloLiver::~CArmadilloLiver()
{
	Release();
}

void CArmadilloLiver::Initialize()
{
	m_tInfo.fCX = 90.f;
	m_tInfo.fCY = 36.f;
	iShape[0][0] = 9;	iShape[0][1] = 9;
	iShape[1][0] = 2;	iShape[1][1] = 2;
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/armadillo/armadilloLiver.bmp", L"ARMADILLOLIVER");
	m_pFrameKey = L"ARMADILLOLIVER";
	m_eObjID = OBJ_FOOD;
}

void CArmadilloLiver::Late_Update() {}

void CArmadilloLiver::Release()
{
	if (m_ePlace == ITEM_FIELD)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CArmadilloLiver>::Create(0, 0, m_ePlace));
	else if (m_ePlace == ITEM_INVENTORY)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CArmadilloLiver>::Create(0, 0, m_ePlace));
}

void CArmadilloLiver::FoodUI()
{
}
