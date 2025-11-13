#include "BasicTower.h"

#include "../Bullet.h"
#include "../Enemy.h"
#include "../../States/PlayState.h"

BasicTower::BasicTower(SDL_Renderer* renderer, float x, float y, float w, float h)
	: Tower(renderer, x, y, w, h)
{
}

void BasicTower::HandleInput(SDL_Event& e)
{
	if (e.type == SDL_EVENT_KEY_DOWN)
	{
		if (e.key.scancode == SDL_SCANCODE_RETURN)
		{
			float tx = -1, ty = -1;

			FindTarget(&tx, &ty);
			Shoot(tx, ty);
		}
	}
}

void BasicTower::Update()
{

}

void BasicTower::Render()
{
	Entity::Render();

	// Render all active bullets
	/*for (Bullet* b : bullets)
	{
	if (b->IsActive())
	b->Render();
	}*/
}

void BasicTower::Shoot(float tx, float ty)
{
	new Bullet(renderer, x, y, tx, ty, 500);
}

TowerType BasicTower::GetType() const { return TowerType::BASIC; }

void BasicTower::FindTarget(float* tx, float* ty)
{
	Enemy* e = PlayState::instance->GetAllEnemies()[0];

	if (!e) return;

	*tx = e->GetX() + (e->GetWidth() / 2.0);
	*ty = e->GetY() + (e->GetHeight() / 2.0);
}
