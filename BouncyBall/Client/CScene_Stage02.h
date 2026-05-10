#pragma once
#include "CScene.h"
#include "CTexture.h"

class CScene_Stage02 :public CScene
{
private:


public:
	virtual void update() override;
	virtual void Enter() override;
	virtual void Exit() override;

	CScene_Stage02();
	~CScene_Stage02();

};

