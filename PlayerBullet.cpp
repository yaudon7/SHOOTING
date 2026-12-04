#include "PlayerBullet.h"
#include "Engine/Model.h"
#include "Engine/Input.h"
#include <list>

PlayerBullet::PlayerBullet(GameObject* parent)
	:GameObject(parent, "PlayerBullet"),
	hModel_(-1),
	speed_(0.0f),
	shootDirection_(0.0f, 0.0f, 0.0f)
{
}

PlayerBullet::~PlayerBullet()
{
	Release();
}

void PlayerBullet::Initialize()
{
	hModel_ = Model::Load("PlayerBullet.fbx");
	assert(hModel_ >= 0);

	transform_.scale_ = { 0.4f, 0.4f, 0.4f };

	speed_ = 0.5f;

	// 当たり判定を追加
	Collider* collider = new SphereCollider({ 0, 0, 0 }, 0.5f);
	AddCollider(collider);
}
void PlayerBullet::Update()
{
	//--------------------------------------------------------------------------
	//PlayerBulletとEnemyBulletの当たり判定
	//--------------------------------------------------------------------------
      //TitleSceneの子を取得
	std::list<GameObject*>* children = GetParent()->GetParent()->GetChildList();

	for (auto it = children->begin(); it != children->end();it++)
	{
		GameObject* obj = *it;

		if (obj == nullptr || obj->IsDead())
			continue;

		if (obj->GetObjectName() != "Enemy01")
			continue;

		  //Enemy01の子を取得
		std::list<GameObject*>* enemyChildren = obj->GetChildList();

		for (auto eBulletIt = enemyChildren->begin();eBulletIt != enemyChildren->end();eBulletIt++)
		{
			GameObject* eBullet = *eBulletIt;

			if (eBullet == nullptr || eBullet->IsDead())
				continue;

			if (eBullet->GetObjectName() != "EnemyBullet")
				continue;

			if (IsHitDistance(eBullet, 1.0f))
			{
				KillMe();
				eBullet->KillMe();
				return;
			}
		}
	}
	//--------------------------------------------------
	//移動処理
	//--------------------------------------------------
	transform_.position_.x += shootDirection_.x * speed_;
	transform_.position_.y += shootDirection_.y * speed_;
	transform_.position_.z += shootDirection_.z * speed_;
	//-----------------------------------
	//削除処理
	//-----------------------------------
	if (transform_.position_.z < -100.0f)
	{
		KillMe();
	}
}

void PlayerBullet::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void PlayerBullet::Release()
{
	if (hModel_ >= 0)
	{
		Model::Release(hModel_);
		hModel_ = -1;
	}
}
