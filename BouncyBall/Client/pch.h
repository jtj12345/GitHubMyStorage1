#pragma once

//windows api 8화 20분대 만드는 거 참조
//미리 컴파일된 헤더:이렇게 하면 모든 cpp파일은 #include "pch.h"가 자동 참조됨.
//#include "define.h"를 맨날 거는 게 불편해서 만들었다.
//즉 pch.h에 모든 헤더파일을 넣고, cpp파일에 pch.h 넣고 컴파일시키면, cpp파일을 컴파일 할때마다 헤더파일들을 컴파일하지 않게 되어 속도가 빨라짐.
//컴파일 속도를 올리기 위해 만들어짐//windows api 8화 24분대참조

//미리컴파일 된 헤더
#pragma once

#include <Windows.h>
#include<iostream>


#include<vector>
using std::vector;

#include <list>
using std::list;

#include<map>
using std::map;
using std::make_pair;

#include <string>
using std::string;
using std::wstring;

#include <math.h>
#include<assert.h>

// TransparentBlt 이 구현되어있는 라이브러리 링크
#pragma comment(lib, "Msimg32.lib")//windowsapi 23화 25분대참조


#include "define.h"
#include "struct.h"
#include "func.h"


#include "CSelectObj.h"

