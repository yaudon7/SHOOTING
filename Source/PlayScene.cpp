#include "PlayScene.h"
#include "Player.h"
#include "Enemy01.h"
#include "Time.h"


PlayScene::PlayScene()
{
	new Player();

	new Enemy01(1000.0f,-100.0f,0,2);
	new Enemy01(1000.0f, -132.0f,0,2);
	new Enemy01(1000.0f, -148.0f,0,2);
	new Enemy01(1000.0f, -164.0f,0,2);
	new Enemy01(200.0f, -100.0f,0,2);
	new Enemy01(200.0f, -132.0f,0,2);
	new Enemy01(200.0f, -148.0f,0,2);
	new Enemy01(200.0f, -164.0f,0,2);

	auto enemies = FindGameObjects<Enemy01>();

	if (enemies.empty())
	{
		RespawnEnemy();
	}
}
PlayScene::~PlayScene()
{
}

void PlayScene::Update()
{
	if (CheckHitKey(KEY_INPUT_T)) {
		SceneManager::ChangeScene("TITLE");
	}
	//éûä‘åoâﬂÇ≈ìGÇèoÇ∑
}

void PlayScene::Draw()
{
	DrawString(0, 0, "PLAY SCENE", GetColor(255, 255, 255));
	DrawString(100, 400, "Push [T]Key To Title", GetColor(255, 255, 255));
}

void PlayScene::RespawnEnemy()
{
		new Enemy01(-100.0f, 0.0f, 2, 0);
}
