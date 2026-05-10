#include "pch.h"
#include "CAnimation.h"

#include "CTimeMgr.h"

#include "CAnimator.h"
#include "CTexture.h"
#include "CObject.h"


CAnimation::CAnimation()
	:m_pAnimator(nullptr)
	,m_pTex(nullptr)
	,m_iCurFrm(0)//현재 프레임 초기값
	,m_fAccTime(0.f)
	, m_bFinish(false)//초기값은 '마지막 애니매이션이 아니다'
{
}

CAnimation::~CAnimation()
{
}

void CAnimation::update()
{
	if (m_bFinish)//마지막 애니매이션일경우 업데이트 안한다
		return;

	//TimeMgr을 이용한 플레이어 렌더링
	m_fAccTime += fDT;

	if (m_vecFrm[m_iCurFrm].fDuration < m_fAccTime)
	{
		++m_iCurFrm;
		
		if (m_vecFrm.size() <= m_iCurFrm)
		{
			m_iCurFrm = -1;//끝났다는 의미로 -1로 둔다
			m_bFinish = true;//마지막 애니매이션으로 끝내고 다시 처음으로 되돌리기
			m_fAccTime = 0.f;//누적 시간 0으로 초기화
			return;//마지막(m_bFinish) 됬으면 리턴 시킨다
		}
		m_fAccTime = m_fAccTime - m_vecFrm[m_iCurFrm].fDuration;//DT와 프레임 싱크율 맞추기
	}
}

void CAnimation::render(HDC _dc)
{
	if (m_bFinish)//마찬가지로 render도 마지막 애니매이션일경우 업데이트 안한다
		return;

	CObject* pObj = m_pAnimator->GetObj();
	Vec2 vPos = pObj->GetPos();
	vPos += m_vecFrm[m_iCurFrm].vOffset;//Object Position 에 Offset 만큼 추가 이동위치

	//그림그리고 배경화면 분홍색 제거하기
	TransparentBlt(_dc
		, (int)(vPos.x - m_vecFrm[m_iCurFrm].vSlice.x / 2.f)
		, (int)(vPos.y - m_vecFrm[m_iCurFrm].vSlice.y / 2.f)
		, (int)(m_vecFrm[m_iCurFrm].vSlice.x)
		, (int)(m_vecFrm[m_iCurFrm].vSlice.y)
		, m_pTex->GetDC()
		, (int)(m_vecFrm[m_iCurFrm].vLT.x)
		, (int)(m_vecFrm[m_iCurFrm].vLT.y)
		, (int)(m_vecFrm[m_iCurFrm].vSlice.x)
		, (int)(m_vecFrm[m_iCurFrm].vSlice.y)
		, RGB(255,0,255)
	);
}

void CAnimation::Create(CTexture* _pTex, Vec2 _vLT, Vec2 _vSliceSize, Vec2 _vStep, float _fDuration, UINT _iFrameCount)
{
	m_pTex = _pTex;

	tAnimFrm frm = {};
	for (UINT i = 0; i < _iFrameCount; ++i)
	{
		frm.fDuration = _fDuration;
		frm.vSlice = _vSliceSize;
		frm.vLT = _vLT + _vStep * i;

		m_vecFrm.push_back(frm);//푸쉬 백
	}


}
