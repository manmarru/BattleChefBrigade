#pragma once
#include "Effect.h"

class CEffectMgr
{
private:
	CEffectMgr();
	~CEffectMgr();

public:
	static CEffectMgr* Get_Instance()
	{
		if (!m_pInstance)
			m_pInstance = new CEffectMgr;

		return m_pInstance;
	}
	static void Destroy()
	{
		if (m_pInstance)
		{
			delete m_pInstance;
			m_pInstance = nullptr;
		}
	}

public:
	void			Initialize();
	void			Update();
	void			Late_Update();
	void			Render(HDC _hDC);
	void			Release();

	void			AddEffect(INFO _info, FRAME _frame, const TCHAR* _pFrameKey);
private:
	static CEffectMgr* m_pInstance;
	list<CEffect*> listEffect;
};

