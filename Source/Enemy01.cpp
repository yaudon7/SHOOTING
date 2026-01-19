#include "Enemy01.h"
#include <assert.h>
#include <cmath>
#include "EnemyBullet.h"
#include "Screen.h"
#include "EnemyBroken.h"

Enemy01::Enemy01()
{
	
}

Enemy01::Enemy01(int x, int y, int vx, int vy)
{
	hImage = LoadGraph("data/images/enemy01.png");
	assert(hImage > 0);
	position = VECTOR3(x, y, 0);
	velosity_= VECTOR3(vx, vy, 0);
	counter = 0;
}

Enemy01::~Enemy01()
{
}

void Enemy01::Update()
{
	/*static int dir = 1;
	const float LEFT_LIMIT = 16.0f;
	const float RIGHT_LIMIT = Screen::WIDTH - 16.0f;*/
	counter += 1;
	if (counter >= 60) {
		new EnemyBullet(position.x, position.y);
		counter = 0;
	}

	/*if (position.y < 200)
	{
		position.y += velosity_.y;
	}
	else
	{
		position.x += velosity_.x * dir;
		if (position.x < LEFT_LIMIT)
		{
			dir = 1;
		}
		else if (position.x > RIGHT_LIMIT)
		{
			dir = -1;
		}
	}*/

	/*position.y += velosity_.y;
	if (position.y > Screen::HEIGHT) DestroyMe();

	position.x += velosity_.x;
	if (position.x > Screen::WIDTH)  DestroyMe();*/
}

void Enemy01::Draw()
{
	int pat = counter / 10;//アニメーションの早さをちょうど良く
	DrawRectGraph((int)position.x, (int)position.y, 32 * pat, 0, 32, 32, hImage, TRUE);
	DrawCircle(position.x + 16, position.y + 16, 16, 0xff, 0);// 当たり判定表示用
}

bool Enemy01::Collide_Enemy_PlayerBullet(VECTOR3 center, float radius)
{
	//ここで円形の当たり判定
	//中心がcenter半径radiusの円と
	//中心が(position.x+16, position.y+16)半径16の円と当てる
	//当たっていればtrue
	VECTOR3 myCenter = position + VECTOR3(16, 16, 0);
	VECTOR3 vec = center - myCenter;
	float dist = vec.Size();
	if (16.0f + radius > dist) {
		new EnemyBroken(position.x, position.y);// 敵破壊エフェクト生成
		DestroyMe();
		return true;
	}
}
