#include "pch.h"
#include "CCore.h"

#include "CTexture.h"
#include "CResMgr.h"

#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CSceneMgr.h"
#include "CPathMgr.h"
#include "CCollisionMgr.h"
#include "CEventMgr.h"
#include "CUIMgr.h"

#include "CSound.h"
#include "CSoundMgr.h"

CCore::CCore()
	:m_hWnd(0)
	, m_ptResolution{}
	, m_hDC{nullptr}
	, m_hBit(0)
	, m_memDC(0)
	, m_arrBrush{}
	, m_arrPen{}
	, m_SubTex(nullptr)
{
}

CCore::~CCore()
{
	//그리기 도구 해제:m_hWnd에 엮여있던 m_hDC를 해제하라.
	ReleaseDC(m_hWnd, m_hDC);//소멸자

	//이중 버퍼링 용도의 배트맵과 DC는 DeleteDC,DeleteObject로 지워야한다. 이유는 내부 구조가 이렇게 되어있어서.
	DeleteDC(m_memDC);//해제
	DeleteObject(m_hBit);//해제

	for (int i = 0; i < (UINT)PEN_TYPE::END; ++i)
	{
		DeleteObject(m_arrPen[i]);//펜 지우기
	}

}

int CCore::init(HWND _hWnd, POINT _ptResolution)
{
	m_hWnd = _hWnd;
	m_ptResolution = _ptResolution;//해상도 정보 제공

	//해상도에 맞게 윈도우 크기 조정
	RECT rt = { 0,0, m_ptResolution.x, m_ptResolution.y };
	AdjustWindowRect(&rt, WS_OVERLAPPEDWINDOW, true);//윈도우창을 내가 지정한 사이즈에 맞게 지정해주는 함수
	SetWindowPos(m_hWnd, nullptr, 100, 100, rt.right - rt.left, rt.bottom - rt.top, 0);//100, 100:시작지점
	//rt.right - rt.left, rt.bottom - rt.top,:가로,세로 길이

	m_hDC = GetDC(m_hWnd);


	//이중 버퍼링 용도의 배트맵과 DC를 만든다.//windowsapi 12화 참조
	m_hBit = CreateCompatibleBitmap(m_hDC, m_ptResolution.x, m_ptResolution.y);//CreateCompatibleBitmap:호환성맵//m_hDC와 호환되게 하자
	m_memDC = CreateCompatibleDC(m_hDC);//m_hDC와 호환되게 하자
	HBITMAP hOldBit = (HBITMAP)SelectObject(m_memDC, m_hBit);//SelectObject:그림을 그리는 타겟을 바꿔주는 함수//m_memDC한테 m_hBit를 전달해준다
	DeleteObject(hOldBit);//1픽셀 bitmap부분을 지워버린다//windowsapi12화 19분대참조

	//자주 사용 할 펜 및 브러쉬 생성
	CreateBrushPen();

	//Manager 초기화
	CPathMgr::GetInst()->init();//texture 경로 찾기
	CTimeMgr::GetInst()->init();
	CKeyMgr::GetInst()->init();
	CSoundMgr::GetInst()->init();
	CSceneMgr::GetInst()->init();


	//Sound 로드 테스트
	//CResMgr::GetInst()->LoadSound(L"BGM_01", L"sound\\DM.wav");
	//CSound* pNewSound = CResMgr::GetInst()->FindSound(L"BGM_01");
	//pNewSound->Play();
	//pNewSound->SetPosition(50.f);//백분률, 소리 위치 설정// 재생위치 설정
	//pNewSound->SetVolume(10.f);//소리 볼륨


	return S_OK;//==0
}



