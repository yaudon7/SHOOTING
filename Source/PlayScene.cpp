#include "PlayScene.h"
#include "Player.h"
#include "Enemy01.h"
#include "Time.h"

PlayScene::PlayScene()
{
	new Player();

	new Enemy01(1000.0f,-100.0f,0,2);
	new Enemy01(1000.0f, -132.0f,0,2);
	/*new Enemy01(1000.0f, -148.0f,0,2);
	new Enemy01(1000.0f, -164.0f,0,2);
	new Enemy01(200.0f, -100.0f,0,2);
	new Enemy01(200.0f, -132.0f,0,2);
	new Enemy01(200.0f, -148.0f,0,2);
	new Enemy01(200.0f, -164.0f,0,2);*/
}

PlayScene::~PlayScene()
{
}

void PlayScene::Update()
{
	// ìGÇ™ëSñ≈ÇµÇƒÇ¢ÇΩÇÁçƒèoåªÇ≥ÇπÇÈ
	auto enemies = FindGameObjects<Enemy01>();
	if (enemies.size()== 0)
	{
		new Enemy01(1000.0f, -100.0f, 0, 2);
		new Enemy01(1000.0f, -132.0f, 0, 2);
	}

	if (CheckHitKey(KEY_INPUT_T)) {
		SceneManager::ChangeScene("TITLE");
	}
}

void PlayScene::Draw()
{
	DrawString(0, 0, "PLAY SCENE", GetColor(255, 255, 255));
	DrawString(100, 400, "Push [T]Key To Title", GetColor(255, 255, 255));
}

