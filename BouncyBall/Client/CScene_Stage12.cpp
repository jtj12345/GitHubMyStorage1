#include "pch.h"
#include "CScene_Stage12.h"

#include"CObject.h"

#include "Star12.h"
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
static PlayerBall* cplayer12 = nullptr;//동적할당으로 객체생성


CScene_Stage12::CScene_Stage12()
{
}

CScene_Stage12::~CScene_Stage12()
{
}


void CScene_Stage12::update()
{
	CScene::update();//오버라이딩했기때문에 자식쪽에 호출되지만 부모의 코드를 재활용하고 싶다

	if (KEY_TAP(KEY::ENTER))//Enter키를 누르면 다음 씬을 변경된다
	{
		ChangeScene(SCENE_TYPE::STAGE_13);//여기선 이벤트로 등록
	}
	if (KEY_TAP(KEY::P))//캐릭터 다시 이 위치에서 생성
	{
		ChangeScene(SCENE_TYPE::STAGE_12);//여기선 이벤트로 등록
	}
}

void CScene_Stage12::Enter()
{
	//타일2생성
	Tile2* tile1 = new Tile2;
	tile1->SetName(L"Tile2");
	tile1->SetPos(Vec2(176.f, 144.f));//포지션 설정
	tile1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile1, GROUP_TYPE::TILE1);//타일설치
	Tile2* tile2 = new Tile2;
	tile2->SetName(L"Tile2");
	tile2->SetPos(Vec2(208.f, 144.f));//포지션 설정
	tile2->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile2, GROUP_TYPE::TILE1);//타일설치

	cplayer12 = new PlayerBall;//동적할당으로 객체생성
	cplayer12->SetName(L"CPlayer");
	cplayer12->SetPos(Vec2(208.f, 112.f));//포지션 설정
	cplayer12->SetScale(Vec2(15.f, 15.f));//스케일 설정
	AddObject(cplayer12, GROUP_TYPE::PLAYER);//플레이어설치

	Tile2* tile3 = new Tile2;
	tile3->SetName(L"Tile2");
	tile3->SetPos(Vec2(240.f, 144.f));//포지션 설정
	tile3->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile3, GROUP_TYPE::TILE1);//타일설치


	//타일2생성
	Trap* trap0_1 = new Trap;
	trap0_1->SetName(L"Trap");
	trap0_1->SetPos(Vec2(48.f, 272.f));//포지션 설정
	trap0_1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap0_1, GROUP_TYPE::TRAP);//타일설치
	Trap* trap0_2 = new Trap;
	trap0_2->SetName(L"Trap");
	trap0_2->SetPos(Vec2(80.f, 272.f));//포지션 설정
	trap0_2->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap0_2, GROUP_TYPE::TRAP);//타일설치
	Trap* trap0_3 = new Trap;
	trap0_3->SetName(L"Trap");
	trap0_3->SetPos(Vec2(112.f, 272.f));//포지션 설정
	trap0_3->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap0_3, GROUP_TYPE::TRAP);//타일설치
	Trap* trap0_4 = new Trap;
	trap0_4->SetName(L"Trap");
	trap0_4->SetPos(Vec2(144.f, 272.f));//포지션 설정
	trap0_4->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap0_4, GROUP_TYPE::TRAP);//타일설치

	//rightblock생성
	RightBlock* rightblock1 = new RightBlock;
	rightblock1->SetName(L"RightBlock");
	rightblock1->SetPos(Vec2(176.f, 272.f));//포지션 설정
	rightblock1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(rightblock1, GROUP_TYPE::RIGHTBLOCK);//타일설치
	//타일2생성
	Tile2* tile10 = new Tile2;
	tile10->SetName(L"Tile2");
	tile10->SetPos(Vec2(720.f, 208.f));//포지션 설정
	tile10->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile10, GROUP_TYPE::TILE1);//타일설치
	Tile2* tile11 = new Tile2;
	tile11->SetName(L"Tile2");
	tile11->SetPos(Vec2(720.f, 240.f));//포지션 설정
	tile11->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile11, GROUP_TYPE::TILE1);//타일설치
	Tile2* tile12 = new Tile2;
	tile12->SetName(L"Tile2");
	tile12->SetPos(Vec2(752.f, 208.f));//포지션 설정
	tile12->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile12, GROUP_TYPE::TILE1);//타일설치
	Tile2* tile13 = new Tile2;
	tile13->SetName(L"Tile2");
	tile13->SetPos(Vec2(784.f, 208.f));//포지션 설정
	tile13->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile13, GROUP_TYPE::TILE1);//타일설치
	//트랩 설치
	Trap* trap1 = new Trap;
	trap1->SetName(L"Trap");
	trap1->SetPos(Vec2(688.f, 304.f));//포지션 설정
	trap1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap1, GROUP_TYPE::TRAP);//타일설치
	Trap* trap2 = new Trap;
	trap2->SetName(L"Trap");
	trap2->SetPos(Vec2(720.f, 304.f));//포지션 설정
	trap2->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap2, GROUP_TYPE::TRAP);//타일설치
	Trap* trap3 = new Trap;
	trap3->SetName(L"Trap");
	trap3->SetPos(Vec2(752.f, 304.f));//포지션 설정
	trap3->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(trap3, GROUP_TYPE::TRAP);//타일설치
	//타일2생성
	Tile2* tile14 = new Tile2;
	tile14->SetName(L"Tile2");
	tile14->SetPos(Vec2(784.f, 304.f));//포지션 설정
	tile14->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile14, GROUP_TYPE::TILE1);//타일설치
	//별생성
	Star12* star1 = new Star12;
	star1->SetName(L"Star");
	star1->SetPos(Vec2(784.f, 272.f));//포지션 설정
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

void CScene_Stage12::Exit()
{
	DeleteAll();//모두 삭제:지정된 해당된 동적배열 그룹을 싹다 지우고 클리어

	CCollisionMgr::GetInst()->Reset();//그룹별로 충돌 체크된거 깔끔하게 해제
}

