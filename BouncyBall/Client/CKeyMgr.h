#pragma once
//키입력을 담당하는 키메니저

//1.프레임 동기화
//동일 프레임 내에서 같은 키에 대해, 동일한 이벤트를 가져간다.

//2.키 입력 이벤트 처리
//tap, hold, away


enum class KEY_STATE
{
	TAP,//막 누른 시점
	HOLD,//누르고 있는
	AWAY,//막 뗀 시점
	NONE,//눌리지 않고, 이전에도 눌리지 않은 상태
	
};

enum class KEY
{
	LEFT,
	RIGHT,
	UP,
	DOWN,

	Q,
	W,
	E,
	R,
	T,
	Y,
	U,
	I,
	O,
	P,
	A,
	S,
	D,
	F,
	G,
	H,
	J,
	K,
	L,
	Z,
	X,
	C,
	V,
	B,

	ALT,
	CTRL,
	LSHIFT,
	SPACE,
	ENTER,
	ESC,

	LBTN,//왼쪽 마우스 버튼
	RBTN,//오른쪽 마우스 버튼

	_0,//충돌박스 없애는 버튼

	LAST,

};

struct tKeyInfo
{
	KEY_STATE	eState;//키의 상태값
	bool		bPrevPush;//이전 프레임에서 눌렸는지 여부
};

//싱글톤 패턴으로 구현된 클래스 생성
class CKeyMgr
{
public:
	SINGLE(CKeyMgr);
private:
	vector<tKeyInfo> m_vecKey;
	Vec2			 m_vCurMousePos;//마우스 위치

public:
	void init();//키값 초기화
	void update();//키값 매번 업데이트:각키의 상태값 체크

public:
	KEY_STATE GetKeyState(KEY _eKey){return m_vecKey[(int)_eKey].eState;}//키상태를 반환해주는 함수//void CCore::update()로 연결된다
	Vec2 GetMousePos() { return m_vCurMousePos; }
};

