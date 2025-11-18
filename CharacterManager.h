#ifndef CHARACTER_MANAGER_H
#define CHARACTER_MANAGER_H

#include "Graphics.h"
#include "Sprite.h"
#include "Model.h"
#include "Keyboard.h"
#include "ObjectPool.h"
#include "Player.h"
#include "EnemyTest.h"

class CharacterManager
{
public:
	CharacterManager(Graphics* gfx, Sprite::Polygon* polygon, Model* model, Camera* camera, ObjectPool* objectPool, Keyboard* kbd);
	~CharacterManager() = default;
	void Update(void);
	void Draw(void);
private:
	Graphics* pGfx;
	Sprite::Polygon* pPolygon;
	Model* pModel;
	Camera* pCamera;
	ObjectPool* pObjectPool;
	Keyboard* pKbd;

	Player* pPlayer;
	std::vector<EnemyTest*> EnemyTests;
};

#endif