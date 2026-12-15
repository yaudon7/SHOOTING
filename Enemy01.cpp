#include "Enemy01.h"
#include "Engine/Model.h"
#include <Windows.h>
#include <list>
#include "Player.h"
#include "Explosion.h"
#include "EnemyBullet.h"

Enemy01::Enemy01(GameObject* parent)
	:GameObject(parent,"Enemy01"),
	hModel_(-1),
	hitModel_(-1),
	pPlayer_(nullptr),
	eBullet_(nullptr),
	speed_(0.0f),
	isShooting_(false),
	attackTimer_(0.0f),
	currentState_(EnemyState::APPROACH),
	health_(0),
	roundsLeft_(0),
	hitTimer_(0.0f)
{
}

Enemy01::~Enemy01()
{
	Release();
}

void Enemy01::Initialize()
{
	hModel_ = Model::Load("Enemy.fbx");
	assert(hModel_ >= 0);
	hitModel_ = Model::Load("EnemyHit.fbx");
	assert(hitModel_ >= 0);

	transform_.position_ = { 0.0f,-2.0f,40.0f };
	speed_ = 5.0f;
	attackTimer_ = 0.0f;
	hitTimer_ = 0.0f;
	health_ = 3;
	roundsLeft_ = 3;
}

void Enemy01::Update()
{
	float dt = 1.0f / 60.0f;

	switch (currentState_)
	{
	case EnemyState::APPROACH:
		UpdateApproach(dt);
		break;
	case EnemyState::ATTACK:
		UpdateAttack(dt);
		break;
	case EnemyState::RETREAT:
		UpdateRetreat(dt);
		break;
	case EnemyState::DEAD:
		UpdateDead();
		break;
	default:
		break;
	}

	CollisionPlayerBullet();

	if (hitTimer_ > 0.0f)
	{
		hitTimer_ -= dt;
		if (hitTimer_ < 0.0f)
		{
			hitTimer_ = 0.0f;
		}
	}
}

void Enemy01::Draw()
{
	int drawModel = hModel_;

	if (hitTimer_ > 0.0f)
	{
		drawModel = hitModel_;
	}

	Model::SetTransform(drawModel, transform_);
	Model::Draw(drawModel);
}

void Enemy01::Release()
{
	if (hModel_ >= 0)
	{
		Model::Release(hModel_);
		hModel_ = -1;
	}
}

void Enemy01::UpdateApproach(float dt)
{
	// Playerの位置を取得
	if (pPlayer_ == nullptr)
	{
		// 親（TestScene）の子を取得
		std::list<GameObject*>* children = GetParent()->GetChildList();
		for (auto it = children->begin(); it != children->end(); ++it)
		{
			GameObject* obj = *it;
			if (obj == nullptr || obj->IsDead())
				continue;
			// Player以外は無視
			if (obj->GetObjectName() != "Player")
				continue;
			pPlayer_ = static_cast<Player*>(obj);
			break;
		}
	}
	//------------------------------------------------------
	//移動処理
	//------------------------------------------------------
	if (pPlayer_ != nullptr)
	{
		XMFLOAT3 playerPosition = pPlayer_->GetWorldPosition();

		// Playerの方向を向く
		XMFLOAT3 direction = {
			playerPosition.x - transform_.position_.x,
			playerPosition.y - transform_.position_.y,
			playerPosition.z - transform_.position_.z
		};

		// 正規化
		XMVECTOR dirVector = XMLoadFloat3(&direction);
		//距離が0より大きい場合のみ正規化する
		float length = XMVectorGetX(XMVector3Length(dirVector));
		if (length > 0.01f)
		{
			dirVector = XMVector3Normalize(dirVector);
			XMStoreFloat3(&direction, dirVector);
		}

		// Playerとの距離が一定以上離れている場合のみ移動する
		if (playerPosition.z - transform_.position_.z < -40.0f)
		{
			// 回転角度を計算
			float angleY = atan2f(direction.x, direction.z) * 180.0f / XM_PI;
			transform_.rotate_.y = angleY;

			//Playerの方向に移動
			transform_.position_.x += speed_ * direction.x * dt;
			transform_.position_.y += speed_ * direction.y * dt;
			transform_.position_.z += speed_ * direction.z * dt;
		}
		else
		{
			//Playerとの距離が最大限近づいたら攻撃開始
			roundsLeft_ = 3; // 攻撃前に残弾数をリセット
			ChangeState(EnemyState::ATTACK);
		}
	}
}

void Enemy01::UpdateAttack(float dt)
{
	if (pPlayer_ != nullptr) {
		XMFLOAT3 playerPosition = pPlayer_->GetWorldPosition();

		// Playerの方向を向く
		XMFLOAT3 direction = {
			playerPosition.x - transform_.position_.x,
			playerPosition.y - transform_.position_.y,
			playerPosition.z - transform_.position_.z
		};

		// 正規化
		XMVECTOR dirVector = XMLoadFloat3(&direction);
		//距離が0より大きい場合のみ正規化する
		float length = XMVectorGetX(XMVector3Length(dirVector));
		if (length > 0.01f)
		{
			dirVector = XMVector3Normalize(dirVector);
			XMStoreFloat3(&direction, dirVector);

		}
		if (isShooting_)
		{
			//弾を撃つ
			EnemyBullet* eBullet = Instantiate<EnemyBullet>(this);
			eBullet->SetDirection(direction);
			roundsLeft_--;
			isShooting_ = false;
		}
	}

	// 攻撃タイマーを更新
	attackTimer_ += 1.0f / 60.0f;

	if (attackTimer_ >= 0.2f && roundsLeft_ != 0)
	{
		isShooting_ = true;
		attackTimer_ = 0.0f;
	}

	// 残弾数が0になったら退避状態に移行
	if(roundsLeft_ <= 0)
	{
		ChangeState(EnemyState::RETREAT);
	}
}

void Enemy01::UpdateRetreat(float dt)
{
	transform_.position_.z += speed_ * dt;

	// 退避状態では、一定の距離まで後退したら接近状態に戻る
	if (transform_.position_.z > 50.0f)
	{
		ChangeState(EnemyState::APPROACH);
	}
}

void Enemy01::UpdateDead()
{
	// 親であるTestSceneの子として爆発を生成
	Explosion* explosion = Instantiate<Explosion>(GetParent());

	// 敵がいた位置を爆発に渡す
	explosion->SetWorldPosition(GetWorldPosition());

	// 敵を削除対象にする
	KillMe();
}

void Enemy01::CollisionPlayerBullet()
{
	// 親（TestScene）の子を取得
	std::list<GameObject*>* children = GetParent()->GetChildList();

	for (auto it = children->begin(); it != children->end(); ++it)
	{
		GameObject* obj = *it;

		if (obj == nullptr || obj->IsDead())
			continue;

		// Player以外は無視
		if (obj->GetObjectName() != "Player")
			continue;

		// Playerの子（弾）を取得
		std::list<GameObject*>* playerChildren = obj->GetChildList();

		for (auto bulletIt = playerChildren->begin();
			bulletIt != playerChildren->end(); ++bulletIt)
		{
			GameObject* bullet = *bulletIt;

			if (bullet == nullptr || bullet->IsDead())
				continue;

			if (bullet->GetObjectName() != "PlayerBullet")
				continue;

			if (IsHitDistance(bullet, 1.5f))
			{
				health_--;
				bullet->KillMe();
				hitTimer_ = 0.1f; // 被弾時のタイマーをリセット
				if (health_ <= 0)
				{
					ChangeState(EnemyState::DEAD);
				}
				return;
			}
		}
	}
}
