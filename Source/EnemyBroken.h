#pragma once
#include "../Library/GameObject.h"

class EnemyBroken : public GameObject
{
public:
	EnemyBroken();
	EnemyBroken(int x, int y);
	~EnemyBroken();
	void Update() override;
	void Draw() override;
private:
	int hImage;
	VECTOR3 position;
	int counter;
};