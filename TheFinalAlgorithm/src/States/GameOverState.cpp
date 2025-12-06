#include "GameOverState.h"
#include "../Game/Game.h"
#include "../Managers/UIManager.h"
#include "../Globals.h"
#include "../Managers/AssetsManager.h"
#include "MenuState.h"
#include "LeaderboardState.h"

GameOverState::GameOverState(Game* g) : State(g)
{
}

void GameOverState::HandleInput(SDL_Event& e)
{
	if (e.type == SDL_EVENT_KEY_DOWN)
	{
		if (e.key.key == SDLK_ESCAPE)
		{
			this->game->ChangeState(new MenuState(this->game));
		}
		else if (e.key.key == SDLK_RETURN)
		{
			this->game->ChangeState(new LeaderboardState(this->game));
		}
	}
}

void GameOverState::Update()
{
}

void GameOverState::Render()
{
	static auto titleFont = AssetsManager::LoadFont("Future Glitch.ttf", 140);

	if (!titleFont)
	{
		SDL_Log("[ERR] GameOver Title Font not found");
	}

	static auto font = AssetsManager::LoadFont("PressStart2P-Regular.ttf", 25);

	if (!font)
	{
		SDL_Log("[ERR] GameOver Font not found");
	}

	static SDL_Color white = { 255, 255, 255, 255 };
	static SDL_Color red = { 255, 50, 50, 255 };
	static SDL_Color mainColor = { 0, 255, 150, 255 };

	int centerX = GlobalSettings::GetScreenWidth() / 2;

	UIManager::DrawText(
		this->game->GetRenderer(),
		titleFont,
		"GAME OVER",
		red,
		centerX,
		180,
		true
	);

	UIManager::DrawText(
		this->game->GetRenderer(),
		font,
		"ENTER -> Leaderboard",
		mainColor,
		centerX,
		350,
		true
	);

	UIManager::DrawText(
		this->game->GetRenderer(),
		font,
		"ESC   -> Main Menu  ",
		white,
		centerX,
		420,
		true
	);
}

