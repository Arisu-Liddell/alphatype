#include "MainWindow.h"
#include "Game.h"
#include "Title.h"
#include "Result.h"

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR IpCmdLine, INT nCmdShow)
{
	MainWindow wnd(hInstance, IpCmdLine, nCmdShow);

	Title theTitle(wnd);
	Game theGame(wnd);
	Result theRusult(wnd);


	do
	{	
		theTitle.RunTitle();
		//theGame.RunGame();
		//theRusult.RunResult();
	} while (wnd.ProcessMessage());

	Game the(wnd);

	return 0;
}