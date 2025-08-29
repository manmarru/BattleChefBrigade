#pragma once
#include "stdafx.h"
#include "UIMgr.h"
#include "BmpMgr.h"
#include "Food.h"
#include "Gem.h"
#include "ObjMgr.h"

#pragma region 테스트
#include "AbstractFactory.h"
#include "ArmadilloHeart.h"
#include "ArmadilloLiver.h"
#include "ArmadilloRibs.h"
#pragma endregion


CUIMgr* CUIMgr::m_pInstance = nullptr;

CUIMgr::CUIMgr()
	: clockangle(-90.f)
	, iHP(10)
	, m_iSubject{ new CGem(9, WINCY - 10, WINCX - 150), new CGem(9, WINCY - 10, WINCX - 50) }
	, m_iSubTable{ new CGem(9, 360, 485), new CGem(9, 360, 635) }
	, m_iScore{ 0,0 }
{
}

CUIMgr::~CUIMgr()
{
	Release();
}

void CUIMgr::Initialize()
{
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/font.bmp", L"NUMBERFONT");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/itemInfo.bmp", L"ITEMINFO");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/NPCInfo.bmp", L"NPCINFO");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/clock.bmp", L"UIclock");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/storage.bmp", L"UISTORAGE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/judgeUI.bmp", L"JUDGEUI");
	Take_Food(CAbstractFactory<CArmadilloHeart>::Create(0, 0, ITEM_INVENTORY));
	Take_Food(CAbstractFactory<CArmadilloLiver>::Create(0, 0, ITEM_INVENTORY));
	Take_Food(CAbstractFactory<CArmadilloRibs>::Create(0, 0, ITEM_INVENTORY));
#pragma region 미니젬UI
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/itemInfo.bmp", L"ITEMINFO");
	//CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/storage.bmp", L"STORAGE");

	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/smallGem/smallGemRed.bmp", L"smallGemRed1");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/smallGem/smallGemRed2.bmp", L"smallGemRed2");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/smallGem/smallGemRed3.bmp", L"smallGemRed3");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/smallGem/smallGemGreen.bmp", L"smallGemGreen1");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/smallGem/smallGemGreen2.bmp", L"smallGemGreen2");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/smallGem/smallGemGreen3.bmp", L"smallGemGreen3");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/smallGem/smallGemBlue.bmp", L"smallGemBlue1");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/smallGem/smallGemBlue2.bmp", L"smallGemBlue2");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/smallGem/smallGemBlue3.bmp", L"smallGemBlue3");
#pragma endregion
}

void CUIMgr::Update()
{
	//clockangle += 0.02;
	clockangle += 0.01;
	for (auto iter = vecInventory.begin(); iter != vecInventory.end(); ++iter)
	{
		(*iter)->Update();
	}

}

void CUIMgr::Late_Update()
{
	m_iSubject[0]->Late_Update();
	m_iSubject[1]->Late_Update();
}

void CUIMgr::Release()
{

	for (auto iter = vecInventory.begin(); iter != vecInventory.end();)
	{
		iter = vecInventory.erase(iter);
	}
	vecInventory.clear();
	for (auto iter = vecStorage.begin(); iter != vecStorage.end();)
	{
		iter = vecStorage.erase(iter);
	}
	vecStorage.clear();
}

void CUIMgr::Set_subject(int _num, int _type)
{
	m_iSubject[_num]->Set_Gemtype(_type);
	m_iSubTable[_num]->Set_Gemtype(_type);
}

void CUIMgr::Storage_AfterDrop(int _iIndex)
{
	vecStorage.erase(vecStorage.begin() + _iIndex);
}

//가방 비우기
void CUIMgr::BagToStorage()
{
	for (auto& iter = vecInventory.begin(); iter != vecInventory.end();)
	{
		(*iter)->Release();
		iter = vecInventory.erase(iter);
	}
}

