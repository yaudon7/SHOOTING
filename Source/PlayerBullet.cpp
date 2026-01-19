#include "PlayerBullet.h"
#include <assert.h>
#include "Enemy01.h"
#include "Enemy02.h"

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
	auto enemies01 = FindGameObjects<Enemy01>();//‚·‚×‚Ä‚Ì“G‚ð’Šo
	for(Enemy01* e : enemies01) {//“G‚ªe‚É“ü‚é
		if (e->Collide_Enemy_PlayerBullet(position, 4.0f)) {
			DestroyMe();
		}
	}

	//Enemy02‚Æ‚Ì“–‚½‚è”»’è
	auto enemies02 = FindGameObjects<Enemy02>();
	for (Enemy02* e2 : enemies02) {
		if (e2->Collide_Enemy02_PlayerBullet(position, 4.0f)) {
			DestroyMe();
		}
	}
}

void PlayerBullet::Draw()
{
	DrawRectGraph((int)position.x, (int)position.y, 8 * 0, 0, 8, 8, hImage, TRUE);
}
