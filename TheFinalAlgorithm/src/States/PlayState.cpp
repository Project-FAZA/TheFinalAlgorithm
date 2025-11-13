#include "PlayState.h"
#include "../Game/Game.h"
#include <SDL3/SDL.h>
#include <iostream>
#include "../Managers/UIManager.h"
#include "../Entities/Bullet.h"
#include "../Entities/Enemy.h"
#include "../Entities/Enemies/BasicEnemy.h"
#include <SDL3/SDL_events.h>
#include "../Globals.h"
#include "../Entities/Tower.h"

PlayState* PlayState::instance = nullptr;

BasicEnemy* enemy;
PlayState::PlayState(Game* g) : State(g)
{
	gridEntity = new Grid(this->game->GetRenderer(), 100, 100, &selectedTab);
	gridEntity->Centralize();

	tst = new TowerSelectionTab(&selectedTab, this->game->GetRenderer());
	enemy = new BasicEnemy(this->game->GetRenderer(), 0, 500, 50, 50);

	instance = this;
}

PlayState::~PlayState()
{
	DeleteAllBullets();
	delete gridEntity;
	delete tst;
	delete enemy;
}

void PlayState::HandleInput(SDL_Event& e)
{
	gridEntity->HandleInput(e);
	tst->HandleInput(e);
}


void PlayState::Update()
{
	SDL_Log("Enemy (%f, %f)", enemy->GetX(), enemy->GetY());
	gridEntity->Update();
	enemy->Update();
	// Update all bullets and remove destroyed ones
	UpdateAllBullets();

	CheckBulletCollisions();

	tst->Update();
}

void PlayState::Render()
{
	gridEntity->Render();
	enemy->Render();

	// Render all active bullets
	RenderAllBullets();

	tst->Render();
}

void PlayState::AddBullet(Bullet* b)
{
	bullets.push_back(b);
}

void PlayState::UpdateAllBullets()
{
	for (size_t i = 0; i < bullets.size();)
	{
		Bullet* b = bullets[i];
		b->Update();

		if (!b->IsActive())
		{
			delete b;
			bullets[i] = bullets.back();
			bullets.pop_back();
		}
		else
		{
			++i;
		}
	}
}

void PlayState::RenderAllBullets()
{
	for (Bullet* b : bullets)
	{
		if (b->IsActive())
			b->Render();
	}
}

void PlayState::DeleteAllBullets()
{
	for (Bullet* b : bullets)
	{
		delete b;
	}

	int n = bullets.size();
	bullets.clear();

	SDL_Log("[DEBUG] Cleared %d bullets.", n);
}

std::vector<Enemy*> PlayState::GetAllEnemies()
{
	std::vector<Enemy*> enemies;
	enemies.push_back(enemy);
	return enemies;
}

void PlayState::CheckBulletCollisions()
{
	float x = gridEntity->GetX();
	float y = gridEntity->GetY();

	for (auto* bullet : bullets)
	{
		if (!bullet) continue;

		SDL_FRect bRect = bullet->GetRect();

		if (bullet->friendly)
		{
			for (auto* enemy : GetAllEnemies())
			{
				SDL_Log("Total: %d", GetAllEnemies().size());
				auto enemyRect = enemy->GetRect();
				if (SDL_HasRectIntersectionFloat(&bRect, &enemyRect))
				{

					SDL_Log("[DEBUG] Bullet hit enemy -> Damage reduced");
					bullet->SetActive(false);
				}
			}
		}
		else
		{
			for (int i = 0; i < GRID_ROWS; i++)
			{
				for (int j = 0; j < GRID_COLS; j++)
				{

					if (!gridEntity->IsBase(i, j)) continue;

					SDL_FRect baseRect;
					baseRect.x = x + j * cellSize;
					baseRect.y = y + i * cellSize;
					baseRect.w = cellSize;
					baseRect.h = cellSize;

					if (SDL_HasRectIntersectionFloat(&bRect, &baseRect))
					{
						gridEntity->ReduceHealth(10); // example: reduce 10 damage
						SDL_Log("[DEBUG] Bullet hit base -> Damage reduced");
						bullet->SetActive(false);
					}
				}
			}
		}
	}
}
