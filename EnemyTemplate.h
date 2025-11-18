#ifndef ENEMY_TEMPLATE_H
#define ENEMY_TEMPLATE_H

#include "Character.h"
#include "Player.h"

// 敵状態のID
enum ENEMY_STATE_ID {
	ENEMY_IDLE,
	ENEMY_CHASE,
	ENEMY_ATTACK,
	ENEMY_HURT,
	ENEMY_DEATH,
};
// 敵状態の名前
static const std::string ENEMY_STATE[] = {
	"ENEMY_IDLE",
	"ENEMY_CHASE",
	"ENEMY_ATTACK",
	"ENEMY_HURT",
	"ENEMY_DEATH",
};

class EnemyTemplate : public Character
{
public:
	EnemyTemplate(Graphics* gfx, Sprite::Polygon* polygon, Model* model, Camera* camera, Item_Array_tag tag, XMFLOAT3 position, XMFLOAT3 size, XMFLOAT3 collisionSize,
		bool onCollision, ObjectPool* objectPool)
		:
		Character(gfx, polygon, model, camera, tag, position, size, collisionSize, true, objectPool)
	{
		// ターゲットをプレイヤーに設定
		AttackTarget = objectPool->GetFirstObjectByTag<Player>(character_Player);
	}
	void OnEnable(void) override = 0;
	void Update(void) override = 0;
	void Draw(void) override = 0;
	void DoChase(void)	// ターゲットを追いかける
	{
		
		if(!IsInAttackArea)
		{
			float dx = AttackTarget->GetPosition().x + AttackTarget->GetCollisionSize().x * AttackTarget->GetIsFlip() - Position.x;
			float dz = AttackTarget->GetPosition().z - Position.z;
			float angel = atan2f(dx, dz);
			SetMoveVelocity(sinf(angel) * GetMoveAccel(), 0.0f, cosf(angel) * GetMoveAccel());
		}
	}
	void CheckIsFlip(void)	{ SetIsFlip(Position.x > AttackTarget->GetPosition().x); }	// 向いている方向の判断
	bool CheckIsAttack(void)	// 攻撃するかどうかを判断
	{
		if (IsInAttackArea && AttackCountDown == 0) SetIsAttack(true);
		return IsAttack;
	}	
	void AttackCollide(float damage, float repel) override
	{
		if (!AttackTarget->GetIsHurt() && !AttackTarget->GetIsDeath() && AttackTarget->GetCollisionOnOff())
		{
			bool isHit = Collision::CheckBoxCollider(GetAttackPosition(), GetAttackCollisionSize(), AttackTarget->GetPosition(), AttackTarget->GetCollisionSize());

			if (isHit)
			{
				AttackTarget->SetIsHurt(true);
				AttackTarget->HpCurrentCalculate(damage);
				AttackTarget->SetMoveVelocity(IsFlip ? -repel : repel, 0.0f, 0.0f);
			}
		}
	}
protected:
	void SetSearchArea(XMFLOAT3 area)	{ SearchArea = area; }
	XMFLOAT3 GetSearchArea(void) const	{ return SearchArea; }
	bool CheckIsInArea(void)
	{
		IsInArea = Collision::CheckBoxCollider(Position, SearchArea, AttackTarget->GetPosition(), AttackTarget->GetCollisionSize());
		return IsInArea;
	}
	bool CheckIsInAttackArea(void)
	{
		IsInAttackArea = Collision::CheckBoxCollider(GetAttackPosition(), GetAttackCollisionSize(), AttackTarget->GetPosition(), AttackTarget->GetCollisionSize());
		return IsInAttackArea;
	}
private:
	void SetupTransitions(void) override = 0;
protected:
	Player* AttackTarget;					// ターゲット
	XMFLOAT3 SearchArea{ 0.0f,0.0f,0.0f };	// 検査範囲
	bool IsInArea{ false };					// ターゲットが検査範囲にいる
	bool IsInAttackArea{ false };			// ターゲットが攻撃範囲にいる
};

#endif