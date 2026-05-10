#include "pch.h"
#include "Star10.h"


#include"CTimeMgr.h"
#include"CCollider.h"

#include "CResMgr.h"//나중에 다시생각하기
#include "CTexture.h"//나중에 다시생각하기

#include "CCore.h"
#include "CScene.h"
#include "CSceneMgr.h"
#include "CCollisionMgr.h"

Star10::Star10()
	:m_vCenterPos(Vec2(0.f, 0.f))//충돌체 포지션:충돌체의 위치를 나타낸다
	, m_pTex(nullptr)//나중에 다시생각하기
{
	//Texture 로딩하기
	m_pTex = CResMgr::GetInst()->LoadTexture(L"StarTax", L"texture\\source\\BlockSource\\star.bmp");

	CreateCollider();
	GetCollider()->SetScale(Vec2(32.f, 32.f));//충돌체 크기
}

Star10::~Star10()
{

}


void Star10::update()
{

	Vec2 vCurPos = GetPos();//vCurPos:현재포지션
	//return;//몬스터의 이동이 멈춰버림


	SetPos(vCurPos);
}

void Star10::render(HDC _dc)//타일 그리기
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
		, RGB(182, 185, 184));
	//iWidth, iHeight:전체를 다 지정할것임(가로,세로길이)m_pTex->GetDC():(원본소스)
	// 0, 0, iWidth, iHeight:원본좌상단으로부터 길이값을 요구
	// RGB(255, 0, 255)):무시할 색상선택
	// windowsapi23화 21분대

	//컴포넌트(충돌체,etc...)가 있는 경우 렌더
	component_render(_dc);
}


void Star10::OnCollisionEnter(CCollider* _pOther)
{
	CObject* pOtherObj = _pOther->GetObj();

	if (pOtherObj->GetName() == L"CPlayer" || pOtherObj->GetName() == L"CMissile")//나랑 충돌하는게 플레이어다
	{
		//DeleteObject(this);//별 자신을 삭제한다     //이것을 설정하면 다음씬으로 넘어갈때 애러뜸
		ChangeScene(SCENE_TYPE::STAGE_11);//다음스테이지로 넘어간다


	}
}