#include "Player.h"
#include "PlayerBullet.h"
#include "Engine/Model.h"
#include "Engine/Input.h"
#include "Engine/Camera.h"
#include "Engine/Direct3D.h"
#include <DirectXMath.h>
#include <cmath>

namespace
{
	XMFLOAT3 mousePosition = { 0.0f, 0.0f, 0.0f };
}

Player::Player(GameObject* parent)
    :GameObject(parent, "Player"),
    hModel_(-1),
    pBullet_(nullptr),
    shootDirection_(0.0f, 0.0f, 0.0f),
    HP_(0),
    maxSpeed_(0),
    acceleration_(0.0f),
    deceleration_(0.0f),
    velocity_(0.0f, 0.0f, 0.0f),
    shootCoolTim_(0.0f),
    roundsLeft(0),
    reloadTim_(0),
    damageIntarval_(0),
    isHit_(false)
   
{
}

Player::~Player()
{
    Release();
}

void Player::Initialize()
{
	hModel_ = Model::Load("Player.fbx");
	assert(hModel_ >= 0);

	transform_.position_ = { 0.0f,0.0f,-5.0f };
	transform_.scale_ = { 0.5f,0.5f,0.5f };
	transform_.rotate_ = { 0.0f,-180.0f,0.0f };

    Collider* collider = new SphereCollider({ 0.0f,0.0f,0.0f }, 1.0f);
    AddCollider(collider);

    HP_ = 5;
    maxSpeed_ = 8.0f;
    acceleration_ = 3.0f;
    deceleration_ = 2.0f;
    roundsLeft = 20;
}

