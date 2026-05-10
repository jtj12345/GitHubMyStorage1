#include "pch.h"
#include "CRigidBody.h"

#include "CObject.h"
#include "CTimeMgr.h"


CRigidBody::CRigidBody()
	:m_pOwner(nullptr)
	,m_fMass(1.f)//질량은 기본 1 
	,m_fFricCoeff(100.f)//마찰계수 초기값
	, m_vMaxVelocity(Vec2(200.f, 500.f))//최대속도 초기값
{
}

CRigidBody::~CRigidBody()
{
}

void CRigidBody::finalupdate()
{
	//힘의 크기
	float fForce = m_vForce.Length();

	if (0.f != fForce)
	{
		//힘의 방향
		m_vForce.Normalize();

		//가속도의 크기
		float m_fAccel = fForce / m_fMass;

		//가속도(속도에 더해질 양)==힘의 방향 * 가속도의 크기(절대값)
		m_vAccel = m_vForce * m_fAccel;
	}
	//추가 가속도를 누적해서 한번 더해준다
	m_vAccel += m_vAccelA;

	//속도
	m_vVelocity += m_vAccel * fDT;

	//마찰력에 의한 반대방향으로의 가속도
	if (!m_vVelocity.IsZero())
	{
		Vec2 vFricDir = -m_vVelocity;
		vFricDir.Normalize();

		Vec2 vFriction = vFricDir * m_fFricCoeff * fDT;
		if (m_vVelocity.Length() <= vFriction.Length())
		{
			//마찰 가속도가 본래 속도보다 더 큰 경우
			m_vVelocity = Vec2(0.f, 0.f);
		}
		else
		{
			m_vVelocity += vFriction;
		}
	}

	//속도 제한 검사
	if (abs(m_vMaxVelocity.x) < abs(m_vVelocity.x))
	{
		m_vVelocity.x = (m_vVelocity.x / abs(m_vVelocity.x)) * abs(m_vMaxVelocity.x);
	}
	if (abs(m_vMaxVelocity.y) < abs(m_vVelocity.y))
	{
		m_vVelocity.y = (m_vVelocity.y / abs(m_vVelocity.y)) * abs(m_vMaxVelocity.y);
	}

	//속도에 따른 이동
	Move();

	//힘 초기화
	m_vForce = Vec2(0.f, 0.f);

	//기존 가속도 초기화
	m_vAccel = Vec2(0.f, 0.f);
	//추가 가속도 초기화(떨어지다가 땅에 부딪힐 것을 생각해서)
	m_vAccelA = Vec2(0.f, 0.f);
}



void CRigidBody::Move()
{ 
	//이동 속력
	float fSpeed = m_vVelocity.Length();

	if (0.f != fSpeed)
	{
		//이동 방향
		Vec2 vDir = m_vVelocity;//속도
		vDir.Normalize();

		Vec2 vPos = m_pOwner->GetPos();

		vPos += m_vVelocity * fDT;//시간당 속도

		m_pOwner->SetPos(vPos);//포지션
	}

}

