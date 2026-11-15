#include "Player.h"
#include "PlayerBullet.h"
#include "Engine/Model.h"
#include "Engine/Input.h"
#include "Engine/Camera.h"
#include "Engine/Direct3D.h"
#include <DirectXMath.h>

namespace
{
	XMFLOAT3 mousePosition = { 0.0f, 0.0f, 0.0f };
}

Player::Player(GameObject* parent)
	:GameObject(parent, "Player"),
    hModel_(-1),
    pBullet_(nullptr),
    shootDirection_(0.0f, 0.0f, 0.0f)
{
}

Player::~Player()
{
}

void Player::Initialize()
{
	hModel_ = Model::Load("Player.fbx");
	assert(hModel_ >= 0);

	transform_.position_ = { 0.0f,-2.0f,-3.0f };
	transform_.rotate_ = { 0.0f,-180.0f,0.0f };
}

void Player::Update()
{
    // 左クリックしたとき
    if (Input::IsMouseButtonDown(0))
    {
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

        // 上下方向だけ反転
        shootDirection_.y *= -1.0f;

        // 弾を生成
        PlayerBullet* pBullet = Instantiate<PlayerBullet>(this);

        // 弾の発射位置と方向を設定
       // Playerの原点を弾のローカル座標での発射位置にする
        pBullet->SetPosition({ 0.0f, 0.0f, 0.0f });
        pBullet->SetDirection(shootDirection_);
    }
}

void Player::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Player::Release()
{
}

