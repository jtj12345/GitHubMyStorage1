#pragma once
#include "CScene.h"
#include "CTexture.h"


class CScene_menu : public CScene
{
private:
	CTexture* m_pTexMenu;//메뉴화면 그리기//텍스처 한장 이미지를 자기자신이 관리한다//동적할당으로 객체를 생성할꺼임//windowsapi23화 2분대참조
	//텍스처는 리소스이므로 똑같은 객체끼리는 같은 사진을 공유해야한다
	//player파트는 객체가 복사되도 상관없다(winapi35화 6분대)
	CTexture* m_pTexMenu_Start;//스타트버튼
	CTexture* m_pTexMenu_Exit;//나가기버튼


public:
	virtual void render(HDC _dc) override;//그리기 함수
	virtual void update();
	virtual void Enter();
	virtual void Exit();

public:
	CScene_menu();
	~CScene_menu();


};

