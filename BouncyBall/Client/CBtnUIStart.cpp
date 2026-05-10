#include "pch.h"
#include "CBtnUIStart.h"
#include "CTexture.h"
#include "CResMgr.h"


CBtnUIStart::CBtnUIStart()
	:CUI(false)
	, m_pTex(nullptr)
{
	//Texture 로딩하기
	m_pTex = CResMgr::GetInst()->LoadTexture(L"UITexStart", L"texture\\map\\START.bmp");
}

CBtnUIStart::~CBtnUIStart()
{
}

void CBtnUIStart::MouseOn()
{
}

void CBtnUIStart::MouseLbtnDown()
{
}

void CBtnUIStart::MouseLbtnUp()
{
}

void CBtnUIStart::MouseLbtnClicked()
{
	if (nullptr != m_pFunc)
	{
		m_pFunc(m_param1, m_param2);
	}
}

void CBtnUIStart::render(HDC _dc)
{
	int iWidth = (int)m_pTex->Width();//입력할때 화면밖인 부분에도 사각형을 만들수 있으므로 UINT가 아닌 int로 했다.//windowsapi23화참조
	int iHeight = (int)m_pTex->Height();

	Vec2 vPos = GetPos();

	//TransparentBlt: _dc에 그려진 texture에서 배경색을 투명하게 만드는 함수. BitBlt를 대체한다
	TransparentBlt(_dc
		, int(vPos.x)
		, int(vPos.y)
		, iWidth, iHeight
		, m_pTex->GetDC()
		, 0, 0, iWidth, iHeight
		, RGB(105, 197, 242));
	//iWidth, iHeight:전체를 다 지정할것임(가로,세로길이)m_pTex->GetDC():(원본소스)
	// 0, 0, iWidth, iHeight:원본좌상단으로부터 길이값을 요구
	// RGB(255, 0, 255)):무시할 색상선택
	// windowsapi23화 21분대

	//컴포넌트(충돌체,etc...)가 있는 경우 렌더
	component_render(_dc);

}


