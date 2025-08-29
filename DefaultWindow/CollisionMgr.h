#pragma once

#include "Obj.h"
class CLine;

class CCollisionMgr
{
public:
	CCollisionMgr();
	~CCollisionMgr();

public:
	static bool Check_Rect(CObj* _Dst, CObj* _Src);

	static DIRECTION Check_Collision_Rect(CObj* _Dst, CObj* _Src); // 충돌방향 반환

	static void After_Collision_Rect(list<CObj*> _Dst, list<CObj*> _Src);	//네모충돌 이걸로

	static void	Collision_Sphere(list<CObj*> _Dst, list<CObj*> _Src);
	static bool Check_Sphere(CObj* pDst, CObj* pSrc);


	static bool Collision_HorizontalLine(CObj* _Dst, CLine* _Src); // 수평선 충돌체크하고 선 위에 올려놓음 + 하향점프확인

	
	static bool Collision_VarticleLine(CObj* _Dst, CLine* _Src); //수직선 충돌체크하고 충돌 전 위치로 돌려놓음

	static void Knockback(CObj* _Dst, int _iLevel, DIRECTION _eDir);
};

