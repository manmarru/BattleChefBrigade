#pragma once
#include "stdafx.h"
#include "Cooking.h"

#include "AbstractFactory.h"
#include "LineMgr.h"
#include "BmpMgr.h"
#include "KeyMgr.h"
#include "UIMgr.h"
#include "SceneMgr.h"
#include "Food.h"
#include "SoundMgr.h"
#include "EffectMgr.h"
#include "ObjMgr.h"

#include "Gem.h"
#include "CookingMina.h"

CCooking::CCooking()
	:m_tFrame({ 0,11,0,130,GetTickCount() })
	, m_tPoint{ 0,0 }
	, m_iPotNum(0)
	, m_iDelay(0)
	, m_eCookUI(COOK_STIR)
	, m_iSelectedIngredient(-1)
	, m_iDropPoint(0)
	, m_EmptySpace{ {0,0,0,0}, {0,0,0,0} }
	, m_iScore{ 0,0 }
	, m_iEffectScore{ 0,0 }
	, m_bStart(true)
	, m_bFlameOn{ false, false }
	, m_cMina(nullptr)
	, m_bLightOn{ false,false }
	, m_iSubmit{0}
	, m_iSubmitCnt(0)
{
}

CCooking::~CCooking() { Release(); }

void CCooking::Enter()
{
	CSoundMgr::Get_Instance()->StopSound(SOUND_ARMADILLOATTACK);
	if (m_bStart)
	{

		m_bStart = false;
	}
	CUIMgr::Get_Instance()->BagToStorage();
	CObjMgr::Get_Instance()->Release_Monster();
}

void CCooking::Initialize()
{
	m_cMina = new CCookingMina;
	m_cMina->Initialize();
	if (m_bStart)
	{
		CSoundMgr::Get_Instance()->PlaySoundW(L"ui_cooking_alert_round_start.wav", SOUND_EFFECT, 0.3f);
		m_bStart = false;
	}

	CSoundMgr::Get_Instance()->StopSound(SOUND_BGM);
	CSoundMgr::Get_Instance()->PlayBGM(L"forestarena_loop.wav", 0.5f);

	CUIMgr::Get_Instance()->BagToStorage();
#pragma region 빈 젬 생성

	for (int i = 0; i < 16; ++i)
	{
		CookingPot[0][i / 4][i % 4] = new CGem(9, i / 4, i % 4);
		CookingPot[0][i / 4][i % 4]->Initialize();
	}
	for (int i = 0; i < 16; ++i)
	{
		CookingPot[1][i / 4][i % 4] = new CGem(9, i / 4, i % 4 + 4);
		CookingPot[1][i / 4][i % 4]->Initialize();
	}
	m_iNumber = 0;
#pragma endregion


#pragma region 이미지 로드

	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/scoreclip.bmp", L"SCOREICON");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/tutocook.bmp", L"COOKING");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/tutocook.bmp", L"COOKING2");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/gemSelector.bmp", L"GEMSELECTOR");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/gemTarget.bmp", L"GEMTARGET");

	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/pot/silver-oven-inside.bmp", L"SILVEROVEN1");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/pot/silver-oven.bmp", L"SILVEROVEN2");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/pot/silver-oven-insideOn.bmp", L"SILVEROVEN3");

	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/cookingIdle.bmp", L"COOKINGIDLE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/minaStirSpatula.bmp", L"COOKINGSTIR");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/flameTorso.bmp", L"FLAMMING");

	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/dragonShankMina.bmp", L"COOKRED");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/plantbugNectarThrash.bmp", L"COOKGREEN");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/berryWeiz.bmp", L"COOKBLUE");
#pragma endregion

}

