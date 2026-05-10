#include "pch.h"
#include "CPlayer.h"

#include "CSceneMgr.h"
#include "CScene.h"

#include "CKeyMgr.h"
#include "CTimeMgr.h"

#include "CMissile.h"

#include "CResMgr.h"
#include "CTexture.h"
#include "CCollider.h"

#include "CAnimator.h"
#include "CAnimation.h"

#include"CRigidBody.h"
#include "CGravity.h"

CPlayer::CPlayer()
	:m_eCurState(PLAYER_STATE::IDLE)//현재 나타내는 애니매이션
	, m_ePrevState(PLAYER_STATE::WALK)//이전에 나타내는 애니매이션
	, m_iDir(1)//현재 방향//오른쪽
	, m_iPrevDir(1)//이전 방향//오른쪽
{
	////Texture 로딩하기
	//m_pTex = CResMgr::GetInst()->LoadTexture(L"PlayerTex", L"texture\\source\\Bouncyball.bmp");

	//<충돌체설정>
	CreateCollider();//충돌체설정
	GetCollider()->SetOffsetPos(Vec2(0.f, 20.f));//충돌체 포지션: 오브젝트로 부터의 충돌체의 위치를 다시 설정한다
	GetCollider()->SetScale(Vec2(15.f,15.f));//충돌체 스케일

	CreateRigidBody();

	//<Texture 로딩하기>
	//<중요>
	//Vec2(0.f, 260.f):애니좌상단 지점, Vec2(60.f, 65.f):한장의 애니매이션 슬라이스 사이즈, Vec2(60.f,0.f):x는 60 y는 0씩 접근, 0.1f:0.1초씩, 10:10프레임
	
	//.CTexture* m_pTex = CResMgr::GetInst()->LoadTexture(L"PlayerTex1", L"texture\\source\\link_0.bmp");
	//CreateAnimator();
	//GetAnimator()->CreateAnimation(L"WALK_DOWN", m_pTex, Vec2(0.f, 260.f), Vec2(60.f, 65.f), Vec2(60.f, 0.f), 0.2f, 10);
	//GetAnimator()->Play(L"WALK_DOWN", true);//초창기에 나타내는 애니매이션
	CTexture* pLeftTex = CResMgr::GetInst()->LoadTexture(L"PlayerLeft", L"texture\\source\\link_0.bmp");
	CTexture* pRightTex = CResMgr::GetInst()->LoadTexture(L"PlayerRight", L"texture\\source\\link_0.bmp");
	CreateAnimator();

	GetAnimator()->CreateAnimation(L"IDLE_LEFT", pLeftTex, Vec2(0.f, 65.f), Vec2(60.f, 65.f), Vec2(60.f, 0.f), 0.2f, 3);//정시상태 왼쪽
	GetAnimator()->CreateAnimation(L"IDLE_RIGHT", pRightTex, Vec2(0.f, 195.f), Vec2(60.f, 65.f), Vec2(60.f, 0.f), 0.2f, 3);//정지상태 오른쪽

	GetAnimator()->CreateAnimation(L"WALK_LEFT", pLeftTex, Vec2(0.f, 325.f), Vec2(60.f, 65.f), Vec2(60.f, 0.f), 0.2f, 10);//오른쪽 걷기
	GetAnimator()->CreateAnimation(L"WALK_RIGHT", pRightTex, Vec2(0.f, 455.f), Vec2(60.f, 65.f), Vec2(60.f, 0.f), 0.2f, 10);//왼쪽 걷기

	CreateGravity();//중력작용

	////vOffset설정해서 나태내기
	//CAnimation* pAnim = GetAnimator()->FindAnimation(L"WALK_DOWN");
	//for (int i = 0; i < pAnim->GetMaxFrame(); ++i)
	//{
	//	pAnim->GetFrame(i).vOffset = Vec2(0.f, -20.f);
	//}


}

CPlayer::~CPlayer()
{

}


void CPlayer::update()
{
	update_move();//움직임 업데이트

	update_state();//좌우 업데이트

	update_animation();//애니매이션 업데이트

	//if (KEY_TAP(KEY::P))//캐릭터 다시 이 위치에서 생성
	//{
	//	SetPos(Vec2(400.f, 200.f));
	//}

	GetAnimator()->update();

	m_ePrevState = m_eCurState;//업데이트 할 때 마다 현재 상태를 이전상태로 받아온다
	m_iPrevDir = m_iDir;//업데이트 할 때 마다 현재 방향을 이전방향에 대입
}



void CPlayer::render(HDC _dc)
{


	//컴포넌트(충돌체,etc...)가 있는 경우 렌더
	component_render(_dc);
}


