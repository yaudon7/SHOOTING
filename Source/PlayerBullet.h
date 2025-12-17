#pragma once
#include "../Library/GameObject.h"

class PlayerBullet : public GameObject
{
public:
	PlayerBullet();
	PlayerBullet(int x, int y);
	~PlayerBullet();
	void Update() override;
	void Draw() override;
private:
	int hImage;
	VECTOR3 position;
};