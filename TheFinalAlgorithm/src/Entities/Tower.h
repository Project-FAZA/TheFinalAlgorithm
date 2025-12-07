#pragma once
#include <vector>
#include <iostream>
#include "Entity.h"
#include "Bullet.h"
#include "../Managers/AudioManager.h"
#include <iostream>
#include "../Cooldown/Cooldown.h"

enum class TowerType
{
	NONE,
	BASIC,
	ADVANCED,
	SNIPER,
	BOMB
};

class Tower : public Entity
{
protected:
	int health = 100;
	Cooldown cooldown;

	float tx, ty;

public:
	Tower(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0, float maxCooldown = 3, const std::string& img = "ex.png") : Entity(renderer, img, x, y, w, h), cooldown(maxCooldown), tx(-1), ty(-1)
	{
	}

	virtual ~Tower() = default;

	void Update() override
	{
		if (health == 0) std::cout << health;

		cooldown.Update(Game::deltaTime);

		if (cooldown.Pending()) return;

		if (TryFindTarget())
		{
			AudioManager::PlaySFX("shoot.mp3");
			Attack();
			cooldown.Activate();
		}
	}

	void Render() override
	{
		Entity::Render();
	}

	virtual TowerType GetType() const { return TowerType::NONE; }

	virtual bool TryFindTarget() = 0;
	virtual void Attack() = 0;
};