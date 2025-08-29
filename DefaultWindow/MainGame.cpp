#include "stdafx.h"
#include "MainGame.h"
#include "Monster.h"
#include "AbstractFactory.h"

#include "CollisionMgr.h"
#include "ObjMgr.h"
#include "KeyMgr.h"
#include "ScrollMgr.h"
#include "LineMgr.h"
#include "BmpMgr.h"
#include "SceneMgr.h"
#include "UIMgr.h"
#include "EffectMgr.h"

#include "Player.h"
#include "Tutorial.h"
#include "Title.h"
#include "SoundMgr.h"

CMainGame::CMainGame() : m_iFPS(0), m_dwTime(GetTickCount()), m_hDC(NULL)
{
	ZeroMemory(m_szFPS, sizeof(m_szFPS));
}

CMainGame::~CMainGame()
{
	Release();
}

void CMainGame::Initialize()
{
	m_hDC = GetDC(g_hWnd);
	CSoundMgr::Get_Instance()->Initialize();
	ObjMgr->Initialize();
	CSceneMgr::Get_Instance()->Initialize();
	CSceneMgr::Get_Instance()->Scene_Change(SC_TITLE);
	CUIMgr::Get_Instance()->Initialize();
	KeyMgr::Get_Instance()->Initailize();
	CEffectMgr::Get_Instance()->Initialize();
}

void CMainGame::Update()
{
	CSceneMgr::Get_Instance()->Update();
	KeyMgr::Get_Instance()->Update();
	if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::KEY_1))
	{
		CSceneMgr::Get_Instance()->Scene_Change(SC_TUTORIAL);
	}

	if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::KEY_2))
	{
		CSceneMgr::Get_Instance()->Scene_Change(SC_COOKING);
	}

	if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::KEY_3))
	{
		CSceneMgr::Get_Instance()->Scene_Change(SC_FOREST);
	}

}

void CMainGame::Late_Update()
{
	CSceneMgr::Get_Instance()->Late_Update();
}

void CMainGame::Render()
{
	CSceneMgr::Get_Instance()->Render(m_hDC);
	// FPS 출력

#pragma region FPS 출력


	//++m_iFPS;

	//if(m_dwTime + 1000 < GetTickCount())
	//{
	//	swprintf_s(m_szFPS, L"FPS : %d", m_iFPS);
	//	SetWindowText(g_hWnd, m_szFPS);

	//	m_iFPS = 0;
	//	m_dwTime = GetTickCount();
	//}
#pragma endregion
	


}

void CMainGame::Release()
{
	CObjMgr::Destroy();
	CScrollMgr::Destroy();
	CLineMgr::Destroy();
	CBmpMgr::Destroy();
	CSceneMgr::Destroy();
	CUIMgr::Destroy();
	CSoundMgr::Destroy_Instance();
	CEffectMgr::Destroy;
	ReleaseDC(g_hWnd, m_hDC);
}

