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

    void SetWorldPosition(XMFLOAT3 pos) { worldPos_ = pos; }
private:
    XMFLOAT3 worldPos_;
    Sprite sprite_;
    int currentFrame_;
    float animationTimer_;
    float frameInterval_;

    static constexpr int FRAME_COUNT = 8;
    static constexpr int FRAME_SIZE = 128;
};

