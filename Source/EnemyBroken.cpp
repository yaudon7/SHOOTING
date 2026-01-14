#include "EnemyBroken.h"
#include <assert.h>

EnemyBroken::EnemyBroken()
{

}

EnemyBroken::EnemyBroken(int x, int y)
{
	hImage = LoadGraph("data/images/enemyBroken.png");
	assert(hImage > 0);
	position = VECTOR3(x - 16, y - 16, 0);// 64x64画像の中心に合わせるために-16する
	counter = 0;// カウンタ初期化
}

EnemyBroken::~EnemyBroken()
{
}

void EnemyBroken::Update()
{
	counter++;
	//2で割っているので２倍
	if (counter > 6*2) DestroyMe();
}

void EnemyBroken::Draw()
{
	//pat:pattern(アニメーションのコマ)
	int pat = counter / 2;
	//アニメーションで表示
	DrawRectGraph((int)position.x, (int)position.y, 64 * pat, 0, 64, 64, hImage, TRUE);
}
