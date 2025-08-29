#pragma once

#pragma region 테스트용 cmd 생성
//#ifdef UNICODE
//#pragma comment(linker, "/entry:wWinMainCRTStartup /subsystem:console")
//#else
//#pragma comment(linker, "/entry:WinMainCRTStartup /subsystem:console")
//#endif
#pragma endregion
extern	HWND		g_hWnd;

#define			WINCX		1200
#define			WINCY		800

#define			PURE		= 0

#define			OBJ_NOEVENT		0
#define			OBJ_DEAD		1

#define			PI			3.141592f



#define DECLARE_SINGLE(classname)      \
private:                        \
   classname() {}                  \
public:                           \
   static classname* Get_Instance()      \
   {                           \
      static classname s_instance;   \
      return &s_instance;            \
   }




#define			VK_MAX		0xff
#define			RADIAN(angle)	angle * (3.141592f / 180)		
#define			ObjMgr		CObjMgr::Get_Instance()

enum SCENEID 
{
	SC_TITLE
	, SC_TUTORIAL
	, SC_BRIGADETOWN
	, SC_FOREST
	, SC_COOKING
	, SC_DUELLINTRO
	, SC_DUELLOUTRO
	, SC_RESULT
	, SC_END 
};

enum CHANNELID
{
	SOUND_EFFECT
	, SOUND_BGM
	, SOUND_PLAYERVOICE
	, SOUND_PLAYERATTACK	//공격소리
	, SOUND_PLAYERHIT		//타격음

	, SOUND_ARMADILLOVOICE
	, SOUND_ARMADILLOATTACK

	, SOUND_BERRYBUSH
	, SOUND_BAURENVOICE
	, SOUND_CHEEPCHIVOICE
	, SOUND_DRAGONVOICE
	, SOUND_PLANTBUGVOICE
	, SOUND_MONSTERATTACK

	, SOUND_FIRE
	, SOUND_SPINE

	, SOUND_MANIPULATEGEM
	, SOUND_COOKUI
	, SOUND_GEMCOMBINE
	, MAXCHANNEL
};

// PLAYERSTATE 수정
enum OBJSTATE //행동타입
{
	OBJSTATE_IDLE
	, OBJSTATE_CROUCH
	, OBJSTATE_RUN
	, OBJSTATE_JUMP
	, OBJSTATE_ATTACKED

	, OBJSTATE_DODGE
	, OBJSTATE_JABA
	, OBJSTATE_JABB
	, OBJSTATE_JABC
	, OBJSTATE_JUMPJABA
	, OBJSTATE_JUMPJABB
	, OBJSTATE_JUMPJABC
	, OBJSTATE_UPPERCUT
	, OBJSTATE_HEAVYATTACK

	, OBJSTATE_STIR //요리장
	, OBJSTATE_FLAMEON

	, OBJSTATE_SWIPE	//드래곤
	, OBJSTATE_BACKHAND
	, OBJSTATE_FIREINTRO

	, OBJSTATE_CHARGE //바우런
	, OBJSTATE_HEADBUTT // 이게 박치기임

	, OBJSTATE_SPIN // 아르마딜로 스핀
	, OBJSTATE_SHOOT
	, OBJSTATE_STUN //포먹돼

	, OBJSTATE_BITE // 플랜트버그 물기

	, OBJSTATE_DEAD
	, OBJSTATE_END
};

enum STANDTYPE //바닥
{
	STAND_GROUND
	, STAND_JUMP
	, STAND_FALLING
	, STAND_END
};

enum AGGROLEVEL //몬스터 어그로
{
	UNRECOGNIZE,	// 미인식
	RECOGNIZE,		// 인식
	ATTACK			// 공격
};

enum OBJID
{
	OBJ_PLAYER
	, OBJ_MONSTER
	, OBJ_PLAYERATTACK
	, OBJ_ENEMYATTACK
	, OBJ_MOUSE
	, OBJ_FOOD
	, OBJ_END 
};

