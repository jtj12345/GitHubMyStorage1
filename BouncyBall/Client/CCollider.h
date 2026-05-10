#pragma once

class CObject;

class CCollider
{
private:
	static UINT g_iNextID;//정적멤버여서 객체에 포함 안됨

	CObject* m_pOwner;		//collider를 소유하고 있는 오브젝트

	Vec2	 m_vOffsetPos = { 0,0 };//오브젝트로 부터 상대적인 위치//처음에는 {0,0}
	Vec2	 m_vFinalPos;	//finalupdate에서 매 프레임마다 계산//매프레임마다 제계산되기때문에 복사생성자에는 필요X(winapi29화 7분대)//충돌체의 현재 마지막 위치
	Vec2	 m_vScale;		//충돌체의 크기
	
	UINT	m_iID;			//충돌체 고유한 ID 값//얕은복사가 아닌 깊은복사를 이용해서 고유 ID값이 겹치면 안됨//winapi 27화 참조3분대

	bool	m_bActive;		//충돌체 활성화 여부

public:
	void SetOffsetPos(Vec2 _vPos) { m_vOffsetPos = _vPos; }
	void SetScale(Vec2 _vScale) { m_vScale = _vScale; }
	
	Vec2 GetOffsetPos() { return m_vOffsetPos; }
	Vec2 GetScale() { return m_vScale; }

	Vec2 GetFinalPos() { return m_vFinalPos; }

	CObject* GetObj() { return m_pOwner; }// 바닥 부분 충돌체
	


	UINT GetID() { return m_iID; }
	UINT m_iCol;


public:
	void finalupdate();
	void render(HDC _dc);

	RECT GetRect();//사각형 충돌체 꼭짓점 좌표 구하기

public:
	//충돌 시점 함수	//플레이어볼이 땅바닥에 부딪힐 때
	void OnCollisionEnter(CCollider* _pOther);//충돌 진입 시
	void OnCollision(CCollider* _pOther);//충돌 중인 경우 호출되는 함수
	void OnCollisionExit(CCollider* _pOther);//충돌 헤제 시




	CCollider& operator = (CCollider& _origin) = delete;//충돌체끼리는 값을 대입하는 것이 안맞기 때문에 대입하는 기능을 막아야한다(winapi29화 10분대)
	//원본을 반환받고 그것을 지운다//대입기능 막아줌


public:
	CCollider();
	CCollider(const CCollider& _origin);//충돌체를 복제하기위해서 복사생성자가 필요하다(winapi29화)
	~CCollider();

	friend class CObject;//CObject의 private나 protected의 맴버함수나 변수를 사용할 수 있게 함
};
