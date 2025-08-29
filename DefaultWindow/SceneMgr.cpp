#pragma once

#include "stdafx.h"
#include "SceneMgr.h"


CSceneMgr* CSceneMgr::m_pInstance = nullptr;

CSceneMgr::CSceneMgr() : m_pScene(nullptr), m_ePreScene(SC_END), m_eCurScene(SC_TITLE)
{
}


CSceneMgr::~CSceneMgr()
{
	Release();
}


void CSceneMgr::Initialize()
{
	m_vecScene.reserve(SC_END);
	for(int i = 0; i < SC_END; ++i)
		m_vecScene.push_back(nullptr);
	m_pScene = new CTitle;
	m_pScene->Initialize();
	m_ePreScene = SC_TITLE;
	m_eField = SC_FOREST;
}

void CSceneMgr::Scene_Change(SCENEID eID)
{
	m_eCurScene = eID;

	if (m_ePreScene != m_eCurScene)
	{
		m_vecScene[m_ePreScene] = m_pScene;
		m_pScene = nullptr;

		switch (m_eCurScene)
		{
		case SC_TITLE:
			if (m_vecScene[SC_TITLE] == nullptr)
			{
				m_pScene = new CTitle;
				m_pScene->Initialize();
				m_vecScene[SC_TITLE] = m_pScene;
			}
			else 
			{
				m_pScene = m_vecScene[SC_TITLE];
				m_pScene->Enter();
			}
			break;

		case SC_TUTORIAL:
			if (m_vecScene[SC_TUTORIAL] == nullptr)
			{
				m_eField = SC_TUTORIAL;
				m_pScene = new CTutorial;
				m_pScene->Initialize();
				m_vecScene[SC_TUTORIAL] = m_pScene;
			}
			else
			{
				m_eField = SC_TUTORIAL;
				m_pScene = m_vecScene[SC_TUTORIAL];
				m_pScene->Enter();
			}
			break;

		case SC_BRIGADETOWN:
			if (m_vecScene[SC_BRIGADETOWN] == nullptr)
			{
				m_eField = SC_BRIGADETOWN;
				m_pScene = new CBrigadeTown;
				m_pScene->Initialize();
				m_vecScene[SC_BRIGADETOWN] = m_pScene;
			}
			else
			{
				m_eField = SC_BRIGADETOWN;
				m_pScene = m_vecScene[SC_BRIGADETOWN];
				m_pScene->Enter();
			}
			break;

		case SC_DUELLINTRO:
			if (m_vecScene[SC_DUELLINTRO] == nullptr)
			{
				m_eField = SC_DUELLINTRO;
				m_pScene = new CDuellIntro;
				m_pScene->Initialize();
				m_vecScene[SC_DUELLINTRO] = m_pScene;
			}
			else
			{
				m_eField = SC_DUELLINTRO;
				m_pScene = m_vecScene[SC_DUELLINTRO];
				m_pScene->Initialize();
			}
			break;

		case SC_DUELLOUTRO:
			if (m_vecScene[SC_DUELLOUTRO] == nullptr)
			{
				m_eField = SC_DUELLOUTRO;
				m_pScene = new CDuellOutro;
				m_vecScene[SC_DUELLOUTRO] = m_pScene;
				m_pScene->Initialize();
				for (int y = 0; y < 4; ++y)
				{
					for (int x = 0; x < 4; ++x)
					{
						static_cast<CDuellOutro*>(m_vecScene[SC_DUELLOUTRO])->set_Gemtype(static_cast<CCooking*>(m_vecScene[SC_COOKING])->get_SubmitGemtype(0, y, x), 0, y, x);
						static_cast<CDuellOutro*>(m_vecScene[SC_DUELLOUTRO])->set_Gemtype(static_cast<CCooking*>(m_vecScene[SC_COOKING])->get_SubmitGemtype(1, y, x), 1, y, x);
					}
				}
			}
			else
			{
				m_eField = SC_DUELLOUTRO;
				m_pScene = m_vecScene[SC_DUELLOUTRO];
				m_pScene->Initialize();
			}
			break;

		case SC_COOKING:
			if (m_vecScene[SC_COOKING] == nullptr)
			{
				m_pScene = new CCooking;
				m_pScene->Initialize();
				m_vecScene[SC_COOKING] = m_pScene;
			}
			else
			{
				m_pScene = m_vecScene[SC_COOKING];
				m_pScene->Enter();
			}
			break;

		case SC_FOREST:
			if (m_vecScene[SC_FOREST] == nullptr)
			{
				m_eField = SC_FOREST;
				m_pScene = new CForest;
				m_vecScene[SC_FOREST] = m_pScene;
				m_pScene->Initialize();
			}
			else
			{
				m_eField = SC_FOREST;
				m_pScene = m_vecScene[SC_FOREST];
				m_pScene->Enter();
			}
			break;

		}

		m_ePreScene = m_eCurScene;
	}
}

void CSceneMgr::Scene_Change_Field()
{
	switch (m_eField)
	{
	case SC_TUTORIAL:
		if (m_vecScene[SC_TUTORIAL] == nullptr)
		{
			m_pScene = new CTutorial;
			m_pScene->Initialize();
		}
		else
		{
			m_pScene = m_vecScene[SC_TUTORIAL];
			m_pScene->Enter();
		}
		break;
	case SC_FOREST:
		if (m_vecScene[SC_FOREST] == nullptr)
		{
			m_pScene = new CForest;
			m_pScene->Initialize();
		}
		else
		{
			m_pScene = m_vecScene[SC_FOREST];
			m_pScene->Enter();
		}
		break;
	default:
		if (m_vecScene[SC_FOREST] == nullptr)
		{
			m_pScene = new CForest;
			m_pScene->Initialize();
		}
		else
		{
			m_pScene = m_vecScene[SC_FOREST];
			m_pScene->Enter();
		}
		break;
	}
	m_ePreScene = m_eField;
	m_eCurScene = m_eField;


}

void CSceneMgr::Update()
{
	m_pScene->Update();
}


void CSceneMgr::Late_Update()
{
	m_pScene->Late_Update();
}

void CSceneMgr::Render(HDC hDC)
{
	m_pScene->Render(hDC);
}

void CSceneMgr::Release()
{
	Safe_Delete(m_pScene);
	for (auto iter = m_vecScene.begin(); iter != m_vecScene.end();)
	{
		iter = m_vecScene.erase(iter);
	}
	m_vecScene.clear();
}
