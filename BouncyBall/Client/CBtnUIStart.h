#pragma once
#include "CUI.h"

class CTexture;
typedef void(*BTN_FUNC) (DWORD_PTR, DWORD_PTR);//함수 포인터로 버튼 재정의 타입 만들기

class CBtnUIStart :
    public CUI
{
private:
    BTN_FUNC    m_pFunc;
    DWORD_PTR   m_param1;
    DWORD_PTR   m_param2;
    CTexture* m_pTex;//텍스처 초기화

public:
    virtual void MouseOn() override;
    virtual void MouseLbtnDown() override;
    virtual void MouseLbtnUp() override;
    virtual void MouseLbtnClicked() override;

    virtual void render(HDC _dc) override;

    void SetClickedCallBack(BTN_FUNC _pFunc, DWORD_PTR _param1, DWORD_PTR _param2)//클릭 했을 때 호출해줄 함수
    {
        m_pFunc = _pFunc;
        m_param1 = _param1;
        m_param2 = _param2;
    }

    CLONE(CBtnUIStart);

public:
    CBtnUIStart();
    ~CBtnUIStart();
};

