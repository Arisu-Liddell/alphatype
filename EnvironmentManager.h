#ifndef ENVIRONMENT_MANAGER_H
#define ENVIRONMENT_MANAGER_H

#include "Graphics.h"
#include "Sprite.h"
#include "Model.h"
#include "ObjectPool.h"
#include "Block.h"
#include "BlockTiled.h"

class EnvironmentManager
{
public:
	EnvironmentManager(Graphics* gfx, Sprite::Polygon* polygon, Model* model, Camera* camera, ObjectPool* objectPool);
	~EnvironmentManager() = default;
	void Update(void);
	void Draw(void);
private:
	Graphics* pGfx;
	Sprite::Polygon* pPolygon;
	Model* pModel;
	Camera* pCamera;
	ObjectPool* pObjectPool;

	std::vector<Block*> blocks;
	BlockTiled* blockTiled;
};

#endif