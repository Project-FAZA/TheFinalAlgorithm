#pragma once

#include "SDL3/SDL.h"
#include "../Tower.h"
#include "../Bullet.h"

class BasicTower : public Tower
{
private:
	Bullet* b;

public:
	BasicTower(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0) : Tower(renderer, x, y, w, h)
	{
	}

	void HandleInput(SDL_Event& e) override
	{
		if (e.type == SDL_EVENT_KEY_DOWN)
		{
			if (e.key.scancode == SDL_SCANCODE_RETURN)
			{
				SDL_Log("Shot!!");
				Shoot(0, 0);
			}
		}
	}

	void Update() override
	{
		Tower::Render();

		if (b && b->IsActive())
		{
			b->Update();
		}
		else
		{
			delete b;
			b = nullptr;
		}
	}

	void Render() override
	{
		Entity::Render();

		if (b && b->IsActive())
		{
			b->Render();
		}
		else
		{
			delete b;
			b = nullptr;
		}
	}

	void Shoot(float tx, float ty)
	{
		b = new Bullet(renderer, x, y, tx, ty, 500);
	}

	TowerType GetType() const override { return TowerType::BASIC; }
};