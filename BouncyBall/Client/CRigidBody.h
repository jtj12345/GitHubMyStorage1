#pragma once
#include "pch.h"

class CObject;

class CRigidBody
{
private:
	CObject* m_pOwner;

	Vec2	m_vForce;//크기, 방향
	Vec2	m_vAccel;//가속도
	Vec2	m_vAccelA;//추가 가속도
	Vec2	m_vVelocity;//속도(크기: 속력, 방향)
	Vec2	m_vMaxVelocity;//최대 속도

	float	m_fMass;//질량
	float	m_fFricCoeff;//마찰 계수


	

	// F = M * A;//힘, 질량, 가속도
	//V +=  A * DT//속도, 가속도, 1프레임당 걸린 시간

public:
	void finalupdate();

public:
	//누적받은 힘//m_vForce:방향정보, 크기 정보
	void AddForce(Vec2 _vF) {m_vForce += _vF;}

	void SetMass(float _fMass) { m_fMass = _fMass; }
	float GetMass() { return m_fMass; }
	float GetSpeed() { return m_vVelocity.Length(); }
	Vec2 GetVelocity() { return m_vVelocity; }

	//속도
	void SetVelocity(Vec2 _v) {m_vVelocity = _v; }//즉시 속도 설정
	void AddVelocity(Vec2 _v) { m_vVelocity += _v; }//즉시 속도를 바로 더해준다
	void SetMaxVelocity(Vec2 _v) { m_vMaxVelocity = _v; }//최대 속도 제한걸기
	void SetAccelAlpha(Vec2 _vAccel){m_vAccelA = _vAccel;}//추가 가속도함수

private:
	void Move();

public:
	CRigidBody();
	~CRigidBody();


	friend class CObject;
};



