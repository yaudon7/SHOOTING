#include "EnemySpawner.h"
#include "Enemy01.h"
#include "Enemy02.h"

EnemySpawner::EnemySpawner(GameObject* parent)
	:GameObject(parent, "EnemySpawner"),
	currentWave_(0),
	waitTime_(0.0f),
	isWaiting_(false),
	isGameCleared_(false)
{
}

EnemySpawner::~EnemySpawner()
{

}

void EnemySpawner::Initialize()
{
	SpawnWave();// 初回のウェーブを生成
}

void EnemySpawner::Update()
{
	//ゲームクリアなら終了
	if (isGameCleared_)
		return;

	float dt = 1.0f / 60.0f;

	if (!isWaiting_)
	{
		if (AreAllEnemiesDefeated())
		{
			isWaiting_ = true;
			waitTime_ = 0.0f; // ウェーブ間の待機時間を設定 
		}
		return;
	}

	// ウェーブ間の待機時間を更新
	waitTime_ += dt;

	if (waitTime_ >= 2.0f)
	{
		isWaiting_ = false;
		currentWave_++;
		//最後のウェーブが終了したらクリア
		if (currentWave_ > MAX_WAVE)
		{
			isGameCleared_ = true;
			OutputDebugStringA("Game Cleared!\n");
			return;
		}
		SpawnWave();
	}
}

void EnemySpawner::Draw()
{
}

void EnemySpawner::Release()
{
}

void EnemySpawner::SpawnWave()
{
	//ウェーブごとに敵を生成
	switch (currentWave_)
	{
	case 1:
	{
		Enemy01* enemy01 = Instantiate<Enemy01>(GetParent());
		enemy01->SetSpawnPosition({ 0.0f,0.0f,30.0f });
		Enemy01* enemy02 = Instantiate<Enemy01>(GetParent());
		enemy02->SetSpawnPosition({ -12.0f,0.0f,30.0f });
		Enemy01* enemy03 = Instantiate<Enemy01>(GetParent());
		enemy03->SetSpawnPosition({ 12.0f,0.0f,30.0f });
		break;
	}
	case 2:
	{
		Enemy02* enemy01 = Instantiate<Enemy02>(GetParent());
		enemy01->SetSpawnPosition({ 2.0f,2.0f,30.0f });
		Enemy02* enemy02 = Instantiate<Enemy02>(GetParent());
		enemy02->SetSpawnPosition({ 2.0f,4.0f,30.0f });
		Enemy02* enemy03 = Instantiate<Enemy02>(GetParent());
		enemy03->SetSpawnPosition({ 2.0f,6.0f,30.0f });
		Enemy02* enemy04 = Instantiate<Enemy02>(GetParent());
		enemy04->SetSpawnPosition({ 2.0f,8.0f,30.0f });
		Enemy02* enemy05 = Instantiate<Enemy02>(GetParent());
		enemy05->SetSpawnPosition({ 2.0f,10.0f,30.0f });
		break;
	}
	case 3:
	{
		Enemy01* enemy01 = Instantiate<Enemy01>(GetParent());
		enemy01->SetSpawnPosition({ -12.0f,10.0f,30.0f });
		Enemy01* enemy02 = Instantiate<Enemy01>(GetParent());
		enemy02->SetSpawnPosition({ 12.0f,10.0f,30.0f });
		Enemy01* enemy03 = Instantiate<Enemy01>(GetParent());
		enemy03->SetSpawnPosition({ -12.0f,-10.0f,30.0f });
		Enemy01* enemy04 = Instantiate<Enemy01>(GetParent());
		enemy04->SetSpawnPosition({ 12.0f,-10.0f,30.0f });
		Enemy02* enemy05 = Instantiate<Enemy02>(GetParent());
		enemy05->SetSpawnPosition({ 6.0f,5.0f,30.0f });
		Enemy02* enemy06 = Instantiate<Enemy02>(GetParent());
		enemy06->SetSpawnPosition({ -6.0f,5.0f,30.0f });
		Enemy02* enemy07 = Instantiate<Enemy02>(GetParent());
		enemy07->SetSpawnPosition({ 6.0f,-5.0f,30.0f });
		Enemy02* enemy08 = Instantiate<Enemy02>(GetParent());
		enemy08->SetSpawnPosition({ -6.0f,-5.0f,30.0f });
		break;
	}
	case 4:
	{
		//BOSS予定
		break;
	}
	default:
		break;
	}
}

bool EnemySpawner::AreAllEnemiesDefeated()
{
	std::list<GameObject*>* children = GetParent()->GetChildList();

	for (auto it = children->begin(); it != children->end(); ++it)
	{
		GameObject* obj = *it;

		if (obj == nullptr || obj->IsDead())
			continue;

		if (obj->GetObjectName() == "Enemy01" ||
			obj->GetObjectName() == "Enemy02")
		{
			return false;
		}
	}
	return true;
}
