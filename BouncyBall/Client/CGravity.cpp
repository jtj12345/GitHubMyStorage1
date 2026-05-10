#include "pch.h"
#include "CGravity.h"

#include "CObject.h"
#include "CRigidBody.h"



CGravity::CGravity()
	:m_pOwner(nullptr)
	, m_bGround(false)
{
}

CGravity::~CGravity()
{
}

void CGravity::SetGround(bool _b)
{
	m_bGround = _b;
	if (m_bGround)
	{
		Vec2 vV = m_pOwner->GetRigidBody()->GetVelocity();
		m_pOwner->GetRigidBody()->SetVelocity(Vec2(vV.x, 0.f));//땅에 있을 때 x축 속도는 유지하고, y축의 속도를 제거하자
	}
}

void CGravity::finalupdate()
{
	m_pOwner->GetRigidBody()->SetAccelAlpha(Vec2(0.f, 1000.f));//물체에 힘을 준다//1000.f:y축으로 1000정도 속도를 준다

	if (m_bGround == false)
	{
		int a = 0;
		
	}
}
