#pragma once

#include <iostream>
#include "Entity.h"

enum class EnemyType
{
	NONE,
	BASIC,
	ADVANCED,
	TRAIN
};

class Enemy : public Entity
{
protected:
	int health = 100;

public:
	Enemy(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0) : Entity(renderer, "Square.png", x, y, w, h)
	{
	}

	virtual ~Enemy() = default;

	void Update() override
	{
		if (health <= 0) Die();
	}

	void Render()
	{
		Entity::Render();
	}

	void Die()
	{
		active = false;
		std::cout << "NO LONGER ACTIVE" << std::endl;
	}

	void TakeDamage(int dmg)
	{
		health -= dmg;
		std::cout << "HP: " << health << std::endl;
	}

	virtual EnemyType GetType() const { return EnemyType::NONE; }

	int GetPriority() const { return health; }
};