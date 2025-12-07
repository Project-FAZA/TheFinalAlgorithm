#include "AdvancedTower.h"
#include "../../States/PlayState.h"

AdvancedTower::AdvancedTower(SDL_Renderer* renderer, float x, float y, float w, float h)
	: Tower(renderer, x, y, w, h, 5, "advanced1.png")
{
}

void AdvancedTower::HandleInput(SDL_Event& e)
{
}

void AdvancedTower::Update()
{
	Tower::Update();
}

void AdvancedTower::Render()
{
	Tower::Render();
}

TowerType AdvancedTower::GetType() const
{
	return TowerType::ADVANCED;
}

bool AdvancedTower::TryFindTarget()
{
	auto* enemy = PlayState::instance->GetStrongestEnemy();

	if (enemy == nullptr) return false;

	tx = enemy->GetX() + enemy->GetWidth() / 2.0f;
	ty = enemy->GetY() + enemy->GetHeight() / 2.0f;

	return true;
}

void AdvancedTower::Attack()
{
	new Bullet(renderer, x + width / 2, y + height / 2, tx, ty, 600, 30);
}
