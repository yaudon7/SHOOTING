#include "TestScene.h"
#include "Player.h"
#include "EnemySpawner.h"
#include "Engine/Camera.h"
#include "Engine/Direct3D.h"
#include <random>


namespace
{
	const float CAMERA_HEIGHT = 1.0f;
	const float CAMERA_DEPTH = -2.0f;

	//乱数
	std::random_device randomNum_;
	std::mt19937 engine(randomNum_());
	std::uniform_real_distribution<float> dist(-0.15, 0.15);
}


//コンストラクタ
TestScene::TestScene(GameObject* parent)
	: GameObject(parent, "TestScene"),
	pPlayer_(nullptr),
	pEnemySpawner_(nullptr),
	pText_(nullptr)
{
}


//初期化
void TestScene::Initialize()
{
	pPlayer_ = Instantiate<Player>(this);
	pEnemySpawner_ = Instantiate<EnemySpawner>(this);

	pText_ = new Text;
	pText_->Initialize();

	//カメラ初期化
	if (pPlayer_)
	{
		Camera::SetPosition({ pPlayer_->GetPosition().x,
							 pPlayer_->GetPosition().y + CAMERA_HEIGHT,
							 CAMERA_DEPTH, });

		Camera::SetTarget({ pPlayer_->GetPosition().x,
							pPlayer_->GetPosition().y + CAMERA_HEIGHT,
							0, });
	}
}

//更新
void TestScene::Update()
{
	if (pPlayer_ == nullptr)
		return;
	//攻撃を受けたら画面揺れ
	float shakeX = 0.0f;
	float shakeY = 0.0f;
	if (pPlayer_->IsHit())
	{
		shakeX = dist(engine);
		shakeY = dist(engine);
	}
	//カメラ更新
	Camera::SetPosition({ pPlayer_->GetPosition().x + shakeX,
					      pPlayer_->GetPosition().y + CAMERA_HEIGHT + shakeY,
					      CAMERA_DEPTH, });

	Camera::SetTarget({ pPlayer_->GetPosition().x + shakeX,
						pPlayer_->GetPosition().y + CAMERA_HEIGHT + shakeY,
						0, });
}

//描画
void TestScene::Draw()
{
	if (pText_ == nullptr)
		return;

	// WAVE
	pText_->Draw(600, 20, "WAVE");
	pText_->Draw(700, 20, pEnemySpawner_->GetCurrentWave());

	// HP
	pText_->Draw(20, 20, "HP");
	pText_->Draw(100, 20, pPlayer_->GetHP());

	// AMMO(残弾数)
	if (pPlayer_->GetRoundsLeft() == 0)
		pText_->Draw(1100, 680, "RELOADING");
	else
	{
		pText_->Draw(1000, 680, "AMMO");
		pText_->Draw(1100, 680, pPlayer_->GetRoundsLeft());
	}
}

//開放
void TestScene::Release()
{
	pText_->Release();
}
