#include "EnvironmentManager.h"

EnvironmentManager::EnvironmentManager(Graphics* gfx, Sprite::Polygon* polygon, Model* model, Camera* camera, ObjectPool* objectPool)
	:
	pGfx(gfx),
	pPolygon(polygon),
	pModel(model),
	pCamera(camera),
	pObjectPool(objectPool)
{
	blocks.push_back(objectPool->GetObjectFromPool<Block>(environment_Block, pGfx, pPolygon, pModel, pCamera, environment_Block,
														  XMFLOAT3(20.0f, -8.0f, -10.0f),XMFLOAT3(10.0f, 10.0f, 10.0f), XMFLOAT3(10.0f, 10.0f, 10.0f), true));

	blocks.push_back(objectPool->GetObjectFromPool<Block>(environment_Block, pGfx, pPolygon, pModel, pCamera, environment_Block,
														  XMFLOAT3(20.0f, -30.0f, -10.0f),XMFLOAT3(100.0f, 10.0f, 100.0f), XMFLOAT3(100.0f, 10.0f, 100.0f), true));

	blockTiled = objectPool->GetObjectFromPool<BlockTiled>(environment_BlockTiled, pGfx, pPolygon, pModel, pCamera, environment_BlockTiled,
														   XMFLOAT3(0.0f, -100.0f, 0.0f), 10.0f, XMFLOAT2(100.0f, 100.0f), true);
}

void EnvironmentManager::Update(void)
{
}

void EnvironmentManager::Draw(void)
{
	for (int i = 0;i < blocks.size();i++)
	{
		if (blocks[i]->IsActive()) blocks[i]->Draw();
	}

	if (blockTiled->IsActive()) blockTiled->Draw();
}