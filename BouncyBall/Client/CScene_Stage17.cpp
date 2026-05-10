#include "pch.h"
#include "CScene_Stage17.h"

#include"CObject.h"

#include"CPlayer.h"
#include"CMonster.h"

#include "CCore.h"

#include "CPathMgr.h"
#include "CResMgr.h"

#include"CCollisionMgr.h"

#include "CKeyMgr.h"
#include "CSceneMgr.h"



CScene_Stage17::CScene_Stage17()
	:m_pTexBackGround17(nullptr)
{
	//<Texture 로딩하기>
	m_pTexBackGround17 = CResMgr::GetInst()->LoadTexture(L"BackGroundStage17", L"texture\\map\\map17.bmp");
}

CScene_Stage17::~CScene_Stage17()
{
}

void CScene_Stage17::render(HDC _dc)
{
	//BitBlt: texture를 _dc에 그려넣기
	BitBlt(_dc
		, 0
		, 0
		, 1000, 562
		, m_pTexBackGround17->GetDC()
		, 0, 0, SRCCOPY);//좌상단가로좌표,좌상단세로좌표,원본가로,원본세로,원본객체,원본객체좌상단가로좌표,원본객체좌상단가로좌표,SRCCOPY
}

void CScene_Stage17::update()
{
	CScene::update();//오버라이딩했기때문에 자식쪽에 호출되지만 부모의 코드를 재활용하고 싶다

	if (KEY_TAP(KEY::ENTER))//Enter키를 누르면 다음 씬을 변경된다
	{
		ChangeScene(SCENE_TYPE::STAGE_18);//여기선 이벤트로 등록
	}
}

void CScene_Stage17::Enter()
{
}

void CScene_Stage17::Exit()
{
	DeleteAll();//모두 삭제:지정된 해당된 동적배열 그룹을 싹다 지우고 클리어

	CCollisionMgr::GetInst()->Reset();//그룹별로 충돌 체크된거 깔끔하게 해제
}