void CPlayer::CreateMissile()
{
	Vec2 vMissilePos = GetPos();//미사일 위치 잡는다
	vMissilePos.y -= GetScale().y / 2.f;//현재 미사일y좌표를 플레이어 본인의 좌표크기 절반 위쪽으로 배치를 함

	//Missile Object
	CMissile* pMissile = new CMissile;//미사일 객체 생성
	pMissile->SetName(L"CMissile");//미사일 이름 부여
	pMissile->SetPos(vMissilePos);//포지션 지정
	pMissile->SetScale(Vec2(25.f, 25.f));//크기정하기
	pMissile->SetDir(Vec2(0.f, -1.f));//<백터로 방향조절>
	CreateObject(pMissile, GROUP_TYPE::PROJ_PLAYER);


	////<단순좌표로 할때 아래 코드를 추가해준다>
	//pMissile->SetDir(true);//방향 y축은 위로 정하기(true니까)


	////<현재씬에서 바로 추가할것이 아니므로 필요없는 코드다>(winapi 32화5분대)
	//CScene* pCurScene = CSceneMgr::GetInst()->GetCurScene();//씬에 나타내기
	//pCurScene->AddObject(pMissile, GROUP_TYPE::DEFAULT);//미사일 설치

}

void CPlayer::update_state()
{
	if (KEY_HOLD(KEY::A))
	{
		m_iDir = -1;
		if (PLAYER_STATE::JUMP != m_eCurState)//점프가 아닌 경우에만 걷는 모션을 준다
		{
			m_eCurState = PLAYER_STATE::WALK;
		}
	}

	if (KEY_HOLD(KEY::D))
	{
		m_iDir = 1;
		if (PLAYER_STATE::JUMP != m_eCurState)//점프가 아닌 경우에만 걷는 모션을 준다
		{
			m_eCurState = PLAYER_STATE::WALK;
		}
	}

	if ((0.f == GetRigidBody()->GetSpeed()) && (PLAYER_STATE::JUMP != m_eCurState))//멈출 때 까지 애니매이션이 걷기 모션을 취하다가 멈추면 IDLE 애니매이션을 출력한다
	{
		m_eCurState = PLAYER_STATE::IDLE;
	}

	if (KEY_TAP(KEY::SPACE))//점프
	{
		
		m_eCurState = PLAYER_STATE::JUMP;

		if (GetRigidBody())
		{
			//GetRigidBody()->AddVelocity(Vec2(0.f, -500.f));
			GetRigidBody()->AddVelocity(Vec2(GetRigidBody()->GetVelocity().x, -500.f));//점프의 속도 y축으로 -500//winapi72화22분대:무조건 점프할때마다 -500을 받는다
			//CRigidBody.cpp의 ', m_vMaxVelocity(Vec2(200.f, 500.f))//최대속도 초기값' 에 500으로 막혀잇어서 안된다
		}

	}

	if (KEY_TAP(KEY::L))//미사일 발사
	{
		CreateMissile();//미사일
	}

	//if (KEY_NONE(KEY::A) && KEY_NONE(KEY::D))//눌리지 않고 이전에도 눌리지 않은 상태이면 그래도 정지 애니매이션을 출력한다
	//{
	//	m_eCurState = PLAYER_STATE::IDLE;
	//}
}

void CPlayer::update_move()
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
		pRigid->AddForce(Vec2(-200.f, 0.f));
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

void CPlayer::update_animation()
{
	if ((m_ePrevState == m_eCurState) && (m_iPrevDir == m_iDir))//두행동이나 방향이 동시에 서로 같은 조건이면 return
	{
		return;
	}

	switch (m_eCurState)
	{
	case PLAYER_STATE::IDLE:
	{
		if (m_iDir == -1)
		{
			GetAnimator()->Play(L"IDLE_LEFT", true);
		}
		else
		{
			GetAnimator()->Play(L"IDLE_RIGHT", true);
		}
	}
	break;

	case PLAYER_STATE::WALK:
	{
		if (m_iDir == -1)
		{
			GetAnimator()->Play(L"WALK_LEFT", true);
		}
		else
		{
			GetAnimator()->Play(L"WALK_RIGHT", true);
		}
	}
	break;

	case PLAYER_STATE::JUMP:
	{
		if (m_iDir == -1)
		{
			GetAnimator()->Play(L"IDLE_LEFT", true);
		}
		else
		{
			GetAnimator()->Play(L"IDLE_RIGHT", true);
		}
	}
		break;

	case PLAYER_STATE::DEAD:
		break;
	}
}

void CPlayer::update_gravity()
{
	GetRigidBody()->AddForce(Vec2(0.f, 500.f));

}

