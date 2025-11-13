#include "Bullet.h"
#include "../States/PlayState.h"

Bullet::Bullet(SDL_Renderer* renderer, float x, float y, float tx, float ty, float s, bool f)
	: Entity(renderer, "Square.png", x, y, 10, 10)
{
	friendly = f;
	float vx = tx - x;
	float vy = ty - y;
	float len = std::sqrt(vx * vx + vy * vy);

	if (len != 0)
	{
		dx = vx / len;
		dy = vy / len;
	}

	speed = s;

	PlayState::instance->AddBullet(this);
}

void Bullet::Update()
{
	// SDL_Log("BULLET RUNNING, AT %f %f", x, y);

	x += dx * speed * Game::deltaTime;
	y += dy * speed * Game::deltaTime;

	if (x < 0 || x > SCREEN_WIDTH || y < 0 || y > SCREEN_HEIGHT)
		active = false;
}
