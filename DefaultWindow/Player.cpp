#include "stdafx.h"
#include "Player.h"

#include "AbstractFactory.h"
#include "ObjMgr.h"
#include "KeyMgr.h"
#include "ScrollMgr.h"
#include "BmpMgr.h"
#include "Phisics.h"
#include "SoundMgr.h"
#include "UIMgr.h"
#include "EffectMgr.h"

#include "Attack.h"

CPlayer::CPlayer() : m_fTime(0.f), m_bCanDown(false)
{
}

CPlayer::~CPlayer()
{
	Release();
}

void CPlayer::Initialize()
{
	m_eObjID = OBJ_PLAYER;
	m_iHp = 1000;
	m_tInfo = { WINCX / 2.f, WINCY / 2.f, 161.f, 237.f };
	m_fSpeed = 10.f;
	m_fYSpeed = 0.f;
	m_fXSpeed = 0.f;
	m_eDir = LEFT;
	m_eState = OBJSTATE_IDLE;
	m_eStand = STAND_FALLING;
	m_eDir = LEFT;
	m_bCanDown = false;
	m_DWTime = GetTickCount();
#pragma region 이미지 로드
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/Idle.bmp", L"IDLE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/Crouch.bmp", L"CROUCH");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/run.bmp", L"RUN");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/Dodge.bmp", L"DODGE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/jabA.bmp", L"JABA");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/jabB.bmp", L"JABB");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/jabC.bmp", L"JABC");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/Uppercut.bmp", L"UPPERCUT");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/Jump.bmp", L"JUMP");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/JumpjabA.bmp", L"JUMPJABA");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/JumpjabB.bmp", L"JUMPJABB");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/JumpjabC.bmp", L"JUMPJABC");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/heavyAttack.bmp", L"HEAVYATTACK");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/hitMedium03.bmp", L"PLAYERATTACKED");
#pragma endregion

	m_tFrame = { 0, 6, 0, 200, GetTickCount() };
	//m_pFrameKey = L"IDLE";

	
}

void CPlayer::Enter(float _fx, float _fy)
{
	m_eObjID = OBJ_PLAYER;
	m_iHp = 1000;
	m_tInfo = { WINCX / 2.f, WINCY / 2.f, 161.f, 237.f };
	m_fSpeed = 10.f;
	m_fYSpeed = 0.f;
	m_fXSpeed = 0.f;
	m_eDir = LEFT;
	m_eState = OBJSTATE_IDLE;
	m_eStand = STAND_FALLING;
	m_eDir = LEFT;
	m_bCanDown = false;
	m_DWTime = GetTickCount();
}

int CPlayer::Update()
{

	CScrollMgr::Get_Instance()->Set_ScrollX(600 - m_tInfo.fX);
	CScrollMgr::Get_Instance()->Set_ScrollY(400 - m_tInfo.fY);
#pragma region 중력
	if (m_eStand != STAND_GROUND)
		m_fYSpeed += 0.3f;
	else if (m_eStand == STAND_GROUND)
		m_fYSpeed = 0.f;
#pragma endregion


	m_tInfo.fY += m_fYSpeed;
	m_tInfo.fX += m_fXSpeed;

	if (m_iCoolTime <= 0)
	{
		Key_Input();
	}
	else
	{
		m_iCoolTime -= 1;
	}

#pragma region cmd
	//cout << endl;
	//cout << "모션 : " << m_tFrame.iMotion << endl;
	//cout << "현재 프레임 : " << m_tFrame.iFrameStart << endl;
	//cout << endl;
#pragma endregion

	return OBJ_NOEVENT;
}

