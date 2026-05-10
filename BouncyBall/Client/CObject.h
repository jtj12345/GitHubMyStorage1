#pragma once
class CCollider;

class CAnimator;
class CRigidBody;
class CGravity;

class CObject//물체 하나하나를 뜻함
{
private:
	wstring		m_strName;//오브젝트마다 구별할수 있는 이름
	Vec2		m_vPos;//포지션(실질적인 위치,진짜 좌표이고 변할 필요가 없는애들(winapi40화초반부분))//좌표성 정보//windowsapi19화 14분대참조
	Vec2		m_vScale;//스케일

	//Component
	CCollider* m_pCollider;//1.모든 object는 다 이걸 맴버로 가지고 있다. 포인터이니까, 만약 nullptr이면 충돌체는 필요없다.//2.충돌체랑 object는 같이 있게 됨


	CAnimator* m_pAnimator;//애니매이터
	CRigidBody* m_pRigidBody;//강체(물리구현)
	CGravity* m_pGravity;//중력


	bool		m_bAlive;//살아있는 오브젝트	//이거 없으면 화면창에 렌더링, 즉 객체들이 그려지지 않는다.주의 하자!!!//winapi32화 5분54초 참조
	

public:
	Vec2 GetPos() { return m_vPos; }//포지션기본값
	Vec2 GetScale() { return m_vScale; }//스케일기본값

	void SetPos(Vec2 _vPos) { m_vPos = _vPos; }//포지션지정
	void SetScale(Vec2 _vScale) { m_vScale = _vScale; }//스케일지정

	virtual void SetName(const wstring& _strName) { m_strName = _strName; }
	virtual const wstring& GetName() { return m_strName; }

	//Comporent 연결함수들
	CCollider* GetCollider() { return m_pCollider; }

	CAnimator* GetAnimator() { return m_pAnimator; }
	CRigidBody* GetRigidBody() { return m_pRigidBody; }
	CGravity* GetGravity() { return m_pGravity; }


	bool IsDead() { return !m_bAlive; }//죽은 상태를 물어보는 함수:false면 true이다

	//Component 함수들
	void CreateCollider();

	void CreateAnimator();
	void CreateRigidBody();
	void CreateGravity();

	//장애물충돌체에 부딪히는 가상함수들
	virtual void OnCollisionEnter(CCollider* _pOther) {}
	virtual void OnCollision(CCollider* _pOther) {}
	virtual void OnCollisionExit(CCollider* _pOther) {}

	//장애물충돌체2에 부딪히는 가상함수들
	virtual void OnCollisionEnter2(CCollider* _pOther) {}
	virtual void OnCollision2(CCollider* _pOther) {}
	virtual void OnCollisionExit2(CCollider* _pOther) {}

private://함부로 죽일 수 없기에 private으로 설정
	void SetDead() { m_bAlive = false; }//Dead으로 처리하고 싶으면 m_bAlive = false로 둔다

public:
	virtual void start() {};//Scene이 시작되기 직전에 호출되는 함수
	virtual void update() = 0;//다형성 상속을 위해 꼭 하기
	virtual void finalupdate();
	//virtual void finalupdate() final;//finalupdate(): 필요한작업 마무리해주는 업데이트  
	////final:여기서 구현한것이 마지막. 더이상 더 아래쪽 클래스로는
	////이 함수를 오버라이딩 할 수 없게 막아둔다.(자기자신만 허용하고 아래의 자식클래스는 막아둔 것)//windowsapi25화 25분대참조
	virtual void render(HDC _dc);//다형성 상속을 위해 꼭 하기
	void component_render(HDC _dc);

	virtual void SetDir(Vec2 _vDir);//좌우블록 방향 조절 함수

	//<순수 가상함수로 '클론 함수'구현>:복사생성자처럼 자기 자신과 같은 객체를 복제하기 위해서이다
	virtual CObject* Clone() = 0;
	int a = 0;


public:
	CObject();
	CObject(const CObject& _origin);
	virtual ~CObject();//자식클래스들을 다 초기화 하기위해서는 virtual을 붙여야한다


	friend class CEventMgr;//winapi32화 37분대
	//자식 오브젝트조차 자기자신을 마음대로 죽은 상태로 만들순 없고, 이벤트로만 죽여야하기에 friend class 선언한다
};


