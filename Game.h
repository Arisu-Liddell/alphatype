#ifndef GAME_H
#define GAME_H

#include <memory>
#include "Graphics.h"
#include "Sprite.h"
#include "Model.h"
#include "Sound.h"

#include "Camera.h"

#include "ObjectPool.h"
#include "CharacterManager.h"
#include "EnvironmentManager.h"

/// 
#include "Keyboard.h"
/// 

class Game
{
public:
	Game(class MainWindow& wnd);
	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;
	~Game() {};
	void RunGame(void);
	///
	Keyboard* GetKbd(void) const { return pKbd; }
	bool IsFinished() const { return finished; }
	bool finished = false;
	void Resetfinished();
	/// 
private:
	void ComposeFrame(void);
	void UpdateModel(void);
	/********************************/
	/*　ゲーム関数　　	            */
	/********************************/
private:
	MainWindow& wnd;
	Graphics gfx;
	Keyboard* pKbd;
	//時間計測用
	int CountFPS;//FPSカウンタ
	DWORD dwExecLastTime;
	DWORD dwFPSLastTime;
	DWORD dwCurrentTime;
	DWORD dwFrameCount;
	/********************************/
	/*　ゲーム変数		            */
	/********************************/
	std::unique_ptr<Sprite> pSprite;
	std::unique_ptr<Sprite::Polygon> pPolygon;
	std::unique_ptr<Model> pModel;
	std::unique_ptr<Sound> pSound;

	std::unique_ptr<Camera> pCamera;

	std::unique_ptr<ObjectPool> pPool;
	std::unique_ptr<CharacterManager> pCharacterManager;
	std::unique_ptr<EnvironmentManager> pEnvironmentManager;
};

#endif