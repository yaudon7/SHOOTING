#pragma once
#include "Engine/GameObject.h"
#include "Engine\\Text.h"

class Player;
class Enemy01;
class Enemy02;

//テストシーンを管理するクラス
class TestScene : public GameObject
{
public:
	//コンストラクタ
	//引数：parent  親オブジェクト（SceneManager）
	TestScene(GameObject* parent);

	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	//描画
	void Draw() override;

	//開放
	void Release() override;
private:
	Player* pPlayer_;
	Enemy01* pEnemy01_;
	Enemy02* pEnemy02_;
	Text* pText_;//テキストクラス
	
};