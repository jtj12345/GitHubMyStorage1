#pragma once
#include "CObject.h"

class CTexture;

class CMissile :
    public CObject
{
private:
    CTexture* m_pTex;//텍스처 한장 이미지를 자기자신이 관리한다//동적할당으로 객체를 생성할꺼임//windowsapi23화 2분대참조  //나중에 다시생각하기



private:
    //<단순좌표로 할때 아래 코드를 추가해준다>
    float     m_fDir;//위 아래 방향

    //<이동 방향//이제부터는 각도를 알려줘서 방향을 정한다>
    float   m_fTheta;

    //<나를 중심으로한 방향성 좌표//windowsapi20화 8분대참조>
    Vec2    m_vDir;//미사일의 중심이 원점



    //winapi19,20화 강의들 참고 하기(좌표관해서는)
    //현재는 '각도'로 미사일 방향을 설정중이다!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
public:
    //<방향 위, 아래조절>
    //void SetDir(bool _bUp)
    //{
    //    if (_bUp)
    //        m_fDir = -1.f;//_bUp가 true이면 x는 왼쪽, y는위로 생성
    //    else
    //        m_fDir = 1.f;//_bUp가 false이면 x는 오른쪽, y는아래로 생성
    //}
    //<각도로 방향지정>
    void SetDir(float _fTheta){m_fTheta = _fTheta;}
    //<백터로 방향지정>
    void SetDir(Vec2 _vDir) 
    { 
        m_vDir = _vDir;//방향지정
        m_vDir.Normalize();//winapi20화10분~22분대참조//방향성 정보를 가지게 됨(22분)
    }


public:
    virtual void update() override;
    virtual void render(HDC _dc);

public:
    virtual void OnCollisionEnter(CCollider* _pOther);


    CLONE(CMissile);
public:
    CMissile();
    ~CMissile();
    

};



