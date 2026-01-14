#pragma once
#include "../Library/GameObject.h"

class Player : public GameObject
{
public:
	Player();
	~Player();
	void Update() override;
	void Draw() override;
	VECTOR3 GetPosition() { return position; }	
	bool Collide_Player_EnemyBullet(VECTOR3 center, float radius);
private:
	int hImage;
	VECTOR3 position;
	bool dead = false;
	int counter = 0;
};