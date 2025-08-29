#pragma once
class CScrollMgr
{
private:
	CScrollMgr();
	~CScrollMgr();

public :
	void Update();


public:
	static CScrollMgr* Get_Instance()
	{
		if (!m_pInstance)
		{
			m_pInstance = new CScrollMgr;
		}
		return m_pInstance;		//매니저 반환
	}
	static void Destroy()
	{
		if (m_pInstance)
		{
			delete m_pInstance;
			m_pInstance = nullptr;
		}
	}

	float Get_ScrollX() { return m_fDelayX; };
	float Get_ScrollY() { return m_fDelayY; };


	void Move_ScrollX(float _fX) { m_fScrollX += _fX; }
	void Move_ScrollY(float _fY) { m_fScrollY += _fY; }
	void Set_ScrollX(float _fX) { m_fScrollX = _fX; }
	void Set_ScrollY(float _fY) { m_fScrollY = _fY; }
	void Set_DelayX(float _fX) { m_fDelayX = _fX; }
	void Set_DelayY(float _fY) { m_fDelayY = _fY; }

	void Set_WorldPointX(float _fStart, float _fEnd)
	{
		m_fStartPointX = _fStart; m_fEndPointX = _fEnd;
	}
	void Set_WorldPointY(float _fStart, float _fEnd)
	{
		m_fStartPointY = _fStart; m_fEndPointY = _fEnd;
	}

private:
	bool m_bIsYScroll;
	bool m_bIsXScroll;


	static CScrollMgr* m_pInstance;
	float m_fScrollX;
	float m_fScrollY;

	float m_fDelayX;
	float m_fDelayY;

	float m_fStartPointX;
	float m_fStartPointY;
	float m_fEndPointX;
	float m_fEndPointY;

};

