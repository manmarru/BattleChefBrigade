#pragma once
#include "stdafx.h"
#include "ArmadilloRibs.h"

#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"

CArmadilloRibs::CArmadilloRibs()
{
}

CArmadilloRibs::~CArmadilloRibs()
{
	Release();
}

void CArmadilloRibs::Initialize()
{
	m_tInfo.fCX = 97.f;
	m_tInfo.fCY = 57.f;
	iShape[0][0] = 9;	iShape[0][1] = 1;
	iShape[1][0] = 5;	iShape[1][1] = 2;
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/armadillo/armadilloRibs.bmp", L"ARMADILLORIBS");
	m_pFrameKey = L"ARMADILLORIBS";
	m_eObjID = OBJ_FOOD;
}

void CArmadilloRibs::Late_Update(){}

void CArmadilloRibs::Release()
{
	if (m_ePlace == ITEM_FIELD)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CArmadilloRibs>::Create(0, 0, m_ePlace));
	else if (m_ePlace == ITEM_INVENTORY)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CArmadilloRibs>::Create(0, 0, m_ePlace));
}

void CArmadilloRibs::FoodUI()
{
}
