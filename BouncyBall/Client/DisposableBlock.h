#pragma once
#include "CObject.h"

class CTexture;

class DisposableBlock :
    public CObject
{
private:
    virtual void update() override;//업데이트 함수를 오버라이딩함
    virtual void render(HDC _dc);//다형성 상속을 위해 꼭 하기

    CTexture* m_pTex;//텍스처 한장 이미지를 자기자신이 관리한다//동적할당으로 객체를 생성할꺼임//windowsapi23화 2분대참조  //나중에 다시생각하기


public:
    virtual void OnCollisionEnter(CCollider* _pOther) override;
    virtual void OnCollision(CCollider* _pOther) override;
    virtual void OnCollisionExit(CCollider* _pOther) override;




    //클론함수
    CLONE(DisposableBlock);

public:
    DisposableBlock();
    ~DisposableBlock();

};

