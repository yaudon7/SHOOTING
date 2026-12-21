#pragma once
#include "Engine/GameObject.h"

class PlayerBullet;

class Player :
    public GameObject
{
public:
    Player(GameObject* parent);
    ~Player();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    int GetRoundsLeft()const { return roundsLeft; }
    int GetHP() const { return HP_; }
    void  SetSpawnPosition(const XMFLOAT3& position) { transform_.position_ = position; }
    bool IsHit() { return isHit_; }
private:
	int hModel_;//モデルのハンドル
	PlayerBullet* pBullet_;//弾のオブジェクト
	XMFLOAT3 shootDirection_;//弾の発射方向
    int HP_;//体力
    XMFLOAT3 velocity_;//速度
    float acceleration_;//加速度
    float maxSpeed_;//最高速度
    float deceleration_;//減速度
    float shootCoolTim_;//弾を発射する頻度
    float reloadTim_;//リロードに必要な時間
    int roundsLeft;//残弾数
    float damageIntarval_;//無敵時間
    bool isHit_;//敵の攻撃が当たったか
    
};

