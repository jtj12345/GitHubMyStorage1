#pragma once

class CTexture;

//싱글톤 패턴
//객체의 생성을 1개로 제한
//어디서든 쉽게 접근 가능

//데이터영역으로 만들기
class CCore
{
public:
	SINGLE(CCore);
private:
	HWND m_hWnd;//메인 윈도우 핸들
	POINT m_ptResolution;//메인 윈도우 해상도
	HDC m_hDC;//메인 윈도우에 Draw 할 DC

	HBITMAP m_hBit;//사본용비트맵
	HDC		m_memDC;//사본용 DC

	//자주 사용하는 GDI Object
	HBRUSH m_arrBrush[(UINT)BRUSH_TYPE::END];//브러쉬 끝까지 돌아라
	HPEN m_arrPen[(UINT)PEN_TYPE::END];//펜 끝까지 돌아라

	CTexture* m_SubTex;		// 충돌박스를 지우기위한 텍스쳐

public:
	int init(HWND _hwnd, POINT _ptResolution);//초기화함수
	void progress();//처리과정함수
	HWND GetHwnd() { return m_hWnd; }

private:
	void CreateBrushPen();
	//void update();//물체가 오른쪽,왼쪽으로 움직이게 하는 함수
	//void render();//그림을 그려내는 함수



public:
	HWND GetMainHwnd() { return m_hWnd; }
	HDC GetMainDC() { return m_hDC; }
	POINT GetResolution() { return m_ptResolution; }
	HBRUSH GetBrush(BRUSH_TYPE _eType) { return m_arrBrush[(UINT)_eType]; }
	HPEN GetPen(PEN_TYPE _eType) { return m_arrPen[(UINT)_eType]; }

	HDC GetSubDC();

};