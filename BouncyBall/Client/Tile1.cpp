#include "pch.h"
#include "Tile1.h"

#include "CResMgr.h"
#include "CTexture.h"
#include"CCollider.h"

#include"CGravity.h"
#include"CRigidBody.h"



Tile1::Tile1()
	:m_pTex(nullptr)
{
	//Texture 로딩하기
	m_pTex = CResMgr::GetInst()->LoadTexture(L"tile1Tax", L"texture\\source\\BlockSource\\tile1.bmp");

	CreateCollider();//충돌체 설정
	GetCollider()->SetOffsetPos(Vec2(0.f, -17.f));//충돌체 포지션: 오브젝트로 부터의 충돌체의 위치를 다시 설정한다
	GetCollider()->SetScale(Vec2(28.f, 1.f));//충돌체 크기
}

Tile1::~Tile1()
{

}


void Tile1::update()
{
	Vec2 vCurPos = GetPos();//vCurPos:현재포지션
	SetPos(vCurPos);
}

void Tile1::render(HDC _dc)
{
	int iWidth = (int)m_pTex->Width();//입력할때 화면밖인 부분에도 사각형을 만들수 있으므로 UINT가 아닌 int로 했다.//windowsapi23화참조
	int iHeight = (int)m_pTex->Height();

	//타일 포지션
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


void Tile1::OnCollisionEnter(CCollider* _pOther)//충돌체 들어가는 함수
{
	CObject* pOtherObj = _pOther->GetObj();//상대방 오브젝트
	if (pOtherObj->GetName() == L"CPlayer")//플레이어와 부딪혔을 경우
	{
		pOtherObj->GetGravity()->SetGround(true);//충돌체 체크

		Vec2 vObjPos = _pOther->GetFinalPos();//상대방 오브젝트 충돌체 포지션
		Vec2 vObjScale = _pOther->GetScale();//상대방 오브잭트 충돌체스케일

		Vec2 vPos = GetCollider()->GetFinalPos();//충돌체포지션
		Vec2 vScale = GetCollider()->GetScale();//충돌체스케일



		//밟으면 자동으로 점프하게 끔 구현했다
		pOtherObj->GetRigidBody()->AddVelocity(Vec2(0.f, -400.f));//점프의 속도 y축으로 -400//winapi72화22분대:무조건 점프할때마다 -400을 받는다

		pOtherObj->SetPos(vObjPos);//최종포지션 셋팅
	}
}

void Tile1::OnCollision(CCollider* _pOther)//충돌체 계속 부딪히는 함수
{
	CObject* pOtherObj = _pOther->GetObj();//상대방 오브젝트
	if (pOtherObj->GetName() == L"CPlayer")//플레이어와 부딪혔을 경우
	{
		pOtherObj->GetGravity()->SetGround(true);//충돌체 체크:부딪힌다

		Vec2 vObjPos = _pOther->GetFinalPos();//상대방 오브젝트 충돌체 포지션
		Vec2 vObjScale = _pOther->GetScale();//상대방 오브잭트 충돌체스케일

		Vec2 vPos = GetCollider()->GetFinalPos();//충돌체포지션
		Vec2 vScale = GetCollider()->GetScale();//충돌체스케일



		//밟으면 자동으로 점프하게 끔 구현했다
		pOtherObj->GetRigidBody()->AddVelocity(Vec2(0.f, -400.f));//점프의 속도 y축으로 -500//winapi72화22분대:무조건 점프할때마다 -500을 받는다

		pOtherObj->SetPos(vObjPos);//최종포지션 셋팅
	}
}

void Tile1::OnCollisionExit(CCollider* _pOther)//충돌체 벗어나기 함수
{
	CObject* pOtherObj = _pOther->GetObj();//상대방 오브젝트
	if (pOtherObj->GetName() == L"CPlayer")//플레이어와 벗어날 경우
	{
		pOtherObj->GetGravity()->SetGround(false);//충돌체 체크:벗어난다
	}
}



void Tile1::OnCollisionEnter2(CCollider* _pOther)
{
}

void Tile1::OnCollision2(CCollider* _pOther)
{
}


void Tile1::OnCollisionExit2(CCollider* _pOther)
{
}




