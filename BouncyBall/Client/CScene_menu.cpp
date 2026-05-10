#include "pch.h"
#include "CScene_menu.h"

#include"CObject.h"

#include"CPlayer.h"
#include"CMonster.h"

#include "CCore.h"

#include "CPathMgr.h"
#include "CResMgr.h"

#include"CCollisionMgr.h"

#include "CKeyMgr.h"
#include "CSceneMgr.h"

#include "ChangeScene0.h"
#include "CBtnUIStart.h"
#include "CBtnUIExit.h"


CScene_menu::CScene_menu()
	:m_pTexMenu(nullptr)
	,m_pTexMenu_Start(nullptr)
	,m_pTexMenu_Exit(nullptr)
{
	//<Texture 로딩하기>
	m_pTexMenu = CResMgr::GetInst()->LoadTexture(L"BackGroundMenu", L"texture\\map\\MenuScreen.bmp");
	m_pTexMenu_Start = CResMgr::GetInst()->LoadTexture(L"BackGroundMenu_Start", L"texture\\map\\START.bmp");
	m_pTexMenu_Exit = CResMgr::GetInst()->LoadTexture(L"BackGroundMenu_Exit", L"texture\\map\\EXIT.bmp");
}

CScene_menu::~CScene_menu()
{
}


void CScene_menu::render(HDC _dc)
{
	//BitBlt: texture를 _dc에 그려넣기
	//MENU화면 그리기
	BitBlt(_dc
		, 0
		, 0
		, 800, 480
		, m_pTexMenu->GetDC()
		, 0, 0, SRCCOPY);//좌상단가로좌표,좌상단세로좌표,원본가로,원본세로,원본객체,원본객체좌상단가로좌표,원본객체좌상단가로좌표,SRCCOPY
	//START화면 그리기
	BitBlt(_dc
		, 0
		, 186
		, 200, 60
		, m_pTexMenu_Start->GetDC()
		, 0, 0, SRCCOPY);//좌상단가로좌표,좌상단세로좌표,원본가로,원본세로,원본객체,원본객체좌상단가로좌표,원본객체좌상단가로좌표,SRCCOPY
	//EXIT화면 그리기
	BitBlt(_dc
		, 0
		, 247
		, 200, 60
		, m_pTexMenu_Exit->GetDC()
		, 0, 0, SRCCOPY);//좌상단가로좌표,좌상단세로좌표,원본가로,원본세로,원본객체,원본객체좌상단가로좌표,원본객체좌상단가로좌표,SRCCOPY

}

void CScene_menu::update()
{
	CScene::update();//오버라이딩했기때문에 자식쪽에 호출되지만 부모의 코드를 재활용하고 싶다

	if (KEY_TAP(KEY::ENTER))//Enter키를 누르면 실험맵으로 변경된다
	{
		ChangeScene(SCENE_TYPE::STAGESTART);//여기선 이벤트로 등록
	}
}

void CScene_menu::Enter()
{
	//스테이지시작버튼 UI객체 만들기
	CBtnUIStart* pBtnUIStart = new CBtnUIStart;
	pBtnUIStart->SetName(L"pBtnUIStart");
	pBtnUIStart->SetScale(Vec2(200.f, 60.f));
	pBtnUIStart->SetPos(Vec2(0.f, 186.f));
	pBtnUIStart->SetClickedCallBack(ChangeSceneStageStart, 0, 0);
	AddObject(pBtnUIStart, GROUP_TYPE::UI);
	//종료버튼 UI객체 만들기
	CBtnUIExit* pBtnUIExit = new CBtnUIExit;
	pBtnUIExit->SetName(L"pBtnUIEXit");
	pBtnUIExit->SetScale(Vec2(200.f, 60.f));
	pBtnUIExit->SetPos(Vec2(0.f, 247.f));
	pBtnUIExit->SetClickedCallBack(ChangeSceneExit, 0, 0);//게임 종료하기
	AddObject(pBtnUIExit, GROUP_TYPE::UI);

}

void CScene_menu::Exit()
{
	DeleteAll();//모두 삭제:지정된 해당된 동적배열 그룹을 싹다 지우고 클리어

	CCollisionMgr::GetInst()->Reset();//그룹별로 충돌 체크된거 깔끔하게 해제
}

