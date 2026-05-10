#include "pch.h"
#include "CScene_Stage14.h"

#include"CObject.h"

#include "Star14.h"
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
static PlayerBall* cplayer14 = nullptr;//동적할당으로 객체생성s


CScene_Stage14::CScene_Stage14()
{
}

CScene_Stage14::~CScene_Stage14()
{
}

//void CScene_Stage14::update()
//{
//	CScene::update();//오버라이딩했기때문에 자식쪽에 호출되지만 부모의 코드를 재활용하고 싶다
//
//	if (KEY_TAP(KEY::ENTER))//Enter키를 누르면 다음 씬을 변경된다
//	{
//		ChangeScene(SCENE_TYPE::STAGE_15);//여기선 이벤트로 등록
//	}
//}

void CScene_Stage14::update()
{
	CScene::update();//오버라이딩했기때문에 자식쪽에 호출되지만 부모의 코드를 재활용하고 싶다

	if (KEY_TAP(KEY::ENTER))//Enter키를 누르면 다음 씬을 변경된다
	{
		ChangeScene(SCENE_TYPE::MENU);//여기선 이벤트로 등록
	}
	if (KEY_TAP(KEY::P))//캐릭터 다시 이 위치에서 생성
	{
		ChangeScene(SCENE_TYPE::STAGE_14);//여기선 이벤트로 등록
	}
}

void CScene_Stage14::Enter()
{
	cplayer14 = new PlayerBall;//동적할당으로 객체생성
	cplayer14->SetName(L"CPlayer");
	cplayer14->SetPos(Vec2(400.f, 68.f));//포지션 설정
	cplayer14->SetScale(Vec2(15.f, 15.f));//스케일 설정
	AddObject(cplayer14, GROUP_TYPE::PLAYER);//플레이어설치

	//<타일2객체생성>
	Tile2* tile1 = new Tile2;
	tile1->SetName(L"Tile2");
	tile1->SetPos(Vec2(400.f, 132.f));//포지션 설정
	tile1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile1, GROUP_TYPE::TILE2);//타일설치
	//Tile2* tile2 = new Tile2;
	//tile2->SetName(L"Tile2");
	//tile2->SetPos(Vec2(400.f, 164.f));//포지션 설정
	//tile2->SetScale(Vec2(32.f, 32.f));//스케일 설정
	//AddObject(tile2, GROUP_TYPE::TILE2);//타일설치
	//Tile2* tile3 = new Tile2;
	//tile3->SetName(L"Tile2");
	//tile3->SetPos(Vec2(400.f, 196.f));//포지션 설정
	//tile3->SetScale(Vec2(32.f, 32.f));//스케일 설정
	//AddObject(tile3, GROUP_TYPE::TILE2);//타일설치


	Tile2* tile4 = new Tile2;
	tile4->SetName(L"Tile2");
	tile4->SetPos(Vec2(400.f, 328.f));//포지션 설정
	tile4->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile4, GROUP_TYPE::TILE2);//타일설치
	//Tile2* tile5 = new Tile2;
	//tile5->SetName(L"Tile2");
	//tile5->SetPos(Vec2(400.f, 360.f));//포지션 설정
	//tile5->SetScale(Vec2(32.f, 32.f));//스케일 설정
	//AddObject(tile5, GROUP_TYPE::TILE2);//타일설치
	//Tile2* tile6 = new Tile2;
	//tile6->SetName(L"Tile2");
	//tile6->SetPos(Vec2(400.f, 392.f));//포지션 설정
	//tile6->SetScale(Vec2(32.f, 32.f));//스케일 설정
	//AddObject(tile6, GROUP_TYPE::TILE2);//타일설치

	//<별생성>
	Star14* star1 = new Star14;
	star1->SetName(L"Star");
	star1->SetPos(Vec2(400.f, 456.f));//포지션 설정
	star1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(star1, GROUP_TYPE::STAR);//타일설치
	//타일2생성
	Tile2* tile7 = new Tile2;
	tile7->SetName(L"Tile2");
	tile7->SetPos(Vec2(400.f, 488.f));//포지션 설정
	tile7->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile7, GROUP_TYPE::TILE2);//타일설치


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

void CScene_Stage14::Exit()
{
	DeleteAll();//모두 삭제:지정된 해당된 동적배열 그룹을 싹다 지우고 클리어

	CCollisionMgr::GetInst()->Reset();//그룹별로 충돌 체크된거 깔끔하게 해제
}

