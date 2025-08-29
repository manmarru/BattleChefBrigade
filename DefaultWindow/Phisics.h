#pragma once

class CObj;

class CPhisics
{
private:
	CPhisics();
	~CPhisics();

public:
	void		Initialize();
	

public:
	static CPhisics* Get_Instance()
	{
		if (!m_pInstance)
			m_pInstance = new CPhisics;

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

	void DownGravity(CObj* _Obj);
	void Friction(CObj* _Obj);

private:
	static CPhisics* m_pInstance;
	const float m_fGravity;
	const float m_fFirction;
};

