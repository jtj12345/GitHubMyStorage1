#pragma once
class CCollider;



union COLLIDER_ID //가장 큰 사이즈로 같은 공간을 공유함 //현재 COLLIDER_ID는 4바이트
{
	struct
	{
		UINT Left_id;
		UINT Right_id;
	};
	ULONGLONG ID;
};

class CCollisionMgr
{
	SINGLE(CCollisionMgr);
private:
	map<LONGLONG, bool> m_mapColInfo;//충돌체 간의 이전 프레임 충돌 정보
	UINT	m_arrCheck[(UINT)GROUP_TYPE::END];//그룹간의 충돌 체크 매트릭스

public:
	void update();
	void CheckGroup(GROUP_TYPE _eLeft, GROUP_TYPE _eRight);
	void Reset()
	{
		memset(m_arrCheck, 0, sizeof(UINT) * (UINT)GROUP_TYPE::END);//배열 m_arrCheck을 전부 0으로 초기화 시킨다(청소하기)//winapi27화 27분참조
	}
private:
	void CollisionGroupUpdate(GROUP_TYPE _eLeft, GROUP_TYPE _eRight);
	bool IsCollision(CCollider* _pLeftCol, CCollider* _pRightCol);



};

