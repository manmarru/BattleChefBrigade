#pragma once
#include "stdafx.h"
#include "EffectMgr.h"
#include "BmpMgr.h"

CEffectMgr* CEffectMgr::m_pInstance = nullptr;

CEffectMgr::CEffectMgr()
{
}

CEffectMgr::~CEffectMgr()
{
	Release();
}

void CEffectMgr::Initialize()
{//어택 이미지 로드도 여기서 함
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/Fx/heavyAttackFX.bmp", L"HEAVYATTACKFX");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/Dragon/fireFX.bmp", L"FIRE");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Monster/armadillo/spine.bmp", L"SPINE");

	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/cookingFlame/cookingFlame.bmp", L"COOKINGFLAME");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/cookingFlame/cookingFlameIntro.bmp", L"COOKINGFLAMEINTRO");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/cookingFlame/cookingFlameOutro.bmp", L"COOKINGFLAMEOUTRO");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/carveFX.bmp", L"CARVEFX");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Cooking/carveFX2.bmp", L"CARVEFX2");

	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/Fx/jabA.bmp", L"JABAFX");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/Fx/jabB.bmp", L"JABBFX");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/Fx/jabC.bmp", L"JABCFX");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/Fx/jumpjabFXA.bmp", L"JUMPJABAFX");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/Fx/jumpjabFXB.bmp", L"JUMPJABBFX");
	CBmpMgr::Get_Instance()->Insert_Bmp(L"../Image/Player/Fx/jumpjabFXC.bmp", L"JUMPJABCFX");
}

void CEffectMgr::Update()
{
	for (auto iter = listEffect.begin(); iter != listEffect.end();)
	{
		if ((*iter)->Update() == OBJ_DEAD)
		{
			if ((*iter)->get_FrameKey() == L"COOKINGFLAMEINTRO")
			{
				AddEffect({ (*iter)->get_INFO().fX, (*iter)->get_INFO().fY,175,75 }, { 0,6,0,50, GetTickCount() }, L"COOKINGFLAME");
			}
			Safe_Delete<CEffect*>(*iter);
			iter = listEffect.erase(iter);
			continue;
		}
		++iter;
	}
}

void CEffectMgr::Late_Update()
{
	for (auto iter : listEffect)
		iter->Late_Update();
}

void CEffectMgr::Render(HDC _hDC)
{
	for (auto iter : listEffect)
		iter->Render(_hDC);
}

void CEffectMgr::Release()
{
	for (auto iter : listEffect)
	{
		listEffect.remove(iter);
	}
}

void CEffectMgr::AddEffect(INFO _info, FRAME _frame, const TCHAR* _pFrameKey)
{
	CEffect* pEffect = new CEffect;
	pEffect->set_INFO(_info);
	pEffect->set_framekey(_pFrameKey);
	pEffect->set_FRAME(_frame);
	pEffect->Initialize();
	listEffect.push_back(pEffect);
}
