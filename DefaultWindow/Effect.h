#pragma once
class CEffect
{
public:
	CEffect();
	virtual ~CEffect();

public:
	virtual void Initialize();
	virtual int Update();
	virtual void Late_Update();
	virtual void Render(HDC _hDC);
	virtual void Release();

	void Move_frame();
	void Motion_Change();

	INFO get_INFO() { return m_tInfo; }
	RECT get_RECT() { return m_tRect; }
	FRAME get_frame() { return m_tFrame; }
	const TCHAR* get_FrameKey() { return m_pFrameKey; }
	void set_INFO(INFO _info) { m_tInfo = _info; }
	void set_RECT(RECT _rect) { m_tRect = _rect; }
	void set_FRAME(FRAME _frame) { m_tFrame = _frame; }
	void set_framekey(const TCHAR* _framekey) { m_pFrameKey = _framekey; }

private:

	bool m_bEnd;
	INFO m_tInfo;
	RECT m_tRect;
	FRAME		m_tFrame;
	const TCHAR* m_pFrameKey = L"";
	ANITYPE	m_eAnitype;
};

