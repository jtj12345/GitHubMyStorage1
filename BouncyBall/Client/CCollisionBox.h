#pragma once
#include "CObject.h"

class CCollisionBox :
    public CObject
{
private:
    virtual void start();
    virtual void update();

public:
    virtual void OnCollisionEnter(CCollider* _pOther);//중력을 가진 충돌체에 들어갔을때
    virtual void OnCollision(CCollider* _pOther);//충돌체에 계속 붙어있을때
    virtual void OnCollisionExit(CCollider* _pOther);//충돌체를 벗어났을 때
    CLONE(CCollisionBox);

public:
    CCollisionBox();
    ~CCollisionBox();
};