// Client.cpp : 애플리케이션에 대한 진입점을 정의합니다.
// 
#include "pch.h"
#include "framework.h"
#include "Client.h"//'resource.h'가 들어있다. 여기서 애플리캐이션에 관해 참조할것
#include"CCore.h"


#define MAX_LOADSTRING 100

// 전역 변수:
HINSTANCE hInst;                     // 현재 인스턴스입니다.
HWND		g_hWnd;					 //메인 윈도우 핸들
WCHAR szTitle[100];                  // 제목 표시줄 텍스트입니다.//문자배열
WCHAR szWindowClass[100];            // 기본 창 클래스 이름입니다.

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);



//지역
//전역
//정적(데이터 영역)
//1.함수 안에 있을 경우 함수안에서만 접근 가능
//2.파일 안에 있을 경우 파일안에서만 접근 가능
//3.클래스 안에
// 
//외부

class CClass
{
private:
	int m_i;

public:
	static int m_iStatic;//정적 맴버(데이터영역메모리에 있다) //객체안에 들어있는 애가 아니다.

public:
	void func()
	{
		this->m_i = 0;
		m_iStatic = 0;//this로 접근 안됨
	}

	//정적 맴버함수, 객체없이 호출 가능, this 가 없다(맴버 접근 불가), 정적 맴버만 접근 가능
	static void FUNC()
	{
		//m_i = 0;//안됨
		m_iStatic = 0;
	}
};

int CClass::m_iStatic = 0;//정적맴버는 반드시 초기화를 해주어야한다//안하면 링크에 문제가 일어남

int Add(int a, int b)
{
	return a + b;
}

#define ADD(a,b) a+b

// SAL 
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,//실행된 프로세스의 시작 주소//_In_:데이터가 이 함수에 입력된다
	_In_opt_ HINSTANCE hPrevInstance,//_In_opt_:부가적인 인자(잉여인자)
	_In_ LPWSTR    lpCmdLine,//문자열을 넣을 수 있다.//딱히 쓰지는 않을 거다//wchar_t*를 LPWSTR로 재정의
	_In_ int       nCmdShow)
{
	// TODO: 여기에 코드를 입력합니다.
	CClass a;
	a.func();
	a.FUNC();
	//CClass::func();//안됨
	CClass::FUNC();//static이어서 가능
	a.m_iStatic = 0;
	CClass::m_iStatic = 0;//static이어서 가능
	int iCal = ADD(10, 10);
	iCal = 10 * ADD(10, 20);


	//메모리 누수 체크(windowsapi24화 14분대참조)
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	////메모리 누수 찾는 코드
	//_CrtSetBreakAlloc(215);


	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	// 전역 문자열을 초기화합니다.
	LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);//szTitle안에 프로젝트 이름인 'client'를 넣는다
	//배열에 103(IDS_APP_TITLE)해당하는 문자정보를 resouce테이블인 string table에 가지고 와서 집어넣어라
	LoadStringW(hInstance, IDC_CLIENT, szWindowClass, MAX_LOADSTRING);//109(IDC_CLIENT)

	//윈도우 정보 등록
	MyRegisterClass(hInstance);

	// 윈도우 생성  //유저와 연결되는 인터페이스
	if (!InitInstance(hInstance, nCmdShow))
	{
		return FALSE;
	}
;

	////Core 초기화(실패시)
	//if (FAILED(CCore::GetInst()->init(g_hWnd, POINT{1280,768})))//POINT:윈도우 사이즈 조정
	//{
	//	MessageBox(nullptr,L"Core 객체 초기화 실패", L"ERROR", MB_OK);//실패사유//MB_OK:확인버튼

	//	return FALSE;
	//}

	//Core 초기화(실패시)
	if (FAILED(CCore::GetInst()->init(g_hWnd, POINT{ 800,480 })))//POINT:윈도우 사이즈 조정
	{
		MessageBox(nullptr, L"Core 객체 초기화 실패", L"ERROR", MB_OK);//실패사유//MB_OK:확인버튼

		return FALSE;
	}


	// 단축키 테이블 정보 로딩
	HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_CLIENT));//alt+?를 누르면 도움말 정보창뜸

	MSG msg;


	//유튜브 windows api 5화 31분46초 참조(메세지출력 문제점)

	//GetMessage//Getmessage:해당메세지를 꺼내보는 것
	//메세지큐에서 메세지 확인할때까지 대기
	//msg.message==WM_QUIT 인 경우 false 를 반환-> 프로그램 종료

	//PeekMessage
	//메세지 유무와 관계없이 반환
	//메세지큐에서 메세지를 확인한 경우 true, 메세지큐에 메세지가 없는 경우 false 를 반환한다.
	//PM_REMOVE:메세지 쌓이는 거 방지
	while (true)
	{
		if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))//메세지가 있으면
		{
			int iTime = GetTickCount();
			if (WM_QUIT == msg.message)
			{
				break;
			}
			if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))//msg.hwnd:메세지 윈도우
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
		else//메세지가 발생하지 않는 대부분의 시간
		{
			//Game 코드 수행
			//디자인 패턴(설계 유형)
			//싱글톤 패턴
			CCore::GetInst()->progress();
		}
	}
	return (int)msg.wParam;//윈도우 종료하면 프로그램 종료한다
}



