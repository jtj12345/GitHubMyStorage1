#pragma once

class CRes;
class CTexture;
class CSound;

class CResMgr
{
	SINGLE(CResMgr);
private:
	map<wstring, CRes*> m_mapTex;
	map<wstring, CRes*> m_mapSound;
	


public:
	CTexture* LoadTexture(const wstring& _strKey, const wstring& _strRelativePath);//로딩기능
	CTexture* FindTexture(const wstring& _strKey);//찾기기능


	CSound* LoadSound(const wstring& _strKey, const wstring& _strRelativePath);
	CSound* FindSound(const wstring& _strKey);
};

