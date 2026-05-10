#include "pch.h"
#include "CPathMgr.h"

#include "CCore.h"

CPathMgr::CPathMgr()
	:m_szContentPath{}
{

}
CPathMgr::~CPathMgr()
{
	
}

void CPathMgr::init()
{
	GetCurrentDirectory(255, m_szContentPath);//255:배열 길이, m_szContentPath:배열의 주소//이렇게 하면 현재 경로가 채워짐

	int iLen = wcslen(m_szContentPath); //널문자 만날때 까지 길이 구하기

	//상위폴더로 나가지려면
	for (int i = iLen - 1; 0 <= i; --i)//맨뒤에서 출발해서 반복문을 돈다
	{
		//'\\'발견하면 실행하고 반복문 탈출
		if ('\\' == m_szContentPath[i])
		{
			m_szContentPath[i]='\0';
			break;
		}
	}

	//문자열 잘린부분부터 이어붙이기
	wcscat_s(m_szContentPath, 255, L"\\bin1\\content\\");


	//SetWindowText(CCore::GetInst()->GetMainHwnd(), m_szContentPath);//맨 윗쪽에 경로표시 뜨게 하기//windowsapi 22화32분대참조
}
//windowapi22화 31분대참조:작업 다렉터리