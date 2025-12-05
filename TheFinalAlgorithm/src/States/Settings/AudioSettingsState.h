#pragma once

#include "../../Managers/AssetsManager.h"
#include "../../Managers/UIManager.h"
#include "../SettingsState.h"

// AudioSettingsState implementation that uses SettingsState's selection variables
class AudioSettingsState : public State
{
private:
	SettingsState* settingsState; // Reference to parent to share selection vars
	std::vector<std::string> audioOpts = { "Master Volume", "Music Volume", "SFX Volume", "Back" };

public:
	AudioSettingsState(Game* g, SettingsState* parent) : State(g), settingsState(parent)
	{
		// Reset selection to 0 when entering audio settings
		settingsState->SetSelected(0);
	}

	void HandleInput(SDL_Event& e) override
	{
		if (e.type == SDL_EVENT_KEY_DOWN)
		{
			switch (e.key.scancode)
			{
			case SDL_SCANCODE_UP:
				settingsState->SetSelected((settingsState->GetSelected() - 1 + audioOpts.size()) % audioOpts.size());
				break;

			case SDL_SCANCODE_DOWN:
				settingsState->SetSelected((settingsState->GetSelected() + 1) % audioOpts.size());
				break;

			case SDL_SCANCODE_RETURN:
				if (settingsState->GetSelected() == 3) // Back
				{
					settingsState->Pop();
				}
				else if (settingsState->GetSelected() == 0) // Master Volume
				{
					SDL_Log("Master Volume settings selected");
				}
				else if (settingsState->GetSelected() == 1) // Music Volume
				{
					SDL_Log("Music Volume settings selected");
				}
				else if (settingsState->GetSelected() == 2) // SFX Volume
				{
					SDL_Log("SFX Volume settings selected");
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
		static SDL_Color green = { 255, 0, 150, 255 };
		static SDL_Color purple = { 255, 0, 255, 255 };

		// Draw title
		UIManager::DrawText(this->game->GetRenderer(), menuFont, "AUDIO SETTINGS", purple, GlobalSettings::GetScreenWidth() / 2.0, 150, true);

		// Draw selector arrow using shared selection variables
		UIManager::DrawText(this->game->GetRenderer(), font, ">", green, settingsState->GetSelectorX(), settingsState->GetSelectorY(), false);

		// Draw menu options (using AudioSettingsState's own options)
		for (int i = 0; i < audioOpts.size(); i++)
		{
			UIManager::DrawText(
				this->game->GetRenderer(),
				font,
				audioOpts[i].c_str(),
				(settingsState->GetSelected() != i) ? white : green,
				settingsState->GetOptionsX(),
				settingsState->GetStartY() + i * settingsState->GetSpacing(),
				false
			);
		}
	}
};