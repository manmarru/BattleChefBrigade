#include "stdafx.h"
#include "Armadillo.h"

#include "AbstractFactory.h"
#include "BmpMgr.h"
#include "ScrollMgr.h"
#include "CollisionMgr.h"
#include "ObjMgr.h"
#include "Attack.h"
#include "Phisics.h"
#include "SoundMgr.h"

#include "ArmadilloHeart.h"
#include "ArmadilloLiver.h"
#include "ArmadilloRibs.h"

CArmadillo::CArmadillo(){}

CArmadillo::~CArmadillo(){}

void CArmadillo::Initialize()
{
	m_iHp = 20;
	m_tInfo.fCX = 323;
	m_tInfo.fCY = 200;
	m_fXSpeed = 0.f;
	m_fYSpeed = 0.f;
	m_fSpeed = 0.f;
	m_fAggroRange = 500.f;
	m_fFollowRange = 400.f;
	m_fAttackRange = 300.f;
	m_iCoolTime = 0;
	m_originalSpot = { long(m_tInfo.fX), long(m_tInfo.fY) };
	m_eState = OBJSTATE_IDLE;
	m_eStand = STAND_FALLING;
	m_eMonsterID = MONSTER_ARMADILLO;
	m_eDir = LEFT;
	m_pFrameKey = L"ARMADILLOIDLE";
#pragma region 이미지 로드

	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/armadillo/armadilloNeutral.bmp", L"ARMADILLOIDLE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/armadillo/armadilloShoot.bmp", L"ARMADILLOSHOOT");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/armadillo/armadilloSpin.bmp", L"ARMADILLOSPIN");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/armadillo/armadilloWalk.bmp", L"ARMADILLOWALK");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/armadillo/armadilloHitReact.bmp", L"ARMADILLOSTUN");
#pragma endregion
}

int CArmadillo::Update()
{

#pragma region 사망
	if (m_bDead == true)
	{
		ObjMgr->Add_Object(OBJ_FOOD, CAbstractFactory<CArmadilloHeart>::Create(m_tInfo.fX - 100, m_tInfo.fY + 50, ITEM_FIELD));
		ObjMgr->Add_Object(OBJ_FOOD, CAbstractFactory<CArmadilloLiver>::Create(m_tInfo.fX, m_tInfo.fY + 50, ITEM_FIELD));
		ObjMgr->Add_Object(OBJ_FOOD, CAbstractFactory<CArmadilloRibs>::Create(m_tInfo.fX + 100, m_tInfo.fY + 50, ITEM_FIELD));
		return OBJ_DEAD;
	}
#pragma endregion

#pragma region 중력
	if (m_eStand != STAND_GROUND)
		m_fYSpeed += 0.2f;
	else if (m_eStand == STAND_GROUND)
		m_fYSpeed = 0.f;
#pragma endregion

#pragma region X마찰력
	m_fXSpeed *= 0.95f;
	if (abs(m_fXSpeed) < 0.1)
	{
		m_fXSpeed = 0.f;
	}
#pragma endregion
	m_tInfo.fX += m_fXSpeed;
	if (m_iCoolTime == 0)
	{
		FindTarget();
		if (m_eState == OBJSTATE_STUN)
		{
			Update_Rect();
			m_tInfo.fY += m_fYSpeed;
			return OBJ_NOEVENT;
		}
		if (m_iHp == 20)
		{
			switch (m_eAggro)
			{
			case UNRECOGNIZE:
				m_eState = OBJSTATE_IDLE;
				break;

			case RECOGNIZE:
				Attack();
				break;

			case ATTACK:
				Attack();
				break;

			default:
				break;
			}
		}
		else
		{

			switch (m_eAggro)
			{
			case UNRECOGNIZE:
				follow();
				break;

			case RECOGNIZE:
				Attack();
				break;

			case ATTACK:
				Spin();
				break;

			default:
				break;
			}
		}

	}
	else
		--m_iCoolTime;

	Update_Rect();
	m_tInfo.fY += m_fYSpeed;


	return OBJ_NOEVENT;
}

void CArmadillo::Late_Update()
{
	if (m_iHp <= 0)
		m_bDead = true;
}

void CArmadillo::Render(HDC hDC)
{

	Motion_change();
	Move_Frame();
	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Image(m_pFrameKey);

#pragma region 랜더링

	GdiTransparentBlt(hDC, // 최종적인 그림을 그릴 dc
		(int)m_tRect.left + (int)CScrollMgr::Get_Instance()->Get_ScrollX(),// 복사 받을 위치의 left
		(int)m_tRect.top + (int)CScrollMgr::Get_Instance()->Get_ScrollY(),			 // 복사 받을 위치의 top
		(int)m_tInfo.fCX,			 // 복사 받을 가로 길이
		(int)m_tInfo.fCY,			 // 복사 받을 세로 길이
		hMemDC,					// 비트맵을 가지고 있는 dc
		m_tFrame.iFrameStart * (int)m_tInfo.fCX,	// 출력할 비트맵의 시작 x좌표
		m_tFrame.iMotion * (int)m_tInfo.fCY,		// 출력할 비트맵의 시작 y좌표
		(int)m_tInfo.fCX,			// 출력할 비트맵의 가로 사이즈
		(int)m_tInfo.fCY,			// 출력할 비트맵의 세로 사이즈
		RGB(214, 214, 214));	// 제거할 픽셀의 색상 값
#pragma endregion

	Move_Frame();

	//TCHAR szHP[32] = L"";
	//swprintf_s(szHP, L"%i", m_iHp);
	//TextOut(hDC, m_tInfo.fX + CScrollMgr::Get_Instance()->Get_ScrollX()
	//	, m_tInfo.fY + CScrollMgr::Get_Instance()->Get_ScrollY(), szHP, lstrlen(szHP));
}

