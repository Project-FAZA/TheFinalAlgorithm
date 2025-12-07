#pragma once


#include "SDL3/SDL.h"
#include "../Enemy.h"
#include "../Bullet.h"
#include "../../Game/Game.h"

class BasicEnemy : public Enemy
{
public:
	BasicEnemy(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0)
		: Enemy(renderer, x, y, w, h, 3, 80, "e1.png", 20)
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

	virtual void Attack() override
	{
		new Bullet(renderer, x, y, x + 1, y, 500, 10, false);
	}

	EnemyType GetType() const override { return EnemyType::BASIC; }
	int GetPriority() const override { return 1; }
};