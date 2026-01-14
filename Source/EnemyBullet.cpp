#include "EnemyBullet.h"
#include <assert.h>
#include "Player.h"


EnemyBullet::EnemyBullet()
{
	EnemyBullet(0, 0);
}

EnemyBullet::EnemyBullet(int x, int y)
{
	hImage = LoadGraph("data/images/bulet1.png");
	assert(hImage > 0);
	position = VECTOR3(x, y, 0);
	Player* p = FindGameObject<Player>();
	if (p == nullptr)
	{
		velocity = VECTOR3(0, 1, 0);
	}
	VECTOR3 pPos = p->GetPosition();//プレイヤーの座標
	velocity = pPos - position;
	velocity = velocity.Normalize();//長さを１にする
}

EnemyBullet::~EnemyBullet()
{
}

void EnemyBullet::Update()
{
	position += velocity * 2;

	//Playerとの当たり判定
	Player* p = FindGameObject<Player>();//Player1体を抽出
		if (p != nullptr && p->Collide_Player_EnemyBullet(position, 4)) {
			DestroyMe();
		}
}

void EnemyBullet::Draw()
{
	DrawRectGraph((int)position.x, (int)position.y, 32 * 0, 0, 32, 32, hImage, TRUE);
}
