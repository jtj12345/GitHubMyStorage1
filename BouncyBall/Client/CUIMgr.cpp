#include "pch.h"
#include "CUIMgr.h"

#include "CsceneMgr.h"
#include "CScene.h"
#include "CUI.h"

#include"CKeyMgr.h"


CUIMgr::CUIMgr()
{
}

CUIMgr::~CUIMgr()
{
}

void CUIMgr::update()
{
	CScene* pCurScene = CSceneMgr::GetInst()->GetCurScene();
	const vector<CObject*>& vecUI = pCurScene->GetGroupObject(GROUP_TYPE::UI);//vecUI:모든 부모 UI가 들어있다


	bool bLbtnTap = KEY_TAP(KEY::LBTN);
	bool bLbtnAway = KEY_AWAY(KEY::LBTN);
	

	for (size_t i = 0; i < vecUI.size(); ++i)
	{
		CUI* pUI = (CUI*)vecUI[i];

		//부모 UI 포함, 자식 UI들 중 실제 타겟팅 된 UI를 가져온다
		pUI = GetTargetedUI(pUI);
		
		if (nullptr != pUI)
		{
			pUI->MouseOn();

			if (bLbtnTap)
			{
				pUI->MouseLbtnDown();
				pUI->m_bLbtnDown = true;
			}
			else if (bLbtnAway)
			{
				pUI->MouseLbtnUp();

				if (pUI->m_bLbtnDown)
				{
					pUI->MouseLbtnClicked();
				}

				//왼쪽버튼 떼면, 눌렸던 체크를 다시 해제한다
				pUI->m_bLbtnDown = false;
			}
		}

	}
	
	
}

CUI* CUIMgr::GetTargetedUI(CUI* _pParentUI)//부모 UI내에서 실제로 타겟팅 UI를 찾아서 반환한다
{
	bool bLbtnAway = KEY_AWAY(KEY::LBTN);

	//1. 부모UI 포함, 모든 자식들을 검사 한다
	CUI* pTargetUI = nullptr;

	static list<CUI*> queue;
	static vector<CUI*> vecNoneTarget;

	queue.clear();
	vecNoneTarget.clear();
	
	queue.push_back(_pParentUI);

	while (!queue.empty())
	{
		// 큐에서 데이터 하나 꺼내기
		CUI* pUI= queue.front();
		queue.pop_front();//내부에서 지우기

		//큐에서 꺼내온 UI가 TargetUI인지 확인
		//타겟 UI 들 중, 더 우선순위가 높은 기준은 더 낮은 계층의 자식 UI
		if (pUI->IsMouseOn())//해당 UI에 마우스가 올라와 있으면
		{
			if (nullptr != pTargetUI)
			{
				vecNoneTarget.push_back(pTargetUI);
			}
			pTargetUI = pUI;
		}
		else
		{
			vecNoneTarget.push_back(pUI);
		}
		
		//얘가 자식을 가지고 있다면 자식목록을 다 받아와서 queue에 집어놓으면 된다
		const vector<CUI*>& vecChild = pUI->GetChildUI();
		for (size_t i = 0; i < vecChild.size(); ++i)
		{
			queue.push_back(vecChild[i]);
		}
	}

	//왼쪽버튼 떼면, 눌렸던 체크를 다시 해제한다.
	if (bLbtnAway)
	{
		for (size_t i = 0; i < vecNoneTarget.size(); ++i)
		{
			vecNoneTarget[i]->m_bLbtnDown = false;
		}
	}

	
	return pTargetUI;
}


