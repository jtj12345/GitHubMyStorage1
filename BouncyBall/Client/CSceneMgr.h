#pragma once

class CScene;

class CSceneMgr
{
	SINGLE(CSceneMgr);
private:
	CScene* m_arrScene[(UINT)SCENE_TYPE::END];//모든 씬 목록//모든 씬을 등록할 수 있게 한다
	CScene* m_pCurScene;					  //현재 씬


public:
	void init();
	void update();
	void render(HDC _dc);

public:
	CScene* GetCurScene() { return m_pCurScene; }

private:
	void ChangeScene(SCENE_TYPE _eNext);//아무나 막 호출하면 안됨. 이벤트메니저로만 처리해야하기 때문이다//winapi 34화 중간부분


	friend class CEventMgr;//이벤트 메니저에게는 private들을 공개
	friend class Star1;
	friend class Star2;
	friend class Star3;
	friend class Star4;
	friend class Star5;
	friend class Star6;
	friend class Star7;
	friend class Star8;
	friend class Star9;
	friend class Star10;
	friend class Star11;
	friend class Star12;
	friend class Star13;
	friend class Star14;
};

