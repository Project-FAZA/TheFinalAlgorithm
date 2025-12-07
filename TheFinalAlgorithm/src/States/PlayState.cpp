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
#include <iomanip>
#include "sstream"

PlayState* PlayState::instance = nullptr;

PlayState::PlayState(Game* g) : State(g), spawnCooldown(3), deadCooldown(3)
{
	gridEntity = new Grid(this->game->GetRenderer(), 100, 100, &selectedTab, &bits);
	gridEntity->Centralize();

	tst = new TowerSelectionTab(&selectedTab, this->game->GetRenderer());

	enemyWave = new EnemyWave(this->game->GetRenderer(), gridEntity);

	// Testing
	enemyWave->GenerateEnemies();

	instance = this;

	AudioManager::LoadMusic("Battle.mp3");
	AudioManager::PlayMusic(true);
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
	// Dead mode
	if (gridEntity->Dead())
	{
		deadCooldown.Update(this->game->deltaTime);
		if (!deadMode)
		{
			deadMode = true;
			deadCooldown.Activate();
			AudioManager::StopMusic();
			AudioManager::PlaySFX("GameOver.mp3");
			return;
		}
		else if (!deadCooldown.Pending())
		{
			this->game->ChangeState(new GameOverState(this->game, this->enemyWave->GetRound() - 1));
			return;
		}
		return;
	}
	// Dead mode end

	EffectsManager::UpdateAll();

	gridEntity->Update();

	spawnCooldown.Update(this->game->deltaTime);
	if (enemyWave->HasEnemiesToSpawn() && !spawnCooldown.Pending())
	{
		enemyWave->SpawnEnemy();
		spawnCooldown.Activate();
	}

	if (enemyWave->Empty())
	{
		enemyWave->NextRound();

		double newCooldown = spawnCooldown.GetMaxCooldown() * 0.9; // 10% faster
		if (newCooldown < 0.2) newCooldown = 0.2; // minimum limit
		spawnCooldown.SetMaxCooldown(newCooldown);
	}

	enemyWave->UpdateAll();
	// Update all bullets and remove destroyed ones
	UpdateAllBullets();

	CheckBulletCollisions();
	CheckEnemyCollisions();

	tst->Update();

}

void PlayState::Render()
{
	// Render the game world
	gridEntity->Render();
	enemyWave->RenderAll();
	RenderAllBullets();
	tst->Render();
	EffectsManager::RenderAll();

	static auto font = AssetsManager::LoadFont("PressStart2P-Regular.ttf", 30);
	SDL_Color white = { 255, 255, 255, 255 };

	std::stringstream ss;
	ss << std::fixed << std::setprecision(2) << bits;  // 2 decimal places
	std::string bitsStr = ss.str() + "B";

	UIManager::DrawText(
		this->game->GetRenderer(),
		font,
		bitsStr.c_str(),
		white,
		GlobalSettings::GetScreenWidth() - 150,
		50,
		true
	);

	UIManager::DrawText(this->game->GetRenderer(), font, ("Round: " + std::to_string(enemyWave->GetRound())).c_str(), white, GlobalSettings::GetScreenWidth() / 2, 50, true);

	// Base health on left side
	int baseHealth = gridEntity->GetHealth();
	SDL_Color healthColor = white;

	// Optional: Change color based on health
	if (baseHealth < 30)
		healthColor = { 255, 50, 50, 255 }; // Red when low
	else if (baseHealth < 70)
		healthColor = { 255, 255, 50, 255 }; // Yellow when medium

	UIManager::DrawText(
		this->game->GetRenderer(),
		font,
		("Base: " + std::to_string(baseHealth)).c_str(),
		healthColor,
		200,
		50,
		true
	);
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
