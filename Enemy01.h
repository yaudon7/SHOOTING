#pragma once
#include "Engine/GameObject.h"
#include "EnemyBullet.h"

class Player;

class Enemy01 :
    public GameObject
{
public:
    Enemy01(GameObject* parent);

    ~Enemy01();

    void Initialize() override;

    void Update() override;

    void Draw() override;

    void Release() override;
private:
	int hModel_;//モデルのハンドル
	Player* pPlayer_;//プレイヤーのオブジェクト
	EnemyBullet* eBullet_;//敵の弾のオブジェクト
	float speed_;//移動速度
	bool isShooting_;//弾を撃つかどうかのフラグ
	float attackTimer_;//攻撃タイマー
};

