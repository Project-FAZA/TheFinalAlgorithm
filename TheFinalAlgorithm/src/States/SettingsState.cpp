#include "SettingsState.h"
#include "../Game/Game.h"
#include "../Managers/AssetsManager.h"
#include "../Managers/UIManager.h"
#include "MenuState.h"
#include "../Globals.h"
#include <SDL3/SDL_keycode.h>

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
		UIManager::DrawText(this->game->GetRenderer(), menuFont, "VIDEO SETTINGS", purple, GlobalSettings::screenWidth / 2.0, 150, true);

		// Draw selector arrow using shared selection variables
		UIManager::DrawText(this->game->GetRenderer(), font, ">", green, settingsState->GetSelectorX(), settingsState->GetSelectorY(), false);

		// Draw menu options (using VideoSettingsState's own options)
		for (int i = 0; i < videoOpts.size(); i++)
		{
			UIManager::DrawText(
				this->game->GetRenderer(),
				font,
				videoOpts[i].c_str(),
				(settingsState->GetSelected() != i) ? white : green,
				settingsState->GetOptionsX(),
				settingsState->GetStartY() + i * settingsState->GetSpacing(),
				false
			);
		}
	}
};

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
		UIManager::DrawText(this->game->GetRenderer(), menuFont, "AUDIO SETTINGS", purple, GlobalSettings::screenWidth / 2.0, 150, true);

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
			if (selected == 0) // Video
			{
				Push(new VideoSettingsState(this->game, this));
			}
			else if (selected == 1) // Audio
			{
				Push(new AudioSettingsState(this->game, this));
			}
			else if (selected == 2) // Back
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
	static SDL_Color green = { 255, 0, 150, 255 };
	static SDL_Color purple = { 255, 0, 255, 255 };

	// Draw title
	UIManager::DrawText(this->game->GetRenderer(), menuFont, "SETTINGS", purple, GlobalSettings::screenWidth / 2.0, 150, true);

	// Draw selector arrow
	UIManager::DrawText(this->game->GetRenderer(), font, ">", green, GetSelectorX(), selectorY, false);

	// Draw menu options (using SettingsState's own rootOpts)
	for (int i = 0; i < rootOpts.size(); i++)
	{
		UIManager::DrawText(
			this->game->GetRenderer(),
			font,
			rootOpts[i].c_str(),
			(selected != i) ? white : green,
			GetOptionsX(),
			startY + i * spacing,
			false
		);
	}
}