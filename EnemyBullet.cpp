#include "EnemyBullet.h"
#include "Engine/Model.h"
#include "Engine/Input.h"

EnemyBullet::EnemyBullet(GameObject* parent)
	:GameObject(parent,"EnemyBullet"),
	 hModel_(-1),
	shootDirection_(0.0f, 0.0f, 0.0f),
	speed_(0.0f)
{
}

EnemyBullet::~EnemyBullet()
{
	Release();
}

void EnemyBullet::Initialize()
{
	hModel_ = Model::Load("EnemyBullet.fbx");
	assert(hModel_ >= 0);

	speed_ = 0.2f;

	transform_.scale_ = { 0.4f,0.4f,0.4f };

	Collider* collider = new SphereCollider({ 0.0f,0.0f,0.0f }, 0.4f);
	AddCollider(collider);
}

void EnemyBullet::Update()
{
	transform_.position_.x += shootDirection_.x * speed_;
	transform_.position_.y += shootDirection_.y * speed_;
	transform_.position_.z += shootDirection_.z * speed_;

	if (transform_.position_.z < -50.0f)
	{
		KillMe();
	}
}

void EnemyBullet::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void EnemyBullet::Release()
{
	if (hModel_ >= 0)
	{
		Model::Release(hModel_);
		hModel_ = -1;
	}
}
