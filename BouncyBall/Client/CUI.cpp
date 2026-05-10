#include "pch.h"
#include "CUI.h"

//카메라 관련 코드 부분은 뺌  winapi48화
#include "CKeyMgr.h"
#include "define.h"

#include "SelectGDI.h"

#include "CResMgr.h"
#include "CSound.h"
#include "CSoundMgr.h"

CUI::CUI(bool _bCamAff)
	:m_pParentUI(nullptr)
	, m_bMouseOn(false)
	, m_bCamAffected(_bCamAff)
{

}

CUI::~CUI()
{
	Safe_Delete_Vec(m_vecChildUI);
}


//자식을 업데이트 시킨다
void CUI::update()
{
	//child ui update
	update_child();
}

void CUI::finalupdate()
{
	CObject::finalupdate();

	//UI의 최종 좌표를 구한다.
	m_vFinalPos = GetPos();//기본적인 최종위치

	if (GetParent())//부모ui가 있을 경우
	{
		Vec2 vParentPos = GetParent()->GetFinalPos();
		m_vFinalPos += vParentPos;
	}


	//UI Mouse 체크
	MouseOnCheck();


	finalupdate_child();
}

void CUI::render(HDC _dc)
{
	Vec2 vPos = GetFinalPos();
	Vec2 vScale = GetScale();
	if (m_bCamAffected)
	{
		vPos;//그래도 자신의 값으로 유지한다
	}
	
	if (m_bLbtnDown)
	{
		SelectGDI select(_dc, PEN_TYPE::GREEN);//일시적으로 초록팬을 준다

		Rectangle(_dc
			, int(vPos.x)
			, int(vPos.y)
			, int(vPos.x + vScale.x)
			, int(vPos.y + vScale.y));
	}
	else
	{
		Rectangle(_dc
			, int(vPos.x)
			, int(vPos.y)
			, int(vPos.x + vScale.x)
			, int(vPos.y + vScale.y));
	}

	//child ui render
	render_child(_dc);
}
void CUI::update_child()
{
	for (size_t i = 0; i < m_vecChildUI.size(); ++i)
	{
		m_vecChildUI[i]->update();
	}
}

void CUI::finalupdate_child()
{
	for (size_t i = 0; i < m_vecChildUI.size(); ++i)
	{
		m_vecChildUI[i]->finalupdate();
	}
}

void CUI::render_child(HDC _dc)
{
	for (size_t i = 0; i < m_vecChildUI.size(); ++i)
	{
		m_vecChildUI[i]->render(_dc);
	}
}

void CUI::MouseOnCheck()
{
	Vec2 vMousePos = MOUSE_POS;
	Vec2 vScale = GetScale();

	if (m_bCamAffected)
	{
		vMousePos;
	}
	if (m_vFinalPos.x <= vMousePos.x && vMousePos.x <= m_vFinalPos.x + vScale.x
		&& m_vFinalPos.y <= vMousePos.y && vMousePos.y <= m_vFinalPos.y + vScale.y)
	{
		m_bMouseOn = true;
	}
	else
	{
		m_bMouseOn = false;
	}
	//<소리넣기>
	CResMgr::GetInst()->LoadSound(L"BouncyBallUI", L"sound\\BouncyBallUI.wav");
	CSound* pNewSound = CResMgr::GetInst()->FindSound(L"BouncyBallUI");

	pNewSound->Play();

	pNewSound->SetPosition(0.f);//백분률, 소리 위치 설정// 재생위치 설정
	pNewSound->SetVolume(10.f);//소리 볼륨

}


void CUI::MouseOn()
{
}

void CUI::MouseLbtnDown()
{
}

void CUI::MouseLbtnUp()
{
}

void CUI::MouseLbtnClicked()
{

}





