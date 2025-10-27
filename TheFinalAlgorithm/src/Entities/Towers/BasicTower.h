#pragma once

#include "SDL3/SDL.h"
#include "../Tower.h"
#include "../Bullet.h"

class BasicTower : public Tower
{
public:
	BasicTower(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0)
		: Tower(renderer, x, y, w, h)
	{
	}

	void HandleInput(SDL_Event& e) override
	{
		if (e.type == SDL_EVENT_KEY_DOWN)
		{
			if (e.key.scancode == SDL_SCANCODE_RETURN)
			{
				Shoot(0, 0);
			}
		}
	}

	void Update() override
	{
		Tower::Render();

		// Update all bullets and remove destroyed ones
		for (size_t i = 0; i < bullets.size();)
		{
			Bullet* b = bullets[i];
			b->Update();

			if (!b->IsActive())
			{
				delete b;
				bullets[i] = bullets.back();
				bullets.pop_back();
			}
			else
			{
				++i;
			}
		}
	}

	void Render() override
	{
		Entity::Render();

		// Render all active bullets
		for (Bullet* b : bullets)
		{
			if (b->IsActive())
				b->Render();
		}
	}

	void Shoot(float tx, float ty)
	{
		bullets.push_back(new Bullet(renderer, x, y, tx, ty, 500));
	}

	TowerType GetType() const override { return TowerType::BASIC; }

	~BasicTower()
	{
		// Clean up remaining bullets
		for (Bullet* b : bullets)
			delete b;
		bullets.clear();
	}
};