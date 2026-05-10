#pragma once

//Singleton 함수 메크로:자주쓰기 귀찮으니까 define.h에 정의//객체없이 CCore를 받아야 하니까 static을 쓴다//static 덕분에 싱글코어가된다
//생성자,소멸자가 private으로 막혀있어 객체생성 불가능. 그래서 싱글코어가 되버림//windowsapi 7화 9분대
//맴버함수를 static으로 사용해서 객체없이 호출가능
#define SINGLE(type) public:\
						 static type* GetInst()\
						{\
							static type mgr;\
							return &mgr;\
						}\
					 private:\
						type(); \
						~type();//생성자,소멸자에 private을 반드시 해주자

#define fDT CTimeMgr::GetInst()->GetfDT()
#define DT CTimeMgr::GetInst()->GetDT()

#define CLONE(type) type* Clone() {return new type(*this);}//클론 함수 정의

#define KEY_CHECK(key, state) CKeyMgr::GetInst()->GetKeyState(key) == state
#define KEY_HOLD(key) KEY_CHECK(key, KEY_STATE::HOLD)
#define KEY_TAP(key) KEY_CHECK(key, KEY_STATE::TAP)
#define KEY_AWAY(key) KEY_CHECK(key, KEY_STATE::AWAY)
#define KEY_NONE(key) KEY_CHECK(key, KEY_STATE::NONE)
#define MOUSE_POS CKeyMgr::GetInst()->GetMousePos()


#define PI 3.1415926535f

#define USE_BRUSH(DC, TYPE) CSelectObj SelectBrush(DC, CCore::GetInst()->GetBrush(TYPE))
#define DC CCore::GetInst()->GetSubDC()

enum class GROUP_TYPE//그룹타입
{
	DEFAULT,//0
	PLAYER,//1
	MONSTER,//2
	PROJ_PLAYER,//3//플레이어 투사체
	PROJ_MONSTER,//4//몬스터 투사체
	PLAYERBALL,
	TILE1,
	TILE2,
	TILE3,
	GROUND,
	TRAP,
	STAR,
	DISPOSABLEBLOCK,
	LEFTBLOCK,
	MOVINGBLOCK,
	RIGHTBLOCK,
	UPBLOCK,
	CCOLLISIONBOX,

	UI = 31,
	END = 32,
};

enum class SCENE_TYPE//장면 타입
{
	START,//0
	MENU,//1
	STAGESTART,//2
	STAGE_01,//3
	STAGE_02,
	STAGE_03,
	STAGE_04,
	STAGE_05,
	STAGE_06,
	STAGE_07,
	STAGE_08,
	STAGE_09,
	STAGE_10,
	STAGE_11,
	STAGE_12,
	STAGE_13,
	STAGE_14,
	STAGE_15,
	STAGE_16,
	STAGE_17,
	STAGE_18,
	STAGE_19,
	STAGE_20,
	STAGE_21,

	END = 32,
};

enum class BRUSH_TYPE//브러쉬 타입
{
	HOLLOW,

	BRUSH_RED,
	BRUSH_GREEN,
	BRUSH_BLUE,
	BRUSH_GRAY,

	BRUSH_HOLLOW,
	BRUSH_BLACK,
	NULLBRISH,//투명색

	END,
};

enum class PEN_TYPE//펜 타입
{
	RED,
	GREEN,
	BLUE,
	WHITE,
	GRAY,
	BLACK,
	NULLPEN,//투명색

	PEN_RED,
	PEN_GREEN,
	PEN_BLUE,

	END,

};


enum class EVENT_TYPE//이벤트 타입
{
	CREATE_OBJECT,
	DELETE_OBJECT,
	SCENE_CHANGE,

	END,
};

enum class DBG_SHAPE
{
	CIRCLE,
	RECT,
	LINE,
};



enum class LOG_TYPE
{
	DBG_LOG,
	DBG_WARNING,
	DBG_ERROR,
};