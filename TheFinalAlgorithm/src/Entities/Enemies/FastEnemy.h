#pragma once

#include "SDL3/SDL.h"
#include "../Enemy.h"
#include "../Bullet.h"
#include "../../Game/Game.h"

class FastEnemy : public Enemy
{
private:
	float zigzagTimer;

public:
	FastEnemy(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0)
		: Enemy(renderer, x, y, w, h, 1.8f, 120.0f, "e1.png", 18),
		zigzagTimer(0.0f)
	{
		health = 45;
	}

	void HandleInput(SDL_Event& e) override
	{
	}

	void Update() override
	{
		Enemy::Update();

		if (x < attackingPoint)
		{
			zigzagTimer += Game::deltaTime * 5.0f;
			float offset = sin(zigzagTimer) * 100.0f;
			y += offset * Game::deltaTime;
		}
	}

	void Render() override
	{
		Enemy::Render();
	}

	virtual void Attack() override
	{
		new Bullet(renderer, x, y, x + 1, y, 700, 4, false);
	}

	EnemyType GetType() const override
	{
		return EnemyType::FAST;
	}
	int GetPriority() const override { return 5; }
};