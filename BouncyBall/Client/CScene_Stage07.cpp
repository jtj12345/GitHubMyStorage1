#include "pch.h"
#include "CScene_Stage07.h"

#include"CObject.h"

#include "Star7.h"
#include "CPlayer.h"
#include "PlayerBall.h"
#include "DisposableBlock.h"
#include "LeftBlock.h"
#include "MovingBlock.h"
#include "RightBlock.h"
#include "UpBlock.h"
#include "Trap.h"
#include "Tile1.h"
#include "Tile2.h"
#include "Tile3.h"

#include "CCore.h"

#include "CPathMgr.h"
#include "CResMgr.h"

#include"CCollisionMgr.h"

#include "CKeyMgr.h"
#include "CSceneMgr.h"
static PlayerBall* cplayer7 = nullptr;//동적할당으로 객체생성

CScene_Stage07::CScene_Stage07()	
{
}

CScene_Stage07::~CScene_Stage07()
{
}


void CScene_Stage07::update()
{
	CScene::update();//오버라이딩했기때문에 자식쪽에 호출되지만 부모의 코드를 재활용하고 싶다

	if (KEY_TAP(KEY::ENTER))//Enter키를 누르면 다음 씬을 변경된다
	{
		ChangeScene(SCENE_TYPE::STAGE_08);//여기선 이벤트로 등록
	}
	if (KEY_TAP(KEY::P))//캐릭터 다시 이 위치에서 생성
	{
		ChangeScene(SCENE_TYPE::STAGE_07);//여기선 이벤트로 등록
	}
}

void CScene_Stage07::Enter()
{
	cplayer7 = new PlayerBall;//동적할당으로 객체생성
	cplayer7->SetName(L"CPlayer");
	cplayer7->SetPos(Vec2(400.f, 100.f));//포지션 설정
	cplayer7->SetScale(Vec2(15.f, 15.f));//스케일 설정
	AddObject(cplayer7, GROUP_TYPE::PLAYER);//플레이어설치

	
	//<타일1객체생성>
	Tile1* tile1 = new Tile1;
	tile1->SetName(L"Tile1");
	tile1->SetPos(Vec2(400.f, 132.f));//포지션 설정
	tile1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile1, GROUP_TYPE::TILE1);//타일설치
	//Trap* trap1 = new Trap;
	//trap1->SetName(L"Trap");
	//trap1->SetPos(Vec2(400.f, 164.f));//포지션 설정
	//trap1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	//AddObject(trap1, GROUP_TYPE::TRAP);//타일설치
	//Trap* trap2 = new Trap;
	//trap2->SetName(L"Tile1");
	//trap2->SetPos(Vec2(400.f, 196.f));//포지션 설정
	//trap2->SetScale(Vec2(32.f, 32.f));//스케일 설정
	//AddObject(trap2, GROUP_TYPE::TRAP);//타일설치
	//Trap* tile4 = new Trap;
	//tile4->SetName(L"Tile1");
	//tile4->SetPos(Vec2(400.f, 228.f));//포지션 설정
	//tile4->SetScale(Vec2(32.f, 32.f));//스케일 설정
	//AddObject(tile4, GROUP_TYPE::TRAP);//타일설치
	//Trap* tile5 = new Trap;
	//tile5->SetName(L"Tile1");
	//tile5->SetPos(Vec2(400.f, 260.f));//포지션 설정
	//tile5->SetScale(Vec2(32.f, 32.f));//스케일 설정
	//AddObject(tile5, GROUP_TYPE::TRAP);//타일설치
	//Trap* tile6 = new Trap;
	//tile6->SetName(L"Tile1");
	//tile6->SetPos(Vec2(400.f, 292.f));//포지션 설정
	//tile6->SetScale(Vec2(32.f, 32.f));//스케일 설정
	//AddObject(tile6, GROUP_TYPE::TRAP);//타일설치
	//Trap* tile7 = new Trap;
	//tile7->SetName(L"Tile1");
	//tile7->SetPos(Vec2(400.f, 324.f));//포지션 설정
	//tile7->SetScale(Vec2(32.f, 32.f));//스케일 설정
	//AddObject(tile7, GROUP_TYPE::TRAP);//타일설치
	Trap* trap1 = new Trap;
	trap1->SetName(L"Trap");
	trap1->SetPos(Vec2(400.f, 356.f));//포지션 설정
	trap1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap1, GROUP_TYPE::TRAP);//타일설치

	//<별생성>
	Star7* star1 = new Star7;
	star1->SetName(L"Star");
	star1->SetPos(Vec2(400.f, 420.f));//포지션 설정
	star1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(star1, GROUP_TYPE::STAR);//타일설치

	Tile1* tile9 = new Tile1;
	tile9->SetName(L"Tile1");
	tile9->SetPos(Vec2(400.f, 452.f));//포지션 설정
	tile9->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile9, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile10 = new Tile1;
	tile10->SetName(L"Tile1");
	tile10->SetPos(Vec2(400.f, 484.f));//포지션 설정
	tile10->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile10, GROUP_TYPE::TILE1);//타일설치


	//충돌 지정
	//Player 그룹과 Monster 그룹간의 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::TILE1);//플레이어와 땅 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::TILE2);//플레이어와 땅 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::TILE3);//플레이어와 땅 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::TRAP);//플레이어와 땅 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::STAR);//플레이어와 땅 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::DISPOSABLEBLOCK);//플레이어와 땅 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::LEFTBLOCK);//플레이어와 땅 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::MOVINGBLOCK);//플레이어와 땅 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::RIGHTBLOCK);//플레이어와 땅 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::UPBLOCK);//플레이어와 땅 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PROJ_PLAYER, GROUP_TYPE::STAR);//플레이어(미사일로 변한것)와 땅 충돌체크


	start();//씬 스타트
}

void CScene_Stage07::Exit()
{
	DeleteAll();//모두 삭제:지정된 해당된 동적배열 그룹을 싹다 지우고 클리어

	CCollisionMgr::GetInst()->Reset();//그룹별로 충돌 체크된거 깔끔하게 해제
}

