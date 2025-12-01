#pragma once


#include "SDL3/SDL.h"
#include "../Enemy.h"
#include "../Bullet.h"
#include "../../Game/Game.h"

class BasicEnemy : public Enemy
{
public:
	BasicEnemy(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0)
		: Enemy(renderer, x, y, 300, w, h)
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

	EnemyType GetType() const override { return EnemyType::BASIC; }
};