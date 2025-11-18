#include "MainWindow.h"

MainWindow::MainWindow(HINSTANCE hInstance, wchar_t* IpCmdLine, int nCmdShow)
	:
	IpCmdLine(IpCmdLine),
	hInstance(hInstance)
{
	//ウインドウクラスの登録
	WNDCLASSEX wcex{};
	wcex.cbSize = sizeof(WNDCLASSEX);
	wcex.lpfnWndProc = _HandleMsgSetup;
	wcex.hInstance = hInstance;
	wcex.hIcon = (HICON)LoadImage(hInstance, MAKEINTRESOURCE((LPCWSTR)IDI_ICON1), IMAGE_ICON, 128, 128, 0);
	wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wcex.hbrBackground = nullptr;
	wcex.lpszMenuName = nullptr;//メニューは作らない
	wcex.lpszClassName = WINDOW_CLASS;
	wcex.hIconSm = (HICON)LoadImage(hInstance, MAKEINTRESOURCE((LPCWSTR)IDI_ICON1), IMAGE_ICON, 128, 128, 0);
	RegisterClassExW(&wcex);

	//クライアント領域のサイズを持った矩形(左からleft, top, right, bottom)
	RECT window_rect = { 0,0,Graphics::ScreenWidth,Graphics::ScreenHeight };
	//ウィンドウのスタイル
	DWORD window_style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
	//指定したクライアント領域を確保するために新たな矩形座標を計算
	AdjustWindowRect(&window_rect, window_style, FALSE);

	//新たなWindowの矩形座標から幅と高さを算出
	int window_width = window_rect.right - window_rect.left;
	int window_height = window_rect.bottom - window_rect.top;

#ifdef _DEBUG
	hWnd = CreateWindowW(WINDOW_CLASS, DEBUG_WINDOW_TITLE, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
		CW_USEDEFAULT, CW_USEDEFAULT, window_width, window_height, nullptr, nullptr, hInstance, this);
#else
	hWnd = CreateWindowW(WINDOW_CLASS, RELEASE_WINDOW_TITLE, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
		CW_USEDEFAULT, CW_USEDEFAULT, window_width, window_height, nullptr, nullptr, hInstance, this);
#endif

	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);
}

MainWindow::~MainWindow()
{
	// unregister window class
	UnregisterClassW(WINDOW_CLASS, hInstance);
}

bool MainWindow::IsActive() const
{
	return GetActiveWindow() == hWnd;
}

bool MainWindow::IsMinimized() const
{
	return IsIconic(hWnd) != 0;
}

void MainWindow::ShowMessageBox(const std::wstring& title, const std::wstring& message, UINT type) const
{
	MessageBoxW(hWnd, message.c_str(), title.c_str(), type);
}

bool MainWindow::ProcessMessage()
{
	MSG msg;
	while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
		if (msg.message == WM_QUIT)
		{
			return false;
		}
	}
	return true;
}

void MainWindow::SetDebugTitle(int CountFPS)
{
	// デバッグ版の時だけFP8を表示する
	_snwprintf_s(
		debugStr,
		_countof(debugStr),
		L"%s FPS:%d",	// 格式字符串
		DEBUG_WINDOW_TITLE,   // 窗口标题
		CountFPS        // FPS值
	);
	SetWindowText(hWnd, debugStr);
}

LRESULT WINAPI MainWindow::_HandleMsgSetup(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	// CreateWindow() から渡された作成パラメータを使用して、WinAPI 側でウィンドウ クラス ポインタを保存する
	if (msg == WM_NCCREATE)
	{
		// 作成データからウィンドウクラスへのポインタを抽出する
		const CREATESTRUCTW* const pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);
		MainWindow* const pWnd = reinterpret_cast<MainWindow*>(pCreate->lpCreateParams);
		// 健全性チェック
		assert(pWnd != nullptr);
		// WinAPI 管理のユーザーデータをウィンドウクラスへのポインターを格納するように設定する
		SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pWnd));
		// セットアップが完了したら、メッセージ プロシージャを通常の (セットアップ以外の) ハンドラーに設定する
		SetWindowLongPtr(hWnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&MainWindow::_HandleMsgThunk));
		// メッセージをウィンドウクラスハンドラーに転送する
		return pWnd->HandleMsg(hWnd, msg, wParam, lParam);
	}
	// WM_NCCREATEメッセージの前にメッセージを受け取った場合は、デフォルトのハンドラで処理する
	return DefWindowProc(hWnd, msg, wParam, lParam);
}

