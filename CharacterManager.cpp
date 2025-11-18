#include "CharacterManager.h"

CharacterManager::CharacterManager(Graphics* gfx, Sprite::Polygon* polygon, Model* model, Camera* camera, ObjectPool* objectPool, Keyboard* kbd)
	:
	pGfx(gfx),
	pPolygon(polygon),
	pModel(model),
	pCamera(camera),
	pObjectPool(objectPool),
	pKbd(kbd)
{
	objectPool->GetObjectFromPool<Player>(character_Player, pGfx, pPolygon, pModel, pCamera, character_Player, XMFLOAT3(0.0f, 0.0f, 0.0f),
										  XMFLOAT3(10.0f, 10.0f, 0.0f), XMFLOAT3(5.0f, 10.0f, 1.0f), true, pKbd, pObjectPool);

	pPlayer = objectPool->GetFirstObjectByTag<Player>(character_Player);

	EnemyTests.push_back(objectPool->GetObjectFromPool<EnemyTest>(character_Enemy_Test, pGfx, pPolygon, pModel, pCamera, character_Enemy_Test, XMFLOAT3(100.0f, 10.0f, 10.0f),
																  XMFLOAT3(30.0f, 20.0f, 0.0f), XMFLOAT3(10.0f, 20.0f, 1.0f), true, pObjectPool));
}

void CharacterManager::Update(void)
{
	if (pPlayer->IsActive()) pPlayer->Update();

	// Tabを押せば新しEnemyTestを生成する
	if (pKbd->KeyIsTriggered(KK_TAB))
		EnemyTests.push_back(pObjectPool->GetObjectFromPool<EnemyTest>(character_Enemy_Test, pGfx, pPolygon, pModel, pCamera, character_Enemy_Test, XMFLOAT3(100.0f, 10.0f, 10.0f),
																	   XMFLOAT3(30.0f, 20.0f, 0.0f), XMFLOAT3(10.0f, 20.0f, 1.0f), true, pObjectPool));

	for (int i = 0;i < EnemyTests.size();i++)
	{
		// 対象かアクティブでいれば更新する、そうでない場合は容器から削除する
		if (EnemyTests[i]->IsActive())
			EnemyTests[i]->Update();
		else
			EnemyTests.erase(EnemyTests.begin() + i);
	}
}

void CharacterManager::Draw(void)
{
	if (pPlayer->IsActive()) pPlayer->Draw();

	for (int i = 0;i < EnemyTests.size();i++)
		EnemyTests[i]->Draw();
}