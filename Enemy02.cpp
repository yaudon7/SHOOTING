#include "Enemy02.h"
#include "Engine/Model.h"

Enemy02::Enemy02(GameObject* parent)
	:GameObject(parent, "Enemy02")
{
}

Enemy02::~Enemy02()
{
}

void Enemy02::Initialize()
{
	hModel_ = Model::Load("Enemy02.fbx");
	assert(hModel_ >= 0);
	hitModel_ = Model::Load("EnemyHit.fbx");
	assert(hitModel_ >= 0);
}

void Enemy02::Update()
{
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
}

void Enemy02::UpdateApproach(float dt)
{
}

void Enemy02::UpdateAttack(float dt)
{
}

void Enemy02::UpdateDead()
{
}

void Enemy02::CollisionPlayerBullet()
{
}
