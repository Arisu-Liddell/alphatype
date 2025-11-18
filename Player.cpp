#include "Player.h"
#include "EnemyTemplate.h"
#include "EnemyTest.h"

void Player::Update(void)
{
	// 変更前の座標を格納
	PositionOld = Position;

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
	if (!IsFlip) AttackPosition = { Position.x + CollisionSize.x / 1.5f, Position.y, Position.z };
	else AttackPosition = { Position.x - CollisionSize.x / 1.5f, Position.y, Position.z };

	// マップ要素との当たり判定
	MapItemCollide();
}

void Player::Draw(void)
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
	if(OnAttackCollision) Collision::DrawBoxWireFrame(AttackPosition, AttackCollision, pGfx, pCamera, Colors::Blue);
	else Collision::DrawBoxWireFrame(AttackPosition, AttackCollision, pGfx, pCamera, Colors::Cyan);
#endif // _DEBUG
}

void Player::DoMove(float ratio)
{
	if (GetKbd()->KeyIsPressed(KK_A) || GetKbd()->KeyIsPressed(KK_D) ||
		GetKbd()->KeyIsPressed(KK_W) || GetKbd()->KeyIsPressed(KK_S))
	{
		float dx = 0.0f, dz = 0.0f;
		if (GetKbd()->KeyIsPressed(KK_A)) dx--;
		if (GetKbd()->KeyIsPressed(KK_D)) dx++;
		if (GetKbd()->KeyIsPressed(KK_W)) dz++;
		if (GetKbd()->KeyIsPressed(KK_S)) dz--;
		float angel = atan2f(dx, dz);
		SetMoveVelocity(sinf(angel) * GetMoveAccel() * ratio, 0.0f, cosf(angel) * GetMoveAccel() * ratio);
	}
}

void Player::AttackCollide(float damage, float repel)
{
	// プレイヤーを攻撃できる全ての敵を探す
	std::vector<EnemyTest*> enemyTest = GetObjectPool()->GetObjectsByTag<EnemyTest>(character_Enemy_Test);

	// 全ての敵を整理する
	std::vector<EnemyTemplate*> enemies;
	enemies.reserve(enemyTest.size());
	enemies.insert(enemies.end(), enemyTest.begin(), enemyTest.end());

	for (auto e : enemies)
	{
		if (!e->GetIsHurt() && !e->GetIsDeath() && e->GetCollisionOnOff())
		{
			bool isHit = Collision::CheckBoxCollider(GetAttackPosition(), GetAttackCollisionSize(), e->GetPosition(), e->GetCollisionSize());

			if (isHit)
			{
				e->SetIsHurt(true);	// 攻撃された状態に遷移
				e->HpCurrentCalculate(damage); // 体力計算
				e->SetMoveVelocity(IsFlip ? -repel : repel, 0.0f, 0.0f); // 撃退する
			}
		}
	}
}

