#include "MainWindow.h"
#include "Game.h"

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR IpCmdLine, INT nCmdShow)
{
	MainWindow wnd(hInstance, IpCmdLine, nCmdShow);

	Game theGame(wnd);

	do
	{
		theGame.RunGame();
	} while (wnd.ProcessMessage());

	return 0;
}