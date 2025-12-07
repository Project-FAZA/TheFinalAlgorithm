#include "PlayState.h"
#include "../Game/Game.h"
#include <SDL3/SDL.h>
#include <iostream>
#include "../Managers/UIManager.h"
#include "../Entities/Bullet.h"
#include "../Entities/Enemy.h"
#include "../Entities/Enemies/BasicEnemy.h"
#include "GameOverState.h"
#include <SDL3/SDL_events.h>
#include "../Globals.h"
#include "../Entities/Tower.h"
#include "../Managers/EffectsManager.h"
#include "../Managers/AudioManager.h"

PlayState* PlayState::instance = nullptr;

PlayState::PlayState(Game* g) : State(g), spawnCooldown(3)
{
	gridEntity = new Grid(this->game->GetRenderer(), 100, 100, &selectedTab, &bits);
	gridEntity->Centralize();

	tst = new TowerSelectionTab(&selectedTab, this->game->GetRenderer());

	enemyWave = new EnemyWave(this->game->GetRenderer(), gridEntity);

	// Testing
	enemyWave->GenerateEnemies();

	instance = this;

	AudioManager::LoadMusic("Battle.mp3");
	AudioManager::PlayMusic(-1);
}

PlayState::~PlayState()
{
	DeleteAllBullets();

	delete gridEntity;
	delete tst;
	delete enemyWave;
}

void PlayState::HandleInput(SDL_Event& e)
{
	gridEntity->HandleInput(e);
	tst->HandleInput(e);
}


void PlayState::Update()
{
	EffectsManager::UpdateAll();

	gridEntity->Update();

	spawnCooldown.Update(this->game->deltaTime);
	if (enemyWave->HasEnemiesToSpawn() && !spawnCooldown.Pending())
	{
		enemyWave->SpawnEnemy();
		spawnCooldown.Activate();
	}

	if (enemyWave->Empty()) enemyWave->NextRound();

	enemyWave->UpdateAll();
	// Update all bullets and remove destroyed ones
	UpdateAllBullets();

	CheckBulletCollisions();
	CheckEnemyCollisions();

	tst->Update();

	if (gridEntity->Dead()) this->game->ChangeState(new GameOverState(this->game, this->enemyWave->GetRound() - 1));
}

void PlayState::Render()
{

	gridEntity->Render();

	enemyWave->RenderAll();

	// Render all active bullets
	RenderAllBullets();

	tst->Render();

	EffectsManager::RenderAll();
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

	SDL_Log("[CLEANUP] Cleared %d bullets.", n);
}

const std::vector<Enemy*>& PlayState::GetAllEnemies() const
{
	return enemyWave->GetAllEnemies();
}

const Enemy* PlayState::GetStrongestEnemy() const
{
	return enemyWave->GetStrongest();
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
				auto enemyRect = enemy->GetRect();
				if (SDL_HasRectIntersectionFloat(&bRect, &enemyRect))
				{

					SDL_Log("[DEBUG] Bullet hit enemy -> Damage reduced");
					bits += bullet->damage / 10;
					enemy->TakeDamage(bullet->damage);
					bullet->SetActive(false);
				}
			}
		}
		else
		{
			float cellSize = gridEntity->GetCellSize();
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
						gridEntity->ReduceHealth(bullet->damage); // example: reduce 10 damage
						SDL_Log("[DEBUG] Bullet hit base -> Damage reduced");
						bullet->SetActive(false);
					}
				}
			}
		}
	}
}

void PlayState::CheckEnemyCollisions()
{
	float x = gridEntity->GetX();
	float y = gridEntity->GetY();
	float cellSize = gridEntity->GetCellSize();

	for (auto* enemy : GetAllEnemies())
	{
		if (!enemy || !enemy->IsActive()) continue;

		SDL_FRect enemyRect = enemy->GetRect();

		for (int i = 0; i < GRID_ROWS; i++)
		{
			bool toBreak = false;
			for (int j = 0; j < GRID_COLS; j++)
			{
				if (!gridEntity->IsBase(i, j)) continue;

				SDL_FRect baseRect;
				baseRect.x = x + j * cellSize;
				baseRect.y = y + i * cellSize;
				baseRect.w = cellSize;
				baseRect.h = cellSize;

				if (SDL_HasRectIntersectionFloat(&enemyRect, &baseRect))
				{
					SDL_Log("[DEBUG] Enemy collided with base -> Base damaged");

					gridEntity->ReduceHealth(10);   // base takes damage
					enemy->SetActive(false);        // enemy dies on impact (optional)

					toBreak = true;
					break;
				}
			}

			if (toBreak) break;
		}
	}
}
