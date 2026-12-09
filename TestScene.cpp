#include "TestScene.h"
#include "Player.h"
#include "Enemy01.h"
#include "Engine/Camera.h"
#include "Engine/Direct3D.h"


namespace
{
	const float CAMERA_HEIGHT = 3.0f;
	const float CAMERA_DEPTH =  -4.0f;
}

//コンストラクタ
TestScene::TestScene(GameObject * parent)
	: GameObject(parent, "TestScene"),
	  pPlayer_(nullptr),
	  pEnemy01_(nullptr)
{
}

//初期化
void TestScene::Initialize()
{
    pPlayer_ = Instantiate<Player>(this);
	pEnemy01_ = Instantiate<Enemy01>(this);
	
	//if (pPlayer_)
	//{
	//	Camera::SetPosition({ pPlayer_->GetPosition().x,
	//						 pPlayer_->GetPosition().y + CAMERA_HEIGHT,
	//						 CAMERA_DEPTH, });

	//	Camera::SetTarget({ pPlayer_->GetPosition().x,
	//						pPlayer_->GetPosition().y+CAMERA_HEIGHT,
	//						0, });
	//}

	//爆発画像を読み込む
	HRESULT hr;
	hr = explosionSprite_.Load("sprite-sheet.png");
	assert(SUCCEEDED(hr));

	//真ん中に描画
	explosionTr_.position_ = {
		Direct3D::screenWidth_ / 2.0f,
		Direct3D::screenHeight_ / 2.0f,
		0.0f
	};

	explosionTr_.scale_ = { 1.0f,1.0f,1.0f };

	//行列を計算
	explosionTr_.Calclation();
}

//更新
void TestScene::Update()
{
	/*if (pPlayer_) {
		Camera::SetPosition({ pPlayer_->GetPosition().x,
							 pPlayer_->GetPosition().y+CAMERA_HEIGHT,
							 CAMERA_DEPTH, });

		Camera::SetTarget({ pPlayer_->GetPosition().x,
							pPlayer_->GetPosition().y+CAMERA_HEIGHT,
							0, });
	}*/
}

//描画
void TestScene::Draw()
{
	RECT rect = {
		0,0,
		128,128
	};

	explosionSprite_.Draw(
		explosionTr_,
		rect,
		1.0f
	);
}

//開放
void TestScene::Release()
{
}
