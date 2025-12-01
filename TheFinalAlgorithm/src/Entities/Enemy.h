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
	float attackingPoint; // amount of grid pixels to cross, in order to attack grid;
	float speed;

public:
	Enemy(SDL_Renderer* renderer, float x, float y, float aP, float w = 0, float h = 0, float maxCooldown = 3, float s = 40) : Entity(renderer, "e1.png", x, y, w, h), cooldown(maxCooldown), attackingPoint(aP), speed(s)
	{
	}

	virtual ~Enemy() = default;

	void Update() override
	{
		if (health <= 0) Die();

		cooldown.Update(Game::deltaTime);

		if (x >= attackingPoint)
		{
			if (!cooldown.Pending())
			{
				Shoot();
				cooldown.Activate();
			}
		}
		else
		{
			double dX = speed * Game::deltaTime;

			this->x += static_cast<float>(dX);
		}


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

	void Shoot()
	{
		new Bullet(renderer, x, y, x + 1, y, 500, 10, false);
	}

	virtual EnemyType GetType() const { return EnemyType::NONE; }

	int GetPriority() const { return health; }
};