#pragma once
//<winapi31화 강의 6분대,8~10분대,11분~16분대 참고>
//(이벤트들을 즉시처리하는게 아니라 씬업데이트이후 일괄적으로처리 하는 곳)
struct tEvent
{
	EVENT_TYPE		eEven;//이벤트 타입 변수
	DWORD_PTR		lParam;//추가인자//8바이트정수//lParam : object adress(오브젝트 주소)
	DWORD_PTR		wParam;//추가인자//8바이트정수//wParam: group type(그룹 타입)
};

class CEventMgr
{
	SINGLE(CEventMgr)
private:
	vector<tEvent> m_vecEvent;//이벤트들을 취합해서 모아둔 동적배열
	vector<CObject*> m_vecDead;//삭제 예정 오브젝트 동적배열

public:
	void update();//업데이트
private:
	void Excute(const tEvent& _eve);//쌓여있는 이벤트를 처리해주는 함수

public:
	void AddEvent(const tEvent& _eve){m_vecEvent.push_back(_eve);}
};


