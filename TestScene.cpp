#include "TestScene.h"
#include "Player.h"
#include "EnemySpawner.h"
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
}

//描画
void TestScene::Draw()
{
	/*if(pPlayer_ != nullptr)
	   pText_->Draw():*/
}

//開放
void TestScene::Release()
{
	pText_->Release();
}