enum MONSTERID 
{
	MONNSTER_DRAGON
	, MONSTER_BAUREN
	, MONSTER_PLANTBUG
	, MONSTER_BOSSBIRD
	, MONSTER_CHEEPCHI
	, MONSTER_BERRYBUSH

	, MONSTER_HYDRA
	, MONSTER_LOBSTER
	, MONSTER_ARMADILLO
	, MONSTER_BABYHYDRA

	, MONSTER_END
};

enum ATTACKTYPE //발사체(또는 근접)
{
	JABA
	, JABB
	, JABC
	
	, JUMPJABA
	, JUMPJABB
	, JUMPJABC

	, HEAVYATTACK
	, UPPERCUT

	, DRAGONFIRE  //드래곤
	, SWIPE
	, BACKHAND

	, CHARGE		//바우런
	, HEADBUTT

	, SPIN			//아르마딜로
	, ARMADILLOSHOOT
	, PLANTBUGBITE //플랜트버그

	, ATTACK_END
};

enum ANITYPE	//애니 반복여부
{
	LOOP
	, STOP
	, SINGLE
	, BACKTOIDLE
	, FIREINTRO

	, INTRO
	, OUTTRO

	, ANI_END
};

enum DIRECTION
{
	LEFT,
	RIGHT,
	UP,
	DOWN,
	DIR_END
};

enum ITEMPLACE {ITEM_FIELD, ITEM_INVENTORY, ITEM_STORAGE, ITEM_END};

enum TASTETYPE {TASTE_RED, TASTE_GREEN, TASTE_BLUE, TASTE_END};

enum OUTRO {
	OUTRO_STANDING
	, OUTRO_LEFTMARK
	, OUTRO_LEFTSCORE
	, OUTRO_LEFTSUBJECT
	, OUTRO_RIGHTMARK
	, OUTRO_RIGHTSCORE
	, OUTRO_RIGHTSUBJECT
	, OUTRO_WINNERCALL
	, OUTRO_WINNGSOUND
	, OUTRO_END
};

typedef enum LineType
{
	HORIZONTAL,
	VIRTICAL,
	TYPE_END

}LINETYPE;

//가이드키 + 키설정
enum COOKUI { COOK_POT, COOK_STIR, COOK_DROP, COOK_INGREDINET, COOK_END };



struct fPOINT
{
	float fX;
	float fY;
};

struct LineInfo
{
	fPOINT fFirst;
	fPOINT fSecond;
	LineType eType;
};

typedef struct tagInfo
{
	float		fX;
	float		fY;

	float		fCX;
	float		fCY;

}INFO;

template<typename T>
void Safe_Delete(T& Temp)
{
	if (Temp)
	{
		delete Temp;
		Temp = nullptr;
	}
}

template<typename T>
void Safe_Delete_Array(T& Temp)
{
	if (Temp)
	{
		delete[] Temp;
		Temp = nullptr;
	}
}

typedef struct tagFrame
{
	int		iFrameStart;
	int		iFrameEnd;
	int		iMotion;
	DWORD	dwSpeed;
	DWORD	dwTime;
}FRAME;


struct DeleteObj
{
	template<typename T>
	void		operator()(T& Obj)
	{
		if (Obj)
		{
			delete Obj;
			Obj = nullptr;
		}
	}
};

struct DeleteMap
{
	template<typename T>
	void		operator()(T& MyPair)
	{
		if (MyPair.second)
		{
			delete MyPair.second;
			MyPair.second = nullptr;
		}
	}
};


// 일치하는 키 찾는 조건자
class CStringCmp
{

public:
	CStringCmp(const TCHAR* pString) : m_pString(pString) {}

public:
	template<typename T>
	bool operator()(T& MyPair)
	{
		// 문자열 두개 비교 -> 왼쪽이 작으면 음수, 같으면 0, 오른쪽이 작으면 양수
		return !lstrcmp(m_pString, MyPair.first);	// 같으면 true, 다르면 false 반환
	}

private:
	const	TCHAR* m_pString;
};