void CCooking::Update()
{
#pragma region 제출 후 종료

	if (*CUIMgr::Get_Instance()->get_clockangle() > 270.f)
	{
		CUIMgr::Get_Instance()->plus_score(0, m_iScore[0]);
		CUIMgr::Get_Instance()->plus_score(1, m_iScore[1]);
		CSceneMgr::Get_Instance()->Scene_Change(SC_DUELLOUTRO);
	}
	if (m_iSubmitCnt == 2)
	{
		CUIMgr::Get_Instance()->plus_score(0, m_iScore[0]);
		CUIMgr::Get_Instance()->plus_score(1, m_iScore[1]);
		CSceneMgr::Get_Instance()->Scene_Change(SC_DUELLOUTRO);
	}
#pragma endregion
	for (int i = 0; i < 2; ++i)
	{
		if (m_iEffectScore[i] < m_iScore[i])
			++m_iEffectScore[i];
	}
	Key_input();
	CUIMgr::Get_Instance()->Update();
	for (int x = 0; x < 4; ++x)
	{
		for (int y = 0; y < 4; ++y)
		{
			CookingPot[0][y][x]->Update();
			CookingPot[1][y][x]->Update();
		}
	}

	m_cMina->Update();
	CEffectMgr::Get_Instance()->Update();
	CountEmpty();

}

void CCooking::Late_Update()
{
	CUIMgr::Get_Instance()->Late_Update();
	CombineGem();
	FallingGem();

	for (int x = 0; x < 4; ++x)
	{
		for (int y = 0; y < 4; ++y)
		{
			CookingPot[0][y][x]->Late_Update();
			CookingPot[1][y][x]->Late_Update();
		}
	}
	m_cMina->Late_Update();
	CEffectMgr::Get_Instance()->Late_Update();
#pragma region energy 프레임 업뎃
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		m_tFrame.dwTime = GetTickCount();
		++m_tFrame.iFrameStart;
		if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
		{
			m_tFrame.iFrameStart = 0;
		}
	}
#pragma endregion

}

