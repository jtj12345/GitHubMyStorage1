#include "pch.h"
#include "CKeyMgr.h"
#include "CCore.h"


//전역배열
int g_arrVK[(int)KEY::LAST] =   
{
	VK_LEFT,//LEFT,
	VK_RIGHT,//RIGHT,
	VK_UP,//UP,
	VK_DOWN,//DOWN,

	'Q',
	'W',
	'E',
	'R',
	'T',
	'Y',
	'U',
	'I',
	'O',
	'P',
	'A',
	'S',
	'D',
	'F',
	'G',
	'H',
	'J',
	'K',
	'L',
	'Z',
	'X',
	'C',
	'V',
	'B',

	VK_MENU,//ALT
	VK_CONTROL,//CTRL
	VK_LSHIFT,
	VK_SPACE,
	VK_RETURN ,//ENTER
	VK_ESCAPE,//ESC

	VK_LBUTTON,
	VK_RBUTTON,

	'0',
	//LAST,
};



CKeyMgr::CKeyMgr()
{

}
CKeyMgr::~CKeyMgr()
{

}

void CKeyMgr::init()
{
	for (int i = 0; i < (int)KEY::LAST; ++i)
	{
		m_vecKey.push_back(tKeyInfo{ KEY_STATE::NONE,false });//tKeyInfo{ KEY_STATE::NONE(안눌렸고),false(안눌렸다) }
	}
}

void CKeyMgr::update()
{ 
	//윈도우 포커싱 알아내기
	//HWND hMainWnd = CCore::GetInst()->GetMainHwnd();
	HWND hWnd = GetFocus();

	//윈도우 포커싱 중일 때 키 이벤트 동작
	if (true)//(nullptr != hWnd)//(true)로 조건문을 걸었을때는 윈도우 포커싱이 안되도 물체가 움직이게 된다
	{
		for (int i = 0; i < (int)KEY::LAST; ++i)
		{
			//키가 눌려있다.
			if (GetAsyncKeyState(g_arrVK[i]) & 0x8000)//'[i]'로 인해 전역배열 int g_arrVK[(int)KEY::LAST]와 vector<tKeyInfo> m_vecKey; 연결됨
			{
				if (m_vecKey[i].bPrevPush)
				{
					//이전에도 눌려있었다.
					m_vecKey[i].eState = KEY_STATE::HOLD;
				}
				else
				{
					//이전에 눌려있지 않았다
					m_vecKey[i].eState = KEY_STATE::TAP;
				}

				m_vecKey[i].bPrevPush = true;
			}

			//키가 안눌려있다.
			else
			{
				if (m_vecKey[i].bPrevPush)
				{
					//이전에 눌려있었다.
					m_vecKey[i].eState = KEY_STATE::AWAY;
				}
				else
				{
					//이전에도 안눌려있었다.
					m_vecKey[i].eState = KEY_STATE::NONE;
				}

				m_vecKey[i].bPrevPush = false;
			}
		}

		//Mouse 위치 계산
		POINT ptPos = {};
		GetCursorPos(&ptPos);//마우스 커서 위치를 알려주는 함수
		ScreenToClient(CCore::GetInst()->GetMainHwnd(), &ptPos);//스크린 좌표에서 특정 클라인언트 기준 좌표로 바꿔주는 함수
		
		m_vCurMousePos = Vec2((float)ptPos.x, (float)ptPos.y);
	}

	//윈도우 포커싱 해제상태
	else 
	{
		for (int i = 0; i < (int)KEY::LAST; ++i)
		{
			m_vecKey[i].bPrevPush = false;
			
			//TAP,HOLD상태이면 AWAY로 처리된다 
			if (KEY_STATE::TAP == m_vecKey[i].eState || KEY_STATE::HOLD == m_vecKey[i].eState)
			{
				m_vecKey[i].eState = KEY_STATE::AWAY;
			}
			//AWAY 상태이면 NONE으로 처리된다
			else if (KEY_STATE::AWAY==m_vecKey[i].eState)
			{
				m_vecKey[i].eState = KEY_STATE::NONE;
			}
		}
	}

	
}
