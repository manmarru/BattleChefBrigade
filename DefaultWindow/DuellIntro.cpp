#pragma once
#include "stdafx.h"
#include "DuellIntro.h"

#include "BmpMgr.h"
#include "KeyMgr.h"
#include "SoundMgr.h"
#include "SceneMgr.h"
#include "UIMgr.h"

#include <ctime>
#include <random>

CDuellIntro::CDuellIntro() : iScrept(0)
{
}

CDuellIntro::~CDuellIntro()
{
}

void CDuellIntro::Initialize()
{
#pragma region Áª ÀÌ¹ÌÁö
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/Gem/gemEnergyRed.bmp", L"GEMENERGY_RED");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/Gem/gemEnergyGreen.bmp", L"GEMENERGY_GREEN");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/Gem/gemEnergyBlue.bmp", L"GEMENERGY_BLUE");

	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/Gem/lvl01Fire.bmp", L"lv1FIRE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/Gem/lvl01Earth.bmp", L"lv1EARTH");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/Gem/lvl01Water.bmp", L"lv1WATER");

	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/Gem/lvl02Fire.bmp", L"lv2FIRE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/Gem/lvl02Earth.bmp", L"lv2EARTH");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/Gem/lvl02Water.bmp", L"lv2WATER");

	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/Gem/lvl03Fire.bmp", L"lv3FIRE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/Gem/lvl03Earth.bmp", L"lv3EARTH");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/Gem/lvl03Water.bmp", L"lv3WATER");
#pragma endregion

	CSoundMgr::Get_Instance()->StopAll();
	CSoundMgr::Get_Instance()->PlayBGM(L"duelIntro.wav", 0.7f);
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/judge.bmp", L"DUELLINTRO1");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/judge.bmp", L"DUELLINTRO2");
	//CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/script1.bmp", L"SCRIPT1");
	//CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/script2.bmp", L"SCRIPT2");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/judgeUI.bmp", L"JUDGEUI");
	CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERVOICE);
	CSoundMgr::Get_Instance()->PlaySoundW(L"VO_Kamin_woatt_UI_VO_Slider.wav", SOUND_PLAYERVOICE, 0.8f);
}

void CDuellIntro::Release()
{
}

void CDuellIntro::Update()
{
	if (iScrept == 5)
	{
		CSceneMgr::Get_Instance()->Scene_Change(SC_COOKING);
		CSceneMgr::Get_Instance()->get_Field();
	}
	key_input();
}

void CDuellIntro::Render(HDC _hDC)
{
	HDC hbackDC = CBmpMgr::Get_Instance()->Find_Image(L"DUELLINTRO1");
	HDC hscreenDC = CBmpMgr::Get_Instance()->Find_Image(L"DUELLINTRO1");

	BitBlt(hbackDC, 0, 0, WINCX, WINCY, hscreenDC, 0, 0, SRCCOPY);
	if (iScrept == 0)
	{
		//GdiTransparentBlt(hbackDC, 507, 84, 200, 100, CBmpMgr::Get_Instance()->Find_Image(L"SCRIPT1"), 0, 0, 200, 100, RGB(214, 214, 214));
	}
	else if (iScrept == 3)
	{
		//GdiTransparentBlt(hbackDC, 507, 84, 200, 100, CBmpMgr::Get_Instance()->Find_Image(L"SCRIPT2"), 0, 0, 200, 100, RGB(214, 214, 214));
	}
	CUIMgr::Get_Instance()->Render_Judge(hbackDC);
	CUIMgr::Get_Instance()->Render_JudgingGem(hbackDC);
	if (iScrept == 4)
	{
		BitBlt(hbackDC, WINCX * 0.5 - 366, WINCY * 0.5 - 241 , 733, 482, CBmpMgr::Get_Instance()->Find_Image(L"QUEST1"), 0, 0, SRCCOPY);
		CSoundMgr::Get_Instance()->PlaySoundW(L"ui_cooking_alert_round_start.wav", SOUND_EFFECT, 0.4f);
	}

	BitBlt(_hDC, 0, 0, WINCX, WINCY, hbackDC, 0, 0, SRCCOPY);
}

void CDuellIntro::Late_Update()
{
	CUIMgr::Get_Instance()->Late_Update();
}

void CDuellIntro::Enter(){}

void CDuellIntro::key_input()
{
	if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::W))
	{
		++iScrept;
		switch (iScrept)
		{
		case 1: //½É»çÀ§¿ø 1 ÀÔ¸À
			CUIMgr::Get_Instance()->Set_subject(0, ((int)time(NULL) % 3) + 6);
			CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERVOICE);
			CSoundMgr::Get_Instance()->PlaySoundW(L"ui_screen_spotlightchef.wav", SOUND_PLAYERVOICE, 1.f);
			CUIMgr::Get_Instance()->Initialize_Judge();
			break;
		case 2: //½É»çÀ§¿ø 2 ÀÔ¸À
			CUIMgr::Get_Instance()->Set_subject(1, ((int)time(NULL) % 3) + 6);
			CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERVOICE);
			CSoundMgr::Get_Instance()->PlaySoundW(L"ui_screen_spotlightchef.wav", SOUND_PLAYERVOICE, 1.f);
			CUIMgr::Get_Instance()->Initialize_Judge();
			break;
		case 3: //vive la brigade!
			CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERVOICE);
			CSoundMgr::Get_Instance()->PlaySoundW(L"VO_DayC2_Briefing_Intro_09_Kamin_vlbvw.wav", SOUND_PLAYERVOICE, 1.f);
			break;
		default:
			break;
		}
	}
}
