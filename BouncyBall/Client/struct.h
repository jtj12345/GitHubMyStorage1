#pragma once
//좌표설정
struct Vec2
{
	float x;
	float y;

public:
	Vec2()
		:x(0.f)
		, y(0.f)
	{}

	Vec2(float _x, float _y)
		:x(_x)
		, y(_y)
	{}

	Vec2(long _x, long _y)
		:x((float)_x)
		, y((float)_y)
	{}

	Vec2(int _x, int _y)
		:x((float)_x)
		, y((float)_y)
	{}

	Vec2(const POINT& _pt)
		:x((float)_pt.x)
		, y((float)_pt.y)
	{}




public:
	bool IsZero()
	{
		return x == 0.f && y == 0.f;
	}

	float Length()
	{
		return sqrt(x * x + y * y);//빗변길이 구하기
	}
	Vec2& Normalize()//삼각함수 노멀라이즈:빛변의 길이를 1로 만들어주는것//windowsapi 20화 참조
	{
		float fLen = Length();

		assert(fLen != 0.f);//0이 아니여야 되므로 만약 0이면 assert 함수를 발동시켜서 에러뜨게 한다

		x /= fLen;
		y /= fLen;

		return *this;
	}


public:
	Vec2 operator - ()
	{
		return Vec2(-x, -y);
	}




	Vec2& operator=(POINT _pt)
	{
		x = (float)_pt.x;
		y = (float)_pt.y;

		return *this;
	}

	Vec2 operator + (Vec2 _vOther)
	{
		return Vec2(x + _vOther.x, y + _vOther.y);
	}

	void operator += (Vec2 _vOther)
	{
		x += _vOther.x;
		y += _vOther.y;
	}

	Vec2 operator - (Vec2 _vOther)
	{
		return Vec2(x - _vOther.x, y - _vOther.y);
	}

	void operator -=(Vec2 _vOther)
	{
		x -= _vOther.x;
		y -= _vOther.y;
	}

	void operator -=(float _f)
	{
		x -= _f;
		y -= _f;
	}


	Vec2 operator * (Vec2 _vOther)
	{
		return Vec2(x * _vOther.x, y * _vOther.y);
	}
	Vec2 operator * (float _i)
	{
		return Vec2(x * (float)_i, y * (float)_i);
	}


	void operator *= (float _f)
	{
		x *= _f;
		y *= _f;
	}


	Vec2 operator / (Vec2 _vOther)
	{
		assert(!(0.f == _vOther.x || 0.f == _vOther.y));//예외처리:이조건이 맞으면 넘어가고 아니면 에러처리
		return Vec2(x / _vOther.x, y / _vOther.y);
	}

};

struct tDbgRenderInfo
{
	DBG_SHAPE	Shape;
	Vec2		Position;
	Vec2		Scale;
	PEN_TYPE	Color;

	float		Duration;
	float		Age;
};

struct tDbgLog
{
	LOG_TYPE	Type;		// 로그의 종류
	wstring		strLog;		// 로그 메세지
	float		Age;		// 로그가 출력된 시간
};