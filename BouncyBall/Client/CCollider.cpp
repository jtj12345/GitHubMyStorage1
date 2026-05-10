#include "pch.h"
#include "CCollider.h"

#include "CObject.h"
#include "CCore.h"

#include"SelectGDI.h"

UINT CCollider::g_iNextID = 0;

CCollider::CCollider()
	:m_pOwner(nullptr)
	, m_iID(g_iNextID++)//충돌체 객체를 받을 때마다 id값을 하나씩하나씩 받으면서 증가한다
	, m_bActive(true)
{
	//CCollider a, b;
	//a = b;//안됨. 대입기능을 막아놔서
}

CCollider::CCollider(const CCollider& _origin)
	:m_pOwner(nullptr)
	, m_iID(g_iNextID++)//스테틱변수를 이용해서 다음 아이디를 받는다
	, m_vOffsetPos(_origin.m_vOffsetPos)//오브젝트로 부터 상대적인 위치
	, m_vScale(_origin.m_vScale)
	, m_bActive(_origin.m_bActive)
{

}

CCollider::~CCollider()
{

}

void CCollider::finalupdate()
{
	//Object 위치를 따라간다
	Vec2 vObjectPos = m_pOwner->GetPos();
	m_vFinalPos = vObjectPos + m_vOffsetPos;

	assert(0 <= m_iCol);//0보다 작으면 충돌에러 검출//winapi30화 18분

}

void CCollider::render(HDC _dc)
{
	PEN_TYPE ePen = PEN_TYPE::NULLPEN;//충돌체를 투명색으로 만든다
	//PEN_TYPE ePen = PEN_TYPE::GREEN;//충돌체를 투명색으로 만든다

	if (m_iCol)//충돌하면 빨간색//winapi30화 12분대 참조
	{
		//ePen = PEN_TYPE::RED;
		ePen = PEN_TYPE::NULLPEN;
	}

	//<임시객체들>
	SelectGDI p(_dc, ePen);//충돌채 색을 초록색으로 만든다//windowsapi26화참조
	SelectGDI b(_dc, BRUSH_TYPE::HOLLOW);

	//충돌체를 사각형으로 만들고 크기정하기
	Rectangle(_dc
		, (int)(m_vFinalPos.x - m_vScale.x / 2.f)
		, (int)(m_vFinalPos.y - m_vScale.y / 2.f)
		, (int)(m_vFinalPos.x + m_vScale.x / 2.f)
		, (int)(m_vFinalPos.y + m_vScale.y / 2.f));

	////충돌체를 사각형으로 만들고 크기정하기
	//Rectangle(_dc
	//	, (int)(m_vFinalPos.x - m_vScale.x / 2.f)
	//	, (int)(m_vFinalPos.y - m_vScale.y / 2.f)
	//	, (int)(m_vFinalPos.x + m_vScale.x / 2.f)
	//	, (int)(m_vFinalPos.y + m_vScale.y / 2.f));

}
//사각형 충돌체 꼭짓점 좌표 구하기
RECT CCollider::GetRect()
{
	Vec2 vPos = m_vFinalPos;//collider를 소유하고 있는 물체의 포지션 구하기
	Vec2 vSize = m_pOwner->GetScale();//물체의 사이즈

	RECT rect = { (long)(vPos.x - vSize.x / 2.f) ,(long)(vPos.y - vSize.y / 2.f), (long)(vPos.x + vSize.x / 2.f), (long)(vPos.y + vSize.y / 2.f) };
	return rect;
}


void CCollider::OnCollisionEnter(CCollider* _pOther)
{
	++m_iCol;
	m_pOwner->OnCollisionEnter(_pOther);
}

void CCollider::OnCollision(CCollider* _pOther)
{
	m_pOwner->OnCollision(_pOther);
}

void CCollider::OnCollisionExit(CCollider* _pOther)
{
	--m_iCol;
	m_pOwner->OnCollisionExit(_pOther);
}







