#pragma once

#include <vector>

#include "./State.h"
#include "../Cooldown/Cooldown.h"
#include "../Entities/Grid.h"
#include "../Entities/TowerSelectionTab.h"
#include "../DataStructures/EnemyWave.h"

class Bullet;
class Enemy;
class PlayState : public State
{
private:
	float offset = 150;

	Grid* gridEntity;

	TowerSelectionTab* tst;
	int selectedTab;

	std::vector<Bullet*> bullets;
	EnemyWave* enemyWave;

	Cooldown spawnCooldown;
	Cooldown deadCooldown;
	bool deadMode = false;

	float bits = 64; // coins
public:
	PlayState(Game* g);
	~PlayState();

	void HandleInput(SDL_Event& e) override;
	void Update() override;
	void Render() override;

	void AddBullet(Bullet* b);

	void UpdateAllBullets();
	void RenderAllBullets();
	void DeleteAllBullets();

	const std::vector<Enemy*>& GetAllEnemies() const;
	const Enemy* GetStrongestEnemy() const;

	void CheckBulletCollisions();
	void CheckEnemyCollisions();

	static PlayState* instance;
};