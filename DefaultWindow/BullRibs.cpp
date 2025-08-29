#pragma once
#include "stdafx.h"
#include "BullRibs.h"

#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "AbstractFactory.h"

CBullRibs::CBullRibs()
{
}

CBullRibs::~CBullRibs()
{
	Release();
}

void CBullRibs::Initialize()
{
	m_tInfo.fCX = 102.f;
	m_tInfo.fCY = 78.f;
	iShape[0][0] = 9;	iShape[0][1] = 1;
	iShape[1][0] = 0;	iShape[1][1] = 0;
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Bauren/bullRibs.bmp", L"BULLRIBS");
	m_pFrameKey = L"BULLRIBS";
	m_eObjID = OBJ_FOOD;
}

void CBullRibs::Late_Update(){}

void CBullRibs::Release()
{
	if (m_ePlace == ITEM_FIELD)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CBullRibs>::Create(0, 0, m_ePlace));
	else if (m_ePlace == ITEM_INVENTORY)
		CUIMgr::Get_Instance()->Take_Food(CAbstractFactory<CBullRibs>::Create(0, 0, m_ePlace));
}

void CBullRibs::FoodUI()
{
}