void CCooking::Render(HDC _hDC)
{
#pragma region 스크린

	HDC hBackDC = CBmpMgr::Get_Instance()->Find_Image(L"COOKING");
	HDC hScreenDC = CBmpMgr::Get_Instance()->Find_Image(L"COOKING2");
	BitBlt(hBackDC, 0, 0, WINCX, WINCY, hScreenDC, 0, 0, SRCCOPY);
#pragma endregion

	m_cMina->Render(hBackDC);
	RenderPot(hBackDC);

#pragma region 잼+에너지 출력

	HDC hEnergyDC;
	for (int y = 0; y < 4; ++y)
	{
		for (int x = 0; x < 4; ++x)
		{
			hEnergyDC = RenderJam(CookingPot[0][y][x]->get_Gemtype());
			GdiTransparentBlt(hBackDC, 405 + 38 * x, 555 + 35 * y, 40, 40
				, hEnergyDC, m_tFrame.iFrameStart * 200, 0, 200, 200,
				RGB(214, 214, 214));

			hEnergyDC = RenderJam(CookingPot[1][y][x]->get_Gemtype());
			GdiTransparentBlt(hBackDC, 557 + 38 * x, 555 + 35 * y, 40, 40
				, hEnergyDC, m_tFrame.iFrameStart * 200, 0, 200, 200,
				RGB(214, 214, 214));

			CookingPot[0][y][x]->Render(hBackDC);
			CookingPot[1][y][x]->Render(hBackDC);
		}
	}
#pragma endregion

	CEffectMgr::Get_Instance()->Render(hBackDC);
	switch (m_eCookUI)
	{
	case COOK_POT:
		RenderTarget(hBackDC,m_tPoint.y, m_tPoint.x);
		break;
	case COOK_STIR:
		RenderTarget(hBackDC, m_tPoint.y, m_tPoint.x);
		break;
	case COOK_DROP:
		CUIMgr::Get_Instance()->Render_Ingredient(hBackDC);
		RenderTarget(hBackDC, m_tPoint.y, m_tPoint.x);
		static_cast<CFood*>(CUIMgr::Get_Instance()->get_Storage()[m_iSelectedIngredient])->DropRender(hBackDC, m_iPotNum, m_iDropPoint);
		break;
	case COOK_INGREDINET:
		CUIMgr::Get_Instance()->Render_Ingredient(hBackDC);
		RenderTarget(hBackDC, m_tPoint.y, m_tPoint.x);
		break;
	case COOK_END:
		break;
	default:
		break;
	}

	CUIMgr::Get_Instance()->Render_Storage(hBackDC);
	CUIMgr::Get_Instance()->Render_Clock(hBackDC);
	CUIMgr::Get_Instance()->Render_Judge(hBackDC);
#pragma region 디버깅

	//TCHAR szPot1[128] = L"";
	//TCHAR szPot2[128] = L"";
	//TCHAR szPot3[128] = L"";
	//TCHAR szPot4[128] = L"";
	//swprintf_s(szPot1, L"%i, %i, %i, %i", CookingPot[0][0][0]->get_Gemtype(), CookingPot[0][0][1]->get_Gemtype(), CookingPot[0][0][2]->get_Gemtype(), CookingPot[0][0][3]->get_Gemtype());
	//TextOut(hBackDC, 0, 0, szPot1, lstrlen(szPot1));
	//swprintf_s(szPot2, L"%i, %i, %i, %i", CookingPot[0][1][0]->get_Gemtype(), CookingPot[0][1][1]->get_Gemtype(), CookingPot[0][1][2]->get_Gemtype(), CookingPot[0][1][3]->get_Gemtype());
	//TextOut(hBackDC, 0, 20, szPot2, lstrlen(szPot2));
	//swprintf_s(szPot3, L"%i, %i, %i, %i", CookingPot[0][2][0]->get_Gemtype(), CookingPot[0][2][1]->get_Gemtype(), CookingPot[0][2][2]->get_Gemtype(), CookingPot[0][2][3]->get_Gemtype());
	//TextOut(hBackDC, 0, 40, szPot3, lstrlen(szPot3));
	//swprintf_s(szPot4, L"%i, %i, %i, %i", CookingPot[0][3][0]->get_Gemtype(), CookingPot[0][3][1]->get_Gemtype(), CookingPot[0][3][2]->get_Gemtype(), CookingPot[0][3][3]->get_Gemtype());
	//TextOut(hBackDC, 0, 60, szPot4, lstrlen(szPot4));
	//TCHAR szscore[32] = L"";
	//swprintf_s(szscore, L"%i", m_iScore[0]);
	//TextOut(hBackDC, 0, 570, szscore, lstrlen(szscore));
	//TCHAR szscore2[32] = L"";
	//swprintf_s(szscore2, L"%i", m_iScore[1]);
	//TextOut(hBackDC, 0, 590, szscore2, lstrlen(szscore2));
#pragma endregion

#pragma region 스코어보드
	if (m_iEffectScore[0] != 0)
	{
		for (int i = 0; i <= (int)log10(m_iEffectScore[0]); ++i)
		{
			GdiTransparentBlt(hBackDC, 310 + 20 * (int)(log10(m_iEffectScore[0]) -i), 560, 25, 25, CBmpMgr::Get_Instance()->Find_Image(L"NUMBERFONT")
				, 25 * (((int)(m_iEffectScore[0] / (int)pow(10, i)))%10), 0, 25, 25, RGB(214, 214, 214));
		}
	}
	GdiTransparentBlt(hBackDC, 270, 550, 50, 50, CBmpMgr::Get_Instance()->Find_Image(L"SCOREICON"), 0, 0, 50, 50, RGB(214, 214, 214));
	if (m_iEffectScore[1] != 0)
	{
		for (int i = 0; i <= (int)log10(m_iEffectScore[1]); ++i)
		{
			GdiTransparentBlt(hBackDC, 760 + 20 * (int)(log10(m_iEffectScore[1]) - i), 560, 25, 25, CBmpMgr::Get_Instance()->Find_Image(L"NUMBERFONT")
				, 25 * (((int)(m_iEffectScore[1] / (int)pow(10, i))) % 10), 0, 25, 25, RGB(214, 214, 214));
		}
	}
	GdiTransparentBlt(hBackDC, 720, 550, 50, 50, CBmpMgr::Get_Instance()->Find_Image(L"SCOREICON"), 0, 0, 50, 50, RGB(214, 214, 214));
#pragma endregion
	BitBlt(_hDC, 0, 0, WINCX, WINCY, hBackDC, 0, 0, SRCCOPY);
}

void CCooking::TurningQ(int _left, int _top)
{
	CookingPot[m_iPotNum][_top][_left]->Plus_fY(1);
	CookingPot[m_iPotNum][_top + 1][_left]->Plus_fX(1);
	CookingPot[m_iPotNum][_top][_left + 1]->Plus_fX(-1);
	CookingPot[m_iPotNum][_top + 1][_left + 1]->Plus_fY(-1);

	swap(CookingPot[m_iPotNum][_top][_left], CookingPot[m_iPotNum][_top + 1][_left]);
	swap(CookingPot[m_iPotNum][_top][_left], CookingPot[m_iPotNum][_top + 1][_left + 1]);
	swap(CookingPot[m_iPotNum][_top][_left], CookingPot[m_iPotNum][_top][_left + 1]);
}

