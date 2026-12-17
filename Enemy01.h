#pragma once
#include "Engine/GameObject.h"
#include "EnemyBullet.h"
#include "Player.h"
#include "Explosion.h"


class Enemy01 :
    public GameObject
{
public:
    enum class EnemyState
    {
		APPROACH, // 接近
		ATTACK,   // 攻撃
		RETREAT,   // 退避
		DEAD      // 死亡
    };


    Enemy01(GameObject* parent);

    ~Enemy01();

    void Initialize() override;

    void Update() override;

    void Draw() override;

    void Release() override;

	void UpdateApproach(float dt);

	void UpdateAttack(float dt);

	void UpdateRetreat(float dt);

	void UpdateDead();

	void ChangeState(EnemyState nextState) { currentState_ = nextState; }

	void CollisionPlayerBullet();
private:
	int hModel_;//モデルのハンドル
	int hitModel_;//被弾したときのモデル
	Player* pPlayer_;//プレイヤーのオブジェクト
	EnemyBullet* eBullet_;//敵の弾のオブジェクト
	EnemyState currentState_;//現在の状態
	float speed_;//移動速度
	bool isShooting_;//弾を撃つかどうかのフラグ
	float attackTimer_;//攻撃タイマー
	int health_;//体力
	int roundsLeft_;//残弾数
	float hitTimer_;//被弾時のタイマー
};

