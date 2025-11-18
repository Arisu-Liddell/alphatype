#pragma once
#ifndef RESULT_H
#define RESULT_H

#include <memory>
#include "Graphics.h"
#include "Sprite.h"
#include "Model.h"
#include "Sound.h"

#include "Camera.h"

#include "ObjectPool.h"
#include "CharacterManager.h"
#include "EnvironmentManager.h"

class Result
{
public:
	Result(class MainWindow& wnd);
	Result(const Result&) = delete;
	Result& operator=(const Result&) = delete;
	~Result() {};
	void RunResult(void);
private:
	void ComposeFrame(void);
	void UpdateModel(void);
	/********************************/
	/*　ゲーム関数　　	            */
	/********************************/
private:
	MainWindow& wnd;
	Graphics gfx;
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