void CArmadillo::Release(){}

void CArmadillo::Attack()
{
	m_eState = OBJSTATE_SHOOT;
	ObjMgr->Add_Object(OBJ_ENEMYATTACK
		, CAbstractFactory<CAttack>::Attack(ARMADILLOSHOOT
			, { m_tInfo.fX + 180 * (m_eDir == LEFT ? -1 : 1), m_tInfo.fY + 50, 136, 51 }, m_eDir, m_eDir == LEFT ? -2 : 2, 0));
	m_iCoolTime = 100;
}

void CArmadillo::follow()
{
	m_tInfo.fX += (m_eDir == LEFT) ? -1 : 1;
	m_eState = OBJSTATE_RUN;
}

void CArmadillo::Spin()
{
	m_fXSpeed += (m_eDir == LEFT) ? -10 : 10;
	m_eState = OBJSTATE_SPIN;
	m_iCoolTime = 100;
}

void CArmadillo::Attacked(int _iInput)
{
	m_iHp -= _iInput;
}

void CArmadillo::Motion_change()
{
	if (m_ePreState != m_eState)
	{
		float fPreCY(m_tInfo.fCY);
		m_tFrame.iFrameStart = 0; //가로시작값
		m_tFrame.iMotion = (m_eDir == LEFT) ? 1 : 0; // 세로값
		m_tFrame.dwTime = GetTickCount();
		switch (m_eState)
		{
		case OBJSTATE_IDLE:
			CSoundMgr::Get_Instance()->StopSound(SOUND_ARMADILLOATTACK);
			m_tInfo.fCX = 323.f;
			m_tInfo.fCY = 200.f;
			m_tFrame.iFrameEnd = 3;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"ARMADILLOIDLE";
			m_eAniType = LOOP;
			break;
		case OBJSTATE_RUN:
			m_tInfo.fCX = 320.f;
			m_tInfo.fCY = 200.f;
			m_tFrame.iFrameEnd = 7;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"ARMADILLOWALK";
			m_eAniType = LOOP;
			break;
		case OBJSTATE_SPIN:
			m_tInfo.fCX = 350.f;
			m_tInfo.fCY = 250.f;
			m_tFrame.iFrameEnd = 5;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"ARMADILLOSPIN";
			CSoundMgr::Get_Instance()->StopSound(SOUND_ARMADILLOATTACK);
			CSoundMgr::Get_Instance()->PlaySoundW(L"armadillo_spin_loop.wav", SOUND_ARMADILLOATTACK, 1.f);
			m_eAniType = BACKTOIDLE;
			break;
		case OBJSTATE_SHOOT:
			m_tInfo.fCX = 317.6f;
			m_tInfo.fCY = 200.f;
			m_tFrame.iFrameEnd = 4;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"ARMADILLOSHOOT";
			CSoundMgr::Get_Instance()->StopSound(SOUND_ARMADILLOATTACK);
			m_eAniType = BACKTOIDLE;
			break;
		case OBJSTATE_STUN:
			CSoundMgr::Get_Instance()->StopSound(SOUND_ARMADILLOATTACK);
			m_tInfo.fCX = 278.f;
			m_tInfo.fCY = 200.f;
			m_tFrame.iFrameEnd = 0;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"ARMADILLOSTUN";
			m_eAniType = STOP;
			break;
		}
		m_tInfo.fY += (fPreCY - m_tInfo.fCY) * 0.5;
		Update_Rect();
		m_ePreState = m_eState;
	}

}

void CArmadillo::Move_Frame()
{

	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		m_tFrame.dwTime = GetTickCount();

		switch (m_eAniType)
		{
		case LOOP:
			// 다음 프레임으로 넘어감
			++m_tFrame.iFrameStart;
			// 끝나면 처음으로
			if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
				m_tFrame.iFrameStart = 0;
			break;

		case STOP:
			// 끝나면 멈춤
			if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
			{
				++m_tFrame.iFrameStart;
			}
			break;

		case BACKTOIDLE:
			//끝나면 IDLE로
			if (m_eState == OBJSTATE_SPIN && m_tFrame.iFrameStart == 3)
			{
				m_tFrame.iFrameStart = 2;
				break;
			}
			++m_tFrame.iFrameStart;
			if (m_tFrame.iFrameStart > m_tFrame.iFrameEnd)
			{

				m_tFrame.iFrameStart = 0;
				m_eState = OBJSTATE_IDLE;
				m_eAniType = LOOP;
			}
			break;
		default:
			break;
		}
	}
}
