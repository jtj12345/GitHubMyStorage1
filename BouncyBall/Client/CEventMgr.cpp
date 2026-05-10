#include "pch.h"
#include "CEventMgr.h"

#include "CObject.h"
#include "CSceneMgr.h"
#include "CScene.h"
//<Event 동작원리>
//winapi32화 28분대~30분대 참조


CEventMgr::CEventMgr()
{

}

CEventMgr::~CEventMgr()
{

}

void CEventMgr::update()
{
	//=====================================================
	//이전 프레임에서 등록해둔 Dead Object들을 삭제한다
	//=====================================================
	for (size_t i = 0; i < m_vecDead.size(); ++i)
	{
		delete m_vecDead[i];
	}
	m_vecDead.clear();//이벤트를 다쎴으니 이제 날려준다

	//========
	//Event처리
	//========
	for (size_t i = 0; i < m_vecEvent.size(); ++i)
	{
		Excute(m_vecEvent[i]);//이벤트하나를 받아서 Excute에서 처리한다
	}
	m_vecEvent.clear();//이벤트를 다쎴으니 이제 날려준다
}

void CEventMgr::Excute(const tEvent& _eve)
{
	switch (_eve.eEven)
	{
	case EVENT_TYPE::CREATE_OBJECT:
	{
		//lParam : object adress
		//wParam: group type
		CObject* pNewObj = (CObject*)_eve.lParam;
		GROUP_TYPE eType = (GROUP_TYPE)_eve.wParam;

		CSceneMgr::GetInst()->GetCurScene()->AddObject(pNewObj, eType);//현재씬 찾아서 거기에 넣어주기
	}
		break;
	case EVENT_TYPE::DELETE_OBJECT://이벤트 처리(오브젝트 삭제부분)
	{
		//lParam : object adress
		//Object 를 Dead 상태로 변경
		//삭제예정 오브젝트들을 모아둔다.
		CObject* pDeadObj = (CObject*)_eve.lParam;
		pDeadObj->SetDead();
		m_vecDead.push_back(pDeadObj);
	}
		break;
	case EVENT_TYPE::SCENE_CHANGE:
	{
		//lParam:Next SCene Type
		CSceneMgr::GetInst()->ChangeScene((SCENE_TYPE)_eve.lParam);//진짜 이벤트 씬을 바꾼다

	}
		break;
	}


}
