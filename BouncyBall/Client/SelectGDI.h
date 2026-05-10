#pragma once

class SelectGDI
{
private:
	HDC		m_hDC;//메인 윈도우에 Draw 할 DC
	HPEN	m_hDefaultPen;//기본펜
	HBRUSH	m_hDefaultBrush;//기본브러쉬


public:
	SelectGDI(HDC _dc, PEN_TYPE _ePenType);
	SelectGDI(HDC _dc, BRUSH_TYPE _ePenType);
	~SelectGDI();
};

