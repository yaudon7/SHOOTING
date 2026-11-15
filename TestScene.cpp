#include "TestScene.h"
#include "Player.h"
#include "Enemy01.h"

//コンストラクタ
TestScene::TestScene(GameObject * parent)
	: GameObject(parent, "TestScene")
{
}

//初期化
void TestScene::Initialize()
{
	Player* pPlayer = Instantiate<Player>(this);
	Enemy01* pEnemy = Instantiate<Enemy01>(this);
}

//更新
void TestScene::Update()
{
}

//描画
void TestScene::Draw()
{
}

//開放
void TestScene::Release()
{
}
