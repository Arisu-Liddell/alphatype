#ifndef PLAYER_H
#define PLAYER_H

#include "Character.h"
#include "ObjectPool.h"
#include "Keyboard.h"

// プレイヤー状態のID
enum PLAYER_STATE_ID {
	PLAYER_IDLE,
	PLAYER_MOVE,
	PLAYER_JUMP,
	PLAYER_ATTACK,
	PLAYER_HURT,
	PLAYER_DEATH,
};
// プレイヤー状態の名前
static const std::string PLAYER_STATE[] = {
	"PLAYER_IDLE",
	"PLAYER_MOVE",
	"PLAYER_JUMP",
	"PLAYER_ATTACK",
	"PLAYER_HURT",
	"PLAYER_DEATH",
};
class Player_IdleState;
class Player_MoveState;
class Player_JumpState;
class Player_AttackState;
class Player_HurtState;
class Player_DeathState;

class Player : public Character
{
public:
	Player(Graphics* gfx, Sprite::Polygon* polygon, Model* model, Camera* camera, Item_Array_tag tag, XMFLOAT3 position, XMFLOAT3 size, XMFLOAT3 collisionSize,
		bool onCollision, Keyboard* kbd, ObjectPool* objectPool)
		:
		Character(gfx, polygon, model, camera, tag, position, size, collisionSize, true, objectPool),
		pKbd(kbd),
		pObjectPool(objectPool)
	{
		// FSMに状態を入る
		FSM = std::make_unique<StateMachine<Player>>(this);
		FSM->AddState(PLAYER_STATE[PLAYER_IDLE],	std::make_unique<Player_IdleState>());
		FSM->AddState(PLAYER_STATE[PLAYER_MOVE],	std::make_unique<Player_MoveState>());
		FSM->AddState(PLAYER_STATE[PLAYER_JUMP],	std::make_unique<Player_JumpState>());
		FSM->AddState(PLAYER_STATE[PLAYER_ATTACK],	std::make_unique<Player_AttackState>());
		FSM->AddState(PLAYER_STATE[PLAYER_HURT],	std::make_unique<Player_HurtState>());
		FSM->AddState(PLAYER_STATE[PLAYER_DEATH],	std::make_unique<Player_DeathState>());

		// FSMに状態遷移条件を入る
		SetupTransitions();
		// 最初の状態を設定する
		FSM->ChangeState(PLAYER_STATE[PLAYER_IDLE]);

		// 必要なパラメータを初期化する
		SetHpMax(3.0f);
		ResetHpCurrent();
		SetMoveAccel(0.1f);
		SetAttackCollisionSize({ 4.0f,8.0f,2.0f });
		SetAttackInterval(80);

		// テクスチャを設定する
		pTex = std::make_unique<Texture>(pGfx->GetDevice(), L"asset\\texture\\Player.png");
	}
	void OnEnable(void) override {};
	void Update(void) override;
	void Draw(void) override;
	Keyboard* GetKbd(void) const			{ return pKbd; }
	ObjectPool* GetObjectPool(void) const	{ return pObjectPool; }
	void SetIsJump(bool state)				{ IsJump = state; }
	bool GetIsJump(void) const				{ return IsJump; }
	void DoMove(float ratio);
	void AttackCollide(float damage, float repel) override;
private:
	void SetupTransitions(void) override;
private:
	Keyboard* pKbd;
	ObjectPool* pObjectPool;
	std::unique_ptr<StateMachine<Player>> FSM;
	bool IsJump{ false };
};

/*------------------------------------------------------------------------------
   Player_IdleState
------------------------------------------------------------------------------*/
class Player_IdleState : public State<Player>
{
public:
	void OnEnter(Player* owner) override;
	void OnExit(Player* owner) override {};
	void Update(Player* owner) override;
	void Draw(Player* owner) override;
	std::string GetName() const override { return PLAYER_STATE[PLAYER_IDLE]; }
};

/*------------------------------------------------------------------------------
   Player_MoveState
------------------------------------------------------------------------------*/
class Player_MoveState : public State<Player>
{
public:
	void OnEnter(Player* owner) override;
	void OnExit(Player* owner) override {};
	void Update(Player* owner) override;
	void Draw(Player* owner) override;
	std::string GetName() const override { return PLAYER_STATE[PLAYER_MOVE]; }
};

/*------------------------------------------------------------------------------
   Player_JumpState
------------------------------------------------------------------------------*/
class Player_JumpState : public State<Player>
{
public:
	void OnEnter(Player* owner) override;
	void OnExit(Player* owner) override;
	void Update(Player* owner) override;
	void Draw(Player* owner) override;
	std::string GetName() const override { return PLAYER_STATE[PLAYER_JUMP]; }
};

/*------------------------------------------------------------------------------
   Player_AttackState
------------------------------------------------------------------------------*/
class Player_AttackState : public State<Player>
{
public:
	void OnEnter(Player* owner) override;
	void OnExit(Player* owner) override;
	void Update(Player* owner) override;
	void Draw(Player* owner) override;
	std::string GetName() const override { return PLAYER_STATE[PLAYER_ATTACK]; }
};

/*------------------------------------------------------------------------------
   Player_HurtState
------------------------------------------------------------------------------*/
class Player_HurtState : public State<Player>
{
public:
	void OnEnter(Player* owner) override;
	void OnExit(Player* owner) override;
	void Update(Player* owner) override;
	void Draw(Player* owner) override;
	std::string GetName() const override { return PLAYER_STATE[PLAYER_HURT]; }
};

/*------------------------------------------------------------------------------
   Player_DeathState
------------------------------------------------------------------------------*/
class Player_DeathState : public State<Player>
{
public:
	void OnEnter(Player* owner) override;
	void OnExit(Player* owner) override {};
	void Update(Player* owner) override;
	void Draw(Player* owner) override;
	std::string GetName() const override { return PLAYER_STATE[PLAYER_DEATH]; }
};

#endif