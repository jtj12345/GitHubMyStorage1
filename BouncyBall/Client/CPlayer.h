#pragma once
#include "CObject.h"

//플레이어 상태 관리
enum class PLAYER_STATE
{
	IDLE,
	WALK,
	ATTACK,
	JUMP,
	DEAD,
	


};
//플레이어 공격 방식 관리
enum class PLAYER_ATTACK_STATE
{
	NORMAL_ATT_1,
	NORMAL_ATT_2,
	NORMAL_ATT_3,

	SKILL_ATT_1,
	
	//....

};


class CTexture;


class CPlayer :
	public CObject
{
private:
	PLAYER_STATE	m_eCurState;//현재 애니매이션 상태 관리
	PLAYER_STATE	m_ePrevState;//이전 애니매이션 상태 관리
	int				m_iDir;//상황에 따라 애니매이션이 전환//1:오른쪽, -1:왼쪽
	int				m_iPrevDir;//이전 방향




public:
	virtual void  update() override;//virtual:부모클래스에서 다형성으로 상속받았으나 햇갈리지 않게 꼭 명시하자//override:재정의
	virtual void render(HDC _dc) override;

private:
	void CreateMissile();//미사일 생성
	void update_state();//애니매이션 좌우 업데이트 함수
	void update_move();//애니매이션 이동 관련 업데이트 함수
	void update_animation();//관련 애니매이션 재생 업데이트 함수
	void update_gravity();//중력 추가함수

	virtual void OnCollisionEnter(CCollider* _pOther);

	void AdjustCollisionPos(CCollider* Mine, CCollider* _pOther);//나의 충돌체와 상대방의 충돌체 체크확인


	CLONE(CPlayer);

public:
	CPlayer();
	~CPlayer();
};

