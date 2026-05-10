#include "pch.h"
#include "CScene_Stage.h"
#include "CCore.h"
#include"CCollisionMgr.h"

#include "CKeyMgr.h"
#include "CUIMgr.h"


#include "CPathMgr.h"
#include "CResMgr.h"

#include "CUI.h"
#include "CBtnUI1.h"
#include "CBtnUI2.h"
#include "CBtnUI3.h"
#include "CBtnUI4.h"
#include "CBtnUI5.h"
#include "CBtnUI6.h"
#include "CBtnUI7.h"
#include "CBtnUI8.h"
#include "CBtnUI9.h"
#include "CBtnUI10.h"
#include "CBtnUI11.h"
#include "CBtnUI12.h"
#include "CBtnUI13.h"
#include "CBtnUI14.h"
//#include "CBtnUI15.h"
//#include "CBtnUI16.h"
//#include "CBtnUI17.h"
//#include "CBtnUI18.h"
//#include "CBtnUI19.h"
//#include "CBtnUI20.h"
//#include "CBtnUI21.h"

#include "ChangeScene0.h"

CScene_Stage::CScene_Stage()
	:m_pTexStage(nullptr)
{
	//<Texture ·ÎµùÇÏ±â>
	m_pTexStage = CResMgr::GetInst()->LoadTexture(L"BackGroundStageScreen", L"texture\\map\\StageScreenBlue.bmp");
	m_pTexStage_chapter1 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter1", L"texture\\map\\1.bmp");
	m_pTexStage_chapter2 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter2", L"texture\\map\\2.bmp");
	m_pTexStage_chapter3 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter3", L"texture\\map\\3.bmp");
	m_pTexStage_chapter4 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter4", L"texture\\map\\4.bmp");
	m_pTexStage_chapter5 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter5", L"texture\\map\\5.bmp");
	m_pTexStage_chapter6 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter6", L"texture\\map\\6.bmp");
	m_pTexStage_chapter7 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter7", L"texture\\map\\7.bmp");
	m_pTexStage_chapter8 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter8", L"texture\\map\\8.bmp");
	m_pTexStage_chapter9 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter9", L"texture\\map\\9.bmp");
	m_pTexStage_chapter10 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter10", L"texture\\map\\10.bmp");
	m_pTexStage_chapter11 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter11", L"texture\\map\\11.bmp");
	m_pTexStage_chapter12 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter12", L"texture\\map\\12.bmp");
	m_pTexStage_chapter13 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter13", L"texture\\map\\13.bmp");
	m_pTexStage_chapter14 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter14", L"texture\\map\\14.bmp");
	//m_pTexStage_chapter15 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter15", L"texture\\map\\15.bmp");
	//m_pTexStage_chapter16 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter16", L"texture\\map\\16.bmp");
	//m_pTexStage_chapter17 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter17", L"texture\\map\\17.bmp");
	//m_pTexStage_chapter18 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter18", L"texture\\map\\18.bmp");
	//m_pTexStage_chapter19 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter19", L"texture\\map\\19.bmp");
	//m_pTexStage_chapter20 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter20", L"texture\\map\\20.bmp");
	//m_pTexStage_chapter21 = CResMgr::GetInst()->LoadTexture(L"m_pTexStage_chapter21", L"texture\\map\\21.bmp");
}

CScene_Stage::~CScene_Stage()
{
}




