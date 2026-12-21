#pragma once
#include "Engine//GameObject.h"
#include <list>

class EnemySpawner :
    public GameObject
{
public:
	EnemySpawner(GameObject* parent);
	~EnemySpawner();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
	int GetCurrentWave() const { return currentWave_; }
private:
	static constexpr int MAX_WAVE = 4; // 最大ウェーブ数
	int currentWave_; // 現在のウェーブ数
	float waitTime_; // ウェーブ間の待機時間
	bool isWaiting_; // ウェーブ間の待機中かどうか
	bool isGameCleared_; // ゲームクリア状態かどうか
	void SpawnWave();//敵の生成
	bool AreAllEnemiesDefeated();//敵が全滅したかどうかをチェックする関数

};

