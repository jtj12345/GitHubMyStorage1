#pragma once

class CAnimator;
class CTexture;

struct tAnimFrm//프레임 구조체
{
	Vec2	vLT;//좌상단
	Vec2	vSlice;//자를 사이즈 영역
	Vec2	vOffset;//이미지를 충돌체보다 위쪽으로 올려주자 //vOffset:기본에서 조금 위쪽으로 이동
	float	fDuration;//시간값

};

class CAnimation
{
private:
	wstring				m_strName;
	CAnimator*			m_pAnimator;
	CTexture*			m_pTex;//Animation이 사용하는 텍스쳐//자기가 어떤 택스쳐를 가져야 하는지 알아야 한다
	vector<tAnimFrm>	m_vecFrm;//모든 프레임 정보
	int					m_iCurFrm;//현재 프레임
	float				m_fAccTime;//시간 누적

	bool				m_bFinish;//피니쉬 체크:재생 끝부분에 도달여부

public:
	const wstring& GetName() { return m_strName; }
	bool IsFinish() { return m_bFinish; }//피니쉬 체크:재생 끝에 도달여부
	void SetFrame(int _iFrameIdx)
	{
		m_bFinish = false;//마지막애니매이션이 아닐경우
		m_iCurFrm = _iFrameIdx;//프레임 수치
		m_fAccTime = 0.f;//누적시간은 0로 밀어준다
	}

	tAnimFrm& GetFrame(int _iIdx) { return m_vecFrm[_iIdx]; }//받아가는 쪽에서 수정하라
	int GetMaxFrame() { return m_vecFrm.size(); }//최대프레임수 알아 오는것

private://애니매이션 고유 이름
	void SetName(const wstring& _strName) { m_strName = _strName; }


public:
	void update();
	void render(HDC _dc);
	void Create(CTexture* _pTex, Vec2 _vLT, Vec2 _vSliceSize, Vec2 _vStep, float _fDuration, UINT _iFrameCount);

public:
	CAnimation();
	~CAnimation();

	friend class CAnimator;
};

