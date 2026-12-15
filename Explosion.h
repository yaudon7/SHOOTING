#pragma once
#include "Engine\\GameObject.h"
#include "Engine\\Sprite.h"

class Explosion :
    public GameObject
{
public:
    Explosion(GameObject* parent);
    void Initialize()override;
    void Update()override;
    void Draw()override;
    void Release()override;

    //ワールド座標を設定
    void SetWorldPosition(XMFLOAT3 pos) { worldPos_ = pos; }
private:
    XMFLOAT3 worldPos_;//ワールド座標
    Sprite sprite_;
    int currentFrame_;//現在のフレーム数
    float animationTimer_;//アニメーション経過時間
    float frameInterval_;//フレームの間隔時間

    static constexpr int FRAME_COUNT = 8;//最大フレーム数
    static constexpr int FRAME_SIZE = 128;//画像サイズ
};