void CPlayer::Late_Update()
{
	//FALLING -> GROUND
	if (m_eStand == STAND_FALLING && m_bNowGround == true)
	{
		
	}
	
	
	//점프하다 떨어지는 상태로 전환
	if (
		m_fYSpeed > 0.f
		&& m_eStand == STAND_JUMP
		&& m_eState != OBJSTATE_JUMPJABA
		&& m_eState != OBJSTATE_JUMPJABB
		&& m_eState != OBJSTATE_JUMPJABC
		)
	{
		m_eStand = STAND_FALLING;
		m_eState = OBJSTATE_JUMP;
		m_pFrameKey = L"JUMP";
		m_eAniType = STOP;
	}
	
	if (m_eStand == STAND_GROUND && m_eState == OBJSTATE_JUMP)
	{
		m_tFrame.iFrameEnd = 5;
		m_tFrame.dwSpeed = 120;
		m_eState = OBJSTATE_IDLE;
		m_eAniType = LOOP;
	}

#pragma region X마찰력
	m_fXSpeed *= 0.9f;
	if (abs(m_fXSpeed) < 0.1)
	{
		m_fXSpeed = 0.f;
	}
#pragma endregion
	Motion_Change();
	Offset();

	m_tFrame.iMotion = (m_eDir == LEFT) ? 1 : 0;
	__super::Update_Rect();
	__super::Move_Frame();
}

void CPlayer::Render(HDC hDC)
{
	//Rectangle(hDC, (int)m_tRect.left + (int)CScrollMgr::Get_Instance()->Get_ScrollX(), (int)m_tRect.top, (int)m_tRect.right + (int)CScrollMgr::Get_Instance()->Get_ScrollX(), (int)m_tRect.bottom);

#pragma region 디버깅
	//TCHAR szPos[32] = L"";
	//TCHAR szState[32] = L"";
	//TCHAR szStand[32] = L"";
	//TCHAR szcool[32] = L"";
	//swprintf_s(szPos, L"%f, %f ", m_tInfo.fX, m_tInfo.fY);
	//TextOut(hDC, 0, 0, szPos, lstrlen(szPos));
	//swprintf_s(szState, L"%i ", m_eState);
	//TextOut(hDC, 0, 30, szState, lstrlen(szState));
	//swprintf_s(szStand, L"%i ", m_eStand);
	//TextOut(hDC, 0, 60, szStand, lstrlen(szStand));
	//swprintf_s(szcool, L"%i ", m_iCoolTime);
	//TextOut(hDC, 0, 90, szcool, lstrlen(szcool));

#pragma endregion

	int	iScrollX = (int)CScrollMgr::Get_Instance()->Get_ScrollX();
	int	iScrollY = (int)CScrollMgr::Get_Instance()->Get_ScrollY();

	HDC	hMemDC = CBmpMgr::Get_Instance()->Find_Image(m_pFrameKey);


#pragma region 동작 애니메이션

	GdiTransparentBlt(hDC, // 최종적인 그림을 그릴 dc
		(int)m_tRect.left + (int)CScrollMgr::Get_Instance()->Get_ScrollX(), // 복사 받을 위치의 left
		(int)m_tRect.top + (int)CScrollMgr::Get_Instance()->Get_ScrollY(),			 // 복사 받을 위치의 top
		(int)m_tInfo.fCX,			 // 복사 받을 가로 길이
		(int)m_tInfo.fCY,			 // 복사 받을 세로 길이
		hMemDC,					// 비트맵을 가지고 있는 dc
		m_tFrame.iFrameStart * (int)m_tInfo.fCX,	// 출력할 비트맵의 시작 x좌표
		m_tFrame.iMotion * (int)m_tInfo.fCY,		// 출력할 비트맵의 시작 y좌표
		(int)m_tInfo.fCX,			// 출력할 비트맵의 가로 사이즈
		(int)m_tInfo.fCY,			// 출력할 비트맵의 세로 사이즈
		RGB(214, 214, 214));	// 제거할 픽셀의 색상 값
	CPlayer::Move_Frame();
#pragma endregion

}

void CPlayer::Release()
{
}

void CPlayer::Attacked(int _iInput)
{
	m_iHp -= _iInput;
	m_eState = OBJSTATE_ATTACKED;
	m_iCoolTime = m_iCoolTime > 50 ? m_iCoolTime : 50;
}


