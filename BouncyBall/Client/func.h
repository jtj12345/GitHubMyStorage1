#pragma once

class CObject;

void CreateObject(CObject* _pObj, GROUP_TYPE _eGroup);//생성용 이벤트 함수
void DeleteObject(CObject* _pObj);//삭제용 이벤트 함수
void ChangeScene(SCENE_TYPE _eNext);//씬을 바꾸는 함수


template<typename T>
void Safe_Delete_Vec(vector<T>& _vec)//동적 배열 지우기
{
	for (size_t i = 0; i < _vec.size(); ++i)
	{
		if (nullptr != _vec[i])
			delete _vec[i];
	}
	_vec.clear();
}

//map template
template<typename T1, typename T2>
void Safe_Delete_Map(map<T1, T2>& _map)
{
	typename map<T1, T2>::iterator iter = _map.begin();

	for (; iter != _map.end(); ++iter)
	{
		if (nullptr != iter->second)
			delete iter->second;
	}
	_map.clear();
}
