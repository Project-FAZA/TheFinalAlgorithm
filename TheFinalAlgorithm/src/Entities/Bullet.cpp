#include "Bullet.h"
#include "../States/PlayState.h"
#include "../Managers/AudioManager.h"

Bullet::Bullet(SDL_Renderer* renderer, float x, float y, float tx, float ty, float s, int dmg, bool f)
	: Entity(renderer, "b1.png", x, y, 10, 10)
{
	friendly = f;
	damage = dmg;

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
	AudioManager::PlaySFX("shoot.mp3");
}

void Bullet::Update()
{
	// SDL_Log("BULLET RUNNING, AT %f %f", x, y);

	x += dx * speed * Game::deltaTime;
	y += dy * speed * Game::deltaTime;

	if (x < 0 || x > GlobalSettings::GetScreenWidth() || y < 0 || y > GlobalSettings::GetScreenHeight())
		active = false;
}
