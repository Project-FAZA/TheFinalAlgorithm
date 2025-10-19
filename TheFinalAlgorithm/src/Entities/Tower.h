#pragma once
#include "Entity.h"
#include<iostream>
using namespace std;

class Tower : public Entity
{

public:
	Tower(SDL_Renderer* renderer, float x, float y, int w = 0, int h = 0) : Entity(renderer, "Assets/Images/Background.bmp", x, y, w, h)
	{

	}

	void Update()
	{
		if (health == 0) cout << health;
	}
protected:
	int health = 100;

};