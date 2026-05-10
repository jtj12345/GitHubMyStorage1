#include "pch.h"
#include "CMonster.h"


#include"CTimeMgr.h"
#include"CCollider.h"

#include "CResMgr.h"//나중에 다시생각하기
#include "CTexture.h"//나중에 다시생각하기

CMonster::CMonster()
	:m_vCenterPos(Vec2(0.f, 0.f))//충돌체 포지션:충돌체의 위치를 나타낸다
	, m_fSpeed(100.f)
	, m_fMaxDistance(100.f)
	, m_iDir(1)//양방향
	, m_pTex(nullptr)//나중에 다시생각하기
	, m_iHP(5)
{
	//Texture 로딩하기
	m_pTex = CResMgr::GetInst()->LoadTexture(L"MonsterTax", L"texture\\source\\BlockSource\\PlayerBall.bmp");

	CreateCollider();//몬스터 충돌체 설정

	GetCollider()->SetOffsetPos(Vec2(0.f, 0.f));//충돌체 포지션: 오브젝트로 부터의 충돌체의 위치를 다시 설정한다
	GetCollider()->SetScale(Vec2(30.f,30.f));//충돌체 크기
}

CMonster::~CMonster()
{

}


void CMonster::update()
{
	
	Vec2 vCurPos = GetPos();//vCurPos:현재포지션
	return;//몬스터의 이동이 멈춰버림

	//진행방향으로 시간당 m_fSpeed 만큼 이동
	vCurPos.x += fDT * m_fSpeed * m_iDir;

	//배회 거리 기준량을 넘어섰는지 확인
	float fDist= m_fMaxDistance < abs(m_vCenterPos.x - vCurPos.x);
	if (0.f < fDist)//최대거리< (센터(처음)포지션- 현재포지션)
	{
		//방향 변경
		m_iDir *= -1;//반대로 변경시킨다
		vCurPos.x += fDist * m_iDir;
	}


	SetPos(vCurPos);
}

void CMonster::render(HDC _dc)//몬스터 그리기
{
	int iWidth = (int)m_pTex->Width();//입력할때 화면밖인 부분에도 사각형을 만들수 있으므로 UINT가 아닌 int로 했다.//windowsapi23화참조
	int iHeight = (int)m_pTex->Height();

	//몬스터 포지션
	Vec2 vPos = GetPos();

	//TransparentBlt: _dc에 그려진 texture에서 배경색을 투명하게 만드는 함수. BitBlt를 대체한다
	TransparentBlt(_dc
		, int(vPos.x - (float)(iWidth / 2))
		, int(vPos.y - (float)(iHeight / 2))
		, iWidth, iHeight
		, m_pTex->GetDC()
		, 0, 0, iWidth, iHeight
		, RGB(245, 245, 245));
	//iWidth, iHeight:전체를 다 지정할것임(가로,세로길이)m_pTex->GetDC():(원본소스)
	// 0, 0, iWidth, iHeight:원본좌상단으로부터 길이값을 요구
	// RGB(255, 0, 255)):무시할 색상선택
	// windowsapi23화 21분대

	//컴포넌트(충돌체,etc...)가 있는 경우 렌더
	component_render(_dc);
}


void CMonster::OnCollisionEnter(CCollider* _pOther)
{
	CObject* pOtherObj = _pOther->GetObj();

	if (pOtherObj->GetName() == L"CMissile")//미사일이 들어올경우
	{
		m_iHP -= 1;

		if (m_iHP <= 0)
		{
			DeleteObject(this);//this로 자기자신을 넘긴다 == 몬스터인 나를 삭제해주세요
		}

	}
}