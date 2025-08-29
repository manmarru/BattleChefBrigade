#pragma once

#include "Define.h"

#include "Title.h"
#include "Tutorial.h"
#include "Cooking.h"
#include "Forest.h"
#include "BrigadeTown.h"
#include "DuellIntro.h"
#include "DuellOutro.h"

class CSceneMgr
{
private:
	CSceneMgr();
	~CSceneMgr();

public:
	static CSceneMgr* Get_Instance()
	{
		if (!m_pInstance)
			m_pInstance = new CSceneMgr;

		return m_pInstance;
	}
	static void		Destroy()
	{
		if (m_pInstance)
		{
			delete m_pInstance;
			m_pInstance = nullptr;
		}
	}

public:
	void			Initialize();
	void			Scene_Change(SCENEID eID);
	void			Scene_Change_Field();
	void			Update();
	void			Late_Update();
	void			Render(HDC hDC);
	void			Release();

	SCENEID			get_Field() { return m_eField; }
private:
	static CSceneMgr* m_pInstance;
	CStage* m_pScene;

	SCENEID					m_ePreScene;
	SCENEID					m_eCurScene;
	SCENEID					m_eField;
	vector<CStage*>			m_vecScene;
};

