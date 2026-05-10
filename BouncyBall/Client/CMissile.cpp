#include "pch.h"
#include "CMissile.h"

#include "CTimeMgr.h"
#include "CCollider.h"

#include "CResMgr.h"
#include "CTexture.h"
#include "CSound.h"

//삼각함수 노멀라이즈:빛변의 길이를 1로 만들어주는것//windowsapi 20화 참조

CMissile::CMissile()
 	//:m_fDir(1.f)//방향초기값
	:m_fTheta(PI / 2.f)//각도초기값 // 각도에 따라 90도이므로 위로 미사일이 나간다
	,m_vDir(Vec2(1.f,1.f))//백터초기값//x로 1갈때,y로 1간다(45도)
	,m_pTex(nullptr)
{
	//Texture 로딩하기
	m_pTex = CResMgr::GetInst()->LoadTexture(L"PlayerBallTax", L"texture\\source\\BlockSource\\PlayerBall.bmp");

	CreateCollider();//충돌체생성
	GetCollider()->SetOffsetPos(Vec2(0.f, 0.f));//충돌체 포지션: 오브젝트로 부터의 충돌체의 위치를 다시 설정한다
	GetCollider()->SetScale(Vec2(15.f, 15.f));//충돌체사이즈 지정
}

CMissile::~CMissile()
{

}

void CMissile::update()
{
	Vec2 vPos = GetPos();
	//<미사일 속도>//
	////<단순좌표로 할때>
	//vPos.x += 600.f * fDT;
	//vPos.y += 600.f * fDT * (float)m_fDir;//CPlayer.cpp에서 true로 떠버리면 m_fDir는 -1이 되서 미사일이 위쪽으로 간다//windowsapi 18화
	////<각도로 할때>
	//vPos.x += 300.f * cosf(m_fTheta) * fDT;
	//vPos.y -= 300.f * sinf(m_fTheta) * fDT;//windowsapi는 y축이 반대방향이므로 -=를 해줘야한다//windowsapi 19화
	////<백터로 할때>(winapi20화 22분대)
	vPos.x += 500.f * m_vDir.x * fDT;//m_vDir.x, m_vDir.y로 방향지정
	vPos.y += 500.f * m_vDir.y * fDT;//windowsapi는 y축이 반대방향이므로 m_vDir.y는 -를 해줘야한다.그래야 미사일이 위로간다

	SetPos(vPos);
}

void CMissile::render(HDC _dc)
{
	int iWidth = (int)m_pTex->Width();//입력할때 화면밖인 부분에도 사각형을 만들수 있으므로 UINT가 아닌 int로 했다.//windowsapi23화참조
	int iHeight = (int)m_pTex->Height();

	Vec2 vPos = GetPos();//부모쪽 맴버로 접근이 안되기 때문에 함수안에 지역변수를 지정한다
	Vec2 vScale = GetScale();//부모쪽 맴버로 접근이 안되기 때문에 함수안에 지역변수를 지정한다

	//TransparentBlt: _dc에 그려진 texture에서 배경색을 투명하게 만드는 함수. BitBlt를 대체한다
	TransparentBlt(_dc
		, int(vPos.x - (float)(iWidth / 2))
		, int(vPos.y - (float)(iHeight / 2))
		, iWidth, iHeight
		, m_pTex->GetDC()
		, 0, 0, iWidth, iHeight
		, RGB(245, 245, 245));
	//iWidth, iHeight:전체를 다 지정할것임(가로,세로길이)m_pTex->GetDC():(원본소스)
	// 0, 0, iWidth, iHeight:원본좌상단으로부터 길이값을 요구
	// RGB(255, 0, 255)):무시할 색상선택
	// windowsapi23화 21분대

	component_render(_dc);
}

void CMissile::OnCollisionEnter(CCollider* _pOther)
{
	CObject* pOtherObj = _pOther->GetObj();

	if (pOtherObj->GetName() == L"Monster")//나랑 충돌하는게 몬스터다
	{
		DeleteObject(this);//미사일 자신을 삭제한다
	}
	if (pOtherObj->GetName() == L"Star")//나랑 충돌하는게 몬스터다
	{
		//<소리넣기>
		CResMgr::GetInst()->LoadSound(L"BouncyBallStar", L"sound\\BouncyBallStar.wav");
		CSound* pNewSound = CResMgr::GetInst()->FindSound(L"BouncyBallStar");

		pNewSound->Play();

		pNewSound->SetPosition(0.f);//백분률, 소리 위치 설정// 재생위치 설정
		pNewSound->SetVolume(10.f);//소리 볼륨
	}
}



