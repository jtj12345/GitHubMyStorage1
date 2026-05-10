#include "pch.h"
#include "CCollisionBox.h"

#include "CResMgr.h"
#include "CTexture.h"
#include"CCollider.h"


#include"CGravity.h"
#include"CRigidBody.h"


CCollisionBox::CCollisionBox()
{
	CreateCollider(); //충돌박스를 얻어옴
	GetCollider()->SetOffsetPos(Vec2(0.f, 0.f));//충돌체 포지션: 오브젝트로 부터의 충돌체의 위치를 다시 설정한다
}

CCollisionBox::~CCollisionBox()
{

}

void CCollisionBox::start()
{
	GetCollider()->SetScale(Vec2(GetScale()));//씬 시작 및 물체의 충돌체 크기를 얻어옴
}

void CCollisionBox::update()
{
}

void CCollisionBox::OnCollisionEnter(CCollider* _pOther)//충돌체 들어가는 함수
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
		pOtherObj->GetRigidBody()->AddVelocity(Vec2(0.f, 0.f));//점프의 속도 y축으로 -400//winapi72화22분대:무조건 점프할때마다 -400을 받는다
		//pOtherObj->GetRigidBody()->AddVelocity(Vec2(-32.f, 0.f));//점프의 속도 y축으로 -400//winapi72화22분대:무조건 점프할때마다 -400을 받는다

		pOtherObj->SetPos(vObjPos);//최종포지션 셋팅
	}
}

void CCollisionBox::OnCollision(CCollider* _pOther)//충돌체 계속 부딪히는 함수
{
}

void CCollisionBox::OnCollisionExit(CCollider* _pOther)//충돌체 벗어나기 함수
{
}



