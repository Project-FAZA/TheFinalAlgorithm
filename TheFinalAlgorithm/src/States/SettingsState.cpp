#include "SettingsState.h"
#include "../Game/Game.h"
#include "../Managers/AssetsManager.h"
#include "../Managers/UIManager.h"
#include "Settings/VideoSettingsState.h"
#include "Settings/AudioSettingsState.h"
#include "Settings/PreferencesSettingsState.h"
#include "MenuState.h"
#include "../Globals.h"
#include <SDL3/SDL_keycode.h>

void SettingsState::HandleInput(SDL_Event& e)
{
	// If stack is not empty, let the top state handle input
	if (!IsStackEmpty())
	{
		GetTopState()->HandleInput(e);
		return;
	}

	// Otherwise, handle input for the main settings menu
	if (e.type == SDL_EVENT_KEY_DOWN)
	{
		switch (e.key.scancode)
		{
		case SDL_SCANCODE_UP:
			selected = (selected - 1 + rootOpts.size()) % rootOpts.size();
			break;

		case SDL_SCANCODE_DOWN:
			selected = (selected + 1) % rootOpts.size();
			break;

		case SDL_SCANCODE_RETURN:
			if (selected == 0) // Preferences
			{
				Push(new PreferencesSettingsState(this->game, this));
			}
			else if (selected == 1) // Video
			{
				Push(new VideoSettingsState(this->game, this));
			}
			else if (selected == 2) // Audio
			{
				Push(new AudioSettingsState(this->game, this));
			}
			else if (selected == 3) // Back
			{
				this->game->ChangeState(new MenuState(this->game));
			}
			break;

		case SDL_SCANCODE_ESCAPE:
			this->game->ChangeState(new MenuState(this->game));
			break;
		}
	}
}

void SettingsState::Update()
{
	// If stack is not empty, update the top state
	if (!IsStackEmpty())
	{
		GetTopState()->Update();
		return;
	}

	// Otherwise, update the main settings menu
	float selectorTargetY = startY + selected * spacing;

	static bool initialized = false;
	if (!initialized)
	{
		selectorY = selectorTargetY;
		initialized = true;
	}

	float lerpFactor = 0.3f;
	selectorY += (selectorTargetY - selectorY) * lerpFactor;
}

void SettingsState::Render()
{
	// If stack is not empty, render the top state
	if (!IsStackEmpty())
	{
		GetTopState()->Render();
		return;
	}

	// Otherwise, render the main settings menu
	static auto menuFont = AssetsManager::LoadFont("Future Glitch.ttf", 100);
	static auto font = AssetsManager::LoadFont("PressStart2P-Regular.ttf", 40);

	static SDL_Color white = { 255, 255, 255, 255 };
	static SDL_Color mainColor = { 255, 0, 150, 255 };
	static SDL_Color purple = { 255, 0, 255, 255 };

	// Draw title
	UIManager::DrawText(this->game->GetRenderer(), menuFont, "SETTINGS", purple, GlobalSettings::GetScreenWidth() / 2.0, 150, true);

	// Draw selector arrow
	UIManager::DrawText(this->game->GetRenderer(), font, ">", mainColor, GetSelectorX(), selectorY, false);

	// Draw menu options (using SettingsState's own rootOpts)
	for (int i = 0; i < rootOpts.size(); i++)
	{
		UIManager::DrawText(
			this->game->GetRenderer(),
			font,
			rootOpts[i].c_str(),
			(selected != i) ? white : mainColor,
			GetOptionsX(),
			startY + i * spacing,
			false
		);
	}
}