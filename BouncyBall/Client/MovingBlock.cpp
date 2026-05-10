#include "pch.h"
#include "MovingBlock.h"


#include"CTimeMgr.h"
#include"CCollider.h"

#include "CGravity.h"
#include "CRigidBody.h"


#include "CResMgr.h"//나중에 다시생각하기
#include "CTexture.h"//나중에 다시생각하기

MovingBlock::MovingBlock()
	: m_vCenterPos(Vec2(400.f, 208.f))//중앙점
	, m_fSpeed(150.f)
	, m_fMaxDistance(448.f)
	, m_iDir(1)//양방향
	, m_pTex(nullptr)//택스처는 처음에 널값으로 초기화
{
	//Texture 로딩하기
	m_pTex = CResMgr::GetInst()->LoadTexture(L"MovingBlockTax", L"texture\\source\\BlockSource\\Movingblock.bmp");

	CreateCollider();//충돌체 설정
	GetCollider()->SetOffsetPos(Vec2(0.f, -17.f));//충돌체 포지션: 오브젝트로 부터의 충돌체의 위치를 다시 설정한다
	GetCollider()->SetScale(Vec2(96.f, 1.f));//충돌체 크기
}

MovingBlock::~MovingBlock()
{

}


void MovingBlock::update()
{

	Vec2 vCurPos = GetPos();//vCurPos:현재포지션
	//return;//몬스터의 이동이 멈춰버림
	//진행방향으로 시간당 m_fSpeed 만큼 이동
	vCurPos.x += fDT * m_fSpeed * m_iDir;

	//배회 거리 기준량을 넘어섰는지 확인
	float fDist = m_fMaxDistance < abs(m_vCenterPos.x - vCurPos.x);
	if (0.f < fDist)//최대거리< (센터(처음)포지션- 현재포지션)
	{
		//방향 변경
		m_iDir *= -1;//반대로 변경시킨다
		vCurPos.x += fDist * m_iDir;
	}

	SetPos(vCurPos);
}

void MovingBlock::render(HDC _dc)//타일 그리기
{
	int iWidth = (int)m_pTex->Width();//입력할때 화면밖인 부분에도 사각형을 만들수 있으므로 UINT가 아닌 int로 했다.//windowsapi23화참조
	int iHeight = (int)m_pTex->Height();

	//MovingBlock 포지션
	Vec2 vPos = GetPos();

	//TransparentBlt: _dc에 그려진 texture에서 배경색을 투명하게 만드는 함수. BitBlt를 대체한다
	TransparentBlt(_dc
		, int(vPos.x - (float)(iWidth / 2))
		, int(vPos.y - (float)(iHeight / 2))
		, iWidth, iHeight
		, m_pTex->GetDC()
		, 0, 0, iWidth, iHeight
		, RGB(255, 0, 255));
	//iWidth, iHeight:전체를 다 지정할것임(가로,세로길이)m_pTex->GetDC():(원본소스)
	// 0, 0, iWidth, iHeight:원본좌상단으로부터 길이값을 요구
	// RGB(255, 0, 255)):무시할 색상선택
	// windowsapi23화 21분대

	//컴포넌트(충돌체,etc...)가 있는 경우 렌더
	component_render(_dc);
}


void MovingBlock::OnCollisionEnter(CCollider* _pOther)//충돌체 들어가는 함수
{
	CObject* pOtherObj = _pOther->GetObj();//상대방 오브젝트
	if (pOtherObj->GetName() == L"CPlayer")//플레이어와 부딪혔을 경우
	{
		pOtherObj->GetGravity()->SetGround(true);//충돌체 체크

		Vec2 vObjPos = _pOther->GetFinalPos();//상대방 오브젝트 충돌체 포지션
		Vec2 vObjScale = _pOther->GetScale();//상대방 오브잭트 충돌체스케일

		Vec2 vPos = GetCollider()->GetFinalPos();//충돌체포지션
		Vec2 vScale = GetCollider()->GetScale();//충돌체스케일

		float fLen = abs(vObjPos.y - vPos.y);
		float fValue = (vObjScale.y / 2.f + vScale.y / 2.f) - fLen;//증가시킬양


		vObjPos = pOtherObj->GetPos();//상대방 오브젝트를 올리면 충돌체는 알아서 올라간다
		vObjPos.y -= fValue;

		//밟으면 자동으로 점프하게 끔 구현했다
		pOtherObj->GetRigidBody()->AddVelocity(Vec2(0.f, -400.f));//점프의 속도 y축으로 -500//winapi72화22분대:무조건 점프할때마다 -500을

		pOtherObj->SetPos(vObjPos);//최종포지션 셋팅
	}
}

void MovingBlock::OnCollision(CCollider* _pOther)//충돌체 계속 부딪히는 함수
{
	CObject* pOtherObj = _pOther->GetObj();//상대방 오브젝트
	if (pOtherObj->GetName() == L"CPlayer")//플레이어와 부딪혔을 경우
	{
		pOtherObj->GetGravity()->SetGround(true);//충돌체 체크:부딪힌다

		Vec2 vObjPos = _pOther->GetFinalPos();//상대방 오브젝트 충돌체 포지션
		Vec2 vObjScale = _pOther->GetScale();//상대방 오브잭트 충돌체스케일

		Vec2 vPos = GetCollider()->GetFinalPos();//충돌체포지션
		Vec2 vScale = GetCollider()->GetScale();//충돌체스케일

		float fLen = abs(vObjPos.y - vPos.y);
		float fValue = (vObjScale.y / 2.f + vScale.y / 2.f) - fLen;//증가시킬양


		vObjPos = pOtherObj->GetPos();//상대방 오브젝트를 올리면 충돌체는 알아서 올라간다
		vObjPos.y -= fValue;

		//밟으면 자동으로 점프하게 끔 구현했다
		pOtherObj->GetRigidBody()->AddVelocity(Vec2(0.f, -400.f));//점프의 속도 y축으로 -500//winapi72화22분대:무조건 점프할때마다 -500을

		pOtherObj->SetPos(vObjPos);//최종포지션 셋팅
	}
}

void MovingBlock::OnCollisionExit(CCollider* _pOther)//충돌체 벗어나기 함수
{
	CObject* pOtherObj = _pOther->GetObj();//상대방 오브젝트
	if (pOtherObj->GetName() == L"CPlayer")//플레이어와 벗어날 경우
	{
		pOtherObj->GetGravity()->SetGround(false);//충돌체 체크:벗어난다
	}
}
