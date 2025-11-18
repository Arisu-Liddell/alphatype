#include "Character.h"
#include "Block.h"
#include "BlockTiled.h"
#include "Player.h"
#include "EnemyTest.h"

void Character::MapItemCollide(void)
{
	OnFloor = false; //先ずは床にいないを想定する

	// 上下左右の当たり方向を検出するため、oldを用いたチェックを行う
	float CharacterTop =		Position.y + CollisionSize.y / 2;	// プレイヤーの上端
	float CharacterBottom =		Position.y - CollisionSize.y / 2;	// プレイヤーの下端
	float CharacterRight =		Position.x + CollisionSize.x / 2;	// プレイヤーの右端
	float CharacterLeft =		Position.x - CollisionSize.x / 2;	// プレイヤーの左端
	float CharacterBack =		Position.z + CollisionSize.z / 2;	// プレイヤーの後端
	float CharacterFront =		Position.z - CollisionSize.z / 2;	// プレイヤーの前端
	float CharacterOldTop =		PositionOld.y + CollisionSize.y / 2;	// プレイヤーの古い位置の上端
	float CharacterOldBottom =	PositionOld.y - CollisionSize.y / 2;	// プレイヤーの古い位置の下端
	float CharacterOldRight =	PositionOld.x + CollisionSize.x / 2;	// プレイヤーの古い位置の右端
	float CharacterOldLeft =	PositionOld.x - CollisionSize.x / 2;	// プレイヤーの古い位置の左端
	float CharacterOldBack =	PositionOld.z + CollisionSize.z / 2;	// プレイヤーの古い位置の後端
	float CharacterOldFront =	PositionOld.z - CollisionSize.z / 2;	// プレイヤーの古い位置の前端
	float ItemTop, ItemBottom, ItemRight, ItemLeft, ItemFront, ItemBack;

	// 全てのマップオブジェクトを探す
	std::vector<Block*> block =				pObjectPool->GetObjectsByTag<Block>(environment_Block);
	std::vector<BlockTiled*> blockTiled =	pObjectPool->GetObjectsByTag<BlockTiled>(environment_BlockTiled);
	std::vector<Player*> player =			pObjectPool->GetObjectsByTag<Player>(character_Player);
	std::vector<EnemyTest*> enemyTest =		pObjectPool->GetObjectsByTag<EnemyTest>(character_Enemy_Test);

	// 全てのマップオブジェクトをマップオブジェクトをして整理する
	std::vector<Object*> mapItems;
	mapItems.reserve(block.size() + blockTiled.size() + player.size() + enemyTest.size());
	mapItems.insert(mapItems.end(),	block.begin(),		block.end());
	mapItems.insert(mapItems.end(),	blockTiled.begin(), blockTiled.end());
	mapItems.insert(mapItems.end(),	player.begin(),		player.end());
	mapItems.insert(mapItems.end(),	enemyTest.begin(),	enemyTest.end());

	// ループでコリジョン判断
	for (auto b : mapItems)
	{
		if (this == b) continue;

		bool isCollide = false;

		ItemTop =		b->GetPosition().y + b->GetCollisionSize().y / 2;	// ブロックの上端
		ItemBottom =	b->GetPosition().y - b->GetCollisionSize().y / 2;	// ブロックの下端
		ItemRight =		b->GetPosition().x + b->GetCollisionSize().x / 2;	// ブロックの右端
		ItemLeft =		b->GetPosition().x - b->GetCollisionSize().x / 2;	// ブロックの左端
		ItemBack =		b->GetPosition().z + b->GetCollisionSize().z / 2;	// ブロックの後端
		ItemFront =		b->GetPosition().z - b->GetCollisionSize().z / 2;	// ブロックの前端

		// 当たっている
		isCollide = Collision::CheckBoxCollider(*this, *b);
		if (isCollide)
		{
			// 上から下に当たった(乗った)
			if (CharacterOldBottom >= ItemTop && CharacterBottom <= ItemTop)
			{
				// プレイヤーの下とブロックの上を比べ、プレイヤーの下がoldの時は上側にあり、現在は下側にある場合
				// 着地
				MoveVelocity.y = 0.0f;
				// プレイヤーの場所を固定(地面に引っかからないように)
				Position.y = ItemTop + CollisionSize.y / 2 + 0.1f;
				// 地面に乗っている
				OnFloor = true;
				continue;
			}
			// 下から上に当たった
			if (CharacterOldTop <= ItemBottom && CharacterTop >= ItemBottom)
			{
				// プレイヤーの上とブロックの下を比べ、プレイヤーの上がoldの時は下側にあり、現在は上側にある場合
				// 止める
				MoveVelocity.y = 0.0f;
				// プレイヤーの場所を固定
				Position.y = ItemBottom - CollisionSize.y / 2 - 0.1f;
				continue;
			}
			// 左から右に当たった
			if (CharacterOldRight <= ItemLeft && CharacterRight >= ItemLeft)
			{
				Position.x = ItemLeft - CollisionSize.x / 2 - 0.1f; // プレイヤーの場所を固定
				continue;
			}
			// 右から左に当たった
			if (CharacterOldLeft >= ItemRight && CharacterLeft <= ItemRight)
			{
				Position.x = ItemRight + CollisionSize.x / 2 + 0.1f; // プレイヤーの場所を固定
				continue;
			}
			// 後から前に当たった
			if (CharacterOldBack <= ItemFront && CharacterBack >= ItemFront)
			{
				Position.z = ItemFront - CollisionSize.z / 2 - 0.1f; // プレイヤーの場所を固定
				continue;
			}
			// 前から後に当たった
			if (CharacterOldFront >= ItemBack && CharacterFront <= ItemBack)
			{
				Position.z = ItemBack + CollisionSize.z / 2 + 0.1f; // プレイヤーの場所を固定
				continue;
			}
		}
	}
}
