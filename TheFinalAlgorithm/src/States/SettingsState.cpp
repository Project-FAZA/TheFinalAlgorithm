#include "SettingsState.h"
#include "../Game/Game.h"
#include "../Managers/AssetsManager.h"
#include "../Managers/UIManager.h"
#include "../Globals.h"

void SettingsState::HandleInput(SDL_Event& e) {}

void SettingsState::Update() {}

void SettingsState::Render()
{
	static auto font = AssetsManager::LoadFont("PressStart2P-Regular.ttf", 40);
	SDL_Color c = { 255, 255, 255, 255 };

	int startX = SCREEN_WIDTH / 2;
	int startY = 300;
	int spacingY = 60;

	for (size_t i = 0; i < rootOpts.size(); ++i)
	{
		UIManager::DrawText(
			this->game->GetRenderer(),
			font,
			rootOpts[i].c_str(),
			c,
			startX,
			startY + (i * spacingY),
			true
		);
	}
}

