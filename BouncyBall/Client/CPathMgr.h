#pragma once
class CPathMgr
{
	SINGLE(CPathMgr);
private:
	wchar_t		m_szContentPath[255];//경로를 배열로 설정하기



public:
	void init();
	const wchar_t* GetContentPath() { return m_szContentPath; }//content 경로 얻어오기//수정 못하게 const 붙이기

	
};