void CCooking::TurningE(int _left, int _top)
{
	CookingPot[m_iPotNum][_top][_left]->Plus_fX(1);
	CookingPot[m_iPotNum][_top + 1][_left]->Plus_fY(-1);
	CookingPot[m_iPotNum][_top + 1][_left + 1]->Plus_fX(-1);
	CookingPot[m_iPotNum][_top][_left + 1]->Plus_fY(1);

	swap(CookingPot[m_iPotNum][_top][_left], CookingPot[m_iPotNum][_top][_left + 1]);
	swap(CookingPot[m_iPotNum][_top][_left], CookingPot[m_iPotNum][_top + 1][_left + 1]);
	swap(CookingPot[m_iPotNum][_top][_left], CookingPot[m_iPotNum][_top + 1][_left]);
}

void CCooking::RenderTarget(HDC _hDC, int _y, int _x)
{
	if (m_eCookUI == COOK_INGREDINET || m_eCookUI == COOK_DROP)
	{
		GdiTransparentBlt(_hDC, 260 + _x * 110, 150 + _y * 110, 110, 110
			, CBmpMgr::Get_Instance()->Find_Image(L"GEMTARGET"), 0, 0
			, 143, 143, RGB(214,214,214));
		return;
	}
	switch (m_iPotNum) // (-2,0) = (-1,1)
	{
	case -2:
		GdiTransparentBlt(_hDC, 405 + 38 * _x, 555 + 35 * _y, 160, 160
			, CBmpMgr::Get_Instance()->Find_Image(L"GEMSELECTOR")
			, 0, 0, 156, 156
			, RGB(214, 214, 214));
		return;
	case -1:
		GdiTransparentBlt(_hDC, 557 + 38 * _x, 555 + 35 * _y, 160, 160
			, CBmpMgr::Get_Instance()->Find_Image(L"GEMSELECTOR")
			, 0, 0, 156, 156
			, RGB(214, 214, 214));
		return;
	case 0:
		GdiTransparentBlt(_hDC, 405 + 38 * _x, 555 + 35 * _y, 80, 80
			, CBmpMgr::Get_Instance()->Find_Image(L"GEMSELECTOR")
			, 0, 0, 156, 156
			, RGB(214, 214, 214));
		return;
	case 1:
		GdiTransparentBlt(_hDC, 557 + 38 * _x, 555 + 35 * _y, 80, 80
			, CBmpMgr::Get_Instance()->Find_Image(L"GEMSELECTOR")
			, 0, 0, 156, 156
			, RGB(214, 214, 214));
		return;
	default:
		return;
	}
}

