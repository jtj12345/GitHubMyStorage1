#include "pch.h"
#include "CScene_Stage10.h"

#include"CObject.h"

#include "Star10.h"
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
static PlayerBall* cplayer10 = nullptr;//동적할당으로 객체생성

CScene_Stage10::CScene_Stage10()
{
}

CScene_Stage10::~CScene_Stage10()
{
}


void CScene_Stage10::update()
{
	CScene::update();//오버라이딩했기때문에 자식쪽에 호출되지만 부모의 코드를 재활용하고 싶다

	if (KEY_TAP(KEY::ENTER))//Enter키를 누르면 다음 씬을 변경된다
	{
		ChangeScene(SCENE_TYPE::STAGE_11);//여기선 이벤트로 등록
	}
	if (KEY_TAP(KEY::P))//캐릭터 다시 이 위치에서 생성
	{
		ChangeScene(SCENE_TYPE::STAGE_10);//여기선 이벤트로 등록
	}
}

void CScene_Stage10::Enter()
{
	//타일2생성
	Tile2* tile1 = new Tile2;
	tile1->SetName(L"Tile2");
	tile1->SetPos(Vec2(112.f, 16.f));//포지션 설정
	tile1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile1, GROUP_TYPE::TILE1);//타일설치
	Tile2* tile2 = new Tile2;
	tile2->SetName(L"Tile2");
	tile2->SetPos(Vec2(112.f, 48.f));//포지션 설정
	tile2->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile2, GROUP_TYPE::TILE1);//타일설치
	Tile2* tile3 = new Tile2;
	tile3->SetName(L"tile2");
	tile3->SetPos(Vec2(112.f, 80.f));//포지션 설정
	tile3->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile3, GROUP_TYPE::TILE1);//타일설치
	Tile2* tile4 = new Tile2;
	tile4->SetName(L"Tile2");
	tile4->SetPos(Vec2(112.f, 112.f));//포지션 설정
	tile4->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile4, GROUP_TYPE::TILE1);//타일설치
	Tile2* tile5 = new Tile2;
	tile5->SetName(L"Tile2");
	tile5->SetPos(Vec2(144.f, 112.f));//포지션 설정
	tile5->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile5, GROUP_TYPE::TILE1);//타일설치
	Tile2* tile6 = new Tile2;
	tile6->SetName(L"Tile2");
	tile6->SetPos(Vec2(176.f, 112.f));//포지션 설정
	tile6->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile6, GROUP_TYPE::TILE1);//타일설치
	Tile2* tile7 = new Tile2;
	tile7->SetName(L"Tile2");
	tile7->SetPos(Vec2(208.f, 112.f));//포지션 설정
	tile7->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile7, GROUP_TYPE::TILE1);//타일설치
	Tile2* tile8 = new Tile2;
	tile8->SetName(L"Tile2");
	tile8->SetPos(Vec2(240.f, 112.f));//포지션 설정
	tile8->SetScale(Vec2(32.f, 32.f));//스케일 설정

	cplayer10 = new PlayerBall;//동적할당으로 객체생성
	cplayer10->SetName(L"CPlayer");
	cplayer10->SetPos(Vec2(240.f, 48.f));//포지션 설정
	cplayer10->SetScale(Vec2(15.f, 15.f));//스케일 설정
	AddObject(cplayer10, GROUP_TYPE::PLAYER);//플레이어설치

	AddObject(tile8, GROUP_TYPE::TILE1);//타일설치
	Tile2* tile9 = new Tile2;
	tile9->SetName(L"Tile2");
	tile9->SetPos(Vec2(272.f, 112.f));//포지션 설정
	tile9->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile9, GROUP_TYPE::TILE1);//타일설치
	//일회용블록생성
	DisposableBlock* disposableblock1 = new DisposableBlock;
	disposableblock1->SetName(L"DisposableBlock");
	disposableblock1->SetPos(Vec2(304.f, 208.f));//포지션 설정
	disposableblock1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(disposableblock1, GROUP_TYPE::DISPOSABLEBLOCK);//타일설치
	DisposableBlock* disposableblock2 = new DisposableBlock;
	disposableblock2->SetName(L"DisposableBlock");
	disposableblock2->SetPos(Vec2(272.f, 304.f));//포지션 설정
	disposableblock2->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(disposableblock2, GROUP_TYPE::DISPOSABLEBLOCK);//타일설치
	DisposableBlock* disposableblock3 = new DisposableBlock;
	disposableblock3->SetName(L"DisposableBlock");
	disposableblock3->SetPos(Vec2(400.f, 432.f));//포지션 설정
	disposableblock3->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(disposableblock3, GROUP_TYPE::DISPOSABLEBLOCK);//타일설치
	//트랩 설치
	Trap* trap1 = new Trap;
	tile1->SetName(L"Trap");
	trap1->SetPos(Vec2(464.f, 208.f));//포지션 설정
	trap1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap1, GROUP_TYPE::TRAP);//타일설치
	Trap* trap2 = new Trap;
	trap2->SetName(L"Trap");
	trap2->SetPos(Vec2(432.f, 208.f));//포지션 설정
	trap2->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap2, GROUP_TYPE::TRAP);//타일설치
	Trap* trap3 = new Trap;
	trap3->SetName(L"Trap");
	trap3->SetPos(Vec2(400.f, 240.f));//포지션 설정
	trap3->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap3, GROUP_TYPE::TRAP);//타일설치
	Trap* trap4 = new Trap;
	trap4->SetName(L"Trap");
	trap4->SetPos(Vec2(368.f, 240.f));//포지션 설정
	trap4->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap4, GROUP_TYPE::TRAP);//타일설치
	Trap* trap5 = new Trap;
	trap5->SetName(L"Trap");
	trap5->SetPos(Vec2(336.f, 272.f));//포지션 설정
	trap5->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap5, GROUP_TYPE::TRAP);//타일설치
	Trap* trap6 = new Trap;
	trap6->SetName(L"Trap");
	trap6->SetPos(Vec2(272.f, 432.f));//포지션 설정
	trap6->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap6, GROUP_TYPE::TRAP);//타일설치
	//타일2설치
	Tile2* tile10 = new Tile2;
	tile10->SetName(L"Tile2");
	tile10->SetPos(Vec2(304.f, 432.f));//포지션 설정
	tile10->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile10, GROUP_TYPE::TILE1);//타일설치
	//트랩설치
	Trap* trap7 = new Trap;
	trap7->SetName(L"Trap");
	trap7->SetPos(Vec2(240.f, 400.f));//포지션 설정
	trap7->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap7, GROUP_TYPE::TRAP);//타일설치
	Trap* trap8 = new Trap;
	trap8->SetName(L"Trap");
	trap8->SetPos(Vec2(208.f, 400.f));//포지션 설정
	trap8->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap8, GROUP_TYPE::TRAP);//타일설치
	Trap* trap9 = new Trap;
	trap9->SetName(L"Trap");
	trap9->SetPos(Vec2(336.f, 464.f));//포지션 설정
	trap9->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap9, GROUP_TYPE::TRAP);//타일설치
	Trap* trap10 = new Trap;
	trap10->SetName(L"Trap");
	trap10->SetPos(Vec2(368.f, 464.f));//포지션 설정
	trap10->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap10, GROUP_TYPE::TRAP);//타일설치
	Trap* trap11 = new Trap;
	trap11->SetName(L"Trap");
	trap11->SetPos(Vec2(400.f, 464.f));//포지션 설정
	trap11->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap11, GROUP_TYPE::TRAP);//타일설치
	Trap* trap12 = new Trap;
	trap12->SetName(L"Trap");
	trap12->SetPos(Vec2(432.f, 464.f));//포지션 설정
	trap12->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap12, GROUP_TYPE::TRAP);//타일설치
	//타일2설치
	Tile2* tile11 = new Tile2;
	tile11->SetName(L"Tile2");
	tile11->SetPos(Vec2(464.f, 464.f));//포지션 설정
	tile11->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile11, GROUP_TYPE::TILE1);//타일설치
	//업블록생성
	UpBlock* upblock1 = new UpBlock;
	upblock1->SetName(L"UpBlock");
	upblock1->SetPos(Vec2(464.f, 432.f));//포지션 설정
	upblock1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(upblock1, GROUP_TYPE::TILE1);//타일설치
	//타일2설치
	Tile2* tile12 = new Tile2;
	tile12->SetName(L"Tile2");
	tile12->SetPos(Vec2(400.f, 336.f));//포지션 설정
	tile12->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile12, GROUP_TYPE::TILE1);//타일설치
	//별생성
	Star10* star1 = new Star10;
	star1->SetName(L"Star");
	star1->SetPos(Vec2(400.f, 304.f));//포지션 설정
	star1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(star1, GROUP_TYPE::STAR);//타일설치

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

void CScene_Stage10::Exit()
{
	DeleteAll();//모두 삭제:지정된 해당된 동적배열 그룹을 싹다 지우고 클리어

	CCollisionMgr::GetInst()->Reset();//그룹별로 충돌 체크된거 깔끔하게 해제
}

