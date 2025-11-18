#include "EnemyTest.h"

void EnemyTest::Update(void)
{
	// 変更前の座標を格納
	PositionOld = Position;
	CheckIsInArea();
	CheckIsInAttackArea();

	// 状態遷移
	FSM->Update();

	// 重力
	if (!OnFloor) MoveVelocity.y -= GRAVITY;

	// 抵抗力
	MoveVelocity.x -= MoveVelocity.x * FORCE_RATE;
	MoveVelocity.z -= MoveVelocity.z * FORCE_RATE;

	// 移動
	Transform(MoveVelocity.x, MoveVelocity.y, MoveVelocity.z);

	// 攻撃範囲の更新
	if (!IsFlip) AttackPosition = { Position.x + CollisionSize.x / 2.0f, Position.y, Position.z };
	else AttackPosition = { Position.x - CollisionSize.x / 2.0f, Position.y, Position.z };

	// マップ要素との当たり判定
	MapItemCollide();
}

void EnemyTest::Draw(void)
{
	// 描画
	FSM->Draw();

#ifdef _DEBUG
	// 色んなコリジュンボックスのワイヤーフレーム
	// 赤色は自分のコリジュンボックス
	// シアンは攻撃のコリジョンスイッチがオフの時の攻撃のコリジュンボックス
	// 青色は攻撃のコリジョンスイッチがオンコの時の攻撃のコリジュンボックス
	// 緑色は敵をプレイヤーを検索する範囲のコリジュンボックス
	Collision::DrawBoxWireFrame(Position, CollisionSize, pGfx, pCamera, Colors::Red);
	Collision::DrawBoxWireFrame(Position, SearchArea, pGfx, pCamera, Colors::Green);
	if (OnAttackCollision) Collision::DrawBoxWireFrame(AttackPosition, AttackCollision, pGfx, pCamera, Colors::Blue);
	else Collision::DrawBoxWireFrame(AttackPosition, AttackCollision, pGfx, pCamera, Colors::Cyan);
#endif // _DEBUG
}

void EnemyTest::SetupTransitions(void)
{
	// 状態の遷移条件を増加する
	// ENEMY_IDLE → ENEMY_CHASE
	FSM->AddTransition(ENEMY_STATE[ENEMY_IDLE], ENEMY_STATE[ENEMY_CHASE], [](Character* owner) {
		auto enemyTest = static_cast<EnemyTest*>(owner);
		return enemyTest->IsInArea && !enemyTest->IsInAttackArea; // 判断の条件
		});

	// ENEMY_IDLE → ENEMY_ATTACK
	FSM->AddTransition(ENEMY_STATE[ENEMY_IDLE], ENEMY_STATE[ENEMY_ATTACK], [](Character* owner) {
		auto enemyTest = static_cast<EnemyTest*>(owner);
		return enemyTest->IsAttack;
		});

	// ENEMY_IDLE → ENEMY_HURT
	FSM->AddTransition(ENEMY_STATE[ENEMY_IDLE], ENEMY_STATE[ENEMY_HURT], [](Character* owner) {
		auto enemyTest = static_cast<EnemyTest*>(owner);
		return enemyTest->IsHurt;
		});

	// ENEMY_CHASE → ENEMY_IDLE
	FSM->AddTransition(ENEMY_STATE[ENEMY_CHASE], ENEMY_STATE[ENEMY_IDLE], [](Character* owner) {
		auto enemyTest = static_cast<EnemyTest*>(owner);
		return (!enemyTest->IsInArea) || (enemyTest->IsInAttackArea && enemyTest->AttackCountDown > 0);
		});

	// ENEMY_CHASE → ENEMY_ATTACK
	FSM->AddTransition(ENEMY_STATE[ENEMY_CHASE], ENEMY_STATE[ENEMY_ATTACK], [](Character* owner) {
		auto enemyTest = static_cast<EnemyTest*>(owner);
		return enemyTest->IsAttack;
		});

	// ENEMY_CHASE → ENEMY_HURT
	FSM->AddTransition(ENEMY_STATE[ENEMY_CHASE], ENEMY_STATE[ENEMY_HURT], [](Character* owner) {
		auto enemyTest = static_cast<EnemyTest*>(owner);
		return enemyTest->IsHurt;
		});

	// ENEMY_ATTACK → ENEMY_IDLE
	FSM->AddTransition(ENEMY_STATE[ENEMY_ATTACK], ENEMY_STATE[ENEMY_IDLE], [](Character* owner) {
		auto enemyTest = static_cast<EnemyTest*>(owner);
		return !enemyTest->IsAttack;
		});

	// ENEMY_ATTACK → ENEMY_HURT
	FSM->AddTransition(ENEMY_STATE[ENEMY_ATTACK], ENEMY_STATE[ENEMY_HURT], [](Character* owner) {
		auto enemyTest = static_cast<EnemyTest*>(owner);
		return enemyTest->IsHurt;
		});

	// ENEMY_HURT → ENEMY_IDLE
	FSM->AddTransition(ENEMY_STATE[ENEMY_HURT], ENEMY_STATE[ENEMY_IDLE], [](Character* owner) {
		auto enemyTest = static_cast<EnemyTest*>(owner);
		return !enemyTest->IsHurt && !enemyTest->IsDeath;
		});

	// ENEMY_HURT → ENEMY_DEATH
	FSM->AddTransition(ENEMY_STATE[ENEMY_HURT], ENEMY_STATE[ENEMY_DEATH], [](Character* owner) {
		auto enemyTest = static_cast<EnemyTest*>(owner);
		return enemyTest->IsDeath;
		});
}


