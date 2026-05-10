#include "pch.h"
#include "CScene.h"
//게임의 각 스테이지라고 생각하자

#include"CObject.h"

CScene::CScene()
{

}

CScene::~CScene()
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; ++i)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); ++j)
		{
			// m_arrObj[i]의 그룹 벡터의 j물체 삭제 == //i번째 백터의 j번째 물체를 지워줘야 한다.
			delete m_arrObj[i][j];
		}
	}
}

void CScene::start()
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; ++i)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); ++j)
		{
			m_arrObj[i][j]->start();
		}
	}
}

void CScene::update()//업데이트 작업
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; ++i)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); ++j)
		{
			if(!m_arrObj[i][j]->IsDead())//Dead상태가 아닌 경우에만 업데이트를 돌린다
			{
				m_arrObj[i][j]->update();
			}
		}
	}
}

void CScene::finalupdate()//마무리 업데이트 작업
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; ++i)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); ++j)
		{
 			m_arrObj[i][j]->finalupdate();
		}
	}
}

void CScene::render(HDC _dc)//그리기
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; ++i)
	{
		vector<CObject*>::iterator iter = m_arrObj[i].begin();
		for (;iter != m_arrObj[i].end();)
		{
			if (!(*iter)->IsDead())//Dead상태가 아닌 경우에만 그리기를 한다
			{
				(*iter)->render(_dc);
				++iter;//그러고 다음 프레임으로 이동한다
			}
			else//Dead 상태이기 때문에 그리기를 안한다
			{
			 	iter = m_arrObj[i].erase(iter);//이벤트에서 지울 객체부분을 삭제한다
			}
		}
	}
}



//지정된 해당된 동적배열 그룹을 싹다 지우고 클리어 //winapi34화 27분 30초
void CScene::DeleteGroup(GROUP_TYPE _eTarget)
{
	Safe_Delete_Vec(m_arrObj[(UINT)_eTarget]);//Safe_Delete_Vec:함수 템플릿임
}
void CScene::DeleteAll()
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; ++i)
	{
		DeleteGroup((GROUP_TYPE)i);
	}
}



