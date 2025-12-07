#include "BombTower.h"
#include "../../States/PlayState.h"

BombTower::BombTower(SDL_Renderer* renderer, float x, float y, float w, float h)
	: Tower(renderer, x, y, w, h, 3, "bomb.png")
{
}

void BombTower::HandleInput(SDL_Event& e)
{
}

void BombTower::Update()
{
	auto& enemies = PlayState::instance->GetAllEnemies();

	for (int i = 0; i < enemies.size(); ++i)
	{
		auto rect1 = GetRect();
		auto rect2 = enemies[i]->GetRect();

		if (SDL_HasRectIntersectionFloat(&rect1, &rect2))
		{
			enemies[i]->TakeDamage(100);
			active = false;
		}
	}
}

void BombTower::Render()
{
	Tower::Render();
}

TowerType BombTower::GetType() const
{
	return TowerType::BOMB;
}

bool BombTower::TryFindTarget()
{
	return false;
}

void BombTower::Attack()
{
}
