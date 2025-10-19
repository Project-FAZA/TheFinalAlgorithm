#pragma once
#include "Entity.h"
#include<iostream>
using namespace std;

class Tower : public Entity
{
protected:
	int health = 100;

public:
	Tower(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0) : Entity(renderer, "Assets/Images/Square.bmp", x, y, w, h) {}

	void Update() override
	{
		if (health == 0) cout << health;
	}
};