#include "MainWindow.h"
#include "Game.h"
#include "Title.h"
#include "Result.h"
#include "SceneManager.h"

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR IpCmdLine, INT nCmdShow)
{
    MainWindow wnd(hInstance, IpCmdLine, nCmdShow);

    Title theTitle(wnd);
    Game theGame(wnd);
    Result theResult(wnd);

    do
    {
        SceneManager(theTitle, theGame, theResult);
    } while (wnd.ProcessMessage());

    //Game the(wnd);

    return 0;
}