void CPlayer::OnCollisionEnter(CCollider* _pOther)
{
	CObject* pOtherObj1 = _pOther->GetObj();
	if (L"CGround" == pOtherObj1->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		Vec2 vPos = GetPos();
		if (vPos.y < pOtherObj1->GetPos().y)
		{
			m_eCurState = PLAYER_STATE::IDLE;
		}
	}

	CObject* pOtherObj1_1 = _pOther->GetObj();
	if (L"CCollisionBox" == pOtherObj1_1->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		Vec2 vPos = GetPos();
		if (vPos.y < pOtherObj1_1->GetPos().y)
		{
			m_eCurState = PLAYER_STATE::IDLE;
		}
		CCollider* b1 = GetCollider();//이객체(플레이어) 충돌체
		CCollider* b2 = _pOther;//몬스터의 충돌체
		if (b1 == nullptr || b2 == nullptr)
			return;
		AdjustCollisionPos(b1, b2);
	}

	CObject* pOtherObj1_2 = _pOther->GetObj();
	if (L"CMonster" == pOtherObj1_2->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		Vec2 vPos = GetPos();
		if (vPos.y < pOtherObj1_2->GetPos().y)
		{
			m_eCurState = PLAYER_STATE::IDLE;
		}
		//CCollider* b1 = GetCollider();//이객체(플레이어) 충돌체
		//CCollider* b2 = _pOther;//몬스터의 충돌체
		//if (b1 == nullptr || b2 == nullptr)
		//	return;
		//AdjustCollisionPos(b1, b2);
	}

	CObject* pOtherObj2 = _pOther->GetObj();
	if (L"Tile1" == pOtherObj2->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		Vec2 vPos = GetPos();
		if (vPos.y < pOtherObj2->GetPos().y)
		{
			m_eCurState = PLAYER_STATE::IDLE;
		}
	}

	CObject* pOtherObj3 = _pOther->GetObj();
	if (L"Tile2" == pOtherObj3->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		Vec2 vPos = GetPos();
		if (vPos.y < pOtherObj3->GetPos().y)
		{
			m_eCurState = PLAYER_STATE::IDLE;
		}
	}

	CObject* pOtherObj4 = _pOther->GetObj();
	if (L"Tile3" == pOtherObj4->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		Vec2 vPos = GetPos();
		if (vPos.y < pOtherObj4->GetPos().y)
		{
			m_eCurState = PLAYER_STATE::IDLE;
		}
	}

	CObject* pOtherObj5 = _pOther->GetObj();
	if (L"Trap" == pOtherObj5->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		Vec2 vPos = GetPos();
		if (vPos.y < pOtherObj5->GetPos().y)
		{
			m_eCurState = PLAYER_STATE::IDLE;
		}
	}

	CObject* pOtherObj6 = _pOther->GetObj();
	if (L"UpBlock" == pOtherObj6->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		Vec2 vPos = GetPos();
		if (vPos.y < pOtherObj6->GetPos().y)
		{
			m_eCurState = PLAYER_STATE::IDLE;
		}
	}

	CObject* pOtherObj7 = _pOther->GetObj();
	if (L"DisposableBlock" == pOtherObj7->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		Vec2 vPos = GetPos();
		if (vPos.y < pOtherObj7->GetPos().y)
		{
			m_eCurState = PLAYER_STATE::IDLE;
		}
	}

	CObject* pOtherObj8 = _pOther->GetObj();
	if (L"LeftBlock" == pOtherObj8->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		Vec2 vPos = GetPos();
		if (vPos.y < pOtherObj8->GetPos().y)
		{
			m_eCurState = PLAYER_STATE::IDLE;
		}
	}

	CObject* pOtherObj9 = _pOther->GetObj();
	if (L"MovingBlock" == pOtherObj9->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		Vec2 vPos = GetPos();
		if (vPos.y < pOtherObj9->GetPos().y)
		{
			m_eCurState = PLAYER_STATE::IDLE;
		}
	}

	CObject* pOtherObj10 = _pOther->GetObj();
	if (L"RightBlock" == pOtherObj10->GetName())//CGround 하고 높은 위치에서, 즉 땅을 밟았을 경우
	{
		Vec2 vPos = GetPos();
		if (vPos.y < pOtherObj10->GetPos().y)
		{
			m_eCurState = PLAYER_STATE::IDLE;
		}
	}

}

void CPlayer::AdjustCollisionPos(CCollider* Mine, CCollider* _pOther)
{
	RECT r1 = Mine->GetRect();//이객체(플레이어) 충돌체
	RECT r2 = _pOther->GetRect();//몬스터의 충돌체


	Vec2 vPos = GetPos();//현재 위치 포지션

	RECT intersect = {};
	if (::IntersectRect(&intersect, &r1, &r2))//'::': 전역함수 호출할때 씀
	{
		long w = intersect.right - intersect.left;
		long h = intersect.bottom - intersect.top;

		if (w > h)
		{
			if (intersect.top == r2.top)
			{
				vPos.y -= h;
			}
			else
			{
				vPos.y += h;
			}
		}
		else
		{
			if (intersect.left == r2.left)
			{
				vPos.x -= w;
			}
			else
			{
				vPos.x += w;
			}
		}
	}
	SetPos(vPos);

}

