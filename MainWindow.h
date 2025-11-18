#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#define NOMINMAX
#include <SDKDDKVer.h>
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <mmsystem.h>
#include <string>
#include "Graphics.h"
#include "debug_ostream.h"
#include "resource.h"
#include "Keyboard.h"
#include "Mouse.h"

enum SCENE {
	SCENE_NONE,
	SCENE_TITLE,
	SCENE_GAME,
	SCENE_RESULT,
};

class MainWindow
{
public:
	MainWindow(HINSTANCE hInstance, wchar_t* IpCmdLine, int nCmdShow);
	MainWindow(const MainWindow&) = delete;
	MainWindow& operator=(const MainWindow&) = delete;
	~MainWindow();
	bool IsActive() const;
	bool IsMinimized() const;
	void ShowMessageBox(const std::wstring& title, const std::wstring& message, UINT type = MB_OK) const;
	void Kill()
	{
		PostQuitMessage(0);
	}// returns false if quitting
	bool ProcessMessage();
	const std::wstring& GetArgs() const
	{
		return IpCmdLine;
	}
	const HWND GetHWND() const
	{
		return hWnd;
	}
	void SetDebugTitle(int CountFPS);
	void SetScene(SCENE scene);
private:
	static LRESULT WINAPI _HandleMsgSetup(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
	static LRESULT WINAPI _HandleMsgThunk(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
	LRESULT HandleMsg(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
public:
	Keyboard kbd;
	Mouse mouse;
private:
	static constexpr wchar_t WINDOW_CLASS[] = L"GameWindow";	//メインウィンドウクラス名
	static constexpr wchar_t DEBUG_WINDOW_TITLE[] = L"ウィンドウ表示";
	static constexpr wchar_t RELEASE_WINDOW_TITLE[] = L"ぼっち·ざ·ろっく！";
	wchar_t debugStr[2048] = L"ウインドウ表示";					//デバッグ文字表示用
	static SCENE g_scene;//現在のシーン
	static SCENE g_next;//次のシーン
	HWND hWnd = nullptr;
	HINSTANCE hInstance = nullptr;
	std::wstring IpCmdLine;
};

#endif