#include "pch.h"
#include "CScene_Stage01.h"

#include"CObject.h"

#include "Star1.h"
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
static PlayerBall* cplayer1 = nullptr;//동적할당으로 객체생성

CScene_Stage01::CScene_Stage01()
	//:m_pTexBackGround01(nullptr)
{
	////<Texture 로딩하기>
	//m_pTexBackGround01 = CResMgr::GetInst()->LoadTexture(L"BackGroundStage01", L"texture\\map\\map1.bmp");
}

CScene_Stage01::~CScene_Stage01()
{
}


//void CScene_Stage01::render(HDC _dc)
//{
//	//BitBlt: texture를 _dc에 그려넣기
//	BitBlt(_dc
//		, 0
//		, 0
//		, 1000, 562
//		, m_pTexBackGround01->GetDC()
//		, 0, 0, SRCCOPY);//좌상단가로좌표,좌상단세로좌표,원본가로,원본세로,원본객체,원본객체좌상단가로좌표,원본객체좌상단가로좌표,SRCCOPY
//}

void CScene_Stage01::update()
{
	CScene::update();//오버라이딩했기때문에 자식쪽에 호출되지만 부모의 코드를 재활용하고 싶다

	if (KEY_TAP(KEY::ENTER))//Enter키를 누르면 다음 씬을 변경된다
	{
		ChangeScene(SCENE_TYPE::STAGE_02);//여기선 이벤트로 등록
	}

	if (KEY_TAP(KEY::P))//캐릭터 다시 이 위치에서 생성
	{
		ChangeScene(SCENE_TYPE::STAGE_01);//여기선 이벤트로 등록
	}
}