void CCooking::RenderPot(HDC _hDC)
{
	HDC hpotDC;
	if (!m_bFlameOn[0])
	{
		hpotDC = CBmpMgr::Get_Instance()->Find_Image(L"SILVEROVEN1");
	}
	else
	{
		if (m_iScore[0] < 500)
		{
			hpotDC = CBmpMgr::Get_Instance()->Find_Image(L"SILVEROVEN2");
		}
		else if (m_iScore[0] >= 500)
		{
			if (!m_bLightOn[0])
			{
				switch (tasting(0))
				{
				case TASTE_RED:
					m_pCookLeft = L"COOKRED";
					break;
				case TASTE_GREEN:
					m_pCookLeft = L"COOKGREEN";
					break;
				case TASTE_BLUE:
					m_pCookLeft = L"COOKBLUE";
					break;
				}
				CSoundMgr::Get_Instance()->PlaySoundW(L"Mina_ymuoy.wav", SOUND_PLAYERVOICE, 1.f);
				CSoundMgr::Get_Instance()->PlaySoundW(L"ui_button_challenge_chef_success.wav", SOUND_ARMADILLOATTACK, 1.f);
				m_bLightOn[0] = true;
			}
			hpotDC = CBmpMgr::Get_Instance()->Find_Image(L"SILVEROVEN3");
		}
		else
		{
			hpotDC = CBmpMgr::Get_Instance()->Find_Image(L"SILVEROVEN1");
		}

	}
	GdiTransparentBlt(_hDC, 419, 389, 138, 131, hpotDC, 0, 0, 138, 131, RGB(214, 214, 214));
	GdiTransparentBlt(_hDC, 435, 449, 103, 49
		, CBmpMgr::Get_Instance()->Find_Image(m_pCookLeft)
		, 0, 0, 103, 49, RGB(214, 214, 214)); // 16 60

	if (!m_bFlameOn[1])
	{
		hpotDC = CBmpMgr::Get_Instance()->Find_Image(L"SILVEROVEN1");
	}
	else
	{
		if (m_iScore[1] < 500)
		{
			hpotDC = CBmpMgr::Get_Instance()->Find_Image(L"SILVEROVEN2");
		}
		else if (m_iScore[1] >= 500)
		{
			if (!m_bLightOn[1])
			{
				switch (tasting(1))
				{
				case TASTE_RED:
					m_pCookRight = L"COOKRED";
					break;
				case TASTE_GREEN:
					m_pCookRight = L"COOKGREEN";
					break;
				case TASTE_BLUE:
					m_pCookRight = L"COOKBLUE";
					break;
				}
				CSoundMgr::Get_Instance()->PlaySoundW(L"Mina_ymuoy.wav", SOUND_PLAYERVOICE, 1.f);
				CSoundMgr::Get_Instance()->PlaySoundW(L"ui_button_challenge_chef_success.wav", SOUND_ARMADILLOATTACK, 1.f);
				m_bLightOn[1] = true;
			}
			hpotDC = CBmpMgr::Get_Instance()->Find_Image(L"SILVEROVEN3");
		}
		else
			hpotDC = CBmpMgr::Get_Instance()->Find_Image(L"SILVEROVEN1");
	}
	GdiTransparentBlt(_hDC, 563, 389, 138, 131, hpotDC, 0, 0, 138, 131, RGB(214, 214, 214));
	GdiTransparentBlt(_hDC, 579, 449, 103, 49
		, CBmpMgr::Get_Instance()->Find_Image(m_pCookRight)
		, 0, 0, 103, 49, RGB(214, 214, 214)); // 16 60
}


void CCooking::Key_input()
{
	switch (m_eCookUI)
	{
	//조리대 선택
	case COOK_POT:
#pragma region 좌우로 선택
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Left))
		{
			m_iPotNum = -2;
			m_cMina->Set_PosX(491);
		}

		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Right))
		{
			m_iPotNum = -1;
			m_cMina->Set_PosX(635);
		}
#pragma endregion
		//제출
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Enter))
		{
			++m_iSubmitCnt;
			if (m_iSubmitCnt == 1)
				CUIMgr::Get_Instance()->Set_leftcook(m_pCookLeft);
			else if (m_iSubmitCnt == 2)
				CUIMgr::Get_Instance()->Set_rightcook(m_pCookRight);

			for (int y = 0; y < 4; ++y)
			{
				for (int x = 0; x < 4; ++x)
				{
					m_iSubmit[m_iPotNum + 2][y][x] = CookingPot[m_iPotNum + 2][y][x]->get_Gemtype();
					CookingPot[m_iPotNum + 2][y][x]->Set_Gemtype(9);
				}
			}
		}
		//전환 - 섞기
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::S))
		{
			m_iPotNum += 2;
			m_eCookUI = COOK_STIR;
			if (!m_bFlameOn[m_iPotNum])
			{
				m_bFlameOn[m_iPotNum] = true;
				m_cMina->Set_State(OBJSTATE_FLAMEON);
				CSoundMgr::Get_Instance()->StopSound(SOUND_FIRE);
				CSoundMgr::Get_Instance()->PlaySoundW(L"player_mina_cook_flame_burst.wav", SOUND_FIRE, 0.8f);
				CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERVOICE);
				CSoundMgr::Get_Instance()->PlaySoundW(L"player_mina_cook_flame_fsnap.wav", SOUND_PLAYERVOICE, 0.8f);
				CEffectMgr::Get_Instance()->AddEffect({ float(488.5f + m_iPotNum * 144) ,501.5f,175.f,90.f }
					, {0, 5, 0, 50, GetTickCount()}
				, L"COOKINGFLAMEINTRO");
			}
			break;
		}
		//요리장 나가기
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Q))
		{
			CSceneMgr::Get_Instance()->Scene_Change_Field();
			return;
		}

		break;

	//섞기
	case COOK_STIR:
		//QE돌리기
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Q))
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_MANIPULATEGEM);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_all_cook_gem_manipulate_backward.wav", SOUND_MANIPULATEGEM, 0.6f);
			TurningQ(m_tPoint.x, m_tPoint.y);
			FallingGem();
			return;
		}
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::E))
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_MANIPULATEGEM);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_all_cook_gem_manipulate_forward.wav", SOUND_MANIPULATEGEM, 0.6f);
			TurningE(m_tPoint.x, m_tPoint.y);
			FallingGem();
			return;
		}

		//전환 - 재료선택
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::W))
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
			CSoundMgr::Get_Instance()->PlaySoundW(L"ui_pantry_open.wav", SOUND_COOKUI, 0.5f);
			m_eCookUI = COOK_INGREDINET;
			m_tPoint = { 0,0 };
		}

		//전환 - 조리대 선택
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::S))
		{
			m_iPotNum -= 2;
			m_tPoint = { 0,0 };
			m_eCookUI = COOK_POT;
		}

