#pragma once

class CObject;
class CAnimation;
class CTexture;

class CAnimator
{
private:
	map<wstring, CAnimation*>	m_mapAnim;//모든 Animation
	CAnimation*					m_pCurAnim;//현재 재생중인 Animation
	CObject*					m_pOwner;//Animator 소유 오브젝트
	bool						m_bRepeat;//반복재생 여부


public:
	CObject* GetObj() { return m_pOwner; }


public:
	void CreateAnimation(const wstring& _strName, CTexture* _pTex,Vec2 _vLT, Vec2 _vSliceSize, Vec2 _vStep, float _fDuration, UINT _iFrameCount);
	//const wstring& _strName: 텍스처 아이디,CTexture* _pTex:텍스처 객체,Vec2 _vLT:지정 라인, Vec2 _vSliceSize:지정 사이즈 _vStep:간격 , float _fDuration,:애니매이션 움직임 속도,  UINT _iFrameCount:애니메이션 프레임갯수
	CAnimation* FindAnimation(const wstring& _strName);
	void Play(const wstring& _strName,bool _bRepeat);

	void update();
	void finalupdate();
	void render(HDC _dc);




public:
	CAnimator();
	~CAnimator();

	friend class CObject;
};

