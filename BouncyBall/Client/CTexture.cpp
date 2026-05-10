#include "pch.h"
#include "CTexture.h"

#include "CCore.h"

CTexture::CTexture()
	:m_hBit{}
	, m_dc{}
	, m_bitInfo{}
{
}

CTexture::~CTexture()
{
	DeleteDC(m_dc);
	DeleteObject(m_hBit);
}

int CTexture::Load(const wstring& _strFilePath)
{
	m_hBit = (HBITMAP)LoadImage(nullptr, _strFilePath.c_str(), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION | LR_LOADFROMFILE);
	//_strFilePath:파일경로의 절대값
	assert(m_hBit);//m_hBit아니면 실패

	//비트맵과 연결할 DC
	m_dc = CreateCompatibleDC(CCore::GetInst()->GetMainDC());

	//비트맵과 DC 연결
	HBITMAP hPrevBit = (HBITMAP)SelectObject(m_dc, m_hBit);
	DeleteObject(hPrevBit);

	//비트맵 정보
	GetObject(m_hBit, sizeof(BITMAP), &m_bitInfo);//특정 오브젝트 정보를 알려주는 함수

	return S_OK;
}

int CTexture::Create(UINT _Width, UINT _Height)
{
	// DC 생성
	m_dc = CreateCompatibleDC(CCore::GetInst()->GetMainDC());

	// Bitmap 생성
	m_hBit = CreateCompatibleBitmap(CCore::GetInst()->GetMainDC(), _Width, _Height);

	// SubDC 가 SubBitmap 을 지정하게 함
	HBITMAP hPrevBitmap = (HBITMAP)SelectObject(m_dc, m_hBit);
	DeleteObject(hPrevBitmap);

	// 로드된 비트맵의 정보를 확인한다.
	GetObject(m_hBit, sizeof(BITMAP), &m_bitInfo);

	return S_OK;
}