#pragma region 방향키로 선택
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Left) && m_tPoint.x > 0)
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_all_cook_gem_manipulate.wav", SOUND_COOKUI, 0.4f);
			m_tPoint.x -= 1;
		}

		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Up) && m_tPoint.y > 0)
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_all_cook_gem_manipulate.wav", SOUND_COOKUI, 0.4f);
			m_tPoint.y -= 1;
		}

		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Right) && m_tPoint.x < 2)
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_all_cook_gem_manipulate.wav", SOUND_COOKUI, 0.4f);
			m_tPoint.x += 1;
		}

		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Down) && m_tPoint.y < 2)
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_all_cook_gem_manipulate.wav", SOUND_COOKUI, 0.4f);
			m_tPoint.y += 1;
		}
#pragma endregion

		break;

		// 재료넣기
	case COOK_DROP:

		//재료 넣고 다시 재료선택으로 돌아감
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::SpaceBar))
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_all_cook_gem_drop.wav", SOUND_COOKUI, 0.5f);
			m_eCookUI = COOK_INGREDINET;
			if (Drop(CUIMgr::Get_Instance()->get_Storage()[m_tPoint.x + m_tPoint.y * 6], m_iDropPoint))
				CUIMgr::Get_Instance()->Storage_AfterDrop(m_tPoint.x + m_tPoint.y * 6);
			FallingGem();
			m_tPoint = { 0,0 };
			m_iDropPoint = 0;
		}
		
		//전환 - 조리대선택
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Q))
		{
			m_iPotNum = -2;
			m_tPoint = { 0,0 };
			m_iDropPoint = 0;
			m_eCookUI = COOK_POT;
		}

		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Left) && m_iDropPoint > 0)
		{
			m_iDropPoint -= 1;
		}

		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Right) && m_iDropPoint < 2)
		{
			m_iDropPoint += 1;
		}

		break;
	case COOK_INGREDINET: //재료선택
		
		//전환 - 섞기
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::S))
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
			CSoundMgr::Get_Instance()->PlaySoundW(L"ui_pantry_close.wav", SOUND_COOKUI, 0.5f);
			m_tPoint = { 0,0 };
			m_eCookUI = COOK_STIR;
		}

		//음식선택 -> 넣기로 전환
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::W))
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
			CSoundMgr::Get_Instance()->PlaySoundW(L"ui_global_button_select.wav", SOUND_COOKUI, 0.5f);
			if (m_tPoint.x + m_tPoint.y * 6 < CUIMgr::Get_Instance()->get_Storage().size())
			{
				m_iSelectedIngredient = m_tPoint.x + m_tPoint.y * 6;
				m_eCookUI = COOK_DROP;
			}
		}

		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Left) && m_tPoint.x > 0)
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_all_cook_gem_manipulate.wav", SOUND_COOKUI, 0.5f);
			m_tPoint.x -= 1;
		}

		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Right) && m_tPoint.x < 6)
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_all_cook_gem_manipulate.wav", SOUND_COOKUI, 0.5f);
			m_tPoint.x += 1;
		}

		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Up) && m_tPoint.y > 0)
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_all_cook_gem_manipulate.wav", SOUND_COOKUI, 0.5f);
			m_tPoint.y -= 1;
		}

		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::Down) && m_tPoint.y == 0)
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_all_cook_gem_manipulate.wav", SOUND_COOKUI, 0.5f);
			m_tPoint.y += 1;
		}
		break;
	default:
		break;
	}
}

