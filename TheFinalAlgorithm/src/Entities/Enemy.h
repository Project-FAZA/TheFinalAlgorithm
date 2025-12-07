#pragma once

#include <iostream>
#include "Entity.h"
#include "../Cooldown/Cooldown.h"
#include "../Managers/EffectsManager.h"
#include "../Managers/AudioManager.h"
#include "Bullet.h"
#include <vector>

enum class EnemyType
{
	NONE,
	BASIC,
	ADVANCED,
	TANK
};

class Enemy : public Entity
{
protected:
	int health = 100;
	Cooldown cooldown;

	float cellsToCross; // amount of cells to cross
	float attackingPoint = 100; // amount of pixels to cross, in order to attack grid;
	float speed;

public:
	Enemy(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0, float maxCooldown = 3, float s = 40, const std::string& img = "e1.png", float cToC = 5) : Entity(renderer, img, x, y, w, h), cooldown(maxCooldown), speed(s), cellsToCross(cToC)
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
				Attack();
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
		AudioManager::PlaySFX("explosion.wav");
		active = false;
		std::cout << "NO LONGER ACTIVE" << std::endl;
		EffectsManager::Add("Explosion", x, y, width, height, 12, 50);
	}

	virtual void TakeDamage(int dmg)
	{
		health -= dmg;
		std::cout << "HP: " << health << std::endl;
	}

	virtual void Attack()
	{
		new Bullet(renderer, x, y, x + 1, y, 500, 10, false);
	}

	virtual EnemyType GetType() const { return EnemyType::NONE; }

	int GetPriority() const { return health; }

	void SetAttackingPoint(float cellSize, float offset)
	{
		attackingPoint = offset + cellsToCross * cellSize;
	}
};