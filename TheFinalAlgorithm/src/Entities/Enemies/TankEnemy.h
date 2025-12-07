#pragma once

#include "SDL3/SDL.h"
#include "../Enemy.h"
#include "../Bullet.h"
#include "../../Game/Game.h"

class TankEnemy : public Enemy
{
public:
	TankEnemy(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0)
		: Enemy(renderer, x, y, w, h, 8, 30, "e1.png", 20)
	{
	}

	void HandleInput(SDL_Event& e) override
	{
	}

	void Update() override
	{
		Enemy::Update();
	}

	void Render() override
	{
		Enemy::Render();
	}

	void TakeDamage(int amount) override
	{
		Enemy::TakeDamage(amount / 10); // only takes 10% of damage
	}

	virtual void Attack() override
	{
		new Bullet(renderer, x, y, x + 1, y, 300, 10, false);
	}

	EnemyType GetType() const override { return EnemyType::TANK; }
	int GetPriority() const override { return 10; }
};
