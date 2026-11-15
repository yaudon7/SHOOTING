#include "PlayerBullet.h"
#include "Engine/Model.h"
#include "Engine/Input.h"

PlayerBullet::PlayerBullet(GameObject* parent)
	:GameObject(parent, "PlayerBullet"),
	hModel_(-1),
	speed_(0.0f),
	shootDirection_(0.0f, 0.0f, 0.0f)
{
}

PlayerBullet::~PlayerBullet()
{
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
	transform_.position_.x += shootDirection_.x * speed_;
	transform_.position_.y += shootDirection_.y * speed_;
	transform_.position_.z += shootDirection_.z * speed_;


	if (transform_.position_.z > 1000.0f)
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
}
