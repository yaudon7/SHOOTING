#include "TestScene.h"
#include "Player.h"
#include "Enemy01.h"
#include "Engine/Camera.h"

//コンストラクタ
TestScene::TestScene(GameObject * parent)
	: GameObject(parent, "TestScene")
{
}

namespace
{
	Player* pPlayer = nullptr;
	Enemy01* pEnemy = nullptr;
}

//初期化
void TestScene::Initialize()
{
	Player* pPlayer = Instantiate<Player>(this);
	Enemy01* pEnemy = Instantiate<Enemy01>(this);
	Camera::SetPosition({0.0f,0.0f,0.0f});
}

//更新
void TestScene::Update()
{
	Camera::SetPosition(pPlayer->GetPosition());
	/*Camera::GetTarget(pPlayer->GetPosition().x,
					   pPlayer->GetPosition().y,
					   pPlayer->GetPosition().z );*/
}

//描画
void TestScene::Draw()
{
}

//開放
void TestScene::Release()
{
}
