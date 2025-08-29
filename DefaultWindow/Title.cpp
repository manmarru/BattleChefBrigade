#pragma once
#include "stdafx.h"
#include "Title.h"
#include "BmpMgr.h"
#include "KeyMgr.h"
#include "SceneMgr.h"
#include "SoundMgr.h"

CTitle::CTitle()
{
}

CTitle::~CTitle()
{
}

void CTitle::Initialize()
{
	CSoundMgr::Get_Instance()->PlayBGM(L"music_menu_title_screen_intro_and_loop.wav",0.7f);
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/title_Logo.Bmp", L"TITLE_LOGO");
}

void CTitle::Release()
{
}

void CTitle::Update()
{
	if (KeyMgr::Get_Instance()->GetButton(KeyType::SpaceBar))
	{
 		CSceneMgr::Get_Instance()->Scene_Change(SC_BRIGADETOWN);
		return;
	}
}

void CTitle::Render(HDC _hDC)
{
	HDC hBackDC = CBmpMgr::Get_Instance()->Find_Image(L"TITLE_LOGO");
	BitBlt(_hDC, 0, 0, WINCX, WINCY, hBackDC, 0, 0, SRCCOPY);
}

void CTitle::Late_Update()
{
}
