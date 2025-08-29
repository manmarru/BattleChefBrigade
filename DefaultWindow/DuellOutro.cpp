#include "stdafx.h"
#include "DuellOutro.h"

#include "BmpMgr.h"
#include "KeyMgr.h"
#include "SoundMgr.h"
#include "SceneMgr.h"
#include "UIMgr.h"
#include "Gem.h"

CDuellOutro::CDuellOutro() 
	: iScrept(0)
	, bDuellEnd(false)
	, iGoalScore(10)
	, iScore{ 0,0 }
	, drumcooltime(0)
	, m_iEffectScore{ 0,0 }
	, iMarkNum{ 0,0 }
	, m_iCutIn{ 0,0,0 }, m_iCutSpeed{35,35,35}
{
}

CDuellOutro::~CDuellOutro()
{
}

void CDuellOutro::Initialize()
{
	CSoundMgr::Get_Instance()->StopAll();
	CSoundMgr::Get_Instance()->PlayBGM(L"judgingLoop.wav", 1.f);
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/judge.bmp", L"DUELLOUTRO1");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/BackGround/judge.bmp", L"DUELLOUTRO2");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/tripleMark.bmp", L"LEFTMARK");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/tripleMark.bmp", L"RIGHTMARK");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/minaNPC_judge.bmp", L"MINAJUDGE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/win.bmp", L"MINAWIN");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/UI/cutin.bmp", L"SUBMISSIONCUTIN");
#pragma region 빈 젬 생성

	for (int i = 0; i < 16; ++i)
	{
		CookingPot[0][i / 4][i % 4] = new CGem(9, i / 4, i % 4); //yx순
		CookingPot[1][i / 4][i % 4] = new CGem(9, i / 4, i % 4 + 4);
	}
	m_iNumber = 0;
#pragma endregion
	Plus_score(0, CUIMgr::Get_Instance()->get_score1());
	Plus_score(1, CUIMgr::Get_Instance()->get_score2());
}

void CDuellOutro::Release()
{
}

void CDuellOutro::Update()
{
	if (bDuellEnd)
		CSceneMgr::Get_Instance()->Scene_Change(SC_RESULT);
	iMarkNum[0] = int(m_iEffectScore[0]/500);
	iMarkNum[1] = int(m_iEffectScore[1]/500);
	key_input();
}

