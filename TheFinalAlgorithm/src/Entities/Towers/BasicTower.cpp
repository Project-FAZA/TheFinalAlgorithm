#include "BasicTower.h"

#include "../Bullet.h"
#include "../Enemy.h"
#include "../../States/PlayState.h"

BasicTower::BasicTower(SDL_Renderer* renderer, float x, float y, float w, float h)
	: Tower(renderer, x, y, w, h, 3, "ex.png")
{
}

void BasicTower::HandleInput(SDL_Event& e)
{
	/*if (e.type == SDL_EVENT_KEY_DOWN)
	{
		if (e.key.scancode == SDL_SCANCODE_RETURN)
		{
			float tx = -1, ty = -1;

			FindTarget(&tx, &ty);
			Shoot(tx, ty);
		}
	}*/
}

void BasicTower::Update()
{
	Tower::Update();
}

void BasicTower::Render()
{
	Tower::Render();
}

void BasicTower::Attack()
{
	new Bullet(renderer, x + width / 2, y + height / 2, tx, ty, 500);
}

TowerType BasicTower::GetType() const { return TowerType::BASIC; }

bool BasicTower::TryFindTarget()
{
	auto& enemies = PlayState::instance->GetAllEnemies();

	if (enemies.empty())
		return false;

	float minDistSq = std::numeric_limits<float>::max();
	Enemy* closestEnemy = nullptr;

	float towerCenterX = x + (width / 2.0f);
	float towerCenterY = y + (height / 2.0f);

	float range = 300.0f; // Tower's range

	for (int i = 0; i < enemies.size(); i++)
	{
		Enemy* enemy = enemies[i];
		if (!enemy || !enemy->IsActive()) continue;

		float enemyCenterX = enemy->GetX() + (enemy->GetWidth() / 2.0f);
		float enemyCenterY = enemy->GetY() + (enemy->GetHeight() / 2.0f);

		float dx = enemyCenterX - towerCenterX;
		float dy = enemyCenterY - towerCenterY;
		float distSq = dx * dx + dy * dy;  // use squared distance

		if (distSq < minDistSq)
		{
			minDistSq = distSq;
			closestEnemy = enemy;
		}
	}

	// Check if closest enemy is within range (squared comparison)
	if (closestEnemy && minDistSq <= range * range)
	{
		tx = closestEnemy->GetX() + (closestEnemy->GetWidth() / 2.0f);
		ty = closestEnemy->GetY() + (closestEnemy->GetHeight() / 2.0f);
		return true;
	}

	return false;
}
