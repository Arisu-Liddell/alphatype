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


    //do
    //{
    //    theTitle.RunTitle();
    //    //theGame.RunGame();
    //    //theRusult.RunResult();
    //} while (wnd.ProcessMessage());
    do
    {
        switch (GetScene())
        {
        case SCENE_TITLE:
            theTitle.RunTitle();          // 毎フレーム Title を動かす

            // Title が終了を通知したら Scene を変更する
            if (theTitle.IsFinished())
            {
                SetScene(SCENE_GAME);  // ← ここでゲームへ切り替え
                theTitle.Resetfinished();
            }
            break;

        case SCENE_GAME:
            theGame.RunGame();            // Title は呼ばれなくなる
			// Game が終了を通知したら Scene を変更する
            if (theGame.IsFinished())
            {
                SetScene(SCENE_RESULT);  // ← ここでリザルトへ切り替え
                theGame.Resetfinished();
            }
            break;

        case SCENE_RESULT:
			theResult.RunResult();      // Result は呼ばれなくなる
			// Result が終了を通知したら Scene を変更する
            if (theResult.IsFinished())
            {
                SetScene(SCENE_TITLE);  // ← ここでタイトルへ切り替え
                theResult.Resetfinished();
            }
            break;
        }
    } while (wnd.ProcessMessage());

    //Game the(wnd);

    return 0;
}