//가방-창고, 필드 - 가방
void CUIMgr::Take_Food(CObj* _food)
{

	if (static_cast<CFood*>(_food)->get_Place() == ITEM_FIELD)
	{
		static_cast<CFood*>(_food)->set_Place(ITEM_INVENTORY);
		_food->Set_PosX(vecInventory.size() * 100 + 50);
		_food->Set_PosY(30);
		vecInventory.push_back(_food);
	}
	else if (static_cast<CFood*>(_food)->get_Place() == ITEM_INVENTORY)
	{
		static_cast<CFood*>(_food)->set_Place(ITEM_STORAGE);
		_food->Set_PosX(vecStorage.size() % 2 * 100);
		_food->Set_PosY(vecStorage.size() / 2 * 80 + 342);
		_food->Update();
		vecStorage.push_back(_food);
	}
}

void CUIMgr::Remove_Food(float _fx, float _fy)
{
	CObj* pobj(nullptr);
	if (vecInventory.size() > 0)
	{
		pobj = vecInventory.back();
		vecInventory.erase(--vecInventory.end());
		pobj->Set_Pos(_fx, _fy);
		static_cast<CFood*>(pobj)->set_Place(ITEM_FIELD);
		ObjMgr->Add_Object(OBJ_FOOD, pobj);
	}
}

void CUIMgr::Render_Clock(HDC _hDC)
{
	HDC hClockDC = CBmpMgr::Get_Instance()->Find_Image(L"UIclock");
	MoveToEx(hClockDC, 143, 70, NULL);
	LineTo(hClockDC, 143 + 30 * cos(clockangle * PI / 180), 70 + 30 * sin(clockangle * PI / 180));
	GdiTransparentBlt(_hDC, WINCX - 222, 0, 222, 125, hClockDC, 0, 0, 222, 125,
		RGB(214, 214, 214));
}

void CUIMgr::Render_Storage(HDC _hDC)
{
	for (auto iter : vecStorage)
	{
		iter->Update();
		iter->Render(_hDC);
	}
}

void CUIMgr::Render_Ingredient(HDC _hDC) //요리 - 재료UI
{
	HDC hUIStorageDC = CBmpMgr::Get_Instance()->Find_Image(L"UISTORAGE");
	GdiTransparentBlt(_hDC, 260, 150, 900, 200, hUIStorageDC, 0, 0, 900, 200, RGB(214, 214, 214));
	if (!vecStorage.empty())
	{
		for (int i = 0; i < vecStorage.size(); ++i)
		{
			static_cast<CFood*>(vecStorage[i])->IngredientRender(_hDC, { i, i / 8 });
		}
	}
}

void CUIMgr::Render_Baggage(HDC _hDC)
{
	for (auto iter = vecInventory.begin(); iter != vecInventory.end(); ++iter)
	{
		(*iter)->Render(_hDC);
		static_cast<CFood*>(*iter)->SmallRender(_hDC);
	}
}

void CUIMgr::Initialize_Judge()
{
	m_iSubject[0]->Initialize();
	m_iSubject[1]->Initialize();
	m_iSubTable[0]->Initialize();
	m_iSubTable[1]->Initialize();
}

bool CUIMgr::Judge(int _potnum, int _gemtype)
{
	if (m_iSubject[_potnum]->get_Gemtype() % 3 == _gemtype)
		return true;
	return false;
}

void CUIMgr::Render_Judge(HDC _hDC)
{
	HDC hUIDC = CBmpMgr::Get_Instance()->Find_Image(L"JUDGEUI");
	GdiTransparentBlt(_hDC, WINCX - 200, WINCY - 100, 200, 100, hUIDC, 0,0, 200, 100, RGB(214,214,214));
	m_iSubject[0]->Render(_hDC);
	m_iSubject[1]->Render(_hDC);
}

void CUIMgr::Render_JudgingGem(HDC _hDC)
{
	m_iSubTable[0]->Render(_hDC);
	m_iSubTable[1]->Render(_hDC);
}

void CUIMgr::Render_leftcook(HDC _hDC)
{
	GdiTransparentBlt(_hDC, 68, 100, 103, 49, CBmpMgr::Get_Instance()->Find_Image(m_leftcook), 0, 0, 103, 49, RGB(214, 214, 214));
}

void CUIMgr::Render_rightcook(HDC _hDC)
{
	GdiTransparentBlt(_hDC, WINCX - 171, 100, 103, 49, CBmpMgr::Get_Instance()->Find_Image(m_rightcook), 0, 0, 103, 49, RGB(214, 214, 214));
}
