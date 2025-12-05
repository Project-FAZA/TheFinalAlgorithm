#pragma once

#include "../../Managers/AssetsManager.h"
#include "../../Managers/UIManager.h"
#include "../SettingsState.h"

// AudioSettingsState implementation that uses SettingsState's selection variables
class AudioSettingsState : public State
{
private:
	SettingsState* settingsState;
	std::vector<std::string> audioOpts = { "Master Volume", "Music Volume", "SFX Volume", "Back" };

	// Slider size
	float sliderWidth = 300;
	float sliderHeight = 20;

	float clamp(float value, float minVal, float maxVal)
	{
		if (value < minVal) return minVal;
		if (value > maxVal) return maxVal;
		return value;
	}
public:
	AudioSettingsState(Game* g, SettingsState* parent) : State(g), settingsState(parent)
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
				settingsState->SetSelected((settingsState->GetSelected() - 1 + audioOpts.size()) % audioOpts.size());
				break;

			case SDL_SCANCODE_DOWN:
				settingsState->SetSelected((settingsState->GetSelected() + 1) % audioOpts.size());
				break;

			case SDL_SCANCODE_LEFT:
				AdjustVolume(-10);
				break;

			case SDL_SCANCODE_RIGHT:
				AdjustVolume(10);
				break;

			case SDL_SCANCODE_RETURN:
				if (settingsState->GetSelected() == 3) // Back
					settingsState->Pop();
				break;

			case SDL_SCANCODE_ESCAPE:
				settingsState->Pop();
				break;
			}
		}
	}

	void AdjustVolume(int delta)
	{
		int sel = settingsState->GetSelected();
		if (sel == 0) GlobalSettings::masterVolume = clamp(GlobalSettings::masterVolume + delta, 0, 100);
		else if (sel == 1) GlobalSettings::musicVolume = clamp(GlobalSettings::musicVolume + delta, 0, 100);
		else if (sel == 2) GlobalSettings::sfxVolume = clamp(GlobalSettings::sfxVolume + delta, 0, 100);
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
		static SDL_Color gray = { 100, 100, 100, 255 };

		// Draw title
		UIManager::DrawText(this->game->GetRenderer(), menuFont, "AUDIO SETTINGS", purple, GlobalSettings::GetScreenWidth() / 2.0, 150, true);

		// Draw selector arrow
		UIManager::DrawText(this->game->GetRenderer(), font, ">", mainColor, settingsState->GetSelectorX(), settingsState->GetSelectorY(), false);

		// Draw menu options
		for (int i = 0; i < audioOpts.size(); i++)
		{
			float y = settingsState->GetStartY() + i * settingsState->GetSpacing();
			UIManager::DrawText(this->game->GetRenderer(), font, audioOpts[i].c_str(),
				(settingsState->GetSelected() != i) ? white : mainColor,
				settingsState->GetOptionsX(), y, false);

			// Draw sliders for the first three options
			if (i < 3)
			{
				int value = 0;
				if (i == 0) value = GlobalSettings::masterVolume;
				else if (i == 1) value = GlobalSettings::musicVolume;
				else if (i == 2) value = GlobalSettings::sfxVolume;

				// Draw slider background
				SDL_FRect bg = {
					settingsState->GetOptionsX() + 600,
					y + 12.5,
					sliderWidth,
					sliderHeight
				};
				SDL_SetRenderDrawColor(this->game->GetRenderer(), gray.r, gray.g, gray.b, gray.a);
				SDL_RenderFillRect(this->game->GetRenderer(), &bg);

				// Draw slider fill based on value
				SDL_FRect fill = bg;
				fill.w = sliderWidth * (value / 100.0f);

				if (i == settingsState->GetSelected()) SDL_SetRenderDrawColor(this->game->GetRenderer(), mainColor.r, mainColor.g, mainColor.b, mainColor.a);
				else SDL_SetRenderDrawColor(this->game->GetRenderer(), white.r, white.g, white.b, white.a);

				SDL_RenderFillRect(this->game->GetRenderer(), &fill);
			}
		}
	}
};
