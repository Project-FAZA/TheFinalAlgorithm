#pragma once

#include <cmath>
#include <SDL3/SDL_render.h>
#include "../Game/Game.h"
#include "Entity.h"
#include "../Globals.h"

class Bullet : public Entity
{
private:
	float dx = 0, dy = 0;
	float speed = 0;

public:
	Bullet(SDL_Renderer* renderer, float x, float y, float tx, float ty, float s)
		: Entity(renderer, "Square.png", x, y, 10, 10)
	{
		float vx = tx - x;
		float vy = ty - y;
		float len = std::sqrt(vx * vx + vy * vy);

		if (len != 0)
		{
			dx = vx / len;
			dy = vy / len;
		}

		speed = s;
	}

	void Update() override
	{
		// SDL_Log("BULLET RUNNING, AT %f %f", x, y);

		x += dx * speed / Game::fps;
		y += dy * speed / Game::fps;

		if (x < 0 || x > SCREEN_WIDTH || y < 0 || y > SCREEN_HEIGHT)
			active = false;
	}
};