//<한 프레임 처리과정 및 이벤트 지연 처리과정>
void CCore::progress()
{
	//<한프레임 업데이트 시작>
	//===============
	//Manager Update
	//===============
	CTimeMgr::GetInst()->update();
	CKeyMgr::GetInst()->update();


	//=========
	//Scene Update
	//=========
	//windowsapi 25화19분대참조//CCore->CSceneMgr의 update->현재 CScene의 update->각각의 오브젝트들이 update->각각의 오브젝트들이 매프레임마다 갱신
	CSceneMgr::GetInst()->update();//씬 업데이트 //기존에는 그냥 사각형을 그렸지만 이제는 씬메니저로 업데이트후 그린다
	//충돌체크
	CCollisionMgr::GetInst()->update();
	//UI 이벤트 체크
	CUIMgr::GetInst()->update();


	//=========
	//Rendering
	//=========
	//화면 Clear
	{
		//USE_BRUSH(m_memDC, BRUSH_TYPE::BRUSH_GRAY);
		Rectangle(m_memDC, -1, -1, m_ptResolution.x + 1, m_ptResolution.y + 1);
	}

	CSceneMgr::GetInst()->render(m_memDC);//씬 렌더링//씬을 m_memDC쪽에 그린다 
	//Rectangle(m_SubTex->GetDC(), -1, -1, m_ptResolution.x + 1, m_ptResolution.y + 1);
	//CSceneMgr::GetInst()->render(m_SubTex->GetDC());//씬 렌더링//씬을 m_memDC쪽에 그린다 

	BitBlt(m_hDC, 0, 0, m_ptResolution.x, m_ptResolution.y, m_memDC, 0, 0, SRCCOPY);//그리고 m_memDC를 m_hDC에 복사붙여놓기 한다
	//BitBlt(m_hDC, 0, 0, m_ptResolution.x, m_ptResolution.y, m_SubTex->GetDC(), 0, 0, SRCCOPY);//그리고 m_memDC를 m_hDC에 복사붙여놓기 한다


	CTimeMgr::GetInst()->render();//왼쪽 맨 윗부분 호출하기//windowsapi 22화30분대참조//타이틀 창 바에다가 dt,fps값을 나타냄
	//<여기까지가 한프레임 업데이트 끝>


	//===============
	//이벤트 지연처리(업데이트 때 발생했던 이벤트들을 여기서 모아두었다가 처리한다)
	//===============
	CEventMgr::GetInst()->update();
}


void CCore::CreateBrushPen()
{
	//hollow brush
	m_arrBrush[(UINT)BRUSH_TYPE::HOLLOW] = (HBRUSH)GetStockObject(HOLLOW_BRUSH);

	//red green blue pen
	m_arrPen[(UINT)PEN_TYPE::RED] = CreatePen(PS_SOLID, 1, RGB(255,0,0));
	m_arrPen[(UINT)PEN_TYPE::GREEN] = CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
	m_arrPen[(UINT)PEN_TYPE::BLUE] = CreatePen(PS_SOLID, 1, RGB(0, 0, 255));
	m_arrPen[(UINT)PEN_TYPE::WHITE] = CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
	m_arrPen[(UINT)PEN_TYPE::GRAY] = CreatePen(PS_SOLID, 1, RGB(182, 182, 182));
	m_arrPen[(UINT)PEN_TYPE::BLACK] = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	m_arrPen[(UINT)PEN_TYPE::NULLPEN] = (HPEN)GetStockObject(NULL_PEN);//투명색 만들기

	m_arrBrush[(UINT)BRUSH_TYPE::BRUSH_GRAY] = CreateSolidBrush(RGB(100, 100, 100));
}

HDC CCore::GetSubDC()
{
	return m_SubTex->GetDC();
}














//void CCore::update()//16화기준필요X
//{
//	Vec2 vPos = g_obj.GetPos();
//
//	if (CKeyMgr::GetInst()->GetKeyState(KEY::LEFT) == KEY_STATE::HOLD)//비트연산결과 걸렸으면 왼쪽키가 눌린것이다
//	{
//		vPos.x -= 300.f * CTimeMgr::GetInst()->GetfDT();//CTImeMgr와 연동해서 1프레임당 -200만큼 이동
//	}
//
//	if (CKeyMgr::GetInst()->GetKeyState(KEY::RIGHT) == KEY_STATE::HOLD)//비트연산결과 걸렸으면 오른쪽키가 눌린것이다
//	{
//		vPos.x += 300.f * CTimeMgr::GetInst()->GetfDT();//CTImeMgr와 연동해서 1프레임당 +200만큼 이동
//	}
//
//	g_obj.SetPos(vPos);
//}
//void CCore::render()//그림을 그려내는 함수//16화기준필요X
//{
//	//그리기
//	Vec2 vPos = g_obj.GetPos();
//	Vec2 vScale = g_obj.GetScale();
//	
//	Rectangle(m_memDC, int(vPos.x - vScale.x / 2.f)
//				   , int(vPos.y - vScale.y / 2.f)
//				   , int(vPos.x + vScale.x / 2.f)
//				   , int(vPos.y + vScale.y / 2.f));
//
//
//}