void CCooking::CombineGem()
{
	if (m_iDelay == 0)
	{
		for (int i = 0; i < 2; ++i)
		{
			//세로줄
			for (int ix = 0; ix < 4; ++ix)
			{
				for (int iy = 0; iy < 2; ++iy)
				{
					if (CookingPot[i][iy][ix]->get_Gemtype() > 5)
						continue;
					if ((CookingPot[i][iy][ix]->get_Gemtype() == CookingPot[i][iy + 1][ix]->get_Gemtype())
						&& (CookingPot[i][iy][ix]->get_Gemtype() == CookingPot[i][iy + 2][ix]->get_Gemtype()))
					{
						m_iDelay = 50;
						CookingPot[i][iy][ix]->Set_Gemtype(9);
						CookingPot[i][iy + 1][ix]->Plus_Gemtype(3);
						CookingPot[i][iy + 2][ix]->Set_Gemtype(9);

						CEffectMgr::Get_Instance()->AddEffect(
							{ float(435 + 38 * (ix + 4 * i)), float(600 + 35 * iy), 30, 90 }
						, { 0, 4, 0, 30, GetTickCount() }, L"CARVEFX2");

						CookingPot[i][iy][ix]->make_Framekey();
						CookingPot[i][iy + 1][ix]->make_Framekey();
						CookingPot[i][iy + 2][ix]->make_Framekey();
						CSoundMgr::Get_Instance()->StopSound(SOUND_GEMCOMBINE);
						CSoundMgr::Get_Instance()->PlaySoundW(L"player_all_cook_gem.wav", SOUND_GEMCOMBINE, 0.4f);
						m_iScore[i] += 50;
						FallingGem();
						return;
					}
				}
			}

			//가로줄
			for (int ix = 0; ix < 2; ++ix)
			{
				for (int iy = 0; iy < 4; ++iy)
				{
					if (CookingPot[i][iy][ix]->get_Gemtype() > 5)
						continue;
					if ((CookingPot[i][iy][ix]->get_Gemtype() == CookingPot[i][iy][ix + 1]->get_Gemtype())
						&& (CookingPot[i][iy][ix]->get_Gemtype() == CookingPot[i][iy][ix + 2]->get_Gemtype()))
					{
						m_iDelay = 50;
						CookingPot[i][iy][ix]->Set_Gemtype(9);
						CookingPot[i][iy][ix + 1]->Plus_Gemtype(3);
						CookingPot[i][iy][ix + 2]->Set_Gemtype(9);

						CEffectMgr::Get_Instance()->AddEffect(
							{ float(435 + 38 * (ix + 4*i)), float(570 + 35 * iy), 90, 30 }
						, { 0, 4, 0, 30, GetTickCount() }, L"CARVEFX");

						CookingPot[i][iy][ix]->make_Framekey();
						CookingPot[i][iy][ix + 1]->make_Framekey();
						CookingPot[i][iy][ix + 2]->make_Framekey();
						CSoundMgr::Get_Instance()->StopSound(SOUND_GEMCOMBINE);
						CSoundMgr::Get_Instance()->PlaySoundW(L"player_all_cook_gem.wav", SOUND_GEMCOMBINE, 0.4f);
						m_iScore[i] += 50;
						FallingGem();
						return;
					}
				}
			}
		}
	}
	else
		--m_iDelay;
}