/*------------------------------------------------------------------------------
   EnemyTest_IdleState
------------------------------------------------------------------------------*/
void EnemyTest_IdleState::OnEnter(EnemyTest* owner)
{
	// ポリゴンから開始時間を取って、アニメーションエラーを避ける
	StartCount = owner->GetPolygon()->PolygonGetCount();
	FrameNo = 1;			// フレームを1から計算
	FrameTotalCount = 8;	// アクションのフレームの総数
}

void EnemyTest_IdleState::Update(EnemyTest* owner)
{
	// フレーム更新
	if ((owner->GetPolygon()->PolygonGetCount() - StartCount) % 10 == 0) FrameNo++;
	if (FrameNo > FrameTotalCount) FrameNo = 1;

	owner->CheckIsFlip();		// 向いている方向の判断
	owner->CheckIsAttack();		// 攻撃するかどうかを判断
	owner->DoAttackCountDown();	// 攻撃をカウントダウン
}

void EnemyTest_IdleState::Draw(EnemyTest* owner)
{
	owner->GetPolygon()->PolygonRectDraw(owner->GetPosition(), owner->GetSize(), 13, 5, 1, FrameTotalCount, FrameNo, owner->GetTexture(), owner->GetIsFlip());
}


/*------------------------------------------------------------------------------
   EnemyTest_ChaseState
------------------------------------------------------------------------------*/
void EnemyTest_ChaseState::OnEnter(EnemyTest* owner)
{
	StartCount = owner->GetPolygon()->PolygonGetCount();
	FrameNo = 1;
	FrameTotalCount = 10;
}

void EnemyTest_ChaseState::Update(EnemyTest* owner)
{
	if ((owner->GetPolygon()->PolygonGetCount() - StartCount) % 10 == 0) FrameNo++;
	if (FrameNo > FrameTotalCount) FrameNo = 1;

	owner->CheckIsFlip();		// 向いている方向の判断
	owner->CheckIsAttack();		// 攻撃するかどうかを判断
	owner->DoChase();			// ターゲットを追いかける
	owner->DoAttackCountDown();	// 攻撃をカウントダウン
}

void EnemyTest_ChaseState::Draw(EnemyTest* owner)
{
	owner->GetPolygon()->PolygonRectDraw(owner->GetPosition(), owner->GetSize(), 13, 5, 14, FrameTotalCount, FrameNo, owner->GetTexture(), owner->GetIsFlip());
}


