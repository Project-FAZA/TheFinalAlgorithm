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
	Bullet(SDL_Renderer* renderer, float x, float y, float tx, float ty, float s);

	void Update() override;
};