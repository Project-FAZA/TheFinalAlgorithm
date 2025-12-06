#pragma once

#include <SDL3/SDL.h>
#include <iostream>
#include "../SettingsState.h"
#include <string>

// VideoSettingsState implementation that uses SettingsState's selection variables
class VideoSettingsState : public State
{
private:
	SettingsState* settingsState; // Reference to parent to share selection vars
	std::vector<std::string> videoOpts = { "Resolution", "Fullscreen", "Back" };

public:
	VideoSettingsState(Game* g, SettingsState* parent) : State(g), settingsState(parent)
	{
		// Reset selection to 0 when entering video settings
		settingsState->SetSelected(0);
	}

	void HandleInput(SDL_Event& e) override
	{
		if (e.type == SDL_EVENT_KEY_DOWN)
		{
			switch (e.key.scancode)
			{
			case SDL_SCANCODE_UP:
				settingsState->SetSelected((settingsState->GetSelected() - 1 + videoOpts.size()) % videoOpts.size());
				break;

			case SDL_SCANCODE_DOWN:
				settingsState->SetSelected((settingsState->GetSelected() + 1) % videoOpts.size());
				break;

			case SDL_SCANCODE_RETURN:
				if (settingsState->GetSelected() == 2) // Back
				{
					settingsState->Pop();
				}
				else if (settingsState->GetSelected() == 0) // Resolution
				{
					SDL_Log("Resolution settings selected");
				}
				else if (settingsState->GetSelected() == 1) // Fullscreen
				{
					GlobalSettings::fullScreen = !GlobalSettings::fullScreen;
					SDL_SetWindowFullscreen(this->game->GetWindow(), GlobalSettings::fullScreen);
					settingsState->RefreshLayout();
					SDL_Log("Fullscreen settings selected");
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
		videoOpts[0] = "Resolution: " + std::to_string(GlobalSettings::GetScreenWidth()) + " x " + std::to_string(GlobalSettings::GetScreenHeight());
		std::string add = GlobalSettings::fullScreen ? "On" : "Off";
		videoOpts[1] = "Fullscreen: " + add;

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

		// Draw title
		UIManager::DrawText(this->game->GetRenderer(), menuFont, "VIDEO SETTINGS", purple, GlobalSettings::GetScreenWidth() / 2.0, 150, true);

		// Draw selector arrow using shared selection variables
		UIManager::DrawText(this->game->GetRenderer(), font, ">", mainColor, settingsState->GetSelectorX(), settingsState->GetSelectorY(), false);

		// Draw menu options (using VideoSettingsState's own options)
		for (int i = 0; i < videoOpts.size(); i++)
		{
			UIManager::DrawText(
				this->game->GetRenderer(),
				font,
				videoOpts[i].c_str(),
				(settingsState->GetSelected() != i) ? white : mainColor,
				settingsState->GetOptionsX(),
				settingsState->GetStartY() + i * settingsState->GetSpacing(),
				false
			);
		}
	}
};