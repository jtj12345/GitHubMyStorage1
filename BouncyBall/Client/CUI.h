#pragma once
#include "CObject.h"

class CUI :
    public CObject
{
private:
    vector<CUI*>    m_vecChildUI;//자식ui를 동적배열로 관리
    CUI*            m_pParentUI;//부모ui를 가리킨다
    Vec2            m_vFinalPos;//최종위치를 나타낸다

    bool            m_bCamAffected;//ui가 카메라에 영향을 받는 유무
    bool            m_bMouseOn;  //ui 위에 마우스가 있는지 없는지의 유무
    bool            m_bLbtnDown;//ui에 왼쪽버튼이 눌린적이 있는지


public:
    Vec2 GetFinalPos() { return m_vFinalPos; }
    CUI* GetParent() { return m_pParentUI; }
    bool IsMouseOn() { return m_bMouseOn; }

    //자식ui가 들어오면 동적배열에 넣어주고 넣어준 자식ui한테 본인이 부모 ui인것을 알려준다
    void AddChild(CUI* _pUI) { m_vecChildUI.push_back(_pUI); _pUI->m_pParentUI = this; }
    const vector<CUI*>& GetChildUI() { return m_vecChildUI; }


public:
    virtual void update();
    virtual void finalupdate();
    virtual void render(HDC _dc);

private:
    void update_child();
    void finalupdate_child();
    void render_child(HDC _dc);

    void MouseOnCheck();

public:
    virtual void MouseOn();//ui위에 마우스가 올라왔을때 호출되는 함수

    virtual void MouseLbtnDown();//마우스 왼쪽버튼을 눌렀을때 함수
    virtual void MouseLbtnUp();//마우스 왼쪽버튼이 해당 ui 영역위에서 때졌을때 함수
    virtual void MouseLbtnClicked();//ui에 위에서 마우스 왼쪽 버튼이 클릭되는 경우



    CLONE(CUI);

public:
    CUI(bool _bCamAff);
    virtual ~CUI();

    friend class CUIMgr;
};

