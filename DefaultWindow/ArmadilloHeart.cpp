#include "stdafx.h"
#include "ArmadilloHeart.h"

#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"

CArmadilloHeart::CArmadilloHeart()
{
}

CArmadilloHeart::~CArmadilloHeart()
{
	Release();
}

void CArmadilloHeart::Initialize()
{
	m_tInfo.fCX = 76.f;
	m_tInfo.fCY = 55.f;
	iShape[0][0] = 9;	iShape[0][1] = 9;
	iShape[1][0] = 5;	iShape[1][1] = 5;
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/armadillo/armadilloHeart.bmp", L"ARMADILLOHEART");
	m_pFrameKey = L"ARMADILLOHEART";
	m_eObjID = OBJ_FOOD;
}

void CArmadilloHeart::Late_Update() {}

void CArmadilloHeart::Release()
{
	if (m_ePlace == ITEM_FIELD)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CArmadilloHeart>::Create(0, 0, m_ePlace));
	else if (m_ePlace == ITEM_INVENTORY)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CArmadilloHeart>::Create(0, 0, m_ePlace));
}

void CArmadilloHeart::FoodUI()
{
}
