#pragma once
#include "CScene.h"
#include "CTexture.h"

class CScene_Start :public CScene
{
private:
    //CTexture* m_pTexBackGround;//텍스처 한장 이미지를 자기자신이 관리한다//동적할당으로 객체를 생성할꺼임//windowsapi23화 2분대참조
    //텍스처는 리소스이므로 똑같은 객체끼리는 같은 사진을 공유해야한다
    //player파트는 객체가 복사되도 상관없다(winapi35화 6분대)

public:
    //부모쪽에서 상속받은 함수들이라서 자동으로 가상함수로 인식된다 그렇지만 가독성을 위해 virtual과 override를 사용한다
    //windows api 16화 9분대
    //virtual void render(HDC _dc) override;//그리기 함수
    virtual void update() override;//winapi 34화 6분대,32분42초
    virtual void Enter() override;
    virtual void Exit() override;


public:
    CScene_Start();
    ~CScene_Start();

};

