#include "SniperTower.h"

#include "../Bullet.h"
#include "../Enemy.h"
#include "../../States/PlayState.h"

SniperTower::SniperTower(SDL_Renderer* renderer, float x, float y, float w, float h)
	: Tower(renderer, x, y, w, h, 7, "sniper1.png")
{
}

void SniperTower::HandleInput(SDL_Event& e)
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

void SniperTower::Update()
{
	Tower::Update();
}

void SniperTower::Render()
{
	Tower::Render();
}

void SniperTower::Attack()
{
	new Bullet(renderer, x + width / 2, y + height / 2, tx, ty, 1000, 50);
}

TowerType SniperTower::GetType() const { return TowerType::SNIPER; }

bool SniperTower::TryFindTarget()
{
	auto& enemies = PlayState::instance->GetAllEnemies();

	if (enemies.empty())
	{
		return false;
	}

	float maxDist = std::numeric_limits<float>::min();
	Enemy* furthestEnemy = nullptr;

	float towerCenterX = x + (width / 2.0f);
	float towerCenterY = y + (height / 2.0f);

	for (int i = 0; i < enemies.size(); i++)
	{
		Enemy* enemy = enemies[i];

		if (!enemy || !enemy->IsActive()) continue;

		float enemyCenterX = enemy->GetX() + (enemy->GetWidth() / 2.0f);
		float enemyCenterY = enemy->GetY() + (enemy->GetHeight() / 2.0f);

		float dx = enemyCenterX - towerCenterX;
		float dy = enemyCenterY - towerCenterY;
		float dist = std::sqrt(dx * dx + dy * dy);

		if (dist > maxDist)
		{
			maxDist = dist;
			furthestEnemy = enemy;
		}
	}

	// If we found a valid target
	if (furthestEnemy)
	{
		tx = furthestEnemy->GetX() + (furthestEnemy->GetWidth() / 2.0f);
		ty = furthestEnemy->GetY() + (furthestEnemy->GetHeight() / 2.0f);
		return true;
	}

	return false;
}
