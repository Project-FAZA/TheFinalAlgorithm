#include "MenuState.h"
#include "PlayState.h"
#include "CreditState.h"
#include "../Game/Game.h"
#include "SettingsState.h"
#include <iostream>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include "../Managers/UIManager.h"
#include "../Managers/AssetsManager.h"
#include "../Managers/AudioManager.h"

MenuState::MenuState(Game* g) : State(g)
{
	if (!AudioManager::IsMusicPlaying())
	{
		AudioManager::LoadMusic("Start.mp3");
		AudioManager::PlayMusic(true);
	}
}

void MenuState::HandleInput(SDL_Event& e)
{
	if (e.type == SDL_EVENT_KEY_DOWN)
	{
		// SDL_Log("Key Pressed: ");
		switch (e.key.scancode)
		{
		case SDL_SCANCODE_UP:
			AudioManager::PlaySFX("menu-click.wav");
			SDL_Log("Up arrow pressed!\n");
			selected = (selected - 1 + opts.size()) % opts.size();
			break;

		case SDL_SCANCODE_DOWN:
			AudioManager::PlaySFX("menu-click.wav");
			SDL_Log("Down arrow pressed!\n");
			selected = (selected + 1) % opts.size();
			break;

		case SDL_SCANCODE_ESCAPE:
			SDL_Log("Escape pressed!\n");
			SDL_Log("Current Selected: %s", opts[selected].c_str());
			break;

		case SDL_SCANCODE_RETURN:
			if (selected == 0)
			{
				this->game->ChangeState(new PlayState(this->game));
			}
			else if (selected == 1)
			{
				this->game->ChangeState(new SettingsState(this->game));
			}
			else if (selected == 2)
			{
				this->game->ChangeState(new CreditState(this->game));
			}
			else if (selected == 3)
			{
				this->game->running = false;

			}
			break;
		}
	}
}

void MenuState::Update()
{
	float selectorTargetY = startY + selected * spacing;

	static bool initialized = false;

	if (!initialized)
	{
		selectorY = selectorTargetY;
		initialized = true;
	}

	// Smooth animation of selector Y position
	float lerpFactor = 0.3f; // smaller = smoother
	selectorY += (selectorTargetY - selectorY) * lerpFactor;
}

void MenuState::Render()
{
	static auto menuFont = AssetsManager::LoadFont("Future Glitch.ttf", 100);

	if (!menuFont)
	{
		SDL_Log("[ERR] Menu Font not found");
	}

	static auto font = AssetsManager::LoadFont("PressStart2P-Regular.ttf", 40);

	if (!font)
	{
		SDL_Log("[ERR] Font not found");
	}

	static SDL_Color white = { 255, 255, 255, 255 };
	static SDL_Color green = { 255, 0, 150, 255 };
	static SDL_Color purple = { 255, 0, 255, 255 };

	UIManager::DrawText(this->game->GetRenderer(), menuFont, "THE FINAL ALGORITHM", purple, GlobalSettings::GetScreenWidth() / 2.0, 150, true);
	UIManager::DrawText(this->game->GetRenderer(), font, ">", green, GlobalSettings::GetScreenWidth() / 2.0 - 600, selectorY, false);

	for (int i = 0; i < opts.size(); i++)
	{
		UIManager::DrawText(this->game->GetRenderer(), font, opts[i].c_str(), (selected != i) ? white : green, GlobalSettings::GetScreenWidth() / 2 - 525, startY + i * spacing, false);
	}
}