void CDuellOutro::Render(HDC _hDC)
{
	HDC hbackDC = CBmpMgr::Get_Instance()->Find_Image(L"DUELLOUTRO1");
	HDC hscreenDC = CBmpMgr::Get_Instance()->Find_Image(L"DUELLOUTRO2");

	BitBlt(hbackDC, 0, 0, WINCX, WINCY, hscreenDC, 0, 0, SRCCOPY);

#pragma region cookingpotRender
	HDC hGemDC;

	for (int y = 0; y < 4; ++y)
	{
		for (int x = 0; x < 4; ++x)
		{
			CookingPot[0][y][x]->Render_Outro(hbackDC);
			CookingPot[1][y][x]->Render_Outro(hbackDC);
		}
	}
#pragma endregion

	CUIMgr::Get_Instance()->Render_JudgingGem(hbackDC);

	//미나IDLE
	if (iScrept < 7)
		GdiTransparentBlt(hbackDC, 267, 543, 52, 252, CBmpMgr::Get_Instance()->Find_Image(L"MINAJUDGE"), 0, 0, 52, 252, RGB(214, 214, 214));
	
	if (iScrept > 0)//좌측 심사위원
	{
		GdiTransparentBlt(hbackDC, 0, 0, 240, 620, CBmpMgr::Get_Instance()->Find_Image(L"LEFTMARK"), iMarkNum[0] * 240, 0, 240, 620, RGB(214, 214, 214));
		GdiTransparentBlt(hbackDC, 70, 0, 100, 100, CBmpMgr::Get_Instance()->Find_Image(L"JUDGEUI"), 0, 0, 100, 100, RGB(214, 214, 214));
	}

	if (iScrept > 1)//요리 + 점수
	{
		CUIMgr::Get_Instance()->Render_leftcook(hbackDC);
#pragma region 첫 점수 정산
		if (iScrept < 4)
		{
			if (m_iEffectScore[0] < iScore[0])
			{
				if (drumcooltime == 0)
				{
					CSoundMgr::Get_Instance()->StopSound(SOUND_BERRYBUSH);
					CSoundMgr::Get_Instance()->PlaySoundW(L"ui_cooking_alert_score_tally_loop.wav", SOUND_BERRYBUSH, 0.5f);
					drumcooltime = 90;
				}
				else
					--drumcooltime;
				if (m_iEffectScore[0] < iScore[0])
					m_iEffectScore[0] += 5;
			}
			else if (m_iEffectScore[0] == iScore[0] && drumcooltime != 0)
			{
				CSoundMgr::Get_Instance()->StopSound(SOUND_BERRYBUSH);
				CSoundMgr::Get_Instance()->PlaySoundW(L"ui_cooking_alert_score_tally_end.wav", SOUND_BERRYBUSH, 0.5f);
				drumcooltime = 0;
			}
			else if (m_iEffectScore[0] > iScore[0])
			{
				m_iEffectScore[0] -= 5;
			}
		}

#pragma region 점수출력
		if (m_iEffectScore[0] != 0)
		{
			for (int i = 0; i <= (int)log10(m_iEffectScore[0]); ++i)
			{
				GdiTransparentBlt(hbackDC, 90 + 25 * (int)(log10(m_iEffectScore[0]) - i), 200, 25, 25, CBmpMgr::Get_Instance()->Find_Image(L"NUMBERFONT")
					, 25 * (((int)(m_iEffectScore[0] / (int)pow(10, i))) % 10), 0, 25, 25, RGB(214, 214, 214));
			}
		}
		GdiTransparentBlt(hbackDC, 40, 190, 50, 50, CBmpMgr::Get_Instance()->Find_Image(L"SCOREICON"), 0, 0, 50, 50, RGB(214, 214, 214));
#pragma endregion

#pragma endregion
	}

	if (iScrept > 2)//좌측 조건달성여부
	{
		if (m_iCutIn[0] < WINCX)
		{
			GdiTransparentBlt(hbackDC, m_iCutIn[0], WINCY * 0.5 - 100, 400, 200
				, CBmpMgr::Get_Instance()->Find_Image(L"SUBMISSIONCUTIN")
				, 0, 0, 400, 200, RGB(214, 214, 214));
			m_iCutIn[0] += m_iCutSpeed[0];
			if (m_iCutIn[0] >= WINCX * 0.5)
				++m_iCutSpeed[0];
			else
				--m_iCutSpeed[0];
		}
	}

	if (iScrept > 3)//우측 심사위원
	{
		GdiTransparentBlt(hbackDC, WINCX - 240, 0, 240, 620, CBmpMgr::Get_Instance()->Find_Image(L"RIGHTMARK"), iMarkNum[1] * 240, 0, 240, 620, RGB(214, 214, 214));
		GdiTransparentBlt(hbackDC, WINCX - 170, 0, 100, 100, CBmpMgr::Get_Instance()->Find_Image(L"JUDGEUI"), 100, 0, 100, 100, RGB(214, 214, 214));
	}

	if (iScrept > 4)//요리 + 점수
	{
		CUIMgr::Get_Instance()->Render_rightcook(hbackDC);
#pragma region 오른쪽 점수 정산


		if (m_iEffectScore[1] < iScore[1])
		{
			if (drumcooltime == 0)
			{
				CSoundMgr::Get_Instance()->StopSound(SOUND_BERRYBUSH);
				CSoundMgr::Get_Instance()->PlaySoundW(L"ui_cooking_alert_score_tally_loop.wav", SOUND_BERRYBUSH, 0.5f);
				drumcooltime = 90;
			}
			else
				--drumcooltime;
			if (m_iEffectScore[1] < iScore[1])
				m_iEffectScore[1] += 5;
		}
		else if (m_iEffectScore[1] == iScore[1] && drumcooltime != 0)
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_BERRYBUSH);
			CSoundMgr::Get_Instance()->PlaySoundW(L"ui_cooking_alert_score_tally_end.wav", SOUND_BERRYBUSH, 0.5f);
			drumcooltime = 0;
		}
		else if (m_iEffectScore[1] > iScore[1])
		{
			m_iEffectScore[1] -= 5;
		}

		if (m_iEffectScore[1] != 0)
		{
			for (int i = 0; i <= (int)log10(m_iEffectScore[1]); ++i)
			{
				GdiTransparentBlt(hbackDC, 90 + 25 * (int)(log10(m_iEffectScore[0]) - i), 200, 25, 25, CBmpMgr::Get_Instance()->Find_Image(L"NUMBERFONT")
					, 25 * (((int)(m_iEffectScore[0] / (int)pow(10, i))) % 10), 0, 25, 25, RGB(214, 214, 214));
			}
		}
