#include "pch.h"
#include "CScene_Start.h"

#include"CObject.h"

#include"CPlayer.h"
#include"CMonster.h"

#include "CCore.h"

#include "CPathMgr.h"
#include "CResMgr.h"

#include"CCollisionMgr.h"

#include "CKeyMgr.h"
#include "CSceneMgr.h"

#include "CGround.h"
#include "CCollisionBox.h"

CScene_Start::CScene_Start()
	//:m_pTexBackGround(nullptr)
{	
	//<Texture 로딩하기>
	//m_pTexBackGround = CResMgr::GetInst()->LoadTexture(L"BackGroundStage01", L"texture\\map\\map1.bmp");
}

CScene_Start::~CScene_Start()
{

}


//void CScene_Start::render(HDC _dc)
//{
//	//BitBlt: texture를 _dc에 그려넣기
//	BitBlt(_dc
//		, 0
//		, 0
//		, 1000, 562
//		, m_pTexBackGround->GetDC()
//		, 0, 0, SRCCOPY);//좌상단가로좌표,좌상단세로좌표,원본가로,원본세로,원본객체,원본객체좌상단가로좌표,원본객체좌상단가로좌표,SRCCOPY
//}

void CScene_Start::update()
{
	CScene::update();//오버라이딩했기때문에 자식쪽에 호출되지만 부모의 코드를 재활용하고 싶다

	if (KEY_TAP(KEY::ENTER))//Enter키를 누르면 다음 씬을 변경된다
	{
		ChangeScene(SCENE_TYPE::MENU);//여기선 이벤트로 등록
	}

}



void CScene_Start::Enter()
{
	//Object 추가
	//Object* 를 통해 플레이어 배치
	CObject* pObj = new CPlayer;//동적할당으로 객체생성
	pObj->SetName(L"CPlayer");//플레이어 이름 정하기
	pObj->SetPos(Vec2(400.f, 84.f));//포지션 설정
	pObj->SetScale(Vec2(100.f, 100.f));//스케일 설정
	AddObject(pObj, GROUP_TYPE::PLAYER);//플레이어설치



	////플레이어 복사생성자로 또 하나 만들기
	//CObject* pOtherPlayer = pObj->Clone();//부모(pObj)쪽에 있는 클론함수로 객체 복제하가
	//pOtherPlayer->SetPos(Vec2(740.f, 384.f));//포지션 설정
	//AddObject(pOtherPlayer, GROUP_TYPE::PLAYER);//플레이어설치



	//몬스터 배치
	int iMonCount = 10;//몬스터 10마리
	float fMoveDist = 25.f;//왔다갔다 하는 거리
	float fObjScale = 50.f;//오브젝트 스케일

	Vec2 vResolution = CCore::GetInst()->GetResolution();//해상도 지정
	float fTerm = (vResolution.x - ((fMoveDist + fObjScale / 2.f) * 2)) / (float)(iMonCount - 1);//전체크기에서 150을 빼고 그 남은 거리를 나눈다

	CMonster* pMonsterObj = nullptr;//몬스터 생성전 초기화

	for (int i = 0; i < iMonCount; ++i)//몬스터 5마리 배치
	{
		//Monster Object 추가
		pMonsterObj = new CMonster;
		pMonsterObj->SetName(L"CMonster");//"Monster"란 이름 주기
		pMonsterObj->SetPos(Vec2((fMoveDist + fObjScale / 2.f) + (float)i * fTerm, 50.f));//몬스터 배치 위치
		pMonsterObj->SetCenterPos(Vec2(pMonsterObj->GetPos()));//이코드를 지우면 중심을 잡지못해서 사각형모형이 버벅거린다


		pMonsterObj->SetMoveDistance(fMoveDist);//움직임 거리 설정
		pMonsterObj->SetScale(Vec2(fObjScale, fObjScale));//몬스터 크기 스케일
		AddObject(pMonsterObj, GROUP_TYPE::MONSTER);//몬스터설치
	}

	CObject* CCollisionBox1 = new CCollisionBox;
	CCollisionBox1->SetName(L"CCollisionBox");
	CCollisionBox1->SetPos(Vec2(128.f, 300.f));
	CCollisionBox1->SetScale(Vec2(128.f, 32.f));
	AddObject(CCollisionBox1, GROUP_TYPE::CCOLLISIONBOX);

	CObject* CCollisionBox2 = new CCollisionBox;
	CCollisionBox2->SetName(L"CCollisionBox");
	CCollisionBox2->SetPos(Vec2(304.f, 300.f));
	CCollisionBox2->SetScale(Vec2(32.f, 32.f));
	AddObject(CCollisionBox2, GROUP_TYPE::CCOLLISIONBOX);


	CObject* CCollisionBox3 = new CCollisionBox;
	CCollisionBox3->SetName(L"CCollisionBox");
	CCollisionBox3->SetPos(Vec2(680.f, 352.f));
	CCollisionBox3->SetScale(Vec2(32.f, 32.f));
	AddObject(CCollisionBox3, GROUP_TYPE::CCOLLISIONBOX);
	CObject* CCollisionBox4 = new CCollisionBox;
	CCollisionBox4->SetName(L"CCollisionBox");
	CCollisionBox4->SetPos(Vec2(680.f, 330.f));
	CCollisionBox4->SetScale(Vec2(32.f, 32.f));
	AddObject(CCollisionBox4, GROUP_TYPE::CCOLLISIONBOX);
	CObject* CCollisionBox5 = new CCollisionBox;
	CCollisionBox5->SetName(L"CCollisionBox");
	CCollisionBox5->SetPos(Vec2(680.f, 298.f));
	CCollisionBox5->SetScale(Vec2(32.f, 32.f));
	AddObject(CCollisionBox5, GROUP_TYPE::CCOLLISIONBOX);
	CObject* CCollisionBox6 = new CCollisionBox;
	CCollisionBox6->SetName(L"CCollisionBox");
	CCollisionBox6->SetPos(Vec2(680.f, 266.f));
	CCollisionBox6->SetScale(Vec2(32.f, 32.f));
	AddObject(CCollisionBox6, GROUP_TYPE::CCOLLISIONBOX);
	CObject* CCollisionBox7 = new CCollisionBox;
	CCollisionBox7->SetName(L"CCollisionBox");
	CCollisionBox7->SetPos(Vec2(680.f, 234.f));
	CCollisionBox7->SetScale(Vec2(32.f, 32.f));
	AddObject(CCollisionBox7, GROUP_TYPE::CCOLLISIONBOX);


	//땅 물체 배치
	CObject* pGround1 = new CGround;
	pGround1->SetName(L"CGround");
	pGround1->SetPos(Vec2(400.f, 384.f));
	pGround1->SetScale(Vec2(600.f,32.f));
	AddObject(pGround1, GROUP_TYPE::GROUND);



	//충돌 지정
	//Player 그룹과 Monster 그룹간의 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::MONSTER);//플레이어와 몬스터 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::MONSTER, GROUP_TYPE::PROJ_PLAYER);//몬스터와 미사일 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::GROUND);//플레이어와 땅 충돌체크
	CCollisionMgr::GetInst()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::CCOLLISIONBOX);//플레이어와 땅 충돌체크

	start();//씬 스타트

}



//다른 씬으로 빠져나가기
void CScene_Start::Exit()
{
	DeleteAll();//모두 삭제:지정된 해당된 동적배열 그룹을 싹다 지우고 클리어

	CCollisionMgr::GetInst()->Reset();//그룹별로 충돌 체크된거 깔끔하게 해제
}



