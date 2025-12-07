#include "LeaderboardState.h"
#include "../Game/Game.h"
#include "../Globals.h"
#include "../Managers/AssetsManager.h"
#include "../Managers/UIManager.h"

#include <sstream>
#include <iomanip>
#include "../Leaderboard/Leaderboard.h"
#include "../Managers/AudioManager.h"
#include "MenuState.h"

LeaderboardState::LeaderboardState(Game* g) : State(g)
{
	GetRecords();
}

void LeaderboardState::GetRecords()
{
	records = Leaderboard::Load();

	while (records.size() < visibleCount)
	{
		records.push_back({ "___", 0 });
	}
}


void LeaderboardState::HandleInput(SDL_Event& e)
{
	if (e.type == SDL_EVENT_KEY_DOWN)
	{
		if (e.key.key == SDLK_DOWN)
		{
			if (scrollIndex + visibleCount < records.size())
				scrollIndex++;
		}
		else if (e.key.key == SDLK_UP)
		{
			if (scrollIndex > 0)
				scrollIndex--;
		}
		else if (e.key.key == SDLK_RETURN)
		{
			AudioManager::StopMusic();
			this->game->ChangeState(new MenuState(this->game));
		}
	}
}


void LeaderboardState::Update()
{
}

void LeaderboardState::Render()
{
	static auto titleFont = AssetsManager::LoadFont("Future Glitch.ttf", 65);
	static SDL_Color mainColor = { 0, 255, 150, 255 };

	SDL_Renderer* renderer = game->GetRenderer();

	float centerX = GlobalSettings::GetScreenWidth() / 2.0f;
	float centerY = GlobalSettings::GetScreenHeight() / 2.0f;

	// ---- ARCADE MACHINE ----
	static SDL_Texture* arcadeTex =
		AssetsManager::LoadTex(renderer, "Arcade.png");

	if (!arcadeTex)
		return;

	float texW = 0, texH = 0;
	SDL_GetTextureSize(arcadeTex, &texW, &texH);

	SDL_FRect dst;
	dst.w = texW * 1.18;
	dst.h = texH * 1.18;
	dst.x = centerX - dst.w / 2.0f;
	dst.y = centerY - dst.h / 2.0f + 300; // push down slightly under title

	SDL_RenderTexture(renderer, arcadeTex, nullptr, &dst);

	// ---- TITLE ----
	UIManager::DrawText(
		renderer,
		titleFont,
		"LEADERBOARD",
		mainColor,
		centerX,
		GlobalSettings::GetScreenHeight() / 2.0f - 260,
		true
	);


	// Display records
	static auto scoreFont = AssetsManager::LoadFont("PressStart2P-Regular.ttf", 20);
	static SDL_Color green = { 0, 247, 255, 200 };

	float startY = centerY - 30;   // inside arcade screen
	float lineSpacing = 35;

	for (int i = 0; i < visibleCount; i++)
	{
		int recordIndex = scrollIndex + i;
		if (recordIndex >= records.size())
			break;

		const auto& rec = records[recordIndex];

		// Format with proper alignment using stringstream
		std::stringstream ss;
		ss << std::setw(2) << std::right << (recordIndex + 1) << ". "
			<< std::setw(3) << std::left << rec.first << "    "
			<< std::setw(5) << std::right << rec.second;

		std::string line = ss.str();

		UIManager::DrawText(
			renderer,
			scoreFont,
			line.c_str(),
			green,
			centerX - 15,
			startY + i * lineSpacing,
			true
		);
	}
}