/*------------------------------------------------------------------------------
   EnemyTest_AttackState
------------------------------------------------------------------------------*/
void EnemyTest_AttackState::OnEnter(EnemyTest* owner)
{
	StartCount = owner->GetPolygon()->PolygonGetCount();
	FrameNo = 1;
	FrameTotalCount = 9;
}

void EnemyTest_AttackState::OnExit(EnemyTest* owner)
{
	owner->ResetAttackCountDown();			// 攻撃終わったら攻撃のカウンターをリセットする
	owner->SetAttackCollisionOnOff(false);	// もし攻撃の途中で攻撃されたら、こっちに攻撃フラグとコリジョンを閉じる
	owner->SetIsAttack(false);
}

void EnemyTest_AttackState::Update(EnemyTest* owner)
{
	if ((owner->GetPolygon()->PolygonGetCount() - StartCount) % 10 == 0) FrameNo++;

	// 攻撃コリジョンを開けるフレーム
	if (FrameNo == 6) owner->SetAttackCollisionOnOff(true);
	// 攻撃コリジョンを閉じるフレーム
	if (FrameNo == 8) owner->SetAttackCollisionOnOff(false);
	// 攻撃当たる判定
	if (owner->GetAttackCollisionOnOff()) owner->AttackCollide(-1.0f, 0.2f);

	// 終わったら攻撃フラグを閉じる
	if (FrameNo == FrameTotalCount) owner->SetIsAttack(false);
}

void EnemyTest_AttackState::Draw(EnemyTest* owner)
{
	owner->GetPolygon()->PolygonRectDraw(owner->GetPosition(), owner->GetSize(), 13, 5, 27, FrameTotalCount, FrameNo, owner->GetTexture(), owner->GetIsFlip());
}


/*------------------------------------------------------------------------------
   EnemyTest_HurtState
------------------------------------------------------------------------------*/
void EnemyTest_HurtState::OnEnter(EnemyTest* owner)
{
	StartCount = owner->GetPolygon()->PolygonGetCount();
	FrameNo = 1;
	FrameTotalCount = 5;
	owner->SetCollisionOnOff(false); // コリジュンを閉じる
}

void EnemyTest_HurtState::OnExit(EnemyTest* owner)
{
	owner->SetIsHurt(false); // DeathStateに遷移するかも、も一回IsHurtをリセットする
	owner->SetCollisionOnOff(true); // コリジュンを開ける
}

void EnemyTest_HurtState::Update(EnemyTest* owner)
{
	if ((owner->GetPolygon()->PolygonGetCount() - StartCount) % 10 == 0) FrameNo++;

	// 攻撃をカウントダウン
	owner->DoAttackCountDown();

	if (FrameNo == FrameTotalCount)
	{
		// もし体力がゼロたら、死ぬ状態で遷移
		if (owner->GetHpCurrent() == 0)	owner->SetIsDeath(true);
		// 終わったら攻撃されたフラグを閉じる
		else owner->SetIsHurt(false);
	}
}

void EnemyTest_HurtState::Draw(EnemyTest* owner)
{
	owner->GetPolygon()->PolygonRectDraw(owner->GetPosition(), owner->GetSize(), 13, 5, 40, FrameTotalCount, FrameNo, owner->GetTexture(), owner->GetIsFlip());
}


/*------------------------------------------------------------------------------
   EnemyTest_DeathState
------------------------------------------------------------------------------*/
void EnemyTest_DeathState::OnEnter(EnemyTest* owner)
{
	StartCount = owner->GetPolygon()->PolygonGetCount();
	FrameNo = 1;
	FrameTotalCount = 13;
}

void EnemyTest_DeathState::Update(EnemyTest* owner)
{
	if ((owner->GetPolygon()->PolygonGetCount() - StartCount) % 10 == 0) FrameNo++;

	// 終わったら使用終わるをセットする
	if (FrameNo == FrameTotalCount) owner->Deactivate();
}

void EnemyTest_DeathState::Draw(EnemyTest* owner)
{
	owner->GetPolygon()->PolygonRectDraw(owner->GetPosition(), owner->GetSize(), 13, 5, 53, FrameTotalCount, FrameNo, owner->GetTexture(), owner->GetIsFlip());
}