void CPlayer::Key_Input()
{
	if (m_iCoolTime != 0)
		return;
	//좌우이동
	if (KeyMgr::Get_Instance()->GetButton(KeyType::Right) && m_eState != OBJSTATE_CROUCH)
	{
		if (m_eStand == STAND_GROUND)
		{
			m_eState = OBJSTATE_RUN;
		}
		m_eDir = RIGHT;
		m_tInfo.fX += 8.f;
		//return;
	}
	
	if (KeyMgr::Get_Instance()->GetButtonUp(KeyType::Right) && m_eStand == STAND_GROUND)
	{
		if (m_eStand == STAND_GROUND)
			m_eState = OBJSTATE_IDLE;
		m_eDir = RIGHT;
		return;
	}
	
	if (KeyMgr::Get_Instance()->GetButton(KeyType::Left) && m_eState != OBJSTATE_CROUCH)
	{
		if (m_eStand == STAND_GROUND)
		{
			m_eState = OBJSTATE_RUN;
		}
		m_eDir = LEFT;
		m_tInfo.fX -= 8.f;
		//return;
	}
	
	if (KeyMgr::Get_Instance()->GetButtonUp(KeyType::Left) && m_eStand == STAND_GROUND)
	{
		if(m_eStand == STAND_GROUND)
			m_eState = OBJSTATE_IDLE;
		m_eDir = LEFT;
		return;
	}

	if (KeyMgr::Get_Instance()->GetButtonUp(KeyType::Down) && m_eStand == STAND_GROUND)
	{
		m_eState = OBJSTATE_IDLE;
		return;
	}

	if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::SpaceBar) && (m_eStand == STAND_GROUND))
	{
		CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERATTACK);
		CSoundMgr::Get_Instance()->PlaySoundW(L"player_mina_move_jump.wav", SOUND_PLAYERATTACK, 0.5f);

		m_eStand = STAND_JUMP;
		m_eState = OBJSTATE_JUMP;
		m_fYSpeed = -10.f;

		return;
	}

	//차올리기 , 하향점프
	if (KeyMgr::Get_Instance()->GetButton(KeyType::Down))
	{
		if (KeyMgr::Get_Instance()->GetButton(KeyType::W))
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERATTACK);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_mina_attack_knockback.wav", SOUND_PLAYERATTACK, 1.f);
			CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERVOICE);
			CSoundMgr::Get_Instance()->PlaySoundW(L"VO_MinaCombatVO_Attack_Heavy_Kick.wav", SOUND_PLAYERVOICE, 1.f);
			m_iCoolTime = 100;
			m_eState = OBJSTATE_HEAVYATTACK;
			ObjMgr->Add_Object(OBJ_PLAYERATTACK, CAbstractFactory<CAttack>::Attack(HEAVYATTACK, {m_tInfo.fX, m_tInfo.fY-50, 300,350}, m_eDir == LEFT ? RIGHT:LEFT, 0.f, 0.f));
			m_bHit = false;
			return;
		}

		if (m_eStand == STAND_GROUND)
		{
			m_eState = OBJSTATE_CROUCH;
			return;
		}

		if (KeyMgr::Get_Instance()->GetButton(KeyType::SpaceBar))// 하향점프
		{
			m_iCoolTime = 30;
			m_tInfo.fY += 40;
			m_fYSpeed += 10;
			m_eStand = STAND_JUMP;
			m_eState = OBJSTATE_JUMP;
		}
	}

	//승룡
	if (KeyMgr::Get_Instance()->GetButton(KeyType::Up))
	{
		if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::W) && m_fYSpeed == 0)
		{
			CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERATTACK);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_mina_attack_uppercut.wav", SOUND_PLAYERATTACK, 0.5f);
			m_iCoolTime = 50;
			m_eState = OBJSTATE_UPPERCUT;
			m_eStand = STAND_JUMP;
			m_pFrameKey = L"UPPERCUT";
			m_fYSpeed = -10.f;
			m_bHit = false;
			return;
		}
	}

	//평타 + 대공콤보
	if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::W))
	{
		//대공콤보
		if (m_eStand != STAND_GROUND)
		{
			switch (m_eState)
			{
			case OBJSTATE_JUMPJABB:
				CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERATTACK);
				CSoundMgr::Get_Instance()->PlaySoundW(L"player_mina_attack_jab_03.wav", SOUND_PLAYERATTACK, 0.5f);
				m_iCoolTime = 10;
				m_fYSpeed = -7.f;
				m_eState = OBJSTATE_JUMPJABC;
				m_eStand = STAND_JUMP;
				m_bHit = false;
				ObjMgr->Add_Object(OBJ_PLAYERATTACK, CAbstractFactory<CAttack>::Attack(JUMPJABC, { m_tInfo.fX, m_tInfo.fY, 300,250 }, m_eDir == LEFT ? RIGHT : LEFT, 0, 0));
				return;

			case OBJSTATE_JUMPJABA:
				CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERATTACK);
				CSoundMgr::Get_Instance()->PlaySoundW(L"player_mina_attack_jab_02.wav", SOUND_PLAYERATTACK, 0.5f);
				m_iCoolTime = 10;
				m_fYSpeed = -7.f;
				m_eState = OBJSTATE_JUMPJABB;
				m_eStand = STAND_JUMP;
				m_bHit = false;
				ObjMgr->Add_Object(OBJ_PLAYERATTACK, CAbstractFactory<CAttack>::Attack(JUMPJABB, { m_tInfo.fX, m_tInfo.fY, 300,150 }, m_eDir == LEFT ? RIGHT : LEFT, 0, 0));
				return;

			default:
				CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERATTACK);
				CSoundMgr::Get_Instance()->PlaySoundW(L"player_mina_attack_jab_01.wav", SOUND_PLAYERATTACK, 0.5f);
				m_iCoolTime = 10;
				m_fYSpeed = -3.f;
				m_eState = OBJSTATE_JUMPJABA;
				m_eStand = STAND_JUMP;
				m_bHit = false;
				ObjMgr->Add_Object(OBJ_PLAYERATTACK, CAbstractFactory<CAttack>::Attack(JUMPJABA, { m_tInfo.fX, m_tInfo.fY, 250,250 }, m_eDir == LEFT ? RIGHT : LEFT, 0, 0));
				return;
			}	
		}
		//평타연계
		switch (m_eState)
		{
		case OBJSTATE_JABA:
			CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERATTACK);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_mina_attack_jab_02.wav", SOUND_PLAYERATTACK, 0.5f);
			m_iCoolTime = 17;
			m_eState = OBJSTATE_JABB;
			m_bHit = false;
			ObjMgr->Add_Object(OBJ_PLAYERATTACK, CAbstractFactory<CAttack>::Attack(JABB, { m_tInfo.fX, m_tInfo.fY, 250,250 }, m_eDir == LEFT ? RIGHT : LEFT, 0, 0));
			break;
			
		case OBJSTATE_JABB:
			CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERATTACK);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_mina_attack_jab_03.wav", SOUND_PLAYERATTACK, 0.5f);
			m_iCoolTime = 25;
			m_eState = OBJSTATE_JABC;
			m_bHit = false;
			ObjMgr->Add_Object(OBJ_PLAYERATTACK, CAbstractFactory<CAttack>::Attack(JABC, { m_tInfo.fX, m_tInfo.fY+10, 300,300 }, m_eDir == LEFT ? RIGHT : LEFT, 0, 0));
			break;

		default:
			CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERATTACK);
			CSoundMgr::Get_Instance()->PlaySoundW(L"player_mina_attack_jab_01.wav", SOUND_PLAYERATTACK, 0.5f);
			m_iCoolTime = 13;
			m_eState = OBJSTATE_JABA;
			m_bHit = false;
			ObjMgr->Add_Object(OBJ_PLAYERATTACK, CAbstractFactory<CAttack>::Attack(JABA, {m_tInfo.fX, m_tInfo.fY, 200,200}, m_eDir == LEFT ? RIGHT:LEFT, 0, 0));
			break;
		}
	}
	
	//대쉬
	if (KeyMgr::Get_Instance()->GetButton(KeyType::A))
	{
		CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERATTACK);
		CSoundMgr::Get_Instance()->PlaySoundW(L"player_mina_attack_dodge.wav", SOUND_PLAYERATTACK, 0.5f);
		m_iCoolTime = 30;
		m_eState = OBJSTATE_DODGE;
		m_fXSpeed = 40.f * ((m_eDir == LEFT) ? -1 : 1);
		return;
	}
	
	if (KeyMgr::Get_Instance()->GetButtonDown(KeyType::S))
	{
		CSoundMgr::Get_Instance()->StopSound(SOUND_PLAYERATTACK);
		CSoundMgr::Get_Instance()->PlaySoundW(L"player_mina_move_dropoff_item.wav", SOUND_PLAYERATTACK, 1.f);
		CUIMgr::Get_Instance()->Remove_Food(m_tInfo.fX, m_tInfo.fY);
	}

	return;
}

