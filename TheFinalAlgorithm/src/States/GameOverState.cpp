#include "GameOverState.h"
#include <sstream>
#include "../Game/Game.h"
#include "../Managers/UIManager.h"
#include "../Globals.h"
#include "../Managers/AssetsManager.h"
#include "MenuState.h"
#include "LeaderboardState.h"
#include "../Leaderboard/Leaderboard.h"

GameOverState::GameOverState(Game* g, int score) : State(g), finalScore(score)
{
	playerName = "ABC";
	nameIndex = 0;
}

void GameOverState::HandleInput(SDL_Event& e)
{
	if (e.type == SDL_EVENT_KEY_DOWN)
	{
		if (e.key.key >= SDLK_A && e.key.key <= SDLK_Z)
		{
			if (((char)e.key.key >= 'a') && ((char)e.key.key <= 'z')) e.key.key -= 32;

			playerName[nameIndex] = (char)e.key.key;
			nameIndex = (nameIndex + 1) % 3;
		}
		else if (e.key.key == SDLK_RETURN)
		{
			// Name entry complete - add to leaderboard
			Leaderboard::AddScore(playerName, finalScore);

			// Go to leaderboard
			this->game->ChangeState(new LeaderboardState(this->game));
		}
		else if (e.key.key == SDLK_BACKSPACE || e.key.key == SDLK_LEFT)
		{
			// Move back one letter
			nameIndex = (nameIndex - 1 + 3) % 3;
		}
		else if (e.key.key == SDLK_RIGHT)
		{
			nameIndex = (nameIndex + 1) % 3;
		}
		else if (e.key.key == SDLK_ESCAPE)
		{
			// Skip leaderboard, go to main menu
			this->game->ChangeState(new MenuState(this->game));
		}

	}
}

void GameOverState::Update()
{
}

void GameOverState::Render()
{
	static auto titleFont = AssetsManager::LoadFont("Future Glitch.ttf", 140);
	static auto font = AssetsManager::LoadFont("PressStart2P-Regular.ttf", 25);
	static auto nameFont = AssetsManager::LoadFont("PressStart2P-Regular.ttf", 40);

	static SDL_Color white = { 255, 255, 255, 255 };
	static SDL_Color red = { 255, 50, 50, 255 };
	static SDL_Color mainColor = { 0, 255, 150, 255 };
	static SDL_Color yellow = { 255, 255, 0, 255 };
	static SDL_Color gray = { 150, 150, 150, 255 };

	float centerX = GlobalSettings::GetScreenWidth() / 2.0f;
	float centerY = GlobalSettings::GetScreenHeight() / 2.0f;

	UIManager::DrawText(
		this->game->GetRenderer(),
		titleFont,
		"GAME OVER",
		red,
		centerX,
		150,
		true
	);

	std::stringstream scoreText;
	scoreText << "SCORE: " << finalScore;

	UIManager::DrawText(
		this->game->GetRenderer(),
		font,
		scoreText.str().c_str(),
		mainColor,
		centerX,
		centerY - 120,
		true
	);

	UIManager::DrawText(
		this->game->GetRenderer(),
		font,
		"ENTER YOUR NAME:",
		white,
		centerX,
		centerY - 60,
		true
	);

	for (int i = 0; i < 3; i++)
	{
		std::string letterStr(1, playerName[i]);
		SDL_Color color = (i == nameIndex) ? yellow : white;

		UIManager::DrawText(
			this->game->GetRenderer(),
			nameFont,
			letterStr.c_str(),
			color,
			centerX - 40 + (i * 40),
			centerY - 10,
			true
		);
	}

	SDL_SetRenderDrawColor(this->game->GetRenderer(), yellow.r, yellow.g, yellow.b, yellow.a);
	SDL_RenderLine(this->game->GetRenderer(),
		centerX - 60 + (nameIndex * 40), centerY + 35,
		centerX - 26 + (nameIndex * 40), centerY + 35
	);

	UIManager::DrawText(
		this->game->GetRenderer(),
		font,
		"A-Z:   SELECT LETTER   ",
		gray,
		centerX,
		centerY + 80,
		true
	);

	UIManager::DrawText(
		this->game->GetRenderer(),
		font,
		"ENTER: SUBMIT          ",
		mainColor,
		centerX,
		centerY + 120,
		true
	);

	UIManager::DrawText(
		this->game->GetRenderer(),
		font,
		"ESC:   SKIP LEADERBOARD",
		gray,
		centerX,
		centerY + 160,
		true
	);
}
