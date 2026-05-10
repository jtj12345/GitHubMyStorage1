#pragma once
#include "CScene.h"
#include "CTexture.h"

class CScene_Stage : public CScene
{
private:
	CTexture* m_pTexStage;//메뉴화면 그리기//텍스처 한장 이미지를 자기자신이 관리한다//동적할당으로 객체를 생성할꺼임//windowsapi23화 2분대참조
	//텍스처는 리소스이므로 똑같은 객체끼리는 같은 사진을 공유해야한다
	//player파트는 객체가 복사되도 상관없다(winapi35화 6분대)
	CTexture* m_pTexStage_chapter1;
	CTexture* m_pTexStage_chapter2;
	CTexture* m_pTexStage_chapter3;
	CTexture* m_pTexStage_chapter4;
	CTexture* m_pTexStage_chapter5;
	CTexture* m_pTexStage_chapter6;
	CTexture* m_pTexStage_chapter7;
	CTexture* m_pTexStage_chapter8;
	CTexture* m_pTexStage_chapter9;
	CTexture* m_pTexStage_chapter10;
	CTexture* m_pTexStage_chapter11;
	CTexture* m_pTexStage_chapter12;
	CTexture* m_pTexStage_chapter13;
	CTexture* m_pTexStage_chapter14;
	CTexture* m_pTexStage_chapter15;
	CTexture* m_pTexStage_chapter16;
	CTexture* m_pTexStage_chapter17;
	CTexture* m_pTexStage_chapter18;
	CTexture* m_pTexStage_chapter19;
	CTexture* m_pTexStage_chapter20;
	CTexture* m_pTexStage_chapter21;//스테이지21개 nullptr초기화


public:
	virtual void render(HDC _dc) override;//그리기 함수
	virtual void update();
	virtual void Enter();
	virtual void Exit();



public:
	CScene_Stage();
	~CScene_Stage();
};

