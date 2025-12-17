#include "PlayerBullet.h"
#include <assert.h>
#include "Enemy01.h"

PlayerBullet::PlayerBullet()
{
	PlayerBullet(100, 100);
}

PlayerBullet::PlayerBullet(int x, int y)
{
	hImage = LoadGraph("data/images/playerBullet.png");
	assert(hImage > 0);
	position = VECTOR3(x, y, 0);
}

PlayerBullet::~PlayerBullet()
{
}

void PlayerBullet::Update()
{
	position.y -= 4.0f;
	if (position.y < -8.0f) DestroyMe();

	//Enemy01‚Æ‚Ì“–‚½‚è”»’è
	auto enemies = FindGameObjects<Enemy01>();//‚·‚×‚Ä‚Ì“G‚ð’Šo
	for(Enemy01* e : enemies) {//“G‚ªe‚É“ü‚é
		if (e->Collide_Enemy_PlayerBullet(position, 4.0f)) {
			DestroyMe();
		}
	}
}

void PlayerBullet::Draw()
{
	DrawRectGraph((int)position.x, (int)position.y, 8 * 0, 0, 8, 8, hImage, TRUE);
}
