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
	animationTimer_++;
	if (animationTimer_ > 7) animationTimer_ = 0;
	currentFrame_ = animationTimer_;
	
}

//描画
void TestScene::Draw()
{

	
}

//開放
void TestScene::Release()
{
}
