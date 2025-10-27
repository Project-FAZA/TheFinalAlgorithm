#pragma once
#include <vector>
#include "Entity.h"
#include "Bullet.h"
#include <iostream>

enum TowerType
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
	std::vector<Bullet*> bullets;

public:
	Tower(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0) : Entity(renderer, "Square.png", x, y, w, h) {}

	void Update() override
	{
		if (health == 0) std::cout << health;
	}

	virtual TowerType GetType() const { return TowerType::NONE; }
};