void CCooking::FallingGem()
{
	for (int i = 0; i < 4; ++i)
	{
		for (int y = 2; y > -1; --y)
		{
			for (int x = 0; x < 4; ++x)
			{
				if (CookingPot[0][y + 1][x]->get_Gemtype() == 9)
				{
					CookingPot[0][y][x]->Set_fY(y + 1);
					CookingPot[0][y + 1][x]->Set_fY(y);
					swap(CookingPot[0][y][x], CookingPot[0][y + 1][x]);
				}
				if (CookingPot[1][y + 1][x]->get_Gemtype() == 9)
				{
					CookingPot[1][y][x]->Set_fY(y + 1);
					CookingPot[1][y + 1][x]->Set_fY(y);
					swap(CookingPot[1][y][x], CookingPot[1][y + 1][x]);
				}
			}
		}
	}
}

bool CCooking::Drop(CObj* _food, int _dropnum)
{
	
	//음식넣기
	int icount[2]{ 0 };//음식의 각 열에 들어있는 Gem 갯수
	for (int i = 0; i < 2; ++i)
	{
		if (static_cast<CFood*>(_food)->get_shape(i, 0) != 9)
			++icount[0];
		if (static_cast<CFood*>(_food)->get_shape(i, 1) != 9)
			++icount[1];
	}

	if (m_EmptySpace[m_iPotNum][_dropnum] < icount[0]
		|| m_EmptySpace[m_iPotNum][_dropnum + 1] < icount[1])
		return false;

	for (int y = 1; y > -1; --y)
	{
		for (int x = 0; x < 2; ++x)
		{
			if (static_cast<CFood*>(_food)->get_shape(y, x) == 9)
				continue;
			if (icount[x] == 0)
				continue;
			CookingPot[m_iPotNum][icount[x] - 1][x + _dropnum]->Set_Gemtype(static_cast<CFood*>(_food)->get_shape(y, x));
			CookingPot[m_iPotNum][icount[x] - 1][x + _dropnum]->make_Framekey();
			m_iScore[m_iPotNum] += 10 * (1 + CookingPot[m_iPotNum][icount[x] - 1][x + _dropnum]->get_Gemtype() / 3);
			--icount[x];
		}
	}

	_dropnum = 0;
	return true;
}

//빈공간 카운트
void CCooking::CountEmpty()
{
	ZeroMemory(m_EmptySpace, sizeof(m_EmptySpace));
	for (int y = 0; y < 4; ++y)
	{
		for (int x = 0; x < 4; ++x)
		{
			if (CookingPot[0][y][x]->get_Gemtype() == 9)
				++m_EmptySpace[0][x];
			if (CookingPot[1][y][x]->get_Gemtype() == 9)
				++m_EmptySpace[1][x];
		}
	}
}

int CCooking::get_SubmitGemtype(int _potnum, int _y, int _x) 
{
	return m_iSubmit[_potnum][_y][_x];
}

TASTETYPE CCooking::tasting(int _potnum)
{
	int iRed(0);
	int iGreen(0);
	int iBlue(0);
	for (int y = 0; y < 4; ++y)
	{
		for (int x = 0; x < 4; ++x)
		{
			if (CookingPot[_potnum][y][x]->get_Gemtype() == 9)
				continue;
			switch (CookingPot[_potnum][y][x]->get_Gemtype() % 3)
			{
			case 0:
				++iRed;
				break;
			case 1:
				++iGreen;
				break;
			case 2:
				++iBlue;
				break;
			}
		}
	}
	int iresult(max(max(iRed, iBlue), iGreen));
	if (iresult == iRed)
		return TASTE_RED;
	else if (iresult == iBlue)
		return TASTE_BLUE;
	else
		return TASTE_GREEN;
		
	return TASTETYPE();
}

void CCooking::Release()
{
	for (int i = 0; i < 16; ++i)
	{
		Safe_Delete<CGem*>(CookingPot[0][i / 4][i % 4]);
		Safe_Delete<CGem*>(CookingPot[1][i / 4][i % 4]);
	}
}

HDC CCooking::RenderJam(int _iJamtype)
{
	if (_iJamtype > 8)
		return NULL;
	else if (_iJamtype == 11)
		return NULL; //뼈

	switch (_iJamtype % 3)
	{
	case 0://R
		return CBmpMgr::Get_Instance()->Find_Image(L"GEMENERGY_RED");
	case 1://G
		return CBmpMgr::Get_Instance()->Find_Image(L"GEMENERGY_GREEN");
	case 2://B
		return CBmpMgr::Get_Instance()->Find_Image(L"GEMENERGY_BLUE");
	}
}