#pragma endregion

#pragma region 오른쪽 점수 표시

		if (m_iEffectScore[1] != 0)
		{
			for (int i = 0; i <= (int)log10(m_iEffectScore[1]); ++i)
			{
				GdiTransparentBlt(hbackDC, WINCX - 150 + 25 * (int)(log10(m_iEffectScore[1]) - i), 200, 25, 25, CBmpMgr::Get_Instance()->Find_Image(L"NUMBERFONT")
					, 25 * (((int)(m_iEffectScore[1] / (int)pow(10, i))) % 10), 0, 25, 25, RGB(214, 214, 214));
			}
		}

		GdiTransparentBlt(hbackDC, WINCX - 200, 190, 50, 50, CBmpMgr::Get_Instance()->Find_Image(L"SCOREICON"), 0, 0, 50, 50, RGB(214, 214, 214));
#pragma endregion
	}

	if (iScrept > 5)//우측 조건달성여부
	{
		if (m_iCutIn[1] < WINCX)
		{
			GdiTransparentBlt(hbackDC, m_iCutIn[1], WINCY * 0.5 - 100, 400, 200
				, CBmpMgr::Get_Instance()->Find_Image(L"SUBMISSIONCUTIN")
				, 0, 0, 400, 200, RGB(214, 214, 214));
			m_iCutIn[1] += m_iCutSpeed[1];
			if (m_iCutIn[1] >= WINCX * 0.5)
				++m_iCutSpeed[1];
			else
				--m_iCutSpeed[1];
		}
	}
	if (iScrept > 6)//승패여부
	{
		for (int i = 0; i <= log10(m_iEffectScore[0] + m_iEffectScore[1]); ++i)
		{
			GdiTransparentBlt(hbackDC, (WINCX * 0.5 - 50) + 25 * (int)(log10(m_iEffectScore[0] + m_iEffectScore[1]) - i)
				, 110, 25, 25, CBmpMgr::Get_Instance()->Find_Image(L"NUMBERFONT")
				, 25 * ((( (int)((m_iEffectScore[0] + m_iEffectScore[1]) / pow(10, i)) )) % 10), 0, 25, 25, RGB(214, 214, 214));
		}

		GdiTransparentBlt(hbackDC, WINCX * 0.5 - 100, 100, 50, 50, CBmpMgr::Get_Instance()->Find_Image(L"SCOREICON"), 0, 0, 50, 50, RGB(214, 214, 214));

		GdiTransparentBlt(hbackDC, 267, 543, 83, 262, CBmpMgr::Get_Instance()->Find_Image(L"MINAWIN"), 0, 0, 83, 262, RGB(214, 214, 214));
	}
	
	BitBlt(_hDC, 0, 0, WINCX, WINCY, hbackDC, 0, 0, SRCCOPY);
}

void CDuellOutro::Late_Update()
{
	for (int x = 0; x < 4; ++x)
	{
		for (int y = 0; y < 4; ++y)
		{
			CookingPot[0][y][x]->Late_Update();
			CookingPot[1][y][x]->Late_Update();
		}
	}
}

void CDuellOutro::Enter(){}

void CDuellOutro::set_Gemtype(int _gemtype, int _potnum, int _y, int _x)
{
	CookingPot[_potnum][_y][_x]->Set_Gemtype(_gemtype);
	CookingPot[_potnum][_y][_x]->make_Framekey();
}

