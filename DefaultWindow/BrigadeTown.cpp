#include "stdafx.h"
#include "BrigadeTown.h"

#include "ObjMgr.h"
#include "ScrollMgr.h"
#include "CollisionMgr.h"
#include "AbstractFactory.h"
#include "LineMgr.h"
#include "BmpMgr.h"
#include "KeyMgr.h"
#include "SoundMgr.h"
#include "SceneMgr.h"
#include "UIMgr.h"

#include "TownPlayer.h"

CBrigadeTown::CBrigadeTown() : m_fScrollx(0), bTutorial(false)
{
}

CBrigadeTown::~CBrigadeTown()
{
	Release();
}

void CBrigadeTown::Initialize()
{
	Mina = new CTownPlayer;
	Mina->Initialize();
	Mina->Set_Info({ WINCX * 0.5f, 445, 100, 500 });
	CSoundMgr::Get_Instance()->StopSound(SOUND_BGM);
	CSoundMgr::Get_Instance()->PlayBGM(L"music_brigade_town_loop.wav", 0.7f);
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/brigadeTownSmall.bmp", L"BRIGADETOWN1");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/brigadeTownSmall.bmp", L"BRIGADETOWN2");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/Quest1.bmp", L"QUEST1");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/Quest2.bmp", L"QUEST2");
	Mina->Set_State(OBJSTATE_IDLE);
}

void CBrigadeTown::Release()
{
	Safe_Delete<CObj*>(Mina);
}

void CBrigadeTown::Update()
{
	key_input();
	Mina->Update();
	
}

void CBrigadeTown::Late_Update()
{
	Mina->Late_Update();
}

void CBrigadeTown::Render(HDC _hDC)
{
	HDC hbackDC = CBmpMgr::Get_Instance()->Find_Image(L"BRIGADETOWN1");
	HDC hscreenDC = CBmpMgr::Get_Instance()->Find_Image(L"BRIGADETOWN2");
	BitBlt(hbackDC, m_fScrollx, 0, 5614, 1134, hscreenDC, 0, 0, SRCCOPY);
	Mina->Render(hbackDC);

	if (m_fScrollx < -3225 && m_fScrollx > -3700) //안내인
	{
		GdiTransparentBlt(hbackDC, 4040 + m_fScrollx, 120, 84, 116, CBmpMgr::Get_Instance()->Find_Image(L"NPCINFO"), 0, 0, 84, 116, RGB(214, 214, 214));
	}

	if (m_fScrollx < -1950 && m_fScrollx > -2295) //단또
	{
		GdiTransparentBlt(hbackDC, WINCX * 0.5 + 2060 + m_fScrollx, 350, 84, 116, CBmpMgr::Get_Instance()->Find_Image(L"NPCINFO"), 0, 0, 84, 116, RGB(214, 214, 214));
	}

	if (bTutorial)
		BitBlt(hbackDC
			, WINCX * 0.5 + 100, WINCY * 0.5 - 200
			, 367, 242
			, CBmpMgr::Get_Instance()->Find_Image(L"QUEST2"), 0, 0, SRCCOPY);

	BitBlt(_hDC, CScrollMgr::Get_Instance()->Get_ScrollX(), CScrollMgr::Get_Instance()->Get_ScrollY(), 5614, 1134, hbackDC, 0, 0, SRCCOPY);
}


void CBrigadeTown::Enter()
{
}

void CBrigadeTown::key_input()
{
	if (KeyMgr::Get_Instance()->GetButton(KeyType::Right))
	{
		m_fScrollx -= 15;
		Mina->Set_State(OBJSTATE_RUN);
		Mina->Set_Dir(RIGHT);
	}

	if (KeyMgr::Get_Instance()->GetButton(KeyType::Left))
	{
		m_fScrollx += 15;
		Mina->Set_State(OBJSTATE_RUN);
		Mina->Set_Dir(LEFT);
	}
	
	if (KeyMgr::Get_Instance()->GetButtonUp(KeyType::Left)
		|| KeyMgr::Get_Instance()->GetButtonUp(KeyType::Right))
		Mina->Set_State(OBJSTATE_IDLE);

	if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::W))
	{
		if (m_fScrollx < -3225 && m_fScrollx > -3700)
			CSceneMgr::Get_Instance()->Scene_Change(SC_DUELLINTRO);
		if (m_fScrollx < -1950 && m_fScrollx > -2295)
		{
			bTutorial = true;
		}
	}

	if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Q))
	{
		bTutorial = false;
	}


}
