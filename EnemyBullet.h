#pragma once
#include "Engine/GameObject.h"
class EnemyBullet :
    public GameObject
{
public:
    EnemyBullet(GameObject* parent);

    ~EnemyBullet();

    void Initialize() override;

    void Update() override;

    void Draw() override;

    void Release() override;

    void SetDirection(XMFLOAT3 direction) { shootDirection_ = direction; }

	void SetSpawnPosition( const XMFLOAT3& position) { transform_.position_ = position; }
private:
    int hModel_;
	XMFLOAT3 shootDirection_;//弾の発射方向
	float speed_;//弾の速さ
};

