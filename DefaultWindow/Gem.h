#pragma once
class CGem
{
public:
	CGem(int _Jamtype, int _y, int _x);
	CGem();
	~CGem();
public:
	void Initialize();
	void Update();
	void Late_Update();
	void Render(HDC _hDC);
	void Release();

	INFO	get_Info()		{ return m_tinfo; }
	int		get_Gemtype()	{ return iGemtype; }

	void	Render_Outro(HDC _hDC);
	void	Set_Gemtype(int _Gemtype) { iGemtype = _Gemtype; }
	void	Plus_Gemtype(int _Gemtype) { iGemtype += _Gemtype; }
	void	Set_fX(float _fX) { m_tinfo.fX = _fX; }
	void	Set_fY(float _fY) { m_tinfo.fY = _fY; }
	void	Plus_fX(float _fX) { m_tinfo.fX += _fX; }
	void	Plus_fY(float _fY) { m_tinfo.fY += _fY; }
	
	void	make_Framekey(); //프레임키
private: 
	INFO m_tinfo;
	int iGemtype;

	FRAME m_tFrame;
	const TCHAR* m_pFrameKey = L"";

};

