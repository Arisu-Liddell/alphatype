#ifndef ENEMY_TEST_H
#define ENEMY_TEST_H

#include "EnemyTemplate.h"

class EnemyTest_IdleState;
class EnemyTest_ChaseState;
class EnemyTest_AttackState;
class EnemyTest_HurtState;
class EnemyTest_DeathState;

class EnemyTest : public EnemyTemplate
{
public:
	EnemyTest(Graphics* gfx, Sprite::Polygon* polygon, Model* model, Camera* camera, Item_Array_tag tag, XMFLOAT3 position, XMFLOAT3 size, XMFLOAT3 collisionSize,
		bool onCollision, ObjectPool* objectPool)
		:
		EnemyTemplate(gfx, polygon, model, camera, tag, position, size, collisionSize, true, objectPool)
	{
		// FSMに状態を入る
		FSM = std::make_unique<StateMachine<EnemyTest>>(this);
		FSM->AddState(ENEMY_STATE[ENEMY_IDLE],	 std::make_unique<EnemyTest_IdleState>());
		FSM->AddState(ENEMY_STATE[ENEMY_CHASE],  std::make_unique<EnemyTest_ChaseState>());
		FSM->AddState(ENEMY_STATE[ENEMY_ATTACK], std::make_unique<EnemyTest_AttackState>());
		FSM->AddState(ENEMY_STATE[ENEMY_HURT],	 std::make_unique<EnemyTest_HurtState>());
		FSM->AddState(ENEMY_STATE[ENEMY_DEATH],  std::make_unique<EnemyTest_DeathState>());

		// FSMに状態遷移条件を入る
		SetupTransitions();
		// 最初の状態を設定する
		FSM->ChangeState(ENEMY_STATE[ENEMY_IDLE]);

		// 必要なパラメータを初期化する
		SetHpMax(3.0f);
		ResetHpCurrent();
		SetMoveAccel(0.05f);
		SetAttackCollisionSize({ 8.0f,10.0f,2.0f });
		SetAttackInterval(120);
		SetSearchArea({ 100.0f,20.0f,50.0f });

		// テクスチャを設定する
		pTex = std::make_unique<Texture>(pGfx->GetDevice(), L"asset\\texture\\EnemyTest.png");
	}
	void OnEnable(void) override 
	{
		SetPosition({ AttackTarget->GetPosition().x + 10.0f, AttackTarget->GetPosition().y + 10.0f, AttackTarget->GetPosition().z });
		FSM->ChangeState(ENEMY_STATE[ENEMY_IDLE]);
		ResetHpCurrent();
		SetIsDeath(false);
	};
	void Update(void) override;
	void Draw(void) override;
private:
	void SetupTransitions(void) override;
private:
	std::unique_ptr<StateMachine<EnemyTest>> FSM;
};

/*------------------------------------------------------------------------------
   EnemyTest_IdleState
------------------------------------------------------------------------------*/
class EnemyTest_IdleState : public State<EnemyTest>
{
public:
	void OnEnter(EnemyTest* owner) override;
	void OnExit(EnemyTest* owner) override {};
	void Update(EnemyTest* owner) override;
	void Draw(EnemyTest* owner) override;
	std::string GetName() const override { return ENEMY_STATE[ENEMY_IDLE]; }
};

/*------------------------------------------------------------------------------
   EnemyTest_ChaseState
------------------------------------------------------------------------------*/
class EnemyTest_ChaseState : public State<EnemyTest>
{
public:
	void OnEnter(EnemyTest* owner) override;
	void OnExit(EnemyTest* owner) override {};
	void Update(EnemyTest* owner) override;
	void Draw(EnemyTest* owner) override;
	std::string GetName() const override { return ENEMY_STATE[ENEMY_CHASE]; }
};

/*------------------------------------------------------------------------------
   EnemyTest_AttackState
------------------------------------------------------------------------------*/
class EnemyTest_AttackState : public State<EnemyTest>
{
public:
	void OnEnter(EnemyTest* owner) override;
	void OnExit(EnemyTest* owner) override;
	void Update(EnemyTest* owner) override;
	void Draw(EnemyTest* owner) override;
	std::string GetName() const override { return ENEMY_STATE[ENEMY_ATTACK]; }
};

/*------------------------------------------------------------------------------
   EnemyTest_HurtState
------------------------------------------------------------------------------*/
class EnemyTest_HurtState : public State<EnemyTest>
{
public:
	void OnEnter(EnemyTest* owner) override;
	void OnExit(EnemyTest* owner) override;
	void Update(EnemyTest* owner) override;
	void Draw(EnemyTest* owner) override;
	std::string GetName() const override { return ENEMY_STATE[ENEMY_HURT]; }
};

/*------------------------------------------------------------------------------
   EnemyTest_DeathState
------------------------------------------------------------------------------*/
class EnemyTest_DeathState : public State<EnemyTest>
{
public:
	void OnEnter(EnemyTest* owner) override;
	void OnExit(EnemyTest* owner) override {};
	void Update(EnemyTest* owner) override;
	void Draw(EnemyTest* owner) override;
	std::string GetName() const override { return ENEMY_STATE[ENEMY_DEATH]; }
};

#endif