void CScene_Stage::Enter()
{
	////UI ÇÏ³ª ¸¸µé¾îº¸±â
	//Vec2 vResolution = CCore::GetInst()->GetResolution();
	////ºÎ¸ð ui»ý¼º
	//CUI* pUI = new CUI(false);
	//pUI->SetName(L"ParentUI");
	//pUI->SetScale(Vec2(500.f, 300.f));
	//pUI->SetPos(Vec2(vResolution.x - pUI->GetScale().x,0.f));
	////ÀÚ½Äui»ý¼º
	//CUI* pChildUI = new CUI(false);
	//pChildUI->SetName(L"ChildUI");
	//pChildUI->SetScale(Vec2(100.f, 40.f));
	//pChildUI->SetPos(Vec2(0.f, 0.f));
	//pUI->AddChild(pChildUI);//ºÎ¸ðui°¡ ÀÚ½Äui¸¦ Áý¾î³Ö¾î ÁØ´Ù
	//AddObject(pUI, GROUP_TYPE::UI);

	CBtnUI1* pBtnUI1 = new CBtnUI1;
	pBtnUI1->SetName(L"ParentUI1");
	pBtnUI1->SetScale(Vec2(80.f, 80.f));
	pBtnUI1->SetPos(Vec2(50.f, 100.f));
	pBtnUI1->SetClickedCallBack(ChangeScene1, 0, 0);
	AddObject(pBtnUI1, GROUP_TYPE::UI);

	CBtnUI2* pBtnUI2 = new CBtnUI2;
	pBtnUI2->SetName(L"ParentUI2");
	pBtnUI2->SetScale(Vec2(80.f, 80.f));
	pBtnUI2->SetPos(Vec2(150.f, 100.f));
	pBtnUI2->SetClickedCallBack(ChangeScene2, 0, 0);
	AddObject(pBtnUI2, GROUP_TYPE::UI);

	CBtnUI3* pBtnUI3 = new CBtnUI3;
	pBtnUI3->SetName(L"ParentUI3");
	pBtnUI3->SetScale(Vec2(80.f, 80.f));
	pBtnUI3->SetPos(Vec2(250.f, 100.f));
	pBtnUI3->SetClickedCallBack(ChangeScene3, 0, 0);
	AddObject(pBtnUI3, GROUP_TYPE::UI);

	CBtnUI4* pBtnUI4 = new CBtnUI4;
	pBtnUI4->SetName(L"ParentUI4");
	pBtnUI4->SetScale(Vec2(80.f, 80.f));
	pBtnUI4->SetPos(Vec2(350.f, 100.f));
	pBtnUI4->SetClickedCallBack(ChangeScene4, 0, 0);
	AddObject(pBtnUI4, GROUP_TYPE::UI);

	CBtnUI5* pBtnUI5 = new CBtnUI5;
	pBtnUI5->SetName(L"ParentUI5");
	pBtnUI5->SetScale(Vec2(80.f, 80.f));
	pBtnUI5->SetPos(Vec2(450.f, 100.f));
	pBtnUI5->SetClickedCallBack(ChangeScene5, 0, 0);
	AddObject(pBtnUI5, GROUP_TYPE::UI);

	CBtnUI6* pBtnUI6 = new CBtnUI6;
	pBtnUI6->SetName(L"ParentUI6");
	pBtnUI6->SetScale(Vec2(80.f, 80.f));
	pBtnUI6->SetPos(Vec2(550.f, 100.f));
	pBtnUI6->SetClickedCallBack(ChangeScene6, 0, 0);
	AddObject(pBtnUI6, GROUP_TYPE::UI);

	CBtnUI7* pBtnUI7 = new CBtnUI7;
	pBtnUI7->SetName(L"ParentUI7");
	pBtnUI7->SetScale(Vec2(80.f, 80.f));
	pBtnUI7->SetPos(Vec2(650.f, 100.f));
	pBtnUI7->SetClickedCallBack(ChangeScene7, 0, 0);
	AddObject(pBtnUI7, GROUP_TYPE::UI);

	CBtnUI8* pBtnUI8 = new CBtnUI8;
	pBtnUI8->SetName(L"ParentUI8");
	pBtnUI8->SetScale(Vec2(80.f, 80.f));
	pBtnUI8->SetPos(Vec2(50.f, 200.f));
	pBtnUI8->SetClickedCallBack(ChangeScene8, 0, 0);
	AddObject(pBtnUI8, GROUP_TYPE::UI);

	CBtnUI9* pBtnUI9 = new CBtnUI9;
	pBtnUI9->SetName(L"ParentUI9");
	pBtnUI9->SetScale(Vec2(80.f, 80.f));
	pBtnUI9->SetPos(Vec2(150.f, 200.f));
	pBtnUI9->SetClickedCallBack(ChangeScene9, 0, 0);
	AddObject(pBtnUI9, GROUP_TYPE::UI);

	CBtnUI10* pBtnUI10 = new CBtnUI10;
	pBtnUI10->SetName(L"ParentUI10");
	pBtnUI10->SetScale(Vec2(80.f, 80.f));
	pBtnUI10->SetPos(Vec2(250.f, 200.f));
	pBtnUI10->SetClickedCallBack(ChangeScene10, 0, 0);
	AddObject(pBtnUI10, GROUP_TYPE::UI);

	CBtnUI11* pBtnUI11 = new CBtnUI11;
	pBtnUI11->SetName(L"ParentUI11");
	pBtnUI11->SetScale(Vec2(80.f, 80.f));
	pBtnUI11->SetPos(Vec2(350.f, 200.f));
	pBtnUI11->SetClickedCallBack(ChangeScene11, 0, 0);
	AddObject(pBtnUI11, GROUP_TYPE::UI);

	CBtnUI12* pBtnUI12 = new CBtnUI12;
	pBtnUI12->SetName(L"ParentUI12");
	pBtnUI12->SetScale(Vec2(80.f, 80.f));
	pBtnUI12->SetPos(Vec2(450.f, 200.f));
	pBtnUI12->SetClickedCallBack(ChangeScene12, 0, 0);
	AddObject(pBtnUI12, GROUP_TYPE::UI);

	CBtnUI13* pBtnUI13 = new CBtnUI13;
	pBtnUI13->SetName(L"ParentUI13");
	pBtnUI13->SetScale(Vec2(80.f, 80.f));
	pBtnUI13->SetPos(Vec2(550.f, 200.f));
	pBtnUI13->SetClickedCallBack(ChangeScene13, 0, 0);
	AddObject(pBtnUI13, GROUP_TYPE::UI);

	CBtnUI14* pBtnUI14 = new CBtnUI14;
	pBtnUI14->SetName(L"ParentUI14");
	pBtnUI14->SetScale(Vec2(80.f, 80.f));
	pBtnUI14->SetPos(Vec2(650.f, 200.f));
	pBtnUI14->SetClickedCallBack(ChangeScene14, 0, 0);
	AddObject(pBtnUI14, GROUP_TYPE::UI);

	//CBtnUI15* pBtnUI15 = new CBtnUI15;
	//pBtnUI15->SetName(L"ParentUI15");
	//pBtnUI15->SetScale(Vec2(80.f, 80.f));
	//pBtnUI15->SetPos(Vec2(50.f, 300.f));
	//pBtnUI15->SetClickedCallBack(ChangeScene15, 0, 0);
	//AddObject(pBtnUI15, GROUP_TYPE::UI);

	//CBtnUI16* pBtnUI16 = new CBtnUI16;
	//pBtnUI16->SetName(L"ParentUI16");
	//pBtnUI16->SetScale(Vec2(80.f, 80.f));
	//pBtnUI16->SetPos(Vec2(150.f, 300.f));
	//pBtnUI16->SetClickedCallBack(ChangeScene16, 0, 0);
	//AddObject(pBtnUI16, GROUP_TYPE::UI);

	//CBtnUI17* pBtnUI17 = new CBtnUI17;
	//pBtnUI17->SetName(L"ParentUI17");
	//pBtnUI17->SetScale(Vec2(80.f, 80.f));
	//pBtnUI17->SetPos(Vec2(250.f, 300.f));
	//pBtnUI17->SetClickedCallBack(ChangeScene17, 0, 0);
	//AddObject(pBtnUI17, GROUP_TYPE::UI);

	//CBtnUI18* pBtnUI18 = new CBtnUI18;
	//pBtnUI18->SetName(L"ParentUI18");
	//pBtnUI18->SetScale(Vec2(80.f, 80.f));
	//pBtnUI18->SetPos(Vec2(350.f, 300.f));
	//pBtnUI18->SetClickedCallBack(ChangeScene18, 0, 0);
	//AddObject(pBtnUI18, GROUP_TYPE::UI);

	//CBtnUI19* pBtnUI19 = new CBtnUI19;
	//pBtnUI19->SetName(L"ParentUI19");
	//pBtnUI19->SetScale(Vec2(80.f, 80.f));
	//pBtnUI19->SetPos(Vec2(450.f, 300.f));
	//pBtnUI19->SetClickedCallBack(ChangeScene19, 0, 0);
	//AddObject(pBtnUI19, GROUP_TYPE::UI);

	//CBtnUI20* pBtnUI20 = new CBtnUI20;
	//pBtnUI20->SetName(L"ParentUI20");
	//pBtnUI20->SetScale(Vec2(80.f, 80.f));
	//pBtnUI20->SetPos(Vec2(550.f, 300.f));
	//pBtnUI20->SetClickedCallBack(ChangeScene20, 0, 0);
	//AddObject(pBtnUI20, GROUP_TYPE::UI);

	//CBtnUI21* pBtnUI21 = new CBtnUI21;
	//pBtnUI21->SetName(L"ParentUI21");
	//pBtnUI21->SetScale(Vec2(80.f, 80.f));
	//pBtnUI21->SetPos(Vec2(650.f, 300.f));
	//pBtnUI21->SetClickedCallBack(ChangeScene21, 0, 0);
	//AddObject(pBtnUI21, GROUP_TYPE::UI);

}

