#pragma once
#include "../Library/GameObject.h"

class Enemy01 : public GameObject
{
public:
	Enemy01();
	Enemy01(int x, int y, int vx, int vy);
	~Enemy01();
	void Update() override;
	void Draw() override;
	bool Collide_Enemy_PlayerBullet(VECTOR3 center, float radius);
private:
	int hImage;
	VECTOR3 position;
	VECTOR3 velosity_;
	int counter;
};