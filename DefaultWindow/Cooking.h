#pragma once
#include "Stage.h"

class CGem;
class CFood;
class CCookingMina;

class CCooking :
    public CStage
{
public:
	CCooking();
	virtual ~CCooking();

public:
	virtual void Initialize();
	virtual void Release();
	virtual void Update();
	virtual void Render(HDC _hDC);
	virtual void Late_Update();
	virtual void Enter() override;

	//각 위치의 JAM 출력
	HDC			RenderJam(int _iJamtype);
	void		RenderTarget(HDC _hDC, int _y, int _x);
	void		RenderPot(HDC _hDC);

	void		TurningQ(int _left, int _top); //반시계
	void		TurningE(int _left, int _top); //시계

	void		Key_input();
	void		CombineGem();
	void		FallingGem();
	bool		Drop(CObj* _food, int _dropnum);
	void		CountEmpty();
	int			get_SubmitGemtype(int _potnum, int _y, int _x);
	int			get_score(int _potnum) { return m_iScore[_potnum]; }
	TASTETYPE	tasting(int _potnum);
	
	
private:
	CGem*	CookingPot[2][4][4];
	int		m_iSubmit[2][4][4];
	const TCHAR* m_pCookLeft = L"";
	const TCHAR* m_pCookRight = L"";
	const TCHAR* m_pFrameKey = L"";

	CCookingMina* m_cMina;
	COOKUI m_eCookUI;
	FRAME m_tFrame;
	POINT m_tPoint;
	int m_iDropPoint; //음식넣기
	int m_iPotNum;
	int m_iSelectedIngredient;
	int m_iDelay;
	int m_EmptySpace[2][4];
	int m_iScore[2];
	int m_iEffectScore[2];
	bool m_bStart;
	bool m_bFlameOn[2];
	bool m_bLightOn[2];
	int m_iSubmitCnt;
};