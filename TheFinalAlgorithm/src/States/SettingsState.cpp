#include "SettingsState.h"
#include "../Game/Game.h"
#include "../Managers/AssetsManager.h"
#include "../Managers/UIManager.h"

void SettingsState::HandleInput(SDL_Event& e) {}

void SettingsState::Update() {}

void SettingsState::Render()
{
	static auto font = AssetsManager::LoadFont("PressStart2P-Regular.ttf", 40);

	SDL_Color c = { 255, 255, 255, 255 };

	UIManager::DrawText(this->game->GetRenderer(), font, "Resolution : 1920 X 1080", c, 50, 200);
}
