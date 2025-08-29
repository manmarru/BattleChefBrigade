#include "stdafx.h"
#include "ScrollMgr.h"

CScrollMgr* CScrollMgr::m_pInstance = nullptr;

CScrollMgr::CScrollMgr() : m_fScrollX(0.f), m_fScrollY(0.f), m_fDelayX(0), m_fDelayY(0)
{
}

CScrollMgr::~CScrollMgr()
{
}

void CScrollMgr::Update()
{
	//창 안벗어나게 만들기
	if (m_fScrollX >= m_fStartPointX)
	{
		m_bIsXScroll = false;
	}
	else if (m_fScrollX <= -m_fEndPointX)
	{
		m_bIsXScroll = false;
	}
	else
	{
		m_bIsXScroll = true;
	}

	if (m_fScrollY >= m_fStartPointY)
	{
		m_bIsYScroll = false;
	}
	else if (m_fScrollY <= -m_fEndPointY)
	{
		m_bIsYScroll = false;
	}
	else
	{
		m_bIsYScroll = true;
	}


	//부드럽게 따라오게 업데이트
	if (m_bIsXScroll)
		m_fDelayX += (m_fScrollX - m_fDelayX) * 0.1f;

	if(m_bIsYScroll)
		m_fDelayY += (m_fScrollY - m_fDelayY) * 0.1f;


}
