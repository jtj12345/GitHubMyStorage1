#include "pch.h"
#include "CTimeMgr.h"

#include "CCore.h"

CTimeMgr::CTimeMgr()
	: m_llCurCount{}
	, m_llPrevCount{}
	, m_llFrequency{}
	, m_dDT(0.)
	, m_dAcc(0.)
	, m_iCallCount(0)
{

}

CTimeMgr::~CTimeMgr()
{

}
void CTimeMgr::init()
{
	//유니온 맴버들//winapi29화 21분//전부다 8바이트 자료형이다
	m_llPrevCount.QuadPart;
	m_llPrevCount.u;
	m_llPrevCount.u.LowPart;
	m_llPrevCount.u.HighPart;
	m_llPrevCount.LowPart;
	m_llPrevCount.HighPart;


	//현재 카운트
	QueryPerformanceCounter(&m_llPrevCount);
	//초당 카운트 횟수
	QueryPerformanceFrequency(&m_llFrequency);
}

void CTimeMgr::update()//1초동안 프레임카운팅을 센다
{
	QueryPerformanceCounter(&m_llCurCount);

	//이전 프레임의카운팅과, 현재 프레임 카운팅 값의 차이를 구한다.
	m_dDT = (double)(m_llCurCount.QuadPart - m_llPrevCount.QuadPart) / (double)m_llFrequency.QuadPart;

	//이전카운트 값을 현재값으로 갱신(다음번에 계산을 위해서)
	m_llPrevCount = m_llCurCount;

	
#ifdef _DEBUG//디비그인 상황일때만 동작한다
	if (m_dDT > (1. / 60.))//m_dDT값이 1/60보다 커질경우
	{
		m_dDT = (1. / 60.);//안전하게 1/60초로 보장하겠다
	}
#endif//끝
}

void CTimeMgr::render()
{
	++m_iCallCount;
	m_dAcc += m_dDT;// DT 누적

	if (m_dAcc >= 1.)
	{
		m_iFPS = m_iCallCount;
		m_dAcc = 0.;
		m_iCallCount = 0;

		wchar_t szBuffer[255] = {};
		swprintf_s(szBuffer, L"FPS : %d,   DT : %lf", m_iFPS, m_dDT);//프레임 출력하는 함수
		SetWindowText(CCore::GetInst()->GetMainHwnd(), szBuffer);
	}
}

