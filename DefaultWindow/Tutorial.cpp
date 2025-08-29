#include "stdafx.h"
#include "Tutorial.h"


#include "ObjMgr.h"
#include "ScrollMgr.h"
#include "CollisionMgr.h"
#include "AbstractFactory.h"
#include "LineMgr.h"
#include "BmpMgr.h"
#include "KeyMgr.h"
#include "UIMgr.h"

#include "Dragon.h"
#include "DragonHeart.h"
#include "Cheepchi.h"
#include "BerryBush.h"

#include "Line.h"
#include "Player.h"

#include "SoundMgr.h"

CTutorial::CTutorial() : m_pClockAngle(nullptr)
{
}

CTutorial::~CTutorial()
{
}

void CTutorial::Initialize()
{
	

	m_iNumber = 0;
	m_pClockAngle = CUIMgr::Get_Instance()->get_clockangle();
	CScrollMgr::Get_Instance()->Set_WorldPointX(0.f, 1920.f);
	CScrollMgr::Get_Instance()->Set_WorldPointY(0.f, 1080.f);

	CLineMgr::Get_Instance()->Load_Line(L"../Data/forest.dat");
#pragma region 땅

	CLineMgr::Get_Instance()->Create_Line({ 300,WINCY - 100 }, { 1700 ,WINCY - 100 }, HORIZONTAL);
	CLineMgr::Get_Instance()->Create_Line({ 300,WINCY }, { 300,WINCY - 500 }, VIRTICAL);
#pragma endregion

	static_cast<CPlayer*>(CObjMgr::Get_Instance()->Get_Player())->SetStageNum(m_iNumber);
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/windyVillageField.bmp", L"Tutorial");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/windyVillageField.bmp", L"Tutorial2");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/forest.bmp", L"FOREST");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/forest.bmp", L"FOREST2");

#pragma region 테스트 몬스터

	ObjMgr->Add_Object(OBJ_MONSTER, CAbstractFactory<CCheepchi>::Create(1140, 650));
	CObjMgr::Get_Instance()->Get_MonsterList().back()->Set_Target(CObjMgr::Get_Instance()->Get_Player());
	ObjMgr->Add_Object(OBJ_MONSTER, CAbstractFactory<CBerryBush>::Create(1000, 650));
	//ObjMgr->Add_Object(OBJ_MONSTER, CAbstractFactory<CDragon>::Create(1140, 584));
	//CObjMgr::Get_Instance()->Get_MonsterList().back()->Set_Target(CObjMgr::Get_Instance()->Get_Player());
#pragma endregion

#pragma region 가방테스트

	//CUIMgr::Get_Instance()->Take_Food(new CDragonHeart);
#pragma endregion

}

void CTutorial::Enter()
{
	m_iNumber = 0;



	CScrollMgr::Get_Instance()->Set_WorldPointX(0.f, 1920.f);
	CScrollMgr::Get_Instance()->Set_WorldPointY(0.f, 1080.f);

}


void CTutorial::Update()
{
	
	ObjMgr->Update();

	for (auto iter : CLineMgr::Get_Instance()->Get_LineList())
	{
		if (iter->Get_LineInfo().eType == HORIZONTAL) 
			CCollisionMgr::Collision_HorizontalLine(ObjMgr->Get_Player(), iter);
		else if (iter->Get_LineInfo().eType == VIRTICAL) 
			CCollisionMgr::Collision_VarticleLine(ObjMgr->Get_Player(), iter);
	}
	CScrollMgr::Get_Instance()->Update();
	CUIMgr::Get_Instance()->Update();

}

void CTutorial::Late_Update()
{
	ObjMgr->Late_Update();
	CUIMgr::Get_Instance()->Late_Update();
}

void CTutorial::Render(HDC _hDC)
{
	HDC hBackDC = CBmpMgr::Get_Instance()->Find_Image(L"Tutorial");
	HDC hScreenDC = CBmpMgr::Get_Instance()->Find_Image(L"Tutorial2");


	BitBlt(hBackDC, CScrollMgr::Get_Instance()->Get_ScrollX(), CScrollMgr::Get_Instance()->Get_ScrollY()
		, WINCX - CScrollMgr::Get_Instance()->Get_ScrollX(), WINCY - CScrollMgr::Get_Instance()->Get_ScrollY(), hScreenDC, 0, 0, SRCCOPY);
	ObjMgr->Render(hBackDC);
	
	CLineMgr::Get_Instance()->Render(hBackDC);

	CUIMgr::Get_Instance()->Render_Clock(hBackDC); // UI니까 제일 위에
	CUIMgr::Get_Instance()->Render_Baggage(hBackDC);
	BitBlt(_hDC, 0, 0, WINCX, WINCY, hBackDC, 0, 0, SRCCOPY);

#pragma region 디버깅


	TCHAR szscroll[32] = L"";
	swprintf_s(szscroll, L"%f, %f ", CScrollMgr::Get_Instance()->Get_ScrollX(), CScrollMgr::Get_Instance()->Get_ScrollY());
	TextOut(_hDC, 0,300, szscroll, lstrlen(szscroll));
#pragma endregion
}

void CTutorial::Release()
{
}

