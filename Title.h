#pragma once
#ifndef TITLE_H
#define TITLE_H

#include <memory>
#include "Graphics.h"
#include "Sprite.h"
#include "Model.h"
#include "Sound.h"

#include "Camera.h"

class Title
{
public:
	Title(class MainWindow& wnd);
	Title(const Title&) = delete;
	Title& operator=(const Title&) = delete;
	~Title() {};
	void RunTitle(void);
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

};

#endif