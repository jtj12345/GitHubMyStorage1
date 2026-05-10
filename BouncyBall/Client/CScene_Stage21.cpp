#include "pch.h"
#include "CScene_Stage21.h"

#include"CObject.h"

#include"PlayerBall.h"
#include"Tile3.h"
#include "Star21.h"

#include "CCore.h"

#include "CPathMgr.h"
#include "CResMgr.h"

#include"CCollisionMgr.h"

#include "CKeyMgr.h"
#include "CSceneMgr.h"



CScene_Stage21::CScene_Stage21()
{
}

CScene_Stage21::~CScene_Stage21()
{
}


void CScene_Stage21::update()
{
	CScene::update();//오버라이딩했기때문에 자식쪽에 호출되지만 부모의 코드를 재활용하고 싶다

	if (KEY_TAP(KEY::ENTER))//Enter키를 누르면 다음 씬을 변경된다
	{
		ChangeScene(SCENE_TYPE::MENU);//여기선 이벤트로 등록
	}
}

void CScene_Stage21::Enter()
{
	//<타일3객체생성>
	Tile3* tile1 = new Tile3;
	tile1->SetPos(Vec2(400.f, 128.f));//포지션 설정
	tile1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile1, GROUP_TYPE::TILE3);//타일설치

	//<별생성>
	Star* star1 = new Star;
	star1->SetPos(Vec2(400.f, 224.f));//포지션 설정
	star1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(star1, GROUP_TYPE::STAR);//타일설치
	Tile3* tile2 = new Tile3;
	tile2->SetPos(Vec2(400.f, 256.f));//포지션 설정
	tile2->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile2, GROUP_TYPE::TILE3);//타일설치

	////<별생성>
	//Star* star2 = new Star;
	//star2->SetPos(Vec2(400.f, 356.f));//포지션 설정
	//star2->SetScale(Vec2(32.f, 32.f));//스케일 설정
	//AddObject(star2, GROUP_TYPE::STAR);//타일설
	Tile3* tile3 = new Tile3;
	tile3->SetPos(Vec2(400.f, 388.f));//포지션 설정
	tile3->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile3, GROUP_TYPE::TILE3);//타일설치

	////<별생성>
	//Star* star3 = new Star;
	//star3->SetPos(Vec2(400.f, 450.f));//포지션 설정
	//star3->SetScale(Vec2(32.f, 32.f));//스케일 설정
	//AddObject(star3, GROUP_TYPE::STAR);//타일설
	Tile3* tile4 = new Tile3;
	tile4->SetPos(Vec2(400.f, 482.f));//포지션 설정
	tile4->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile4, GROUP_TYPE::TILE3);//타일설치
}

void CScene_Stage21::Exit()
{
	DeleteAll();//모두 삭제:지정된 해당된 동적배열 그룹을 싹다 지우고 클리어

	CCollisionMgr::GetInst()->Reset();//그룹별로 충돌 체크된거 깔끔하게 해제
}

