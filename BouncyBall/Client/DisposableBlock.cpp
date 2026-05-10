#include "pch.h"
#include "DisposableBlock.h""


#include"CTimeMgr.h"
#include"CCollider.h"

#include "CGravity.h"
#include "CRigidBody.h"

#include "CResMgr.h"
#include "CTexture.h"

#include "CScene.h"
#include "CCollisionMgr.h"

DisposableBlock::DisposableBlock()
	: m_pTex(nullptr)	
{
	//Texture 로딩하기
	m_pTex = CResMgr::GetInst()->LoadTexture(L"DisposableBlockTax", L"texture\\source\\BlockSource\\Disposableblock.bmp");
	CreateCollider();//충돌체 설정
	GetCollider()->SetOffsetPos(Vec2(0.f, -17.f));//충돌체 포지션: 오브젝트로 부터의 충돌체의 위치를 다시 설정한다
	GetCollider()->SetScale(Vec2(28.f, 1.f));//충돌체 크기기
}

DisposableBlock::~DisposableBlock()
{

}

void DisposableBlock::update()
{

	Vec2 vCurPos = GetPos();//vCurPos:현재포지션
	//return;//몬스터의 이동이 멈춰버림


	SetPos(vCurPos);
}

void DisposableBlock::render(HDC _dc)//타일 그리기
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


void DisposableBlock::OnCollisionEnter(CCollider* _pOther)
{
	CObject* pOtherObj = _pOther->GetObj();

	if (pOtherObj->GetName() == L"CPlayer")//나랑 충돌하는게 플레이어다
	{
		DeleteObject(this);//일회용 박스 자신을 삭제한다
		
		//밟으면 자동으로 점프하게 끔 구현했다
		pOtherObj->GetRigidBody()->AddVelocity(Vec2(0.f, -800.f));//점프의 속도 y축으로 -500//winapi72화22분대:무조건 점프할때마다 -500을 받는다
	}
}

void DisposableBlock::OnCollision(CCollider* _pOther)
{
}

void DisposableBlock::OnCollisionExit(CCollider* _pOther)
{
}


