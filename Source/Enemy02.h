#pragma once
#include "../Library/GameObject.h"

class Enemy02 : public GameObject
{
public:
	Enemy02();
	Enemy02(int x, int y, int vx, int vy);
	~Enemy02();
	void Update() override;
	void Draw() override;
	bool Collide_Enemy02_PlayerBullet(VECTOR3 center, float radius);
private:
	int hImage;
	VECTOR3 position;
	VECTOR3 velosity_;
	int counter;
};