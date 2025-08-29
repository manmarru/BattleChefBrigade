#include "stdafx.h"
#include "Forest.h"

#include "ObjMgr.h"
#include "ScrollMgr.h"
#include "CollisionMgr.h"
#include "AbstractFactory.h"
#include "LineMgr.h"
#include "BmpMgr.h"
#include "KeyMgr.h"
#include "UIMgr.h"
#include "SoundMgr.h"
#include "SceneMgr.h"

#include "Bauren.h"
#include "Dragon.h"
#include "Cheepchi.h"
#include "BerryBush.h"
#include "Plantbug.h"
#include "Armadillo.h"

#include "Line.h"
#include "Player.h"

CForest::CForest() : m_pClockAngle(nullptr)
{	
}

CForest::~CForest()
{
}

void CForest::Initialize()
{
	m_iNumber = 0;
	m_pClockAngle = CUIMgr::Get_Instance()->get_clockangle();
	CScrollMgr::Get_Instance()->Set_WorldPointX(0.f, 3700.f);
	CScrollMgr::Get_Instance()->Set_WorldPointY(0.f, 950.f);
	

	ObjMgr->Get_Player()->Set_Info({ 4000, 800, 161.f, 237.f });
	static_cast<CPlayer*>(CObjMgr::Get_Instance()->Get_Player())->SetStageNum(m_iNumber);
	/*CScrollMgr::Get_Instance()->Set_DelayX(ObjMgr->Get_Player()->Get_Info().fX);
	CScrollMgr::Get_Instance()->Set_DelayY(ObjMgr->Get_Player()->Get_Info().fY);*/

	CLineMgr::Get_Instance()->Load_Line(L"../Data/forest.dat");


	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/forest.bmp", L"FOREST");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/forest.bmp", L"FOREST2");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/forestBackgroundLeafFill.bmp", L"FORESTLEAF");



#pragma region 몬스터배치
	ObjMgr->Add_Object(OBJ_MONSTER, CAbstractFactory<CBauren>::Create(2000, 100));
	CObjMgr::Get_Instance()->Get_MonsterList().back()->Set_Target(CObjMgr::Get_Instance()->Get_Player());

	ObjMgr->Add_Object(OBJ_MONSTER, CAbstractFactory<CCheepchi>::Create(2729, 90));
	CObjMgr::Get_Instance()->Get_MonsterList().back()->Set_Target(CObjMgr::Get_Instance()->Get_Player());
	ObjMgr->Add_Object(OBJ_MONSTER, CAbstractFactory<CCheepchi>::Create(2529, 90));
	CObjMgr::Get_Instance()->Get_MonsterList().back()->Set_Target(CObjMgr::Get_Instance()->Get_Player());

	ObjMgr->Add_Object(OBJ_MONSTER, CAbstractFactory<CArmadillo>::Create(2729, 600));
	CObjMgr::Get_Instance()->Get_MonsterList().back()->Set_Target(CObjMgr::Get_Instance()->Get_Player());

	ObjMgr->Add_Object(OBJ_MONSTER, CAbstractFactory<CPlantbug>::Create(3736, 500));
	CObjMgr::Get_Instance()->Get_MonsterList().back()->Set_Target(CObjMgr::Get_Instance()->Get_Player());
	ObjMgr->Add_Object(OBJ_MONSTER, CAbstractFactory<CPlantbug>::Create(3536, 500));
	CObjMgr::Get_Instance()->Get_MonsterList().back()->Set_Target(CObjMgr::Get_Instance()->Get_Player());

	ObjMgr->Add_Object(OBJ_MONSTER, CAbstractFactory<CBerryBush>::Create(4000, 966)); //베리는 공격 안해!

	ObjMgr->Add_Object(OBJ_MONSTER, CAbstractFactory<CDragon>::Create(1140, 584));
	CObjMgr::Get_Instance()->Get_MonsterList().back()->Set_Target(CObjMgr::Get_Instance()->Get_Player());
#pragma endregion


}

void CForest::Enter()
{
	CScrollMgr::Get_Instance()->Set_WorldPointX(0.f, 3700.f);
	CScrollMgr::Get_Instance()->Set_WorldPointY(0.f, 950.f);

	ObjMgr->Get_Player()->Set_Info({ 4000, 800, 161.f, 237.f });
	static_cast<CPlayer*>(CObjMgr::Get_Instance()->Get_Player())->SetStageNum(m_iNumber);

	CLineMgr::Get_Instance()->Load_Line(L"../Data/forest.dat");
}

void CForest::Update()
{
	if (*CUIMgr::Get_Instance()->get_clockangle() > 270.f)
		CSceneMgr::Get_Instance()->Scene_Change(SC_DUELLOUTRO);

	if (ObjMgr->Get_Player()->Get_Info().fX >= 4600)
	{
		CObjMgr::Get_Instance()->Get_Player()->Set_State(OBJSTATE_IDLE);
		CObjMgr::Get_Instance()->Get_Player()->Set_YSpeed(0);
		CObjMgr::Get_Instance()->Get_Player()->Set_XSpeed(0);
		CSceneMgr::Get_Instance()->Scene_Change(SC_COOKING);
	}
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

void CForest::Late_Update()
{
	ObjMgr->Late_Update();
	CUIMgr::Get_Instance()->Late_Update();
}

void CForest::Render(HDC _hDC)
{

	HDC hBackDC = CBmpMgr::Get_Instance()->Find_Image(L"FOREST");
	HDC hScreenDC = CBmpMgr::Get_Instance()->Find_Image(L"FOREST2");
	HDC hScreenDC2 = CBmpMgr::Get_Instance()->Find_Image(L"FORESTLEAF");
	//GdiTransparentBlt(hBackDC
	//	, 0
	//	, 0
	//	, 1200,800
	//	, hScreenDC2
	//	, 0, 0
	//	, 512,512
	//	, RGB(214, 214, 214));
	BitBlt(hBackDC, CScrollMgr::Get_Instance()->Get_ScrollX()
		, CScrollMgr::Get_Instance()->Get_ScrollY()
		, 4800, 1361
		, hScreenDC, 0, 0, SRCCOPY);

	ObjMgr->Render(hBackDC);

	//CLineMgr::Get_Instance()->Render(hBackDC);

	CUIMgr::Get_Instance()->Render_Judge(hBackDC);
	CUIMgr::Get_Instance()->Render_Clock(hBackDC); // UI니까 제일 위에
	CUIMgr::Get_Instance()->Render_Baggage(hBackDC);
	BitBlt(_hDC, 0, 0, WINCX, WINCY, hBackDC, 0, 0, SRCCOPY);
}

void CForest::Release()
{
}

