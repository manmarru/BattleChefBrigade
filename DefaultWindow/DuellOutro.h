#pragma once
#include "Stage.h"

class CGem;

class CDuellOutro :
    public CStage
{
public:
    CDuellOutro();
    virtual ~CDuellOutro();

public:
	virtual void Initialize();
	virtual void Release();
	virtual void Update();
	virtual void Render(HDC _hDC);
	virtual void Late_Update();
	virtual void Enter();

	void		Plus_score(int _potnum, int _input) { iScore[_potnum] += _input; }
	int			get_goalscore() { return iGoalScore; }
	void		set_goalscore(int _iInput) { iGoalScore = _iInput; }
	void		set_Gemtype(int _gemtype,int _potnum, int _y, int _x);
	void		key_input();
	HDC			RenderGem(int _iJamtype);
	CGem*		CookingPot[2][4][4];
	TASTETYPE	FoodTaste(int _ipotnum);
	
private:
	int iScore[2];
	int iScrept;
	int m_iEffectScore[2];
	bool bDuellEnd;
	int iGoalScore;
	int drumcooltime;
	int iMarkNum[2];
	int m_iCutIn[3];//좌측미션, 우측미션, 점수합계
	int m_iCutSpeed[3];
};

