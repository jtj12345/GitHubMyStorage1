#pragma once

class CUI;

class CUIMgr
{
	SINGLE(CUIMgr);//여기서 이미 생성자,소멸자를 선언해버림

private:
	


public:
	void update();

private:
	CUI* GetTargetedUI(CUI* _pParentUI);//부모 UI내에서 실제로 타겟팅 UI를 찾아서 반환한다


};