void CDuellOutro::key_input()
{
	if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::W))
	{
		++iScrept;
		switch (iScrept)
		{
		case OUTRO_LEFTMARK:
			break;

		case OUTRO_LEFTSCORE://첫음식
			CSoundMgr::Get_Instance()->StopSound(SOUND_ARMADILLOATTACK);
			CSoundMgr::Get_Instance()->PlaySoundW(L"VO_Paz_daish.wav", SOUND_ARMADILLOATTACK, 1.f);
			break;

		case OUTRO_LEFTSUBJECT:
			if (CUIMgr::Get_Instance()->Judge(0, FoodTaste(0)))
			{
				CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
				CSoundMgr::Get_Instance()->PlaySoundW(L"ui_restaurant_order_correct.wav", SOUND_COOKUI, 1.f);
				iScore[0] += 100;
				m_iCutIn[0] = 0;
			}
			else
			{
				CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
				CSoundMgr::Get_Instance()->PlaySoundW(L"ui_global_score_down.wav", SOUND_COOKUI, 1.f);
				iScore[0] -= 100;
				m_iCutIn[0] = WINCX + 1;
			}
			break;

		case OUTRO_RIGHTMARK:// 둘째음식
			break;

		case OUTRO_RIGHTSCORE://점수확인
			CSoundMgr::Get_Instance()->StopSound(SOUND_ARMADILLOATTACK);
			CSoundMgr::Get_Instance()->PlaySoundW(L"VO_DelightedVO_Vivian_04_Vivian_ibmee.wav", SOUND_ARMADILLOATTACK, 1.f);
			break;

		case OUTRO_RIGHTSUBJECT:
			if (CUIMgr::Get_Instance()->Judge(1, FoodTaste(1)))
			{
				CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
				CSoundMgr::Get_Instance()->PlaySoundW(L"ui_restaurant_order_correct.wav", SOUND_COOKUI, 1.f);
				iScore[1] += 100;
				m_iCutIn[1] = 0;
			}
			else
			{
				CSoundMgr::Get_Instance()->StopSound(SOUND_COOKUI);
				CSoundMgr::Get_Instance()->PlaySoundW(L"ui_global_score_down.wav", SOUND_COOKUI, 1.f);
				iScore[1] -= 100;
				m_iCutIn[1] = WINCX + 1;
			}
			break;

		case OUTRO_WINNERCALL:
			if (iScore[0] + iScore[1] >= iGoalScore)//승리
			{
				CSoundMgr::Get_Instance()->StopAll();
				CSoundMgr::Get_Instance()->StopSound(SOUND_CHEEPCHIVOICE);
				CSoundMgr::Get_Instance()->PlaySoundW(L"music_ingame_fanfare_final_intro.wav", SOUND_CHEEPCHIVOICE, 1.f);
				CSoundMgr::Get_Instance()->StopSound(SOUND_ARMADILLOATTACK);
				CSoundMgr::Get_Instance()->PlaySoundW(L"VO_Kamin_MinaVictor_Day2B_01_Kamin_asvft.wav", SOUND_ARMADILLOATTACK, 1.f);				
				CSoundMgr::Get_Instance()->PlaySoundW(L"VO_MinaKitchenVO_Win.wav", SOUND_PLAYERVOICE, 1.f);
			}
			else
			{
				//CSceneMgr::Get_Instance()->Scene_Change(SC_BRIGADETOWN);
			}
			break;

		case OUTRO_WINNGSOUND:
			if (iScore[0] + iScore[1] >= iGoalScore)
			{
				CSoundMgr::Get_Instance()->StopSound(SOUND_CHEEPCHIVOICE);
				CSoundMgr::Get_Instance()->PlayBGM(L"music_ingame_fanfare_final_loop.wav", 1.f);
			}
			break;
		default:
			break;
		}
		
	}
}

HDC CDuellOutro::RenderGem(int _iGemtype)
{
	if (_iGemtype > 8)
		return NULL;
	else if (_iGemtype == 11)
		return NULL; //뼈

	switch (_iGemtype % 3)
	{
	case 0://R
		return CBmpMgr::Get_Instance()->Find_Image(L"GEMENERGY_RED");
	case 1://G
		return CBmpMgr::Get_Instance()->Find_Image(L"GEMENERGY_GREEN");
	case 2://B
		return CBmpMgr::Get_Instance()->Find_Image(L"GEMENERGY_BLUE");
	}
}

TASTETYPE CDuellOutro::FoodTaste(int _ipotnum)
{
	int iRed(0);
	int iGreen(0);
	int iBlue(0);
	for (int y = 0; y < 4; ++y)
	{
		for (int x = 0; x < 4; ++x)
		{
			if (CookingPot[_ipotnum][y][x]->get_Gemtype() == 9)
				continue;
			switch (CookingPot[_ipotnum][y][x]->get_Gemtype() % 3)
			{
			case 0:
				iRed += 1 + 2 * (CookingPot[_ipotnum][y][x]->get_Gemtype() / 3);
				break;
			case 1:
				iGreen += 1 + 2 * (CookingPot[_ipotnum][y][x]->get_Gemtype() / 3);
				break;
			case 2:
				iBlue += 1 + 2 * (CookingPot[_ipotnum][y][x]->get_Gemtype() / 3);
				break;
			default:
				break;
			}
		}
	}
	int itaste = max(max(iRed, iBlue), iGreen);
	if (itaste == iRed)
		return TASTE_RED;
	else if (itaste == iBlue)
		return TASTE_BLUE;
	else
		return TASTE_GREEN;

	return TASTETYPE();
}
