#include "Explosion.h"
#include "Engine\\Direct3D.h"
#include "Engine\\Camera.h"

Explosion::Explosion(GameObject* parent)
	:GameObject(parent,"Explosion"),
	worldPos_(0.0f,0.0f,0.0f),
	currentFrame_(0),
	animationTimer_(0),
	frameInterval_(0.05f)
{
}

void Explosion::Initialize()
{
	HRESULT hr = sprite_.Load(R"(D:\GE2A15\Program\SHOOTING\SHOOTING\Assets\
                                 Pixel Art VFX - Fire Explosions - FREE Version\VFX3\sprite-sheet.png)");

	assert(SUCCEEDED(hr));

	transform_.scale_ = {
		1.0f,
		1.0f,
		1.0f
	};

	//行列を計算
	transform_.Calclation();
}

void Explosion::Update()
{
	float dt = 1.0f / 60.0f;

	animationTimer_ += dt;

	while (animationTimer_ >= frameInterval_)
	{
		animationTimer_ -= frameInterval_;

		currentFrame_++;

		if (currentFrame_ >= FRAME_COUNT)
		{
			KillMe();
			return;
		}
	}
}

void Explosion::Draw()
{
	// ワールド変換行列
	XMMATRIX world = XMMatrixIdentity();

	// 画面座標を3D空間に変換
	XMVECTOR screenPoint = XMVector3Unproject(
		XMLoadFloat3(&worldPos_),
		0.0f,
		0.0f,
		(float)Direct3D::screenWidth_,
		(float)Direct3D::screenHeight_,
		0.0f,
		1.0f,
		Camera::GetProjectionMatrix(),
		Camera::GetViewMatrix(),
		world
	);

	//XMVECTORからXMFLOAT3に変換
	XMFLOAT3 screenPosition;
	XMStoreFloat3(&screenPosition, screenPoint);

	//画面外なら表示しない
	if (screenPosition.z < 0 ||
		screenPosition.z > 1.0f)
	{
		return;
	}



	RECT rect = {
		currentFrame_ * FRAME_SIZE,
		0,
		(currentFrame_ + 1) * FRAME_SIZE,
		FRAME_SIZE
	};

	sprite_.Draw(
		transform_,
		rect,
		1.0f
	);
}

void Explosion::Release()
{
}
