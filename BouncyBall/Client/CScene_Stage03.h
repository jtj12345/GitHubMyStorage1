#pragma once
#include "CScene.h"
#include "CTexture.h"

class CScene_Stage03 :public CScene
{
private:


public:
	virtual void update() override;
	virtual void Enter() override;
	virtual void Exit() override;

	CScene_Stage03();
	~CScene_Stage03();

};

