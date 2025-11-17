#pragma once
#include <vector>
#include "Entity.h"
#include "Bullet.h"
#include <iostream>

enum class TowerType
{
	NONE,
	BASIC,
	ADVANCED,
	SNIPER
};

class Tower : public Entity
{
protected:
	int health = 100;

public:
	Tower(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0) : Entity(renderer, "Square.png", x, y, w, h)
	{
	}

	virtual ~Tower() = default;

	void Update() override
	{
		if (health == 0) std::cout << health;
	}

	void Render() override
	{
		Entity::Render();
	}

	virtual TowerType GetType() const { return TowerType::NONE; }
};