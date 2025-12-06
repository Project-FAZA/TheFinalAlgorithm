#pragma once

#include "../../Managers/AssetsManager.h"
#include "../../Managers/UIManager.h"
#include "../SettingsState.h"
#include "../../Globals.h"
#include "../../Game/Game.h"
#include <vector>
#include <string>

class PreferencesSettingsState : public State
{
private:
	SettingsState* settingsState;
	std::vector<std::string> prefOpts = { "Background", "Back" };

public:
	PreferencesSettingsState(Game* g, SettingsState* parent) : State(g), settingsState(parent)
	{
		settingsState->SetSelected(0);
	}

	void HandleInput(SDL_Event& e) override
	{
		if (e.type == SDL_EVENT_KEY_DOWN)
		{
			switch (e.key.scancode)
			{
			case SDL_SCANCODE_UP:
				settingsState->SetSelected((settingsState->GetSelected() - 1 + prefOpts.size()) % prefOpts.size());
				break;

			case SDL_SCANCODE_DOWN:
				settingsState->SetSelected((settingsState->GetSelected() + 1) % prefOpts.size());
				break;

			case SDL_SCANCODE_RETURN:
				if (settingsState->GetSelected() == 0) // Background
				{
					GlobalSettings::usesMainBg = !GlobalSettings::usesMainBg;
				}
				else if (settingsState->GetSelected() == 1) // Back
				{
					settingsState->Pop();
				}
				break;

			case SDL_SCANCODE_ESCAPE:
				settingsState->Pop();
				break;
			}
		}
	}

	void Update() override
	{
		float selectorTargetY = settingsState->GetStartY() + settingsState->GetSelected() * settingsState->GetSpacing();
		static bool initialized = false;
		if (!initialized)
		{
			settingsState->SetSelectorY(selectorTargetY);
			initialized = true;
		}

		float lerpFactor = 0.3f;
		float currentY = settingsState->GetSelectorY();
		settingsState->SetSelectorY(currentY + (selectorTargetY - currentY) * lerpFactor);
	}

	void Render() override
	{
		static auto menuFont = AssetsManager::LoadFont("Future Glitch.ttf", 100);
		static auto font = AssetsManager::LoadFont("PressStart2P-Regular.ttf", 40);

		static SDL_Color white = { 255, 255, 255, 255 };
		static SDL_Color mainColor = { 255, 0, 150, 255 };
		static SDL_Color purple = { 255, 0, 255, 255 };

		UIManager::DrawText(this->game->GetRenderer(), menuFont, "PREFERENCES", purple, GlobalSettings::GetScreenWidth() / 2.0, 150, true);
		UIManager::DrawText(this->game->GetRenderer(), font, ">", mainColor, settingsState->GetSelectorX(), settingsState->GetSelectorY(), false);

		for (int i = 0; i < prefOpts.size(); i++)
		{
			std::string text = prefOpts[i];
			if (i == 0)
				text += ": " + std::string(GlobalSettings::usesMainBg ? "BG1" : "BG2");

			UIManager::DrawText(
				this->game->GetRenderer(),
				font,
				text.c_str(),
				(settingsState->GetSelected() != i) ? white : mainColor,
				settingsState->GetOptionsX(),
				settingsState->GetStartY() + i * settingsState->GetSpacing(),
				false
			);
		}
	}
};