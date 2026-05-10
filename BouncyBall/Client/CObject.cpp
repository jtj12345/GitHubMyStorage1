#include "pch.h"
#include "CObject.h"

#include "CCollider.h"

#include"CAnimator.h"
#include"CRigidBody.h"
#include"CGravity.h"


CObject::CObject()
	: m_vPos{}
	, m_vScale{}
	, m_pCollider(nullptr)//충돌체 유무1
	, m_pAnimator(nullptr)//애니메이터 기본값
	, m_pRigidBody(nullptr)//강체 기본값
	, m_pGravity(nullptr)//중력 기본값
	, m_bAlive(true)//이거 없으면 화면창에 렌더링, 즉 객체들이 그려지지 않는다.주의 하자!!!//winapi32화 5분54초 참조
{
}

CObject::CObject(const CObject& _origin)
	:m_strName(_origin.m_strName)
	,m_vPos(_origin.m_vPos)//포지션(위치)
	,m_vScale(_origin.m_vScale)//스케일
	,m_pCollider(nullptr)//충돌체 유무1

	,m_pAnimator(nullptr)//애니메이터 기본값
	,m_pRigidBody(nullptr)//강체 기본값
	, m_pGravity(nullptr)//중력 기본값
	,m_bAlive(true)//무조건 생성되야하니까 true 
{
	if (_origin.m_pCollider)
	{
		m_pCollider = new CCollider(*_origin.m_pCollider);
		m_pCollider->m_pOwner = this;
	}
	//에니매이터 복사생성자
	if (_origin.m_pAnimator)
	{
		m_pAnimator = new CAnimator(*_origin.m_pAnimator);
		m_pAnimator->m_pOwner = this;
	}
	//강체 복사생성자
	if (_origin.m_pRigidBody)
	{
		m_pRigidBody = new CRigidBody(*_origin.m_pRigidBody);
		m_pRigidBody->m_pOwner = this;
	}
	//중력 복사생성자
	if (_origin.m_pGravity)
	{
		m_pGravity = new CGravity(*_origin.m_pGravity);
		m_pGravity->m_pOwner = this;
	}
}


CObject::~CObject()
{
	if (nullptr != m_pCollider)
		delete m_pCollider;//당연히 object지워지면 충돌체1도 해제

	if (nullptr != m_pAnimator)//애니메이터를 보유하면
		delete m_pAnimator;//애니메이터를 지운다

	if (nullptr != m_pRigidBody)
		delete m_pRigidBody;

	if (nullptr != m_pGravity)
		delete m_pGravity;
}

void CObject::finalupdate()
{
	if (m_pAnimator)
		m_pAnimator->finalupdate();

	if (m_pGravity)
		m_pGravity->finalupdate();

	if (m_pRigidBody)
		m_pRigidBody->finalupdate();

	//충돌체들을 나중에 업데이트/winapi71화 40분대참조
	if (m_pCollider)
		m_pCollider->finalupdate();
}

void CObject::render(HDC _dc)
{
	//오브젝트 사각형 만들기
	Rectangle(_dc
		, (int)(m_vPos.x - m_vScale.x / 2.f)
		, (int)(m_vPos.y - m_vScale.y / 2.f)
		, (int)(m_vPos.x + m_vScale.x / 2.f)
		, (int)(m_vPos.y + m_vScale.y / 2.f));//사각형 그리기

	component_render(_dc);
}
//컴포넌트 그리기
void CObject::component_render(HDC _dc)
{
	//애니매이션 그리기
	if (nullptr != m_pAnimator)
	{
		m_pAnimator->render(_dc);
	}

	//충돌체 그리기
	if (nullptr != m_pCollider)
	{
		m_pCollider->render(_dc);
	}
}

void CObject::SetDir(Vec2 _vDir)
{
}

//장애물충돌체1 생성
void CObject::CreateCollider()
{
	m_pCollider = new CCollider;
	m_pCollider->m_pOwner = this;
}



//에니메이터 생성
void CObject::CreateAnimator()
{
	m_pAnimator = new CAnimator;
	m_pAnimator->m_pOwner = this;
}
//강체생성
void CObject::CreateRigidBody()
{
	m_pRigidBody = new CRigidBody;
	m_pRigidBody->m_pOwner = this;
}
//중력생성
void CObject::CreateGravity()
{
	m_pGravity = new CGravity;
	m_pGravity->m_pOwner = this;
}




