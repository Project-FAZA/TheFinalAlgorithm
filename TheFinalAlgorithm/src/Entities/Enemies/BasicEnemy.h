#pragma once


#include "SDL3/SDL.h"
#include "../Enemy.h"
#include "../Bullet.h"
#include "../../Game/Game.h"

class BasicEnemy : public Enemy
{
public:
	BasicEnemy(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0)
		: Enemy(renderer, x, y, w, h)
	{
	}

	void HandleInput(SDL_Event& e) override
	{
		if (e.type == SDL_EVENT_KEY_DOWN)
		{
			if (e.key.scancode == SDL_SCANCODE_RETURN)
			{
				Shoot(500, 500);
			}
		}
	}

	void Update() override
	{
		Enemy::Update();

		double dX = 40.0 * Game::deltaTime;

		this->x += static_cast<float>(dX);
	}

	void Render() override
	{
		Enemy::Render();
	}

	void Shoot(float tx, float ty)
	{
		new Bullet(renderer, x, y, tx, ty, 500, false);
	}

	EnemyType GetType() const override { return EnemyType::BASIC; }
};