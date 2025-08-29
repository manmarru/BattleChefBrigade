#pragma once

class CObj;

class CStage
{
public :
	CStage();
	virtual ~CStage();

public :
	virtual void Initialize()		PURE;
	virtual void Release()			PURE;
	virtual void Update()			PURE;
	virtual void Render(HDC _hDC)	PURE;
	virtual void Late_Update()		PURE;
	virtual void Enter()			PURE;

	int		Get_StageNum() { return m_iNumber; }

protected :
	void CreateMonster(float _fX, float _fY);	//오브젝트 리스트에 푸쉬할 객체 생성
	void CreateMonster(float _fX, float _fY, MONSTERID _monsterId);



protected :
	int m_iNumber;		//스테이지 넘버링


};

