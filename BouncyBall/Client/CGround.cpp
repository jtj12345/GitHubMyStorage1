#include "pch.h"
#include "CGround.h"

#include "CCollider.h"
#include "CGravity.h"

CGround::CGround()
{
	CreateCollider();

	GetCollider()->SetOffsetPos(Vec2(0.f, 0.f));//충돌체 포지션: 오브젝트로 부터의 충돌체의 위치를 다시 설정한다
}

CGround::~CGround()
{

}

void CGround::start()
{
	GetCollider()->SetScale(Vec2(GetScale()));//씬 시작
}

void CGround::update()
{
	
}

void CGround::OnCollisionEnter(CCollider* _pOther)//충돌체 들어가는 함수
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
		float fValue =(vObjScale.y / 2.f + vScale.y / 2.f) - fLen;//증가시킬양
		
		//충돌을 접한상태로 유지하기 위해서 일부로 1픽셀 덜 올려줌
		vObjPos = pOtherObj->GetPos();//상대방 오브젝트를 올리면 충돌체는 알아서 올라간다
		vObjPos.y -= fValue;

		pOtherObj->SetPos(vObjPos);//최종포지션 셋팅
	}
}

void CGround::OnCollision(CCollider* _pOther)//충돌체 계속 부딪히는 함수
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

		//충돌을 접한상태로 유지하기 위해서 일부로 1픽셀 덜 올려줌
		vObjPos = pOtherObj->GetPos();//상대방 오브젝트를 올리면 충돌체는 알아서 올라간다
		vObjPos.y -= fValue;

		pOtherObj->SetPos(vObjPos);//최종포지션 셋팅
	}
}

void CGround::OnCollisionExit(CCollider* _pOther)//충돌체 벗어나기 함수
{
	CObject* pOtherObj = _pOther->GetObj();//상대방 오브젝트
	if (pOtherObj->GetName() == L"CPlayer")//플레이어와 벗어날 경우
	{
		pOtherObj->GetGravity()->SetGround(false);//충돌체 체크:벗어난다
	}
}
