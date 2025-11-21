#pragma once

#include <iostream>
#include "Entity.h"
#include "../Cooldown/Cooldown.h"
#include "Bullet.h"
#include <vector>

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
	Cooldown cooldown;

public:
	Enemy(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0, float maxCooldown = 3) : Entity(renderer, "e1.png", x, y, w, h), cooldown(maxCooldown)
	{
	}

	virtual ~Enemy() = default;

	void Update() override
	{
		if (health <= 0) Die();

		cooldown.Update(Game::deltaTime);

		if (cooldown.Pending()) return;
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