void CPlayer::Offset()
{
	int		iOffSetminX = 100;
	int		iOffSetmaxX = 700;
	int		iOffSetminY = 100;
	int		iOffSetmaxY = WINCY - 100;

	float	fScrollX = CScrollMgr::Get_Instance()->Get_ScrollX();
	float	fScrollY = CScrollMgr::Get_Instance()->Get_ScrollY();

	// 최소보다 왼쪽으로 가면 그 외에는 다 오른쪽으로 오는 거니까 +
	if ((float)iOffSetminX > m_tInfo.fX + fScrollX)
		CScrollMgr::Get_Instance()->Move_ScrollX(m_fSpeed);

	// 최대보다 오른쪽으로 가면 그 외에는 다 왼쪽으로 가는 거니까 -
	if ((float)iOffSetmaxX < m_tInfo.fX + fScrollX)
		CScrollMgr::Get_Instance()->Move_ScrollX(-m_fSpeed);

	if((float)iOffSetminY > m_tInfo.fY + fScrollY)
		CScrollMgr::Get_Instance()->Move_ScrollY(m_fSpeed);

	if ((float)iOffSetmaxY < m_tInfo.fY + fScrollY)
		CScrollMgr::Get_Instance()->Move_ScrollY(-m_fSpeed);
}