void Player::Update()
{

    //仮のdeltaTime
    float dt = 1.0f / 60.0f;

    //入力した方向
    XMFLOAT3 inputDirection = { 0.0f,0.0f,0.0f };

    // 弾を発射
      // 左クリックしたとき
    if (Input::IsMouseButton(0) &&
        shootCoolTim_ <= 0)
    {
        if (roundsLeft <= 0 && reloadTim_ <= 0)
        {
            roundsLeft = 20;
        }
        //残弾数減少
        if (roundsLeft > 0)
        {
            roundsLeft--;
        }
        //クールタイムセット
        shootCoolTim_ = 0.2f;
        if(roundsLeft <= 0 && reloadTim_ <= 0)
            reloadTim_ = 3.0f;
        // マウスカーソルの画面座標を取得
        XMFLOAT3 mousePosition = Input::GetMousePosition();


        // スクリーン座標
        XMFLOAT3 nearScreen(
            mousePosition.x,
            mousePosition.y,
            0.0f
        );

        XMFLOAT3 farScreen(
            mousePosition.x,
            mousePosition.y,
            1.0f
        );

        // ワールド変換行列
        XMMATRIX world = XMMatrixIdentity();

        // 画面座標を3D空間に変換
        XMVECTOR nearPoint = XMVector3Unproject(
            XMLoadFloat3(&nearScreen),
            0.0f,
            0.0f,
            (float)Direct3D::screenWidth_,
            (float)Direct3D::screenHeight_,
            0.0f,
            1.0f,
            Camera::GetProjectionMatrix(),
            Camera::GetViewMatrix(),
            world
        );

        XMVECTOR farPoint = XMVector3Unproject(
            XMLoadFloat3(&farScreen),
            0.0f,
            0.0f,
            (float)Direct3D::screenWidth_,
            (float)Direct3D::screenHeight_,
            0.0f,
            1.0f,
            Camera::GetProjectionMatrix(),
            Camera::GetViewMatrix(),
            world
        );

        // カメラからマウス位置に向かう方向
        XMVECTOR rayDirection =
            XMVector3Normalize(farPoint - nearPoint);

        // レイを伸ばして目標地点を求める
        XMVECTOR targetPoint =
            nearPoint + rayDirection * 100.0f;

        // 目標地点をXMFLOAT3に変換
        XMFLOAT3 targetPosition;
        XMStoreFloat3(&targetPosition, targetPoint);

        // 弾の発射位置
        XMFLOAT3 bulletPosition = GetWorldPosition();

        // 発射位置から目標地点への方向
        XMVECTOR direction =
            XMLoadFloat3(&bulletPosition) -
            XMLoadFloat3(&targetPosition);

        // 正規化
        direction = XMVector3Normalize(direction);

        XMStoreFloat3(&shootDirection_, direction);

        // 弾を生成
        if (roundsLeft > 0)
        {
            PlayerBullet* pBullet = Instantiate<PlayerBullet>(GetParent());

            // 弾の発射位置と方向を設定
            pBullet->SetPosition(GetWorldPosition());
            pBullet->SetDirection(shootDirection_);
        }
    }
    //PlayerとEnemyBulletの衝突処理
    std::list<GameObject*>* children = GetParent()->GetChildList();

    for (auto it = children->begin(); it != children->end();it++)
    {
        GameObject* obj = *it;

        if (obj == nullptr || obj->IsDead())
            continue;

        if (obj->GetObjectName() != "EnemyBullet")
            continue;

        if (IsHitDistance(obj, 1.0f) && damageIntarval_ <= 0.0f)
        {
            isHit_ = true;
            HP_--;
            damageIntarval_ = 1.0f;
            obj->KillMe();
        }
    }
    //移動処理
    if (Input::IsKey(DIK_W))
    {
        inputDirection.y += 1.0f;
    }
    if (Input::IsKey(DIK_S))
    {
        inputDirection.y -= 1.0f;
    }
    if (Input::IsKey(DIK_D))
    {
        inputDirection.x += 1.0f;
    }
    if (Input::IsKey(DIK_A))
    {
        inputDirection.x -= 1.0f;
    }

    //入力方向の正規化(斜め移動が速くなる防止）
    float inputLength = { sqrtf(inputDirection.x * inputDirection.x +
                                inputDirection.y * inputDirection.y)
    };

    if (inputLength > 0) {
        inputDirection.x /= inputLength;
        inputDirection.y /= inputLength;

        //速度を計算（加速）
        velocity_.x += inputDirection.x * acceleration_ * dt;
        velocity_.y += inputDirection.y * acceleration_ * dt;
    }
    else
    {
        //キーを離したら減速
        float speed = sqrtf(
            velocity_.x * velocity_.x +
            velocity_.y * velocity_.y
        );

        if (speed > 0)
        {
            float newSpeed = speed - deceleration_ * dt;

            if (newSpeed < 0)
            {
                newSpeed = 0.0f;
            }

            // 速度の方向を維持しながら減速
            float rate = newSpeed / speed;

            velocity_.x *= rate;
            velocity_.y *= rate;
        }

    }
    
    // 最高速度を制限
    float speed = sqrtf(
        velocity_.x * velocity_.x +
        velocity_.y * velocity_.y
    );

    if (speed > maxSpeed_)
    {
        velocity_.x = velocity_.x / speed * maxSpeed_;
        velocity_.y = velocity_.y / speed * maxSpeed_;
    }
    //位置を更新
    transform_.position_.x += velocity_.x * dt;
    transform_.position_.y += velocity_.y * dt;

    const float minX = -8.0f;
    const float minY = -5.0f;
    const float maxX = 8.0f;
    const float maxY = 6.0f;

    //移動範囲の制限
    if (transform_.position_.x < minX)
    {
        transform_.position_.x = minX;

        if(velocity_.x < 0.0f)
           velocity_.x = 0.0f;
    }
    else if (transform_.position_.x > maxX)
    {
        transform_.position_.x = maxX;

        if(velocity_.x > 0.0f)
           velocity_.x = 0.0f;
    }

    if (transform_.position_.y < minY)
    {
        transform_.position_.y = minY;

        if(velocity_.y < 0.0f)
           velocity_.y = 0.0f;
    }
    else if (transform_.position_.y > maxY)
    {
        transform_.position_.y = maxY;

        if(velocity_.y > 0.0f)
           velocity_.y = 0.0f;
    }

    //クールタイム処理
    if (shootCoolTim_ > 0)
    {
        shootCoolTim_ -= dt;
    }
    else if(shootCoolTim_ <= 0)
    {
        shootCoolTim_ = 0.0f;
    }

    if (reloadTim_ > 0)
    {
        reloadTim_ -= dt;
    }
    else if(reloadTim_ <= 0)
    {
        reloadTim_ = 0.0f;
    }

    if (damageIntarval_ > 0)
    {
        damageIntarval_ -= dt;
    }
    else if (damageIntarval_ <= 0.0f)
    {
        isHit_ = false;
        damageIntarval_ = 0.0f;
    }
}

void Player::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Player::Release()
{
    if (hModel_ >= 0)
    {
        Model::Release(hModel_);
        hModel_ = -1;
    }
}