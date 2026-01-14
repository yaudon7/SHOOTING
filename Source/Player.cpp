#include "Player.h"
#include <assert.h>
#include "Screen.h"
#include "PlayerBullet.h"

Player::Player()
{
	hImage = LoadGraph("data/images/player.png");//失敗すると-1が入る
	assert(hImage > 0);//正常に入っているかチェック
	position = VECTOR3(640, 500, 0);
	dead = false;// 初期状態は生存
	counter = 0;// カウンタ初期化
}

Player::~Player()
{
}

void Player::Update()//複雑なものはUpdateに
{
	// 死亡していたら操作を受け付けない
	if (dead)
	{
		counter++;
		if (counter >= 60)
		{
			SceneManager::ChangeScene("TITLE");
		}
		return;
	}

	if (CheckHitKey(KEY_INPUT_D))	
	{
		position.x += 10.0f;
		if (position.x > Screen::WIDTH - 32 - 16) position.x = Screen::WIDTH -32 -16;
	}
	if (CheckHitKey(KEY_INPUT_A))
	{
		position.x -= 10.0f;
		if (position.x < -16.0f) position.x = -16.0f;
	}
	if (CheckHitKey(KEY_INPUT_W))
	{
		position.y -= 10.0f;
		if (position.y < -16.0f) position.y = -16.0f;
	}
	if (CheckHitKey(KEY_INPUT_S))
	{
		position.y += 10.0f;
		if (position.y > Screen::HEIGHT - 32 - 16) position.y = Screen::HEIGHT - 32 - 16;
	}
	if (Input::IsKeyOnTrig(KEY_INPUT_SPACE))
	{
		new PlayerBullet(position.x+28, position.y+18);
	}
}

void Player::Draw()//Drawの中はできるだけ簡単に
{
	int pat = counter / 2;
	//アニメーションで表示
	DrawRectGraph((int)position.x, (int)position.y, 64 * pat, 0, 64, 64, hImage, TRUE);
	//           表示座標                            絵の左上 サイズ
}

bool Player::Collide_Player_EnemyBullet(VECTOR3 center, float radius)
{
	VECTOR3 myCenter = position + VECTOR3(32, 32, 0);
	VECTOR3 vec = center - myCenter;
	float dist = vec.Size();
	if (32.0f + radius > dist) {
		dead = true;// プレイヤー死亡フラグON
		return true;
	}
	return false;
}
