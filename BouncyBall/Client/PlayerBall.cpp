#include "pch.h"
#include "PlayerBall.h"
#include "CMissile.h"

#include "CSceneMgr.h"
#include "CScene.h"

#include "CKeyMgr.h"
#include "CTimeMgr.h"

#include "CResMgr.h"
#include "CTexture.h"
#include "CCollider.h"


#include "CAnimator.h"
#include "CAnimation.h"

#include"CRigidBody.h"
#include "CGravity.h"

#include "CSound.h"
#include "CSoundMgr.h"

PlayerBall::PlayerBall()
	: m_pTex(nullptr)
	, m_iDir(1)//현재 방향//오른쪽
	, m_iPrevDir(1)//이전 방향//오른쪽
	, vm_vDir(0.f,1.f)//좌우블록부딪힐때 방향

	
{
	//Texture 로딩하기
	 m_pTex = CResMgr::GetInst()->LoadTexture(L"PlayerBallTax", L"texture\\source\\BlockSource\\PlayerBall.bmp");

	 CreateCollider();//충돌체설정
	 GetCollider()->SetOffsetPos(Vec2(0.f, 0.f));//충돌체 포지션: 오브젝트로 부터의 충돌체의 위치를 다시 설정한다
	 GetCollider()->SetScale(Vec2(5.f, 5.f));//충돌체 스케일

	 CreateRigidBody();//강체적용
	 CreateGravity();//중력작용
}

PlayerBall::~PlayerBall()
{

}


void PlayerBall::update()
{
	//Vec2 vCurPos = GetPos();//vCurPos:현재포지션
	//SetPos(vCurPos);
	update_move();//움직임 업데이트



}

void PlayerBall::render(HDC _dc)//타일 그리기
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
		, RGB(245, 245, 245));
	//iWidth, iHeight:전체를 다 지정할것임(가로,세로길이)m_pTex->GetDC():(원본소스)
	// 0, 0, iWidth, iHeight:원본좌상단으로부터 길이값을 요구
	// RGB(255, 0, 255)):무시할 색상선택
	// windowsapi23화 21분대

	//컴포넌트(충돌체,etc...)가 있는 경우 렌더
	component_render(_dc);
}


void PlayerBall::update_move()
{
	CRigidBody* pRigid = GetRigidBody();

	//if (KEY_HOLD(KEY::W))
	//{
	//	pRigid->AddForce(Vec2(0.f, -200.f));
	//}

	//if (KEY_HOLD(KEY::S))
	//{
	//	pRigid->AddForce(Vec2(0.f, 200.f));
	//}

	if (KEY_HOLD(KEY::A))
	{
		pRigid->AddForce(Vec2(-200.f, 0.f));//Vec2(-200.f, 0.f):이런 형태(-200.f, 0.f)의 생성자를 만들고 거기에 맞는 객체(Vec2 _vF)를 호출해라
	}

	if (KEY_HOLD(KEY::D))
	{
		pRigid->AddForce(Vec2(200.f, 0.f));
	}
	//if (KEY_TAP(KEY::W))
	//{
	//	pRigid->SetVelocity(Vec2(0.f, -100.f));
	//}

	//if (KEY_TAP(KEY::S))
	//{
	//	pRigid->SetVelocity(Vec2(0.f, 100.f));
	//}

	if (KEY_TAP(KEY::A))
	{
		pRigid->SetVelocity(Vec2(-100.f, pRigid->GetVelocity().y));//-100.f: 추가 속도,pRigid->GetVelocity().y):기본값으로 지정
	}

	if (KEY_TAP(KEY::D))
	{
		pRigid->SetVelocity(Vec2(100.f, pRigid->GetVelocity().y));//100.f: 추가 속도,pRigid->GetVelocity().y):기본값으로 지정
	}
}

void PlayerBall::update_gravity()
{
	GetRigidBody()->AddForce(Vec2(0.f, 500.f));

}



