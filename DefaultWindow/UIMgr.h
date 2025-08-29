#pragma once
#include "Obj.h"
#include "Gem.h"

class CFood;

class CUIMgr
{
private:
	CUIMgr();
	~CUIMgr();

public:
	static CUIMgr* Get_Instance()
	{
		if (!m_pInstance)
			m_pInstance = new CUIMgr;
		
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
	void			Release();

	float*			get_clockangle() { return &clockangle; }
	vector<CObj*>	get_Inventory() { return vecInventory; }
	vector<CObj*>	get_Storage() { return vecStorage; }
	int				get_Hp() { return iHP; }
	int				get_score1() { return m_iScore[0]; }
	int				get_score2() { return m_iScore[1]; }
	void			plus_score(int _potnum, int _score) { m_iScore[_potnum] += _score; }
	void			Set_subject(int _num, int _type);
	void			Set_leftcook(const TCHAR* _input) 
	{
		m_leftcook = _input; 
	}
	void			Set_rightcook(const TCHAR* _input) 
	{
		m_rightcook = _input; 
	}

	void			Storage_AfterDrop(int _iIndex);
	void			BagToStorage();
	void			Take_Food(CObj* _food);
	void			Remove_Food(float _fx, float _fy); //필드에 음식 버리기
	void			Render_Clock(HDC _hDC);
	void			Render_Storage(HDC _hDC);
	void			Render_Ingredient(HDC _hDC);
	void			Render_Baggage(HDC _hDC);
	void			Render_Judge(HDC _hDC);
	void			Render_JudgingGem(HDC _hDC);
	void			Render_leftcook(HDC _hDC);
	void			Render_rightcook(HDC _hDC);
	void			Initialize_Judge();

	bool			Judge(int _potnum, int _gemtype);

private:
	static CUIMgr* m_pInstance;
	vector<CObj*> vecInventory;
	vector<CObj*> vecStorage;

	int m_iScore[2];
	float clockangle;
	int iHP;
	CGem* m_iSubject[2];	//심사타입
	CGem* m_iSubTable[2];
	const TCHAR* m_leftcook = L"";
	const TCHAR* m_rightcook = L"";
};

