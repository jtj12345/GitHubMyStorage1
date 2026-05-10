#include "pch.h"
#include "CSceneMgr.h"

#include "CScene_Start.h"
#include "CScene_menu.h"
#include "CScene_Stage.h"
#include "CScene_Stage01.h"
#include "CScene_Stage02.h"
#include "CScene_Stage03.h"
#include "CScene_Stage04.h"
#include "CScene_Stage05.h"
#include "CScene_Stage06.h"
#include "CScene_Stage07.h"
#include "CScene_Stage08.h"
#include "CScene_Stage09.h"
#include "CScene_Stage10.h"
#include "CScene_Stage11.h"
#include "CScene_Stage12.h"
#include "CScene_Stage13.h"
#include "CScene_Stage14.h"
//#include "CScene_Stage15.h"
//#include "CScene_Stage16.h"
//#include "CScene_Stage17.h"
//#include "CScene_Stage18.h"
//#include "CScene_Stage19.h"
//#include "CScene_Stage20.h"
//#include "CScene_Stage21.h"


#include "CEventMgr.h"

CSceneMgr::CSceneMgr()
	:m_arrScene{}
	, m_pCurScene(nullptr)
{

}

CSceneMgr::~CSceneMgr()
{
	//씬 전부 삭제
	for (UINT i = 0; i < (UINT)SCENE_TYPE::END; ++i)
	{
		if (nullptr != m_arrScene[i])
		{
			delete m_arrScene[i];
		}
	}
}

void CSceneMgr::init()
{
	////Scene 생성
	



	m_arrScene[(UINT)SCENE_TYPE::MENU] = new CScene_menu;//메인메뉴 씬을 동적할당으로 생성
	m_arrScene[(UINT)SCENE_TYPE::MENU]->SetName(L"Menu Scene");

	//<실험맵>
	m_arrScene[(UINT)SCENE_TYPE::START] = new CScene_Start;//스타트(실험맵) 씬을 동적할당으로 생성
	m_arrScene[(UINT)SCENE_TYPE::START]->SetName(L"Start Scene");
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	m_arrScene[(UINT)SCENE_TYPE::STAGESTART] = new CScene_Stage;//스테이지 씬 생성
	m_arrScene[(UINT)SCENE_TYPE::STAGESTART]->SetName(L"Stage Scene");

	m_arrScene[(UINT)SCENE_TYPE::STAGE_01] = new CScene_Stage01;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_01]->SetName(L"Stage01 Scene");
	
	m_arrScene[(UINT)SCENE_TYPE::STAGE_02] = new CScene_Stage02;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_02]->SetName(L"Stage02 Scene");

	m_arrScene[(UINT)SCENE_TYPE::STAGE_03] = new CScene_Stage03;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_03]->SetName(L"Stage03 Scene");

	m_arrScene[(UINT)SCENE_TYPE::STAGE_04] = new CScene_Stage04;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_04]->SetName(L"Stage04 Scene");

	m_arrScene[(UINT)SCENE_TYPE::STAGE_05] = new CScene_Stage05;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_05]->SetName(L"Stage05 Scene");

	m_arrScene[(UINT)SCENE_TYPE::STAGE_06] = new CScene_Stage06;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_06]->SetName(L"Stage06 Scene");

	m_arrScene[(UINT)SCENE_TYPE::STAGE_07] = new CScene_Stage07;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_07]->SetName(L"Stage07 Scene");

	m_arrScene[(UINT)SCENE_TYPE::STAGE_08] = new CScene_Stage08;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_08]->SetName(L"Stage08 Scene");

	m_arrScene[(UINT)SCENE_TYPE::STAGE_09] = new CScene_Stage09;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_09]->SetName(L"Stage09 Scene");

	m_arrScene[(UINT)SCENE_TYPE::STAGE_10] = new CScene_Stage10;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_10]->SetName(L"Stage10 Scene");

	m_arrScene[(UINT)SCENE_TYPE::STAGE_11] = new CScene_Stage11;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_11]->SetName(L"Stage11 Scene");

	m_arrScene[(UINT)SCENE_TYPE::STAGE_12] = new CScene_Stage12;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_12]->SetName(L"Stage12 Scene");

	m_arrScene[(UINT)SCENE_TYPE::STAGE_13] = new CScene_Stage13;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_13]->SetName(L"Stage13 Scene");

	m_arrScene[(UINT)SCENE_TYPE::STAGE_14] = new CScene_Stage14;
	m_arrScene[(UINT)SCENE_TYPE::STAGE_14]->SetName(L"Stage14 Scene");

	//m_arrScene[(UINT)SCENE_TYPE::STAGE_15] = new CScene_Stage15;
	//m_arrScene[(UINT)SCENE_TYPE::STAGE_15]->SetName(L"Stage15 Scene");

	//m_arrScene[(UINT)SCENE_TYPE::STAGE_16] = new CScene_Stage16;
	//m_arrScene[(UINT)SCENE_TYPE::STAGE_16]->SetName(L"Stage16 Scene");

	//m_arrScene[(UINT)SCENE_TYPE::STAGE_17] = new CScene_Stage17;
	//m_arrScene[(UINT)SCENE_TYPE::STAGE_17]->SetName(L"Stage17 Scene");

	//m_arrScene[(UINT)SCENE_TYPE::STAGE_18] = new CScene_Stage18;
	//m_arrScene[(UINT)SCENE_TYPE::STAGE_18]->SetName(L"Stage18 Scene");

	//m_arrScene[(UINT)SCENE_TYPE::STAGE_19] = new CScene_Stage19;
	//m_arrScene[(UINT)SCENE_TYPE::STAGE_19]->SetName(L"Stage19 Scene");

	//m_arrScene[(UINT)SCENE_TYPE::STAGE_20] = new CScene_Stage20;
	//m_arrScene[(UINT)SCENE_TYPE::STAGE_20]->SetName(L"Stage20 Scene");

	//m_arrScene[(UINT)SCENE_TYPE::STAGE_21] = new CScene_Stage21;
	//m_arrScene[(UINT)SCENE_TYPE::STAGE_21]->SetName(L"Stage21 Scene");


	//현재 씬 지정
	m_pCurScene = m_arrScene[(UINT)SCENE_TYPE::MENU];
	m_pCurScene->Enter();
}

void CSceneMgr::update()
{
	m_pCurScene->update();

	m_pCurScene->finalupdate();
}

void CSceneMgr::render(HDC _dc)
{
	m_pCurScene->render(_dc);
}

void CSceneMgr::ChangeScene(SCENE_TYPE _eNext)
{
	m_pCurScene->Exit();//이 씬을 벗어난다
	
	m_pCurScene = m_arrScene[(UINT)_eNext];//다음 씬으로 지정해주고

	m_pCurScene->Enter();//진짜로 다음 씬으로 이동
}