//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
	WNDCLASSEXW wcex;

	wcex.cbSize = sizeof(WNDCLASSEX);

	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = WndProc;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = hInstance;

	wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_CLIENT));//아이콘 출력함수//IDI_CLIENT:바운스볼 아이콘 Client.ico


	wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_CLIENT);//메뉴바
	//wcex.lpszMenuName = nullptr;//nullptr:메뉴바를 쓰지 않음
	wcex.lpszClassName = L"Key";//szWindowClass:키값

	wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));//IDI_CLIENT:바운스볼 아이콘 Client.ico


	return RegisterClassExW(&wcex);//윈도우에서 제공하는 함수
}

//
//   함수: InitInstance(HINSTANCE, int)
//
//   용도: 인스턴스 핸들을 저장하고 주 창을 만듭니다.
//
//   주석:
//
//        이 함수를 통해 인스턴스 핸들을 전역 변수에 저장하고
//        주 프로그램 창을 만든 다음 표시합니다.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
	hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.

	//HWND:윈도우 아이디값 받는 자료형
	g_hWnd = CreateWindowW(L"Key", L"MyGame", WS_OVERLAPPEDWINDOW,//szTitle안에 프로젝트 이름인 'MyGame'를 넣는다
		CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

	if (!g_hWnd)
	{
		return FALSE;
	}

	ShowWindow(g_hWnd, true);//윈도우를 보이게 하라
	UpdateWindow(g_hWnd);

	return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	//wParam(키보드),lParam(마우스):message의 인자값
	switch (message)
	{
	case WM_COMMAND:
	{//case안에 지역변수를 선언하려면 '{}'를 써야한다.
		int wmId = LOWORD(wParam);
		// 메뉴 선택을 구문 분석합니다:
		switch (wmId)
		{
		case IDM_ABOUT:
			DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
			break;
		case IDM_EXIT:
			DestroyWindow(hWnd);
			break;
		default:
			return DefWindowProc(hWnd, message, wParam, lParam);//왠만한건 다 여기에 처리됨
		}
	}
	break;
	case WM_PAINT://무효화 영역(invalidate)이 발생한 경우라고 한다.//윈도우 창을 가려지고 나타내는 것
	{	
		PAINTSTRUCT ps;

		//Device Context 만들어서 ID를 반환
		HDC hdc = BeginPaint(hWnd, &ps);//Device Contexts(그리기)//DC자료형의 아이디값을 받는 변수:(hdc)//hWnd:윈도우 아이디값
		
		//Rectangle(hdc, 1180, 668, 1280, 768);
		
		//그리기 종료
		EndPaint(hWnd, &ps);
	}
	break;

	case WM_KEYDOWN://키입력 포지션
	{
		
	}
		break;

	case WM_LBUTTONDOWN://마우스 왼쪽버튼 눌릴때
		break;

	case WM_MOUSEMOVE://마우스 움직일때
		break;
	case WM_LBUTTONUP://마우스 땔때
		break;


	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}
	return 0;
}

// 정보 대화 상자의 메시지 처리기입니다.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	UNREFERENCED_PARAMETER(lParam);
	switch (message)
	{
	case WM_INITDIALOG:
		return (INT_PTR)TRUE;

	case WM_COMMAND:
		if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
		{
			EndDialog(hDlg, LOWORD(wParam));
			return (INT_PTR)TRUE;
		}
		break;
	}
	return (INT_PTR)FALSE;
}