void Player::SetupTransitions(void)
{
	// 状態の遷移条件を増加する
	// PLAYER_IDLE → PLAYER_MOVE
	FSM->AddTransition(PLAYER_STATE[PLAYER_IDLE], PLAYER_STATE[PLAYER_MOVE], [](Character* owner) {
		auto player = static_cast<Player*>(owner);	// 入った対象をPlayerになる
		return player->pKbd->KeyIsPressed(KK_A) || player->pKbd->KeyIsPressed(KK_D) || player->pKbd->KeyIsPressed(KK_W) || player->pKbd->KeyIsPressed(KK_S); // 判断の条件
		});

	// PLAYER_IDLE → PLAYER_JUMP
	FSM->AddTransition(PLAYER_STATE[PLAYER_IDLE], PLAYER_STATE[PLAYER_JUMP], [](Character* owner) {
		auto player = static_cast<Player*>(owner);
		return player->IsJump && player->OnFloor;
		});

	// PLAYER_IDLE → PLAYER_ATTACK
	FSM->AddTransition(PLAYER_STATE[PLAYER_IDLE], PLAYER_STATE[PLAYER_ATTACK], [](Character* owner) {
		auto player = static_cast<Player*>(owner);
		return player->IsAttack;
		});

	// PLAYER_IDLE → PLAYER_HURT
	FSM->AddTransition(PLAYER_STATE[PLAYER_IDLE], PLAYER_STATE[PLAYER_HURT], [](Character* owner) {
		auto player = static_cast<Player*>(owner);
		return player->IsHurt;
		});

	// PLAYER_MOVE → PLAYER_IDLE
	FSM->AddTransition(PLAYER_STATE[PLAYER_MOVE], PLAYER_STATE[PLAYER_IDLE], [](Character* owner) {
		auto player = static_cast<Player*>(owner);
		return !player->pKbd->KeyIsPressed(KK_A) && !player->pKbd->KeyIsPressed(KK_D) && !player->pKbd->KeyIsPressed(KK_W) && !player->pKbd->KeyIsPressed(KK_S);
		});

	// PLAYER_MOVE → PLAYER_JUMP
	FSM->AddTransition(PLAYER_STATE[PLAYER_MOVE], PLAYER_STATE[PLAYER_JUMP], [](Character* owner) {
		auto player = static_cast<Player*>(owner);
		return player->IsJump && player->OnFloor;
		});

	// PLAYER_MOVE → PLAYER_ATTACK
	FSM->AddTransition(PLAYER_STATE[PLAYER_MOVE], PLAYER_STATE[PLAYER_ATTACK], [](Character* owner) {
		auto player = static_cast<Player*>(owner);
		return player->IsAttack;
		});

	// PLAYER_MOVE → PLAYER_HURT
	FSM->AddTransition(PLAYER_STATE[PLAYER_MOVE], PLAYER_STATE[PLAYER_HURT], [](Character* owner) {
		auto player = static_cast<Player*>(owner);
		return player->IsHurt;
		});

	// PLAYER_JUMP → PLAYER_IDLE
	FSM->AddTransition(PLAYER_STATE[PLAYER_JUMP], PLAYER_STATE[PLAYER_IDLE], [](Character* owner) {
		auto player = static_cast<Player*>(owner);
		return player->FSM->IsInState(PLAYER_STATE[PLAYER_JUMP]) && player->OnFloor;
		});

	// PLAYER_ATTACK → PLAYER_IDLE
	FSM->AddTransition(PLAYER_STATE[PLAYER_ATTACK], PLAYER_STATE[PLAYER_IDLE], [](Character* owner) {
		auto player = static_cast<Player*>(owner);
		return !player->IsAttack;
		});

	// PLAYER_ATTACK → PLAYER_HURT
	FSM->AddTransition(PLAYER_STATE[PLAYER_ATTACK], PLAYER_STATE[PLAYER_HURT], [](Character* owner) {
		auto player = static_cast<Player*>(owner);
		return player->IsHurt;
		});

	// PLAYER_HURT → PLAYER_IDLE
	FSM->AddTransition(PLAYER_STATE[PLAYER_HURT], PLAYER_STATE[PLAYER_IDLE], [](Character* owner) {
		auto player = static_cast<Player*>(owner);
		return !player->IsHurt && !player->IsDeath;
		});

	// PLAYER_HURT → PLAYER_DEATH
	FSM->AddTransition(PLAYER_STATE[PLAYER_HURT], PLAYER_STATE[PLAYER_DEATH], [](Character* owner) {
		auto player = static_cast<Player*>(owner);
		return player->IsDeath;
		});
}


/*------------------------------------------------------------------------------
   Player_IdleState関数
------------------------------------------------------------------------------*/
void Player_IdleState::OnEnter(Player* owner)
{
	// ポリゴンから開始時間を取って、アニメーションエラーを避ける
	StartCount = owner->GetPolygon()->PolygonGetCount();
	FrameNo = 1;			// フレームを1から計算
	FrameTotalCount = 2;	// アクションのフレームの総数
}

void Player_IdleState::Update(Player* owner)
{
	// フレーム更新
	if ((owner->GetPolygon()->PolygonGetCount() - StartCount) % 10 == 0) FrameNo++;
	if (FrameNo > FrameTotalCount) FrameNo = 1; // 繰り返すのアクションはフレームを1からリセット

	if (owner->GetKbd()->KeyIsTriggered(KK_SPACE))	owner->SetIsJump(true);
	if (owner->GetKbd()->KeyIsTriggered(KK_J))		owner->SetIsAttack(true);

	owner->DoAttackCountDown();	// 攻撃をカウントダウン
}

void Player_IdleState::Draw(Player* owner)
{
	owner->GetPolygon()->PolygonRectDraw(owner->GetPosition(), owner->GetSize(), 8, 9, 1, FrameTotalCount, FrameNo, owner->GetTexture(), owner->GetIsFlip());
}


/*------------------------------------------------------------------------------
   Player_MoveState関数
------------------------------------------------------------------------------*/
void Player_MoveState::OnEnter(Player* owner)
{
	StartCount = owner->GetPolygon()->PolygonGetCount();
	FrameNo = 1;
	FrameTotalCount = 4;
}

void Player_MoveState::Update(Player* owner)
{
	if ((owner->GetPolygon()->PolygonGetCount() - StartCount) % 10 == 0) FrameNo++;
	if (FrameNo > FrameTotalCount) FrameNo = 1;

	// 移動
	owner->DoMove(1.0f);

	// 方向判断
	if (owner->GetKbd()->KeyIsPressed(KK_A)) owner->SetIsFlip(true);
	if (owner->GetKbd()->KeyIsPressed(KK_D)) owner->SetIsFlip(false);

	// 遷移判断
	if (owner->GetKbd()->KeyIsTriggered(KK_SPACE))	owner->SetIsJump(true);
	if (owner->GetKbd()->KeyIsTriggered(KK_J))	owner->SetIsAttack(true);

	// 攻撃をカウントダウン
	owner->DoAttackCountDown();
}

void Player_MoveState::Draw(Player* owner)
{
	owner->GetPolygon()->PolygonRectDraw(owner->GetPosition(), owner->GetSize(), 8, 9, 25, FrameTotalCount, FrameNo, owner->GetTexture(), owner->GetIsFlip());
}


