#pragma once
class CObject;

class CGravity
{
private:
	CObject* m_pOwner;

	bool	m_bGround;//땅에 붙어있는지 아닌지

public:
	void SetGround(bool _b);//땅에 있는지 없는지 유무

public:
	void finalupdate();

public:
	CGravity();
	~CGravity();
	

	friend class CObject;
};

