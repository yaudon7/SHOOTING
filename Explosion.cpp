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
	//HRESULT hr = sprite_.Load(R"(D:\GE2A15\Program\SHOOTING\SHOOTING\Assets\Pixel Art VFX - Fire Explosions - FREE Version\VFX3\sprite-sheet.png)");

	//assert(SUCCEEDED(hr));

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
	XMVECTOR screenPoint = XMVector3Project(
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

	/*char message[256];

	sprintf_s(message,
		"World: X=%.2f Y=%.2f Z=%.2f\n"
		"Screen: X=%.2f Y=%.2f Z=%.4f\n",
		worldPos_.x,
		worldPos_.y,
		worldPos_.z,
		screenPosition.x,
		screenPosition.y,
		screenPosition.z
	);

	OutputDebugStringA(message);*/

	//画面外なら表示しない
	if (screenPosition.z < 0 ||
		screenPosition.z > 1.0f)
	{
		return;
	}

	// スクリーン座標をNDC座標に変換
	float x = screenPosition.x /
		Direct3D::screenWidth_ * 2.0f - 1.0f;

	float y = 1.0f -
		screenPosition.y /
		Direct3D::screenHeight_ * 2.0f;

	// Spriteの表示位置を設定
	transform_.position_ = { x, y, 0.0f };

	// Transformの行列を更新
	transform_.Calclation();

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
