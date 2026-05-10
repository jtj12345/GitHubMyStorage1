#pragma once
//상속을 시킬 클래스 CScene


//전방선언
class CObject;//컴파일러 속도에 영향을 안주기 위해서// windowsapi15화 6분30초대참조

class CScene
{
private://웬만하면 private:으로 하자.protected를 쓰면 버그가 일어났을때 고치기가 어렵다
	vector<CObject*> m_arrObj[(UINT)GROUP_TYPE::END];//오브젝트를 저장 및 관리할 벡터를 그룹 개수만큼 선언//32개의 vector들:END==32이기 때문이다
	wstring			 m_strName;//Scene 이름

public:
	void SetName(const wstring& _strName) { m_strName = _strName; }
	const wstring& GetName() { return m_strName; }


	virtual void start();
	virtual void update();//업데이트 함수
	virtual void finalupdate();//마지막 업데이트 함수
	virtual void render(HDC _dc);//그리기 함수

	//순수가상함수
	virtual void Enter() = 0;//해당 Scene 에 진입 시 호출
	virtual void Exit() = 0;//해당 Scene을 탈출 시 호출

public:
	void AddObject(CObject* _pObj, GROUP_TYPE _eType)
	{
		m_arrObj[(UINT)_eType].push_back(_pObj);
	}

	const vector<CObject*>& GetGroupObject(GROUP_TYPE _eType) { return m_arrObj[(UINT)_eType]; }
	void DeleteGroup(GROUP_TYPE _eTarget);//그룹지정하면 해당 물체 전부 삭제함수
	void DeleteAll();

public:
	CScene();
	virtual ~CScene();
};