LRESULT WINAPI MainWindow::_HandleMsgThunk(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	// ウィンドウクラスへのポインタを取得する
	MainWindow* const pWnd = reinterpret_cast<MainWindow*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));
	// メッセージをウィンドウクラスハンドラーに転送する
	return pWnd->HandleMsg(hWnd, msg, wParam, lParam);
}

LRESULT MainWindow::HandleMsg(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_DESTROY: //ウインドウの廃棄メッセージ
		Kill();	//WM_QUITメッセージの送信
		break;
	case WM_KILLFOCUS:
		kbd.ClearState();
		break;
	case WM_CLOSE:
	{
		int ret = MessageBox(hWnd, L"終了しましたか？", L"ゲーム", MB_OKCANCEL);
		if (ret == IDOK)
		{
			DestroyWindow(hWnd);
		}
		break;
	}
	// ************ キーボード情報 ************ //
	case WM_KEYDOWN:
		if (!(lParam & 0x40000000) || kbd.AutorepeatIsEnabled()) // no thank you on the autorepeat
		{
			kbd.OnKeyPressed(static_cast<unsigned char>(wParam));
			if (wParam == VK_ESCAPE)
			{
				SendMessage(hWnd, WM_CLOSE, 0, 0);
			}
		}
		break;
	case WM_KEYUP:
		kbd.OnKeyReleased(static_cast<unsigned char>(wParam));
		break;
	case WM_CHAR:
		kbd.OnChar(static_cast<unsigned char>(wParam));
		break;
		// ************ キーボード情報終了 ************ //

		// ************ マウス情報 ************ //
	case WM_MOUSEMOVE:
	{
		POINTS pt = MAKEPOINTS(lParam);
		if (pt.x > 0 && pt.x < Graphics::ScreenWidth && pt.y > 0 && pt.y < Graphics::ScreenHeight)
		{
			mouse.OnMouseMove(pt.x, pt.y);
			if (!mouse.IsInWindow())
			{
				SetCapture(hWnd);
				mouse.OnMouseEnter();
			}
		}
		else
		{
			if (wParam & (MK_LBUTTON | MK_RBUTTON))
			{
				pt.x = std::max(short(0), pt.x);
				pt.x = std::min(short(Graphics::ScreenWidth - 1), pt.x);
				pt.y = std::max(short(0), pt.y);
				pt.y = std::min(short(Graphics::ScreenHeight - 1), pt.y);
				mouse.OnMouseMove(pt.x, pt.y);
			}
			else
			{
				ReleaseCapture();
				mouse.OnMouseLeave();
				mouse.OnLeftReleased(pt.x, pt.y);
				mouse.OnRightReleased(pt.x, pt.y);
			}
		}
		break;
	}
	case WM_LBUTTONDOWN:
	{
		const POINTS pt = MAKEPOINTS(lParam);
		mouse.OnLeftPressed(pt.x, pt.y);
		SetForegroundWindow(hWnd);
		break;
	}
	case WM_RBUTTONDOWN:
	{
		const POINTS pt = MAKEPOINTS(lParam);
		mouse.OnRightPressed(pt.x, pt.y);
		break;
	}
	case WM_LBUTTONUP:
	{
		const POINTS pt = MAKEPOINTS(lParam);
		mouse.OnLeftReleased(pt.x, pt.y);
		break;
	}
	case WM_RBUTTONUP:
	{
		const POINTS pt = MAKEPOINTS(lParam);
		mouse.OnRightReleased(pt.x, pt.y);
		break;
	}
	case WM_MOUSEWHEEL:
	{
		const POINTS pt = MAKEPOINTS(lParam);
		if (GET_WHEEL_DELTA_WPARAM(wParam) > 0)
		{
			mouse.OnWheelUp(pt.x, pt.y);
		}
		else if (GET_WHEEL_DELTA_WPARAM(wParam) < 0)
		{
			mouse.OnWheelDown(pt.x, pt.y);
		}
		break;
	}
	// ************ マウス情報終了 ************ //
	}

	//通常のメッセージ処理はこの関数に任せる
	return DefWindowProc(hWnd, msg, wParam, lParam);
}