void CScene_Stage::Exit()
{
	DeleteAll();//¸ðµÎ »èÁ¦:ÁöÁ¤µÈ ÇØ´çµÈ µ¿Àû¹è¿­ ±×·ìÀ» ½Ï´Ù Áö¿ì°í Å¬¸®¾î

	CCollisionMgr::GetInst()->Reset();//±×·ìº°·Î Ãæµ¹ Ã¼Å©µÈ°Å ±ò²ûÇÏ°Ô ÇØÁ¦
}

//<StageÈ­¸é ±×¸®±â>
void CScene_Stage::render(HDC _dc)
{
	//BitBlt: texture¸¦ _dc¿¡ ±×·Á³Ö±â
	//<Stage¹è°æÈ­¸é ±×¸®±â>
	BitBlt(_dc
		, 0
		, 0
		, 800, 480
		, m_pTexStage->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	//<stage UI 1~21±îÁö ±×¸®±â>
	//1
	BitBlt(_dc
		, 50
		, 100
		, 80, 80
		, m_pTexStage_chapter1->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	//2
	BitBlt(_dc
		, 150
		, 100
		, 80, 80
		, m_pTexStage_chapter2->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	//3
	BitBlt(_dc
		, 250
		, 100
		, 80, 80
		, m_pTexStage_chapter3->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	//4
	BitBlt(_dc
		, 350
		, 100
		, 80, 80
		, m_pTexStage_chapter4->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY

	//5
	BitBlt(_dc
		, 450
		, 100
		, 80, 80
		, m_pTexStage_chapter5->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	//6
	BitBlt(_dc
		, 550
		, 100
		, 80, 80
		, m_pTexStage_chapter6->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	//7
	BitBlt(_dc
		, 650
		, 100
		, 80, 80
		, m_pTexStage_chapter7->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	//8
	BitBlt(_dc
		, 50
		, 200
		, 80, 80
		, m_pTexStage_chapter8->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	//9
	BitBlt(_dc
		, 150
		, 200
		, 80, 80
		, m_pTexStage_chapter9->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	//10
	BitBlt(_dc
		, 250
		, 200
		, 80, 80
		, m_pTexStage_chapter10->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	//11
	BitBlt(_dc
		, 350
		, 200
		, 80, 80
		, m_pTexStage_chapter11->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	//12
	BitBlt(_dc
		, 450
		, 200
		, 80, 80
		, m_pTexStage_chapter12->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	//13
	BitBlt(_dc
		, 550
		, 200
		, 80, 80
		, m_pTexStage_chapter13->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	//14
	BitBlt(_dc
		, 650
		, 200
		, 80, 80
		, m_pTexStage_chapter14->GetDC()
		, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	////15
	//BitBlt(_dc
	//	, 50
	//	, 300
	//	, 80, 80
	//	, m_pTexStage_chapter15->GetDC()
	//	, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	////16
	//BitBlt(_dc
	//	, 150
	//	, 300
	//	, 80, 80
	//	, m_pTexStage_chapter16->GetDC()
	//	, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	////17
	//BitBlt(_dc
	//	, 250
	//	, 300
	//	, 80, 80
	//	, m_pTexStage_chapter17->GetDC()
	//	, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	////18
	//BitBlt(_dc
	//	, 350
	//	, 300
	//	, 80, 80
	//	, m_pTexStage_chapter18->GetDC()
	//	, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	////19
	//BitBlt(_dc
	//	, 450
	//	, 300
	//	, 80, 80
	//	, m_pTexStage_chapter19->GetDC()
	//	, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	////20
	//BitBlt(_dc
	//	, 550
	//	, 300
	//	, 80, 80
	//	, m_pTexStage_chapter20->GetDC()
	//	, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
	////21
	//BitBlt(_dc
	//	, 650
	//	, 300
	//	, 80, 80
	//	, m_pTexStage_chapter21->GetDC()
	//	, 0, 0, SRCCOPY);//ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,ÁÂ»ó´Ü¼¼·ÎÁÂÇ¥,¿øº»°¡·Î,¿øº»¼¼·Î,¿øº»°´Ã¼,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,¿øº»°´Ã¼ÁÂ»ó´Ü°¡·ÎÁÂÇ¥,SRCCOPY
}

void CScene_Stage::update()
{
	CScene::update();//¿À¹ö¶óÀÌµùÇß±â¶§¹®¿¡ ÀÚ½ÄÂÊ¿¡ È£ÃâµÇÁö¸¸ ºÎ¸ðÀÇ ÄÚµå¸¦ ÀçÈ°¿ëÇÏ°í ½Í´Ù

	if (KEY_TAP(KEY::ENTER))//EnterÅ°¸¦ ´©¸£¸é ´ÙÀ½ ¾ÀÀ» º¯°æµÈ´Ù
	{
		ChangeScene(SCENE_TYPE::MENU);//¿©±â¼± ÀÌº¥Æ®·Î µî·Ï
	}
}


