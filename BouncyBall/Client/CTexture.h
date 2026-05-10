#pragma once
#include "CRes.h"

class CTexture :
    public CRes
{
private:
    HDC     m_dc;//그릴 곳:자체적인 DC를 가져야 나중에 m_memDC에 붙일수 있다
    HBITMAP m_hBit;//비트맵
    BITMAP  m_bitInfo;//텍스쳐 가로세로길이 (구조체로 초기화됨)

public:
    int Load(const wstring& _strFilePath);
    int Create(UINT _Width, UINT _Height);
    
public:
    HDC GetDC() { return m_dc; }
    UINT Width() { return m_bitInfo.bmWidth; }//가로길이
    UINT Height() { return m_bitInfo.bmHeight; }//세로길이

    


public://자체적으로 동적할당못하게 private을 막는다.아무나 생성 못하게.//windowsapi24화 21분대
   CTexture();
   virtual ~CTexture();

    friend class CResMgr;//리소스메니저만 생성할 수 있게 friend class로 지정한다//windowsapi24화 21분대
};



