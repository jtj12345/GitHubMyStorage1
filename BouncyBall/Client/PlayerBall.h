#pragma once
#include "CObject.h"

//플레이어 상태 관리
enum class PLAYER_STATE_PLAYERBALL
{
    IDLE,
    WALK,
    ATTACK,
    JUMP,
    DEAD,



};

class CTexture;
class CCollider;//플레이어랑 벽 충돌체 끼리 부딪힐 때 반응하기
class CCollider2;//플레이어랑 벽 충돌체 끼리 부딪힐 때 반응하기


class PlayerBall :
    public CObject
{
private:
    PLAYER_STATE_PLAYERBALL	m_eCurState;//현재 애니매이션 상태 관리
    PLAYER_STATE_PLAYERBALL	m_ePrevState;//이전 애니매이션 상태 관리
    int				m_iDir;//상황에 따라 애니매이션이 전환//1:오른쪽, -1:왼쪽
    int				m_iPrevDir;//이전 방향





    CTexture* m_pTex;//텍스처 한장 이미지를 자기자신이 관리한다//동적할당으로 객체를 생성할꺼임//windowsapi23화 2분대참조  //나중에 다시생각하기

public:
    virtual void update() override;//업데이트 함수를 오버라이딩함
    virtual void render(HDC _dc);//다형성 상속을 위해 꼭 하기

  

private:
    //void update_state();//애니매이션 좌우 업데이트 함수
    void update_move();//애니매이션 이동 관련 업데이트 함수
    //void update_animation();//관련 애니매이션 재생 업데이트 함수
    void update_gravity();//중력 추가함수

    

public:
    //장애물충돌체1 들을 가상함수로 만들기
    virtual void OnCollisionEnter(CCollider* _pOther) override;
    virtual void OnCollision(CCollider* _pOther) override;
    virtual void OnCollisionExit(CCollider* _pOther) override;

    //장애물충돌체2 들을 가상함수로 만들기
    //virtual void OnCollisionEnter2(CCollider* _pOther) override;
    //virtual void OnCollision2(CCollider* _pOther) override;
    //virtual void OnCollisionExit2(CCollider* _pOther) override;
  
    //void AdjustCollisionPos(CCollider* Mine, CCollider* _pOther);//나의 충돌체와 상대방의 충돌체 체크확인





private:
    //<나를 중심으로한 방향성 좌표//windowsapi20화 8분대참조>
    Vec2    vm_vDir;//미사일의 중심이 원점

    //<백터로 방향지정>
    void SetDir(Vec2 _vDir)
    {
        vm_vDir = _vDir;//방향지정
        vm_vDir.Normalize();//winapi20화10분~22분대참조//방향성 정보를 가지게 됨(22분)
    }









    //클론함수
    CLONE(PlayerBall);

public:
    PlayerBall();
    ~PlayerBall();

};