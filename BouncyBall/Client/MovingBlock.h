#pragma once
#include "CObject.h"

class CTexture;

class MovingBlock :
    public CObject
{
private:
    Vec2        m_vCenterPos;//중앙점(기준점)
    float       m_fSpeed;//초당스피드
    float       m_fMaxDistance;//최대이동거리
    int         m_iDir;//양뱡향(1),음방향(-1)
    //int         m_iHP;//몬스터 체력
    virtual void update() override;//업데이트 함수를 오버라이딩함
    virtual void render(HDC _dc);//다형성 상속을 위해 꼭 하기


    CTexture* m_pTex;//텍스처 한장 이미지를 자기자신이 관리한다//동적할당으로 객체를 생성할꺼임//windowsapi23화 2분대참조  //나중에 다시생각하기


public:
    virtual void OnCollisionEnter(CCollider* _pOther) override;
    virtual void OnCollision(CCollider* _pOther) override;
    virtual void OnCollisionExit(CCollider* _pOther) override;




public:
    float GetSpeed() { return m_fSpeed; }
    void SetSpeed(float _f) { m_fSpeed = _f; }
    void SetMoveDistance(float _f) { m_fMaxDistance = _f; }
    void SetCenterPos(Vec2 _vPos) { m_vCenterPos = _vPos; }//너 여기를 기준으로 삼은뒤 왔다갔다해라


    //클론함수
    CLONE(MovingBlock);

public:
    MovingBlock();
    ~MovingBlock();

};