void CScene_Stage01::Enter()
{
	//CPlayer* pObj = new CPlayer;//동적할당으로 객체생성
	//pObj->SetPos(Vec2(640.f, 384.f));//포지션 설정
	//pObj->SetScale(Vec2(100.f, 100.f));//스케일 설정
	////float fMoveDist = 100.f;//왔다갔다 하는 거리
	////pObj->SetCenterPos(Vec2(pObj->GetPos()));//이코드를 지우면 중심을 잡지못해서 사각형모형이 버벅거린다
	////pObj->SetMoveDistance(fMoveDist);//움직임 거리 설정
	//AddObject(pObj, GROUP_TYPE::PLAYER);//플레이어설치

	//<타일1객체생성>
	Tile1* tile1 = new Tile1;
	tile1->SetName(L"Tile1");
	tile1->SetPos(Vec2(18.f, 100.f));//포지션 설정
	tile1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile1, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile2 = new Tile1;
	tile2->SetName(L"Tile1");
	tile2->SetPos(Vec2(18.f, 132.f));//포지션 설정
	tile2->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile2, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile3 = new Tile1;
	tile3->SetName(L"Tile1");
	tile3->SetPos(Vec2(18.f, 164.f));//포지션 설정
	tile3->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile3, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile4 = new Tile1;
	tile4->SetName(L"Tile1");
	tile4->SetPos(Vec2(18.f, 196.f));//포지션 설정
	tile4->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile4, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile5 = new Tile1;
	tile5->SetName(L"Tile1");
	tile5->SetPos(Vec2(18.f, 228.f));//포지션 설정
	tile5->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile5, GROUP_TYPE::TILE1);//타일설치

	//<별생성>
	Star1* star1 = new Star1;
	star1->SetName(L"Star");
	star1->SetPos(Vec2(50.f, 228.f));//포지션 설정
	star1->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(star1, GROUP_TYPE::STAR);//타일설치


	//<타일1객체생성>
	Tile1* tile6 = new Tile1;
	tile6->SetName(L"Tile1");
	tile6->SetPos(Vec2(18.f, 260.f));//포지션 설정
	tile6->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile6, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile7 = new Tile1;
	tile7->SetName(L"Tile1");
	tile7->SetPos(Vec2(50.f, 260.f));//포지션 설정
	tile7->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile7, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile8 = new Tile1;
	tile8->SetName(L"Tile1");
	tile8->SetPos(Vec2(82.f, 260.f));//포지션 설정
	tile8->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile8, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile9 = new Tile1;
	tile9->SetName(L"Tile1");
	tile9->SetPos(Vec2(114.f, 260.f));//포지션 설정
	tile9->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile9, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile10 = new Tile1;
	tile10->SetName(L"Tile1");
	tile10->SetPos(Vec2(146.f, 260.f));//포지션 설정
	tile10->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile10, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile11 = new Tile1;
	tile11->SetName(L"Tile1");
	tile11->SetPos(Vec2(178.f, 260.f));//포지션 설정
	tile11->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile11, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile12 = new Tile1;
	tile12->SetName(L"Tile1");
	tile12->SetPos(Vec2(210.f, 260.f));//포지션 설정
	tile12->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile12, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile13 = new Tile1;
	tile13->SetName(L"Tile1");
	tile13->SetPos(Vec2(242.f, 292.f));//포지션 설정
	tile13->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile13, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile14 = new Tile1;
	tile14->SetName(L"Tile1");
	tile14->SetPos(Vec2(274.f, 292.f));//포지션 설정
	tile14->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile14, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile15 = new Tile1;
	tile15->SetName(L"Tile1");
	tile15->SetPos(Vec2(306.f, 324.f));//포지션 설정
	tile15->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile15, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile16 = new Tile1;
	tile16->SetName(L"Tile1");
	tile16->SetPos(Vec2(338.f, 324.f));//포지션 설정
	tile16->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile16, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile17 = new Tile1;
	tile17->SetName(L"Tile1");
	tile17->SetPos(Vec2(370.f, 324.f));//포지션 설정
	tile17->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile17, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile18 = new Tile1;
	tile18->SetName(L"Tile1");
	tile18->SetPos(Vec2(402.f, 324.f));//포지션 설정
	tile18->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile18, GROUP_TYPE::TILE1);//타일설치



	cplayer1 = new PlayerBall;
	cplayer1->SetName(L"CPlayer");
	cplayer1->SetPos(Vec2(402.f, 100.f));//포지션 설정
	cplayer1->SetScale(Vec2(15.f, 15.f));//스케일 설정
	AddObject(cplayer1, GROUP_TYPE::PLAYER);//플레이어설치



	Tile1* tile19 = new Tile1;
	tile19->SetName(L"Tile1");
	tile19->SetPos(Vec2(434.f, 324.f));//포지션 설정
	tile19->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile19, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile20 = new Tile1;
	tile20->SetName(L"Tile1");
	tile20->SetPos(Vec2(466.f, 324.f));//포지션 설정
	tile20->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile20, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile21 = new Tile1;
	tile21->SetName(L"Tile1");
	tile21->SetPos(Vec2(498.f, 324.f));//포지션 설정
	tile21->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile21, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile22 = new Tile1;
	tile22->SetName(L"Tile1");
	tile22->SetPos(Vec2(530.f, 292.f));//포지션 설정
	tile22->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile22, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile23 = new Tile1;
	tile23->SetName(L"Tile1");
	tile23->SetPos(Vec2(562.f, 292.f));//포지션 설정
	tile23->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile23, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile24 = new Tile1;
	tile24->SetName(L"Tile1");
	tile24->SetPos(Vec2(594.f, 260.f));//포지션 설정
	tile24->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile24, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile25 = new Tile1;
	tile25->SetName(L"Tile1");
	tile25->SetPos(Vec2(626.f, 260.f));//포지션 설정
	tile25->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile25, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile26 = new Tile1;
	tile26->SetName(L"Tile1");
	tile26->SetPos(Vec2(658.f, 260.f));//포지션 설정
	tile26->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile26, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile27 = new Tile1;
	tile27->SetName(L"Tile1");
	tile27->SetPos(Vec2(690.f, 260.f));//포지션 설정
	tile27->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile27, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile28 = new Tile1;
	tile28->SetName(L"Tile1");
	tile28->SetPos(Vec2(722.f, 260.f));//포지션 설정
	tile28->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile28, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile29 = new Tile1;
	tile29->SetName(L"Tile1");
	tile29->SetPos(Vec2(754.f, 260.f));//포지션 설정
	tile29->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile29, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile30 = new Tile1;
	tile30->SetName(L"Tile1");
	tile30->SetPos(Vec2(786.f, 260.f));//포지션 설정
	tile30->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile30, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile31 = new Tile1;
	tile31->SetName(L"Tile1");
	tile31->SetPos(Vec2(786.f, 228.f));//포지션 설정
	tile31->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile31, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile32 = new Tile1;
	tile32->SetName(L"Tile1");
	tile32->SetPos(Vec2(786.f, 196.f));//포지션 설정
	tile32->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile32, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile33 = new Tile1;
	tile33->SetName(L"Tile1");
	tile33->SetPos(Vec2(786.f, 164.f));//포지션 설정
	tile33->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile33, GROUP_TYPE::TILE1);//타일설치
	Tile1* tile34 = new Tile1;
	tile34->SetName(L"Tile1");
	tile34->SetPos(Vec2(786.f, 132.f));//포지션 설정
	tile34->SetScale(Vec2(32.f, 32.f));//스케일 설정
	AddObject(tile34, GROUP_TYPE::TILE1);//타일설치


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

void CScene_Stage01::Exit()
{
	DeleteAll();//모두 삭제:지정된 해당된 동적배열 그룹을 싹다 지우고 클리어

	CCollisionMgr::GetInst()->Reset();//그룹별로 충돌 체크된거 깔끔하게 해제
}

