#include "TestScene.h"
#include "Player.h"
#include "Enemy01.h"
#include "Enemy02.h"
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
	  pEnemy01_(nullptr),
	  pText_(nullptr),
	pEnemy02_(nullptr)
{
}


//初期化
void TestScene::Initialize()
{
    pPlayer_ = Instantiate<Player>(this);
	//pEnemy01_ = Instantiate<Enemy01>(this);
	pEnemy02_ = Instantiate<Enemy02>(this);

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
