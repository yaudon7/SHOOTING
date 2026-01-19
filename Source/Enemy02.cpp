#include "Enemy02.h"
#include <assert.h>
#include "EnemyBroken.h"

Enemy02::Enemy02()
{
}

Enemy02::Enemy02(int x, int y, int vx, int vy)
{
    hImage = LoadGraph("data/images/enemy02.png");
    assert(hImage > 0);
    position = VECTOR3(x, y, 0);
    velosity_ = VECTOR3(vx, vy, 0);
    counter = 0;
}

Enemy02::~Enemy02()
{
}

void Enemy02::Update()
{
    counter++;
    if (counter >= 60)
    {
        counter = 0;
    }
}

void Enemy02::Draw()
{
    int pat = counter / 10;
    DrawRectGraph((int)position.x, (int)position.y, 32 * pat, 0, 32, 32, hImage, TRUE);
    DrawCircle(position.x + 16, position.y + 16, 16, 0xff, 0);
}

bool Enemy02::Collide_Enemy02_PlayerBullet(VECTOR3 center, float radius)
{
    VECTOR3 myCenter = position + VECTOR3(16, 16, 0);
    VECTOR3 vec = center - myCenter;
    float dist = vec.Size();
    if (16.0f + radius > dist) {
        new EnemyBroken(position.x, position.y);        
        DestroyMe();
        return true;
    }
    return false;
}