/*------------------------------------------------------------------------------
   Player_JumpState関数
------------------------------------------------------------------------------*/
void Player_JumpState::OnEnter(Player* owner)
{
	StartCount = owner->GetPolygon()->PolygonGetCount();
	FrameNo = 1;
	FrameTotalCount = 4;

	owner->SetMoveVelocity(0.0f, owner->GetMoveAccel() * 20, 0.0f);
}

void Player_JumpState::OnExit(Player* owner)
{
	owner->SetIsJump(false);
}

void Player_JumpState::Update(Player* owner)
{
	if(FrameNo < FrameTotalCount)
		if ((owner->GetPolygon()->PolygonGetCount() - StartCount) % 10 == 0) FrameNo++;

	// 移動
	owner->DoMove(0.5f);

	// 方向判断
	if (owner->GetKbd()->KeyIsPressed(KK_A)) owner->SetIsFlip(true);
	if (owner->GetKbd()->KeyIsPressed(KK_D)) owner->SetIsFlip(false);

	// 攻撃をカウントダウン
	owner->DoAttackCountDown();
}

void Player_JumpState::Draw(Player* owner)
{
	owner->GetPolygon()->PolygonRectDraw(owner->GetPosition(), owner->GetSize(), 8, 9, 41, FrameTotalCount, FrameNo, owner->GetTexture(), owner->GetIsFlip());
}


/*------------------------------------------------------------------------------
   Player_AttackState関数
------------------------------------------------------------------------------*/
void Player_AttackState::OnEnter(Player* owner)
{
	StartCount = owner->GetPolygon()->PolygonGetCount();
	FrameNo = 1;
	FrameTotalCount = 8;
}

void Player_AttackState::OnExit(Player* owner)
{
	owner->ResetAttackCountDown();			// 攻撃終わったら攻撃のカウンターをリセットする
	owner->SetAttackCollisionOnOff(false);	// もし攻撃の途中で攻撃されたら、こっちに攻撃フラグとコリジョンを閉じる
	owner->SetIsAttack(false);
}

void Player_AttackState::Update(Player* owner)
{
	if (FrameNo < FrameTotalCount)	if ((owner->GetPolygon()->PolygonGetCount() - StartCount) % 5 == 0) FrameNo++;

	// 攻撃コリジョンを開けるフレーム
	if (FrameNo == 5) owner->SetAttackCollisionOnOff(true);
	// 攻撃コリジョンを閉じるフレーム
	if (FrameNo == 6) owner->SetAttackCollisionOnOff(false);
	// 攻撃当たる判定
	if (owner->GetAttackCollisionOnOff()) owner->AttackCollide(-1.0f, 0.2f);

	// 移動
	owner->DoMove(0.2f);

	// 終わったら攻撃フラグを閉じる
	if (FrameNo == FrameTotalCount) owner->SetIsAttack(false);
}

void Player_AttackState::Draw(Player* owner)
{
	owner->GetPolygon()->PolygonRectDraw(owner->GetPosition(), owner->GetSize(), 8, 9, 65, FrameTotalCount, FrameNo, owner->GetTexture(), owner->GetIsFlip());
}


/*------------------------------------------------------------------------------
   Player_HurtState
------------------------------------------------------------------------------*/
void Player_HurtState::OnEnter(Player* owner)
{
	StartCount = owner->GetPolygon()->PolygonGetCount();
	FrameNo = 1;
	FrameTotalCount = 4;
	owner->SetCollisionOnOff(false); // コリジュンを閉じる
}

void Player_HurtState::OnExit(Player* owner)
{
	owner->SetIsHurt(false); // DeathStateに遷移するかも、も一回IsHurtをリセットする
	owner->SetCollisionOnOff(true); // コリジュンを開ける
}

void Player_HurtState::Update(Player* owner)
{
	if (FrameNo < FrameTotalCount)	if ((owner->GetPolygon()->PolygonGetCount() - StartCount) % 10 == 0) FrameNo++;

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

void Player_HurtState::Draw(Player* owner)
{
	owner->GetPolygon()->PolygonRectDraw(owner->GetPosition(), owner->GetSize(), 8, 9, 57, FrameTotalCount, FrameNo, owner->GetTexture(), owner->GetIsFlip());
}


/*------------------------------------------------------------------------------
   Player_DeathState
------------------------------------------------------------------------------*/
void Player_DeathState::OnEnter(Player* owner)
{
	StartCount = owner->GetPolygon()->PolygonGetCount();
	FrameNo = 1;
	FrameTotalCount = 5;
}

void Player_DeathState::Update(Player* owner)
{
	if ((owner->GetPolygon()->PolygonGetCount() - StartCount) % 10 == 0) FrameNo++;

	// 終わったら何がする…
	//if (FrameNo == FrameTotalCount) owner->Deactivate();
}

void Player_DeathState::Draw(Player* owner)
{
	owner->GetPolygon()->PolygonRectDraw(owner->GetPosition(), owner->GetSize(), 8, 9, 60, FrameTotalCount, FrameNo, owner->GetTexture(), owner->GetIsFlip());
}
