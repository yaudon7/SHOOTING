#pragma once
#include "Engine/GameObject.h"
class PlayerBullet :
    public GameObject
{
public:
	PlayerBullet(GameObject* parent);
	~PlayerBullet();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
	void SetDirection(XMFLOAT3 direction) { shootDirection_ = direction; }
	void SetPosition(XMFLOAT3 position){transform_.position_ = position;}
private:
	int hModel_;//モデルのハンドル
	float speed_;//弾の速さ
	XMFLOAT3 shootDirection_;//弾の発射方向
	void CollisionEnemyBullet();//敵の弾との当たり判定
};