void PlayerBall::OnCollisionEnter(CCollider* _pOther)
{
	//<실험맵>
	CObject* pOtherObj1 = _pOther->GetObj();
	if (L"CGround" == pOtherObj1->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		////<애니매이션 움직임>
		//Vec2 vPos = GetPos();
		//if (vPos.y < pOtherObj1->GetPos().y)
		//{
		//	//m_eCurState = PLAYER_STATE::IDLE;
		//}
	}
	///////////////////////////////////////////////////////////////////////////////////////////////////////


	CObject* pOtherObj2 = _pOther->GetObj();
	if (L"Tile1" == pOtherObj2->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		////<애니매이션 움직임>
		//Vec2 vPos = GetPos();
		//if (vPos.y < pOtherObj2->GetPos().y)
		//{
		//	//m_eCurState = PLAYER_STATE::IDLE;
		//}
		//<소리넣기>
		CResMgr::GetInst()->LoadSound(L"BouncyBallCollision", L"sound\\BouncyBallCollision.wav");
		CSound* pNewSound = CResMgr::GetInst()->FindSound(L"BouncyBallCollision");

		pNewSound->Play();

		pNewSound->SetPosition(0.f);//백분률, 소리 위치 설정// 재생위치 설정
		pNewSound->SetVolume(10.f);//소리 볼륨

	}

	CObject* pOtherObj3 = _pOther->GetObj();
	if (L"Tile2" == pOtherObj3->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		////<애니매이션 움직임>
		//Vec2 vPos = GetPos();
		//if (vPos.y < pOtherObj3->GetPos().y)
		//{
		//	//m_eCurState = PLAYER_STATE::IDLE;
		//}
		//<소리넣기>
		CResMgr::GetInst()->LoadSound(L"BouncyBallCollision", L"sound\\BouncyBallCollision.wav");
		CSound* pNewSound = CResMgr::GetInst()->FindSound(L"BouncyBallCollision");

		pNewSound->Play();

		pNewSound->SetPosition(0.f);//백분률, 소리 위치 설정// 재생위치 설정
		pNewSound->SetVolume(10.f);//소리 볼륨
	}

	CObject* pOtherObj4 = _pOther->GetObj();
	if (L"Tile3" == pOtherObj4->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		////<애니매이션 움직임>
		//Vec2 vPos = GetPos();
		//if (vPos.y < pOtherObj4->GetPos().y)
		//{
		//	//m_eCurState = PLAYER_STATE::IDLE;
		//}
		//<소리넣기>
		CResMgr::GetInst()->LoadSound(L"BouncyBallCollision", L"sound\\BouncyBallCollision.wav");
		CSound* pNewSound = CResMgr::GetInst()->FindSound(L"BouncyBallCollision");

		pNewSound->Play();

		pNewSound->SetPosition(0.f);//백분률, 소리 위치 설정// 재생위치 설정
		pNewSound->SetVolume(10.f);//소리 볼륨
	}

	CObject* pOtherObj5 = _pOther->GetObj();
	if (L"Trap" == pOtherObj5->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		////<애니매이션 움직임>
		//Vec2 vPos = GetPos();
		//if (vPos.y < pOtherObj5->GetPos().y)
		//{
		//	//m_eCurState = PLAYER_STATE::IDLE;
		//}
		//<소리넣기>
		CResMgr::GetInst()->LoadSound(L"BouncyBallDead", L"sound\\BouncyBallDead.wav");
		CSound* pNewSound = CResMgr::GetInst()->FindSound(L"BouncyBallDead");

		pNewSound->Play();

		pNewSound->SetPosition(0.f);//백분률, 소리 위치 설정// 재생위치 설정
		pNewSound->SetVolume(10.f);//소리 볼륨
	}

	CObject* pOtherObj6 = _pOther->GetObj();
	if (L"UpBlock" == pOtherObj6->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		////<애니매이션 움직임>
		//Vec2 vPos = GetPos();
		//if (vPos.y < pOtherObj6->GetPos().y)
		//{
		//	//m_eCurState = PLAYER_STATE::IDLE;
		//}
		//<소리넣기>
		CResMgr::GetInst()->LoadSound(L"BouncyBallLeftRight", L"sound\\BouncyBallLeftRight.wav");
		CSound* pNewSound = CResMgr::GetInst()->FindSound(L"BouncyBallLeftRight");

		pNewSound->Play();

		pNewSound->SetPosition(0.f);//백분률, 소리 위치 설정// 재생위치 설정
		pNewSound->SetVolume(10.f);//소리 볼륨
	}

	CObject* pOtherObj7 = _pOther->GetObj();
	if (L"DisposableBlock" == pOtherObj7->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		////<애니매이션 움직임>
		//Vec2 vPos = GetPos();
		//if (vPos.y < pOtherObj7->GetPos().y)
		//{
		//	//m_eCurState = PLAYER_STATE::IDLE;
		//}
		//<소리넣기>
		CResMgr::GetInst()->LoadSound(L"BouncyBallCollision", L"sound\\BouncyBallCollision.wav");
		CSound* pNewSound = CResMgr::GetInst()->FindSound(L"BouncyBallCollision");

		pNewSound->Play();

		pNewSound->SetPosition(0.f);//백분률, 소리 위치 설정// 재생위치 설정
		pNewSound->SetVolume(10.f);//소리 볼륨
	}

	CObject* pOtherObj9 = _pOther->GetObj();
	if (L"MovingBlock" == pOtherObj9->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		////<애니매이션 움직임>
		//Vec2 vPos = GetPos();
		//if (vPos.y < pOtherObj9->GetPos().y)
		//{
		//	//m_eCurState = PLAYER_STATE::IDLE;
		//}
		//<소리넣기>
		CResMgr::GetInst()->LoadSound(L"BouncyBallCollision", L"sound\\BouncyBallCollision.wav");
		CSound* pNewSound = CResMgr::GetInst()->FindSound(L"BouncyBallCollision");

		pNewSound->Play();

		pNewSound->SetPosition(0.f);//백분률, 소리 위치 설정// 재생위치 설정
		pNewSound->SetVolume(10.f);//소리 볼륨
	}

	CObject* pOtherObj8 = _pOther->GetObj();
	if (L"LeftBlock" == pOtherObj8->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		////<애니매이션 움직임>
		//Vec2 vPos = GetPos();
		//if (vPos.y < pOtherObj8->GetPos().y)
		//{
		//	//m_eCurState = PLAYER_STATE::IDLE;
		//}
		//<소리넣기>
		CResMgr::GetInst()->LoadSound(L"BouncyBallLeftRight", L"sound\\BouncyBallLeftRight.wav");
		CSound* pNewSound = CResMgr::GetInst()->FindSound(L"BouncyBallLeftRight");

		pNewSound->Play();

		pNewSound->SetPosition(0.f);//백분률, 소리 위치 설정// 재생위치 설정
		pNewSound->SetVolume(10.f);//소리 볼륨

		//<소리가 난 이후 자기자신을 지우고 오른쪽을 재생성하여서 왼쪽으로 이동시킨다>
		DeleteObject(this);//플레이어 자신을 삭제한다
		Vec2 vPos = pOtherObj8->GetPos();//플레이어볼(미사일로변환) 위치 잡는다
		vPos.x -= pOtherObj8->GetScale().x / 2.f;//현재 플레이어볼 x좌표를 플레이어 본인의 좌표크기 절반 왼쪽으로 배치를 함

		CMissile* REpOtherObj = new CMissile;
		REpOtherObj->SetName(L"CMissile");//미사일 이름 부여
		REpOtherObj->SetPos(vPos);//포지션 지정
		REpOtherObj->SetScale(Vec2(15.f, 15.f));//크기정하기
		REpOtherObj->SetDir(Vec2(-1.f, 0.f));//<백터로 방향조절>
		CreateObject(REpOtherObj, GROUP_TYPE::PROJ_PLAYER);
	}

	CObject* pOtherObj10 = _pOther->GetObj();
	if (L"RightBlock" == pOtherObj10->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		////<애니매이션 움직임>
		//Vec2 vPos = GetPos();
		//if (vPos.y < pOtherObj10->GetPos().y)
		//{
		//	//m_eCurState = PLAYER_STATE::IDLE;
		//}
		//<소리넣기>
		CResMgr::GetInst()->LoadSound(L"BouncyBallLeftRight", L"sound\\BouncyBallLeftRight.wav");
		CSound* pNewSound = CResMgr::GetInst()->FindSound(L"BouncyBallLeftRight");

		pNewSound->Play();

		pNewSound->SetPosition(0.f);//백분률, 소리 위치 설정// 재생위치 설정
		pNewSound->SetVolume(10.f);//소리 볼륨

		//<소리가 난 이후 자기자신을 지우고 오른쪽을 재생성하여서 오른쪽으로 이동시킨다>
		DeleteObject(this);//자신을 삭제한다		
		Vec2 vPos = pOtherObj10->GetPos();//플레이어볼 위치 잡는다
		vPos.x += pOtherObj10->GetScale().x / 2.f ;//현재 플레이어볼 x좌표를 플레이어 본인의 좌표크기 절반 오른쪽으로 배치를 함

		CMissile* REpOtherObj = new CMissile;
		REpOtherObj->SetName(L"CMissile");//미사일 이름 부여
		REpOtherObj->SetPos(vPos);//포지션 지정
		REpOtherObj->SetScale(Vec2(15.f, 15.f));//크기정하기
		REpOtherObj->SetDir(Vec2(1.f, 0.f));//<백터로 방향조절>
		CreateObject(REpOtherObj, GROUP_TYPE::PROJ_PLAYER);
	}

	CObject* pOtherObj11 = _pOther->GetObj();
	if (L"Star" == pOtherObj11->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		////<애니매이션 움직임>
		//Vec2 vPos = GetPos();
		//if (vPos.y < pOtherObj11->GetPos().y)
		//{
		//	//m_eCurState = PLAYER_STATE::IDLE;
		//}
		//<소리넣기>
		CResMgr::GetInst()->LoadSound(L"BouncyBallStar", L"sound\\BouncyBallStar.wav");
		CSound* pNewSound = CResMgr::GetInst()->FindSound(L"BouncyBallStar");

		pNewSound->Play();

		pNewSound->SetPosition(0.f);//백분률, 소리 위치 설정// 재생위치 설정
		pNewSound->SetVolume(10.f);//소리 볼륨
	}

}

void PlayerBall::OnCollision(CCollider* _pOther)
{
}

void PlayerBall::OnCollisionExit(CCollider* _pOther)
{
}








