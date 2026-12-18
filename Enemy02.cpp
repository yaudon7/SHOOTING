#include "Enemy02.h"
#include "Engine/Model.h"

Enemy02::Enemy02(GameObject* parent)
	:GameObject(parent, "Enemy02"),
	hModel_(-1),
	hitModel_(-1),
	pPlayer_(nullptr),
	speed_(0.0f),
	isShooting_(false),
	attackTimer_(0.0f),
	currentState_(EnemyState::APPROACH),
	health_(0),
	roundsLeft_(0),
	hitTimer_(0.0f),
	moveTimer_(0.0f),
	moveDirection_(1)
{
}

Enemy02::~Enemy02()
{
	Release();
}

void Enemy02::Initialize()
{
	hModel_ = Model::Load("Enemy02.fbx");
	assert(hModel_ >= 0);
	hitModel_ = Model::Load("EnemyHit.fbx");
	assert(hitModel_ >= 0);

	transform_.scale_ = { 0.5f, 0.5f, 0.5f };

	speed_ = 3.0f;
	health_ = 3;
	roundsLeft_ = 1;
}

void Enemy02::Update()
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

void Enemy02::Draw()
{
	int drawModel = hModel_;

	if (hitTimer_ > 0.0f)
	{
		drawModel = hitModel_;
	}

	Model::SetTransform(drawModel, transform_);
	Model::Draw(drawModel);
}

void Enemy02::Release()
{
	if (hModel_ >= 0)
	{
		Model::Release(hModel_);
		hModel_ = -1;
	}
}

void Enemy02::UpdateApproach(float dt)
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

	moveTimer_ += dt;
	attackTimer_ += dt;
	// 一定時間ごとに移動方向を切り替える
	if (moveTimer_ >= 2.0f)
	{
		moveDirection_ *= -1; // 移動方向を反転
		moveTimer_ = 0.0f;    // タイマーをリセット
	}

	transform_.position_.x += speed_ * moveDirection_ * dt;

	//attackTimer_が一定時間経過したら攻撃状態に移行
	if (attackTimer_ >= 3.0f)
	{
		ChangeState(EnemyState::ATTACK);
		attackTimer_ = 0.0f; // タイマーをリセット

		isShooting_ = true; // 攻撃開始
	}
}

void Enemy02::UpdateAttack(float dt)
{
	if (pPlayer_ != nullptr) {
		XMFLOAT3 playerPosition = pPlayer_->GetWorldPosition();
		XMFLOAT3 enemyPosition = GetWorldPosition();

		// Playerの方向を向く
		XMFLOAT3 direction = {
			playerPosition.x - enemyPosition.x,
			playerPosition.y - enemyPosition.y,
			playerPosition.z - enemyPosition.z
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

		// 弾を撃つ
		if (isShooting_)
		{

			//弾を撃つ
			EnemyBullet* eBullet = Instantiate<EnemyBullet>(GetParent());
			eBullet->SetSpawnPosition(GetWorldPosition());
			eBullet->SetDirection(direction);
			roundsLeft_--;
			isShooting_ = false;
		}

	}


	//弾切れ
	if (roundsLeft_ <= 0)
	{
		ChangeState(EnemyState::APPROACH);
		roundsLeft_ = 1; // 攻撃前に残弾数をリセット
	}
}

void Enemy02::UpdateDead()
{
	// 親であるTestSceneの子として爆発を生成
	//Explosion* explosion = Instantiate<Explosion>(GetParent());

	// 敵がいた位置を爆発に渡す
	//explosion->SetWorldPosition(GetWorldPosition());

	// 敵を削除対象にする
	KillMe();
}

void Enemy02::CollisionPlayerBullet()
{
	// 親（TestScene）の子を取得
	std::list<GameObject*>* children = GetParent()->GetChildList();

	for (auto it = children->begin(); it != children->end(); ++it)
	{
		GameObject* obj = *it;

		if (obj == nullptr || obj->IsDead())
			continue;

		// PlayerBullet以外は無視
		if (obj->GetObjectName() != "PlayerBullet")
			continue;

		if (IsHitDistance(obj, 1.5f))
		{
			health_--;
			obj->KillMe();
			hitTimer_ = 0.1f; // 被弾時のタイマーをリセット
			if (health_ <= 0)
			{
				ChangeState(EnemyState::DEAD);
			}
			return;
		}
	}
}

