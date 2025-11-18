#ifndef CHARACTER_H
#define CHARACTER_H

#include "ObjectPool.h"
#include "Object.h"
#include "Collision.h"
#include "FSM.h"

// キャラクタークラス、オブジェクトから継承する
class Character : public Object
{
// 生成位置、サイズ、コリジュンサイズ、コリジュンスイッチ、オブジェクトプール
public:
	Character(Graphics* gfx, Sprite::Polygon* polygon, Model* model, Camera* camera, Item_Array_tag tag, XMFLOAT3 position, XMFLOAT3 size, XMFLOAT3 collisionSize, 
		bool onCollision, ObjectPool* objectPool)
		:
		Object(gfx, polygon, model, camera, tag),
		pObjectPool(objectPool)
	{
		SetPosition(position);
		SetSize(size);
		SetCollisionSize(collisionSize);
		SetCollisionOnOff(onCollision);
	}
	virtual void OnEnable(void) override = 0;	// 再起動の時を1回やる
	virtual void Update(void) override = 0;		// 更新処理
	virtual void Draw(void) override = 0;		// 描画処理
	void HpCurrentCalculate(float hpOffset)				{ HpCurrent += hpOffset; if (HpCurrent < 0) HpCurrent = 0; }		// 今の体力の計算
	float GetHpCurrent(void) const						{ return HpCurrent; }												// 今の体力をゲット
	void SetMoveVelocity(float X, float Y, float Z)		{ MoveVelocity.x += X; MoveVelocity.y += Y; MoveVelocity.z += Z; }	// 移動値をセット
	void SetMoveAccel(float accel)						{ MoveAccel = accel; }			// 移動加速値をセット
	float GetMoveAccel(void) const						{ return MoveAccel; }			// 移動加速値をゲット
	void SetAttackPosition(XMFLOAT3 position)			{ AttackPosition = position; }	// 攻撃の位置をセット
	XMFLOAT3 GetAttackPosition(void) const				{ return AttackPosition; }		// 攻撃の位置をゲット
	void SetAttackCollisionSize(XMFLOAT3 size)			{ AttackCollision = size; }		// 攻撃のコリジョンをセット
	XMFLOAT3 GetAttackCollisionSize(void) const			{ return AttackCollision; }		// 攻撃のコリジョンをゲット
	void SetAttackCollisionOnOff(bool OnOff)			{ OnAttackCollision = OnOff; }	// 攻撃間隔カウントダウンをセット
	bool GetAttackCollisionOnOff(void) const			{ return OnAttackCollision; }	// 攻撃間隔カウントダウンをゲット
	void ResetAttackCountDown(void)						{ AttackCountDown = AttackInterval; }			// 攻撃のコリジョンをリセット
	void DoAttackCountDown(void)						{ if (AttackCountDown > 0) AttackCountDown--; }	// 攻撃をカウントダウン
	void SetIsFlip(bool isFlip)							{ IsFlip = isFlip;}		// 向いている方向をセット
	bool GetIsFlip(void) const							{ return IsFlip; }		// 向いている方向をゲット
	void SetIsAttack(bool state)						{ IsAttack = state; }	// 攻撃状態をセット
	bool GetIsAttack(void) const						{ return IsAttack; }	// 攻撃状態をゲット
	void SetIsHurt(bool state)							{ IsHurt = state; }		// 攻撃された状態をセット
	bool GetIsHurt(void) const							{ return IsHurt; }		// 攻撃された状態をゲット
	void SetIsDeath(bool state)							{ IsDeath = state; }	// 死亡状態をセット
	bool GetIsDeath(void) const							{ return IsDeath; }		// 死亡状態をゲット
	virtual void AttackCollide(float damage, float repel) = 0;					// 攻撃コリジョンの仮想関数
protected:
	virtual void SetupTransitions(void) = 0;	// 状態遷移条件
	virtual void MapItemCollide(void);			// マップオブジェクトとのコリジョン
	void SetHpMax(float hp)				{ HpMax = hp; }					// 最大体力をセット
	void ResetHpCurrent(void)			{ HpCurrent = HpMax; }			// 今の体力をリセット
	void SetAttackInterval(int count)	{ AttackInterval = count; }		// 攻撃間隔をセット
	int GetAttackInterval(void) const	{ return AttackInterval; }		// 攻撃間隔をゲット
	void SetAttackCountDown(int count)	{ AttackCountDown = count; }	// 攻撃間隔カウントダウンをセット
	int GetAttackCountDown(void) const	{ return AttackCountDown; }		// 攻撃間隔カウントダウンをゲット
private:
	ObjectPool* pObjectPool;
protected:
	static constexpr float GRAVITY = 0.1f;		// 重力
	static constexpr float 	FORCE_RATE = 0.1f;	// 摩擦力
	float HpMax{ 0.0f };						// 最大体力
	float HpCurrent{ 0.0f };					// 今の体力
	XMFLOAT3 PositionOld{ Position };			// 1フレーム前の座標
	float MoveAccel{ 0.0f };					// 移動加速値
	XMFLOAT3 MoveVelocity{ 0.0f,0.0f,0.0f };	// 移動値
	XMFLOAT3 AttackPosition{ 0.0f,0.0f,0.0f };	// 攻撃の位置
	XMFLOAT3 AttackCollision{ 0.0f,0.0f,0.0f };	// 攻撃のコリジョン
	int AttackInterval{ 0 };					// 攻撃間隔
	int AttackCountDown{ 0 };					// 攻撃間隔カウントダウン
	bool OnAttackCollision{ false };			// 攻撃のコリジョンスイッチ
	bool IsFlip{ false };						// 向いている方向の反転の判断、右は正方向
	bool OnFloor{ false };						// 地面に乗っているかどうかの判断
	bool IsAttack{ false };						// 攻撃状態の判断
	bool IsHurt{ false };						// 攻撃された状態の判断
	bool IsDeath{ false };						// 死亡状態の判断
};

#endif