void CPlayer::Motion_Change()
{ 
	if (m_ePreState != m_eState)
	{
		float fPreCY(m_tInfo.fCY);
		m_ePreState = m_eState;
		m_tFrame.iFrameStart = 0; //가로시작값
		m_tFrame.iMotion = (m_eDir == LEFT) ? 1 : 0; // 세로값
		m_tFrame.dwTime = GetTickCount();
		switch (m_eState)
		{
		case OBJSTATE_IDLE:

			m_tFrame.iFrameEnd = 5; // 끝나는 사진 장수
			//m_tInfo.fCY += (m_tInfo.fCY - 237) * 0.5;
			m_tInfo.fCX = 161;
			m_tInfo.fCY = 237;
			m_tFrame.dwSpeed = 120;
			m_pFrameKey = L"IDLE";
			m_eAniType = LOOP;

			break;

		case OBJSTATE_CROUCH:
			m_tInfo.fCX = 115.f;
			m_tInfo.fCY = 133.f;
			m_tFrame.iFrameEnd = 0;	
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"CROUCH"; 
			m_eAniType = SINGLE;
			break;

		case OBJSTATE_RUN:
			m_tInfo.fCX = 200.f;
			m_tInfo.fCY = 231.f;
			m_tFrame.iFrameEnd = 7;
			m_tFrame.dwSpeed = 130;
			m_pFrameKey = L"RUN";
			m_eAniType = LOOP;
			break;

		case OBJSTATE_JUMP:
			if (m_eStand == STAND_FALLING)
			{
				m_tFrame.iFrameStart = 2;
			}
			m_tInfo.fCX = 124.f;
			m_tInfo.fCY = 237.f;
			m_tFrame.iFrameEnd = 4;
			m_tFrame.dwSpeed = 150;
			m_pFrameKey = L"JUMP";
			m_eAniType = STOP;
			break;

		case OBJSTATE_DODGE:
			m_tInfo.fCX = 200.f;
			m_tInfo.fCY = 207.5f;
			m_tFrame.iFrameEnd = 5;
			m_tFrame.dwSpeed = 50;
			m_pFrameKey = L"DODGE";
			m_eAniType = BACKTOIDLE;
			break;

		case OBJSTATE_JABA:
			m_tInfo.fCX = 200.f;
			m_tInfo.fCY = 250.f;
			m_tFrame.iFrameEnd = 3;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"JABA";
			m_eAniType = BACKTOIDLE;
			break;

		case OBJSTATE_JABB:
			m_tInfo.fCX = 200.f;
			m_tInfo.fCY = 300.f;
			m_tFrame.iFrameEnd = 3;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"JABB";
			m_eAniType = BACKTOIDLE;
			break;

		case OBJSTATE_JABC:
			m_tInfo.fCX = 200.f;
			m_tInfo.fCY = 250.f;
			m_tFrame.iFrameEnd = 5;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"JABC";
			m_eAniType = BACKTOIDLE;
			break;

			
		case OBJSTATE_JUMPJABA:
			m_tInfo.fCX = 201.f;
			m_tInfo.fCY = 184.f;
			m_tFrame.iFrameEnd = 1;
			m_tFrame.dwSpeed = 150;
			m_pFrameKey = L"JUMPJABA";
			m_eAniType = BACKTOIDLE;
			break;

		case OBJSTATE_JUMPJABB:
			m_tInfo.fCX = 150.f;
			m_tInfo.fCY = 170.f;
			m_tFrame.iFrameEnd = 2;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"JUMPJABB";
			m_eAniType = BACKTOIDLE;
			break;

		case OBJSTATE_JUMPJABC:
			m_tInfo.fCX = 250.f;
			m_tInfo.fCY = 230.f;
			m_tFrame.iFrameEnd = 3;
			m_tFrame.dwSpeed = 80;
			m_pFrameKey = L"JUMPJABC";
			m_eAniType = BACKTOIDLE;
			break;

		case OBJSTATE_UPPERCUT:
			m_tInfo.fCX = 154.f;
			m_tInfo.fCY = 296.f;
			m_tFrame.iFrameEnd = 0;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"UPPERCUT";
			m_eAniType = SINGLE;
			break;

		case OBJSTATE_HEAVYATTACK:
			m_tInfo.fCX = 250.f;
			m_tInfo.fCY = 280.f;
			m_tFrame.iFrameEnd = 11;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"HEAVYATTACK";
			m_eAniType = BACKTOIDLE;
			break;

		case OBJSTATE_ATTACKED:
			m_tInfo.fCX = 156;
			m_tInfo.fCY = 211;
			m_tFrame.iFrameEnd = 0;
			m_tFrame.dwSpeed = 100;
			m_pFrameKey = L"PLAYERATTACKED";
			m_eAniType = SINGLE;

		case OBJSTATE_DEAD:
			break;

		}
		m_tInfo.fY += (fPreCY - m_tInfo.fCY) * 0.5;
		Update_Rect();
	}
}

void CPlayer::Reset_state()
{
	m_eState = OBJSTATE_IDLE;
	m_fXSpeed = 0; m_fYSpeed = 0;
}

