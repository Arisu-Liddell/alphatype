#include "Game.h"
#include "MainWindow.h"
#include <mmsystem.h>

#pragma comment(lib,"winmm.lib")

Game::Game(MainWindow& wnd)
	:
	wnd(wnd),
	gfx(wnd.GetHWND()),
	pKbd(&wnd.kbd),
	CountFPS(0)
{
	//フレームカウント初期化
	timeBeginPeriod(1);//分解能を設定
	dwExecLastTime = dwFPSLastTime = timeGetTime();//システム時刻をミリ秒単位で取得
	dwCurrentTime = dwFrameCount = 0;

	/********************************/
	/*　ゲーム要素		            */
	/********************************/
	pCamera = std::make_unique<Camera>(&gfx);

	pSprite = std::make_unique<Sprite>(&gfx, pCamera.get());
	pPolygon = std::make_unique<Sprite::Polygon>(pSprite.get());
	pModel = std::make_unique<Model>(&gfx, pCamera.get());
	pSound = std::make_unique<Sound>(wnd.GetHWND());

	pPool = std::make_unique<ObjectPool>();
	pCharacterManager = std::make_unique<CharacterManager>(&gfx, pPolygon.get(), pModel.get(), pCamera.get(), pPool.get(), &wnd.kbd);
	pEnvironmentManager = std::make_unique<EnvironmentManager>(&gfx, pPolygon.get(), pModel.get(), pCamera.get(), pPool.get());
}

void Game::RunGame()
{
	//フレームカウント
	dwCurrentTime = timeGetTime();//システム時刻を取得

	if ((dwCurrentTime - dwFPSLastTime) >= 1000)//1秒ごとに実行
	{
#ifdef _DEBUG
		CountFPS = dwFrameCount;
#endif
		dwFPSLastTime = dwCurrentTime;//FPSを測定した時刻を保存
		dwFrameCount = 0;//カウントをクリア
	}
	if ((dwCurrentTime - dwExecLastTime) >= (1000 / 60))//1/60秒ごとに実行
	{
		dwExecLastTime = dwCurrentTime;//処理した時刻を保存

#ifdef _DEBUG
		// デバッグ版の時だけFP8を表示する
		wnd.SetDebugTitle(CountFPS);
#endif

		/********************************/
		/*　　	   　更新処理           */
		pPolygon->Update();
		UpdateModel();
		wnd.kbd.Update();
		/********************************/

		/********************************/
		/*　　	   　描画処理           */
		gfx.Clear();
		ComposeFrame();
		gfx.Present();
		/********************************/

		dwFrameCount++;//処理回数のカウントを加算
	}
}

void Game::UpdateModel()
{
	pCharacterManager->Update();
	pEnvironmentManager->Update();

	pCamera->Update(static_cast<Player*>(pPool->GetFirstObjectByTag<Player>(character_Player))->GetPosition());

	/// //////////////////////////////
	if (GetKbd()->KeyIsTriggered(KK_END))
	{
		finished = true;
	}
	////////////////////////////////////
}

void Game::ComposeFrame()
{
	gfx.SetDepthEnable(true);
	pCamera->Draw();
	pEnvironmentManager->Draw();

	pCharacterManager->Draw();

	gfx.SetDepthEnable(false);
}

void Game::Resetfinished()
{
	finished = false;
}